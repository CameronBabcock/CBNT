#pragma once
// clang-format off

/// @file Ws2_32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for ws2_32.dll.
/// @note Winsock 2 networking API (above mswsock.dll + ntdll.dll).
///       Total exports: 196 | Typed wrappers: 196/196 (100.0%: 196 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 184 | Data: 0 | Untyped: 0 | Forwarded: 1 | Undocumented: 172 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::Ws2_32
{
inline constexpr const wchar_t* ModuleName = L"ws2_32.dll";
inline constexpr std::string_view ModuleId = "ws2_32";
inline constexpr std::size_t kExportCount = 196U;
inline constexpr std::size_t kTypedWrapperCount = 196U;
inline constexpr std::size_t kSemanticTypedCount = 196U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 184U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 1U;
inline constexpr std::size_t kUndocumentedCount = 172U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 196U> kExports{{
    ExportDescriptor{ "FreeAddrInfoEx", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "FreeAddrInfoExW", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "FreeAddrInfoW", 26U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetAddrInfoExA", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "NameResolution", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "GetAddrInfoExCancel", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetAddrInfoExOverlappedResult", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetAddrInfoExW", 30U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "NameResolution", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "GetAddrInfoW", 31U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "NameResolution", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetHostNameW", 32U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetNameInfoW", 33U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "NameResolution", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "InetNtopW", 34U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "NameResolution", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "InetPtonW", 35U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "NameResolution", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ProcessSocketNotifications", 36U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 7, true, "mswsock.ProcessSocketNotifications", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "SetAddrInfoExA", 37U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "NameResolution", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "SetAddrInfoExW", 38U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "NameResolution", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "WEP", 500U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "WPUCompleteOverlappedRequest", 39U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WPUGetProviderPathEx", 40U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAAccept", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAAddressToStringA", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAAddressToStringW", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAAdvertiseProvider", 44U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSAAsyncGetHostByAddr", 102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Winsock", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WSAAsyncGetHostByName", 103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSAAsyncGetProtoByName", 105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSAAsyncGetProtoByNumber", 104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSAAsyncGetServByName", 107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSAAsyncGetServByPort", 106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSAAsyncSelect", 101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Winsock", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WSACancelAsyncRequest", 108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSACancelBlockingCall", 113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Winsock", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSACleanup", 116U, ExportKind::Function, DocStatus::Documented, 26100U, 0, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSACloseEvent", 45U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSAConnect", 46U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Winsock", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WSAConnectByList", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "WSAConnectByNameA", 48U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "WSAConnectByNameW", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "WSACreateEvent", 50U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Winsock", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSADuplicateSocketA", 58U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSADuplicateSocketW", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAEnumNameSpaceProvidersA", 60U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WSAEnumNameSpaceProvidersExA", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WSAEnumNameSpaceProvidersExW", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WSAEnumNameSpaceProvidersW", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WSAEnumNetworkEvents", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAEnumProtocolsA", 65U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSAEnumProtocolsW", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSAEventSelect", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAGetLastError", 111U, ExportKind::Function, DocStatus::Documented, 26100U, 0, true, "", "Winsock", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSAGetOverlappedResult", 68U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSAGetQOSByName", 69U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSAGetServiceClassInfoA", 70U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSAGetServiceClassInfoW", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSAGetServiceClassNameByClassIdA", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSAGetServiceClassNameByClassIdW", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSAHtonl", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAHtons", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAInstallServiceClassA", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSAInstallServiceClassW", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSAIoctl", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Winsock", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "WSAIsBlocking", 114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Winsock", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSAJoinLeaf", 79U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Winsock", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "WSALookupServiceBeginA", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "NameResolution", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSALookupServiceBeginW", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "NameResolution", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSALookupServiceEnd", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSALookupServiceNextA", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "NameResolution", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSALookupServiceNextW", 84U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "NameResolution", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSANSPIoctl", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Winsock", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "WSANtohl", 86U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSANtohs", 87U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAPoll", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSAProviderCompleteAsyncCall", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSAProviderConfigChange", 90U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSARecv", 91U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Winsock", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WSARecvDisconnect", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSARecvFrom", 93U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "WSARemoveServiceClass", 94U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSAResetEvent", 95U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSASend", 96U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Winsock", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WSASendDisconnect", 97U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSASendMsg", 98U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSASendTo", 99U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "Winsock", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "WSASetBlockingHook", 109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSASetEvent", 100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSASetLastError", 112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSASetServiceA", 117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSASetServiceW", 118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WSASocketA", 119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSASocketW", 120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSAStartup", 115U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSAStringToAddressA", 121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAStringToAddressW", 122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSAUnadvertiseProvider", 123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSAUnhookBlockingHook", 110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Winsock", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WSAWaitForMultipleEvents", 124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSApSetPostRoutine", 125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WSCDeinstallProvider", 126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSCDeinstallProvider32", 127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCDeinstallProviderEx", 128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WSCEnableNSProvider", 129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSCEnableNSProvider32", 130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCEnumNameSpaceProviders32", 131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCEnumNameSpaceProvidersEx32", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCEnumProtocols", 133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSCEnumProtocols32", 134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCEnumProtocolsEx", 135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WSCGetApplicationCategory", 136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSCGetApplicationCategoryEx", 137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WSCGetProviderInfo", 138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WSCGetProviderInfo32", 139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCGetProviderPath", 140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WSCGetProviderPath32", 141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCInstallNameSpace", 142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSCInstallNameSpace32", 143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCInstallNameSpaceEx", 144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSCInstallNameSpaceEx2", 145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WSCInstallNameSpaceEx32", 146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCInstallProvider", 147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSCInstallProvider64_32", 148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCInstallProviderAndChains64_32", 149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "WSCInstallProviderEx", 150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WSCSetApplicationCategory", 152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WSCSetApplicationCategoryEx", 153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "WSCSetProviderInfo", 154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WSCSetProviderInfo32", 155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCUnInstallNameSpace", 156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WSCUnInstallNameSpace32", 157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCUnInstallNameSpaceEx2", 158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WSCUpdateProvider", 159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WSCUpdateProvider32", 160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCUpdateProviderEx", 161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WSCWriteNameSpaceOrder", 162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSCWriteNameSpaceOrder32", 163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCWriteProviderOrder", 164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WSCWriteProviderOrder32", 165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WSCWriteProviderOrderEx", 166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WahCloseApcHelper", 167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahCloseHandleHelper", 168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahCloseNotificationHandleHelper", 169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahCloseSocketHandle", 170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahCloseThread", 171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahCompleteRequest", 172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WahCreateHandleContextTable", 173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahCreateNotificationHandle", 174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahCreateSocketHandle", 175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahDestroyHandleContextTable", 176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahDisableNonIFSHandleSupport", 177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "WahEnableNonIFSHandleSupport", 178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "WahEnumerateHandleContexts", 179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WahInsertHandleContext", 180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahNotifyAllProcesses", 181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahOpenApcHelper", 182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahOpenCurrentThread", 183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahOpenHandleHelper", 184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahOpenNotificationHandleHelper", 185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WahQueueUserApc", 186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WahReferenceContextByHandle", 187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahRemoveHandleContext", 188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WahWaitForNotification", 189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WahWriteLSPEvent", 190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "__WSAFDIsSet", 151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "accept", 1U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "bind", 2U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Sockets", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "closesocket", 3U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Sockets", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "connect", 4U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "freeaddrinfo", 191U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "getaddrinfo", 192U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "gethostbyaddr", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "NameResolution", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "gethostbyname", 52U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "gethostname", 57U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "getnameinfo", 193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "NameResolution", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "getpeername", 5U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "getprotobyname", 53U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "getprotobynumber", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "getservbyname", 55U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "NameResolution", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "getservbyport", 56U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "NameResolution", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "getsockname", 6U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Sockets", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "getsockopt", 7U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "htonl", 8U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "htons", 9U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "inet_addr", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "inet_ntoa", 12U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "NameResolution", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "inet_ntop", 194U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "inet_pton", 195U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "LifecycleAndAddress", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ioctlsocket", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Winsock", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "listen", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ntohl", 14U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ntohs", 15U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "LifecycleAndAddress", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "recv", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Winsock", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "recvfrom", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "select", 18U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Winsock", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "send", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Winsock", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "sendto", 20U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Winsock", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "setsockopt", 21U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Winsock", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "shutdown", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Winsock", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "socket", 23U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Sockets", AbiSource::SdkOracleVerified, 12, false },
}};

/// @brief Dynamic wrapper for `FreeAddrInfoEx` (ord=24 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeAddrInfoEx = void(CBNT_WINAPI*)(void* pAddrInfoEx);
[[nodiscard]] inline std::expected<TFnFreeAddrInfoEx, LoadError> ResolveFreeAddrInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeAddrInfoEx>(s_cache, ModuleName, "FreeAddrInfoEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeAddrInfoEx(void* pAddrInfoEx) noexcept
{
    const auto fn = ResolveFreeAddrInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pAddrInfoEx);
    return {};
}
/// @brief Dynamic wrapper for `FreeAddrInfoExW` (ord=25 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeAddrInfoExW = void(CBNT_WINAPI*)(void* pAddrInfoEx);
[[nodiscard]] inline std::expected<TFnFreeAddrInfoExW, LoadError> ResolveFreeAddrInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeAddrInfoExW>(s_cache, ModuleName, "FreeAddrInfoExW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeAddrInfoExW(void* pAddrInfoEx) noexcept
{
    const auto fn = ResolveFreeAddrInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pAddrInfoEx);
    return {};
}
/// @brief Dynamic wrapper for `FreeAddrInfoW` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeAddrInfoW = void(CBNT_WINAPI*)(void* pAddrInfo);
[[nodiscard]] inline std::expected<TFnFreeAddrInfoW, LoadError> ResolveFreeAddrInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeAddrInfoW>(s_cache, ModuleName, "FreeAddrInfoW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeAddrInfoW(void* pAddrInfo) noexcept
{
    const auto fn = ResolveFreeAddrInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pAddrInfo);
    return {};
}
/// @brief Dynamic wrapper for `GetAddrInfoExA` (ord=27 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnGetAddrInfoExA = std::int32_t(CBNT_WINAPI*)(const char* pName, const char* pServiceName, std::uint32_t dwNameSpace, void* nspId, const void* hints, void* ppResult, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle);
[[nodiscard]] inline std::expected<TFnGetAddrInfoExA, LoadError> ResolveGetAddrInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAddrInfoExA>(s_cache, ModuleName, "GetAddrInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAddrInfoExA(const char* pName, const char* pServiceName, std::uint32_t dwNameSpace, void* nspId, const void* hints, void* ppResult, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle) noexcept
{
    const auto fn = ResolveGetAddrInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName, pServiceName, dwNameSpace, nspId, hints, ppResult, timeout, overlapped, completionRoutine, nameHandle);
}
/// @brief Dynamic wrapper for `GetAddrInfoExCancel` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetAddrInfoExCancel = std::int32_t(CBNT_WINAPI*)(HANDLE* handle);
[[nodiscard]] inline std::expected<TFnGetAddrInfoExCancel, LoadError> ResolveGetAddrInfoExCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAddrInfoExCancel>(s_cache, ModuleName, "GetAddrInfoExCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAddrInfoExCancel(HANDLE* handle) noexcept
{
    const auto fn = ResolveGetAddrInfoExCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}
/// @brief Dynamic wrapper for `GetAddrInfoExOverlappedResult` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetAddrInfoExOverlappedResult = std::int32_t(CBNT_WINAPI*)(void* overlapped);
[[nodiscard]] inline std::expected<TFnGetAddrInfoExOverlappedResult, LoadError> ResolveGetAddrInfoExOverlappedResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAddrInfoExOverlappedResult>(s_cache, ModuleName, "GetAddrInfoExOverlappedResult");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAddrInfoExOverlappedResult(void* overlapped) noexcept
{
    const auto fn = ResolveGetAddrInfoExOverlappedResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(overlapped);
}
/// @brief Dynamic wrapper for `GetAddrInfoExW` (ord=30 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnGetAddrInfoExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pName, const wchar_t* pServiceName, std::uint32_t dwNameSpace, void* nspId, const void* hints, void* ppResult, void* timeout, void* overlapped, void* completionRoutine, HANDLE* handle);
[[nodiscard]] inline std::expected<TFnGetAddrInfoExW, LoadError> ResolveGetAddrInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAddrInfoExW>(s_cache, ModuleName, "GetAddrInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAddrInfoExW(const wchar_t* pName, const wchar_t* pServiceName, std::uint32_t dwNameSpace, void* nspId, const void* hints, void* ppResult, void* timeout, void* overlapped, void* completionRoutine, HANDLE* handle) noexcept
{
    const auto fn = ResolveGetAddrInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName, pServiceName, dwNameSpace, nspId, hints, ppResult, timeout, overlapped, completionRoutine, handle);
}
/// @brief Dynamic wrapper for `GetAddrInfoW` (ord=31 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetAddrInfoW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pNodeName, const wchar_t* pServiceName, const void* pHints, void* ppResult);
[[nodiscard]] inline std::expected<TFnGetAddrInfoW, LoadError> ResolveGetAddrInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAddrInfoW>(s_cache, ModuleName, "GetAddrInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAddrInfoW(const wchar_t* pNodeName, const wchar_t* pServiceName, const void* pHints, void* ppResult) noexcept
{
    const auto fn = ResolveGetAddrInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNodeName, pServiceName, pHints, ppResult);
}
/// @brief Dynamic wrapper for `GetHostNameW` (ord=32 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetHostNameW = std::int32_t(CBNT_WINAPI*)(wchar_t* name, std::int32_t namelen);
[[nodiscard]] inline std::expected<TFnGetHostNameW, LoadError> ResolveGetHostNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetHostNameW>(s_cache, ModuleName, "GetHostNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetHostNameW(wchar_t* name, std::int32_t namelen) noexcept
{
    const auto fn = ResolveGetHostNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, namelen);
}
/// @brief Dynamic wrapper for `GetNameInfoW` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnGetNameInfoW = std::int32_t(CBNT_WINAPI*)(const void* pSockaddr, std::int32_t sockaddrLength, void* pNodeBuffer, std::uint32_t nodeBufferSize, void* pServiceBuffer, std::uint32_t serviceBufferSize, std::int32_t flags);
[[nodiscard]] inline std::expected<TFnGetNameInfoW, LoadError> ResolveGetNameInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNameInfoW>(s_cache, ModuleName, "GetNameInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetNameInfoW(const void* pSockaddr, std::int32_t sockaddrLength, void* pNodeBuffer, std::uint32_t nodeBufferSize, void* pServiceBuffer, std::uint32_t serviceBufferSize, std::int32_t flags) noexcept
{
    const auto fn = ResolveGetNameInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSockaddr, sockaddrLength, pNodeBuffer, nodeBufferSize, pServiceBuffer, serviceBufferSize, flags);
}
/// @brief Dynamic wrapper for `InetNtopW` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnInetNtopW = const wchar_t*(CBNT_WINAPI*)(std::int32_t family, const void* pAddr, wchar_t* pStringBuf, std::size_t stringBufSize);
[[nodiscard]] inline std::expected<TFnInetNtopW, LoadError> ResolveInetNtopW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInetNtopW>(s_cache, ModuleName, "InetNtopW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeInetNtopW(std::int32_t family, const void* pAddr, wchar_t* pStringBuf, std::size_t stringBufSize) noexcept
{
    const auto fn = ResolveInetNtopW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(family, pAddr, pStringBuf, stringBufSize);
}
/// @brief Dynamic wrapper for `InetPtonW` (ord=35 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInetPtonW = std::int32_t(CBNT_WINAPI*)(std::int32_t family, const wchar_t* pszAddrString, void* pAddrBuf);
[[nodiscard]] inline std::expected<TFnInetPtonW, LoadError> ResolveInetPtonW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInetPtonW>(s_cache, ModuleName, "InetPtonW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInetPtonW(std::int32_t family, const wchar_t* pszAddrString, void* pAddrBuf) noexcept
{
    const auto fn = ResolveInetPtonW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(family, pszAddrString, pAddrBuf);
}
/// @brief Dynamic wrapper for `ProcessSocketNotifications` (ord=36 | minBuild=26100 | abi=sdk_header_no_wow | fwd=mswsock.ProcessSocketNotifications).
using TFnProcessSocketNotifications = std::uint32_t(CBNT_WINAPI*)(HANDLE completionPort, std::uint32_t registrationCount, void* registrationInfos, std::uint32_t timeoutMs, std::uint32_t completionCount, void* completionPortEntries, std::uint32_t* receivedEntryCount);
[[nodiscard]] inline std::expected<TFnProcessSocketNotifications, LoadError> ResolveProcessSocketNotifications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessSocketNotifications>(s_cache, ModuleName, "ProcessSocketNotifications");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessSocketNotifications(HANDLE completionPort, std::uint32_t registrationCount, void* registrationInfos, std::uint32_t timeoutMs, std::uint32_t completionCount, void* completionPortEntries, std::uint32_t* receivedEntryCount) noexcept
{
    const auto fn = ResolveProcessSocketNotifications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(completionPort, registrationCount, registrationInfos, timeoutMs, completionCount, completionPortEntries, receivedEntryCount);
}
/// @brief Dynamic wrapper for `SetAddrInfoExA` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnSetAddrInfoExA = std::int32_t(CBNT_WINAPI*)(const char* pName, const char* pServiceName, void* pAddresses, std::uint32_t dwAddressCount, void* blob, std::uint32_t dwFlags, std::uint32_t dwNameSpace, void* nspId, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle);
[[nodiscard]] inline std::expected<TFnSetAddrInfoExA, LoadError> ResolveSetAddrInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetAddrInfoExA>(s_cache, ModuleName, "SetAddrInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetAddrInfoExA(const char* pName, const char* pServiceName, void* pAddresses, std::uint32_t dwAddressCount, void* blob, std::uint32_t dwFlags, std::uint32_t dwNameSpace, void* nspId, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle) noexcept
{
    const auto fn = ResolveSetAddrInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName, pServiceName, pAddresses, dwAddressCount, blob, dwFlags, dwNameSpace, nspId, timeout, overlapped, completionRoutine, nameHandle);
}
/// @brief Dynamic wrapper for `SetAddrInfoExW` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnSetAddrInfoExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pName, const wchar_t* pServiceName, void* pAddresses, std::uint32_t dwAddressCount, void* blob, std::uint32_t dwFlags, std::uint32_t dwNameSpace, void* nspId, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle);
[[nodiscard]] inline std::expected<TFnSetAddrInfoExW, LoadError> ResolveSetAddrInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetAddrInfoExW>(s_cache, ModuleName, "SetAddrInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetAddrInfoExW(const wchar_t* pName, const wchar_t* pServiceName, void* pAddresses, std::uint32_t dwAddressCount, void* blob, std::uint32_t dwFlags, std::uint32_t dwNameSpace, void* nspId, void* timeout, void* overlapped, void* completionRoutine, HANDLE* nameHandle) noexcept
{
    const auto fn = ResolveSetAddrInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName, pServiceName, pAddresses, dwAddressCount, blob, dwFlags, dwNameSpace, nspId, timeout, overlapped, completionRoutine, nameHandle);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=500 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnWEP = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWEP, LoadError> ResolveWEP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWEP>(s_cache, ModuleName, "WEP");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWEP() noexcept
{
    const auto fn = ResolveWEP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WPUCompleteOverlappedRequest` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWPUCompleteOverlappedRequest = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* overlapped, std::uint32_t dwError, std::uint32_t cbTransferred, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWPUCompleteOverlappedRequest, LoadError> ResolveWPUCompleteOverlappedRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWPUCompleteOverlappedRequest>(s_cache, ModuleName, "WPUCompleteOverlappedRequest");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWPUCompleteOverlappedRequest(std::uintptr_t s, void* overlapped, std::uint32_t dwError, std::uint32_t cbTransferred, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWPUCompleteOverlappedRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, overlapped, dwError, cbTransferred, outInt);
}
/// @brief Dynamic wrapper for `WPUGetProviderPathEx` (ord=40 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWPUGetProviderPathEx = std::uintptr_t(CBNT_WINAPI*)(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnWPUGetProviderPathEx, LoadError> ResolveWPUGetProviderPathEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWPUGetProviderPathEx>(s_cache, ModuleName, "WPUGetProviderPathEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWPUGetProviderPathEx(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, void* context, void* context2) noexcept
{
    const auto fn = ResolveWPUGetProviderPathEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, providerDllPathLen, context, context2);
}
/// @brief Dynamic wrapper for `WSAAccept` (ord=41 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSAAccept = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t s, void* addr, std::int32_t* addrlen, void* condition, std::uintptr_t dwCallbackData);
[[nodiscard]] inline std::expected<TFnWSAAccept, LoadError> ResolveWSAAccept() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAccept>(s_cache, ModuleName, "WSAAccept");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSAAccept(std::uintptr_t s, void* addr, std::int32_t* addrlen, void* condition, std::uintptr_t dwCallbackData) noexcept
{
    const auto fn = ResolveWSAAccept();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, addr, addrlen, condition, dwCallbackData);
}
/// @brief Dynamic wrapper for `WSAAddressToStringA` (ord=42 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSAAddressToStringA = std::int32_t(CBNT_WINAPI*)(void* lpsaAddress, std::uint32_t dwAddressLength, void* protocolInfo, char* addressString, std::uint32_t* addressStringLength);
[[nodiscard]] inline std::expected<TFnWSAAddressToStringA, LoadError> ResolveWSAAddressToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAddressToStringA>(s_cache, ModuleName, "WSAAddressToStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAAddressToStringA(void* lpsaAddress, std::uint32_t dwAddressLength, void* protocolInfo, char* addressString, std::uint32_t* addressStringLength) noexcept
{
    const auto fn = ResolveWSAAddressToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpsaAddress, dwAddressLength, protocolInfo, addressString, addressStringLength);
}
/// @brief Dynamic wrapper for `WSAAddressToStringW` (ord=43 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSAAddressToStringW = std::int32_t(CBNT_WINAPI*)(void* lpsaAddress, std::uint32_t dwAddressLength, void* protocolInfo, wchar_t* addressString, std::uint32_t* addressStringLength);
[[nodiscard]] inline std::expected<TFnWSAAddressToStringW, LoadError> ResolveWSAAddressToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAddressToStringW>(s_cache, ModuleName, "WSAAddressToStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAAddressToStringW(void* lpsaAddress, std::uint32_t dwAddressLength, void* protocolInfo, wchar_t* addressString, std::uint32_t* addressStringLength) noexcept
{
    const auto fn = ResolveWSAAddressToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpsaAddress, dwAddressLength, protocolInfo, addressString, addressStringLength);
}
/// @brief Dynamic wrapper for `WSAAdvertiseProvider` (ord=44 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSAAdvertiseProvider = std::int32_t(CBNT_WINAPI*)(const void* puuidProviderId, void* pNSPv2Routine);
[[nodiscard]] inline std::expected<TFnWSAAdvertiseProvider, LoadError> ResolveWSAAdvertiseProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAdvertiseProvider>(s_cache, ModuleName, "WSAAdvertiseProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAAdvertiseProvider(const void* puuidProviderId, void* pNSPv2Routine) noexcept
{
    const auto fn = ResolveWSAAdvertiseProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(puuidProviderId, pNSPv2Routine);
}
/// @brief Dynamic wrapper for `WSAAsyncGetHostByAddr` (ord=102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWSAAsyncGetHostByAddr = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, const char* addr, std::int32_t len, std::int32_t type, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetHostByAddr, LoadError> ResolveWSAAsyncGetHostByAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetHostByAddr>(s_cache, ModuleName, "WSAAsyncGetHostByAddr");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetHostByAddr(HWND hWnd, std::uint32_t wMsg, const char* addr, std::int32_t len, std::int32_t type, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetHostByAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, addr, len, type, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncGetHostByName` (ord=103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSAAsyncGetHostByName = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, const char* name, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetHostByName, LoadError> ResolveWSAAsyncGetHostByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetHostByName>(s_cache, ModuleName, "WSAAsyncGetHostByName");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetHostByName(HWND hWnd, std::uint32_t wMsg, const char* name, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetHostByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, name, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncGetProtoByName` (ord=105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSAAsyncGetProtoByName = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, const char* name, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetProtoByName, LoadError> ResolveWSAAsyncGetProtoByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetProtoByName>(s_cache, ModuleName, "WSAAsyncGetProtoByName");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetProtoByName(HWND hWnd, std::uint32_t wMsg, const char* name, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetProtoByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, name, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncGetProtoByNumber` (ord=104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSAAsyncGetProtoByNumber = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, std::int32_t number, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetProtoByNumber, LoadError> ResolveWSAAsyncGetProtoByNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetProtoByNumber>(s_cache, ModuleName, "WSAAsyncGetProtoByNumber");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetProtoByNumber(HWND hWnd, std::uint32_t wMsg, std::int32_t number, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetProtoByNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, number, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncGetServByName` (ord=107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSAAsyncGetServByName = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, const char* name, const char* proto, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetServByName, LoadError> ResolveWSAAsyncGetServByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetServByName>(s_cache, ModuleName, "WSAAsyncGetServByName");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetServByName(HWND hWnd, std::uint32_t wMsg, const char* name, const char* proto, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetServByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, name, proto, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncGetServByPort` (ord=106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSAAsyncGetServByPort = HANDLE(CBNT_WINAPI*)(HWND hWnd, std::uint32_t wMsg, std::int32_t port, const char* proto, char* buf, std::int32_t buflen);
[[nodiscard]] inline std::expected<TFnWSAAsyncGetServByPort, LoadError> ResolveWSAAsyncGetServByPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncGetServByPort>(s_cache, ModuleName, "WSAAsyncGetServByPort");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeWSAAsyncGetServByPort(HWND hWnd, std::uint32_t wMsg, std::int32_t port, const char* proto, char* buf, std::int32_t buflen) noexcept
{
    const auto fn = ResolveWSAAsyncGetServByPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, wMsg, port, proto, buf, buflen);
}
/// @brief Dynamic wrapper for `WSAAsyncSelect` (ord=101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWSAAsyncSelect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, HWND hWnd, std::uint32_t wMsg, std::int32_t lEvent);
[[nodiscard]] inline std::expected<TFnWSAAsyncSelect, LoadError> ResolveWSAAsyncSelect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAAsyncSelect>(s_cache, ModuleName, "WSAAsyncSelect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAAsyncSelect(std::uintptr_t s, HWND hWnd, std::uint32_t wMsg, std::int32_t lEvent) noexcept
{
    const auto fn = ResolveWSAAsyncSelect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hWnd, wMsg, lEvent);
}
/// @brief Dynamic wrapper for `WSACancelAsyncRequest` (ord=108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSACancelAsyncRequest = std::int32_t(CBNT_WINAPI*)(HANDLE hAsyncTaskHandle);
[[nodiscard]] inline std::expected<TFnWSACancelAsyncRequest, LoadError> ResolveWSACancelAsyncRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSACancelAsyncRequest>(s_cache, ModuleName, "WSACancelAsyncRequest");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSACancelAsyncRequest(HANDLE hAsyncTaskHandle) noexcept
{
    const auto fn = ResolveWSACancelAsyncRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsyncTaskHandle);
}
/// @brief Dynamic wrapper for `WSACancelBlockingCall` (ord=113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSACancelBlockingCall = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSACancelBlockingCall, LoadError> ResolveWSACancelBlockingCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSACancelBlockingCall>(s_cache, ModuleName, "WSACancelBlockingCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSACancelBlockingCall() noexcept
{
    const auto fn = ResolveWSACancelBlockingCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSACleanup` (ord=116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSACleanup = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSACleanup, LoadError> ResolveWSACleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSACleanup>(s_cache, ModuleName, "WSACleanup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSACleanup() noexcept
{
    const auto fn = ResolveWSACleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSACloseEvent` (ord=45 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSACloseEvent = std::int32_t(CBNT_WINAPI*)(void* hEvent);
[[nodiscard]] inline std::expected<TFnWSACloseEvent, LoadError> ResolveWSACloseEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSACloseEvent>(s_cache, ModuleName, "WSACloseEvent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSACloseEvent(void* hEvent) noexcept
{
    const auto fn = ResolveWSACloseEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEvent);
}
/// @brief Dynamic wrapper for `WSAConnect` (ord=46 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWSAConnect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const void* name, std::int32_t namelen, void* callerData, void* calleeData, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnWSAConnect, LoadError> ResolveWSAConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAConnect>(s_cache, ModuleName, "WSAConnect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAConnect(std::uintptr_t s, const void* name, std::int32_t namelen, void* callerData, void* calleeData, void* context, void* context2) noexcept
{
    const auto fn = ResolveWSAConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, name, namelen, callerData, calleeData, context, context2);
}
/// @brief Dynamic wrapper for `WSAConnectByList` (ord=47 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnWSAConnectByList = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* socketAddress, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved);
[[nodiscard]] inline std::expected<TFnWSAConnectByList, LoadError> ResolveWSAConnectByList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAConnectByList>(s_cache, ModuleName, "WSAConnectByList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAConnectByList(std::uintptr_t s, void* socketAddress, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved) noexcept
{
    const auto fn = ResolveWSAConnectByList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, socketAddress, localAddressLength, localAddress, remoteAddressLength, remoteAddress, timeout, reserved);
}
/// @brief Dynamic wrapper for `WSAConnectByNameA` (ord=48 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnWSAConnectByNameA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const char* nodename, const char* servicename, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved);
[[nodiscard]] inline std::expected<TFnWSAConnectByNameA, LoadError> ResolveWSAConnectByNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAConnectByNameA>(s_cache, ModuleName, "WSAConnectByNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAConnectByNameA(std::uintptr_t s, const char* nodename, const char* servicename, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved) noexcept
{
    const auto fn = ResolveWSAConnectByNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, nodename, servicename, localAddressLength, localAddress, remoteAddressLength, remoteAddress, timeout, reserved);
}
/// @brief Dynamic wrapper for `WSAConnectByNameW` (ord=49 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnWSAConnectByNameW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, wchar_t* nodename, wchar_t* servicename, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved);
[[nodiscard]] inline std::expected<TFnWSAConnectByNameW, LoadError> ResolveWSAConnectByNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAConnectByNameW>(s_cache, ModuleName, "WSAConnectByNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAConnectByNameW(std::uintptr_t s, wchar_t* nodename, wchar_t* servicename, std::uint32_t* localAddressLength, void* localAddress, std::uint32_t* remoteAddressLength, void* remoteAddress, const void* timeout, void* reserved) noexcept
{
    const auto fn = ResolveWSAConnectByNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, nodename, servicename, localAddressLength, localAddress, remoteAddressLength, remoteAddress, timeout, reserved);
}
/// @brief Dynamic wrapper for `WSACreateEvent` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSACreateEvent = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSACreateEvent, LoadError> ResolveWSACreateEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSACreateEvent>(s_cache, ModuleName, "WSACreateEvent");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWSACreateEvent() noexcept
{
    const auto fn = ResolveWSACreateEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSADuplicateSocketA` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSADuplicateSocketA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t dwProcessId, void* protocolInfo);
[[nodiscard]] inline std::expected<TFnWSADuplicateSocketA, LoadError> ResolveWSADuplicateSocketA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSADuplicateSocketA>(s_cache, ModuleName, "WSADuplicateSocketA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSADuplicateSocketA(std::uintptr_t s, std::uint32_t dwProcessId, void* protocolInfo) noexcept
{
    const auto fn = ResolveWSADuplicateSocketA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, dwProcessId, protocolInfo);
}
/// @brief Dynamic wrapper for `WSADuplicateSocketW` (ord=59 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSADuplicateSocketW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t dwProcessId, void* protocolInfo);
[[nodiscard]] inline std::expected<TFnWSADuplicateSocketW, LoadError> ResolveWSADuplicateSocketW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSADuplicateSocketW>(s_cache, ModuleName, "WSADuplicateSocketW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSADuplicateSocketW(std::uintptr_t s, std::uint32_t dwProcessId, void* protocolInfo) noexcept
{
    const auto fn = ResolveWSADuplicateSocketW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, dwProcessId, protocolInfo);
}
/// @brief Dynamic wrapper for `WSAEnumNameSpaceProvidersA` (ord=60 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWSAEnumNameSpaceProvidersA = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* lpnspBuffer);
[[nodiscard]] inline std::expected<TFnWSAEnumNameSpaceProvidersA, LoadError> ResolveWSAEnumNameSpaceProvidersA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumNameSpaceProvidersA>(s_cache, ModuleName, "WSAEnumNameSpaceProvidersA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumNameSpaceProvidersA(std::uint32_t* bufferLength, void* lpnspBuffer) noexcept
{
    const auto fn = ResolveWSAEnumNameSpaceProvidersA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, lpnspBuffer);
}
/// @brief Dynamic wrapper for `WSAEnumNameSpaceProvidersExA` (ord=61 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWSAEnumNameSpaceProvidersExA = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* lpnspBuffer);
[[nodiscard]] inline std::expected<TFnWSAEnumNameSpaceProvidersExA, LoadError> ResolveWSAEnumNameSpaceProvidersExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumNameSpaceProvidersExA>(s_cache, ModuleName, "WSAEnumNameSpaceProvidersExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumNameSpaceProvidersExA(std::uint32_t* bufferLength, void* lpnspBuffer) noexcept
{
    const auto fn = ResolveWSAEnumNameSpaceProvidersExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, lpnspBuffer);
}
/// @brief Dynamic wrapper for `WSAEnumNameSpaceProvidersExW` (ord=62 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWSAEnumNameSpaceProvidersExW = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* lpnspBuffer);
[[nodiscard]] inline std::expected<TFnWSAEnumNameSpaceProvidersExW, LoadError> ResolveWSAEnumNameSpaceProvidersExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumNameSpaceProvidersExW>(s_cache, ModuleName, "WSAEnumNameSpaceProvidersExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumNameSpaceProvidersExW(std::uint32_t* bufferLength, void* lpnspBuffer) noexcept
{
    const auto fn = ResolveWSAEnumNameSpaceProvidersExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, lpnspBuffer);
}
/// @brief Dynamic wrapper for `WSAEnumNameSpaceProvidersW` (ord=63 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWSAEnumNameSpaceProvidersW = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* lpnspBuffer);
[[nodiscard]] inline std::expected<TFnWSAEnumNameSpaceProvidersW, LoadError> ResolveWSAEnumNameSpaceProvidersW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumNameSpaceProvidersW>(s_cache, ModuleName, "WSAEnumNameSpaceProvidersW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumNameSpaceProvidersW(std::uint32_t* bufferLength, void* lpnspBuffer) noexcept
{
    const auto fn = ResolveWSAEnumNameSpaceProvidersW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, lpnspBuffer);
}
/// @brief Dynamic wrapper for `WSAEnumNetworkEvents` (ord=64 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAEnumNetworkEvents = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* hEventObject, void* networkEvents);
[[nodiscard]] inline std::expected<TFnWSAEnumNetworkEvents, LoadError> ResolveWSAEnumNetworkEvents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumNetworkEvents>(s_cache, ModuleName, "WSAEnumNetworkEvents");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumNetworkEvents(std::uintptr_t s, void* hEventObject, void* networkEvents) noexcept
{
    const auto fn = ResolveWSAEnumNetworkEvents();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hEventObject, networkEvents);
}
/// @brief Dynamic wrapper for `WSAEnumProtocolsA` (ord=65 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSAEnumProtocolsA = std::int32_t(CBNT_WINAPI*)(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnWSAEnumProtocolsA, LoadError> ResolveWSAEnumProtocolsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumProtocolsA>(s_cache, ModuleName, "WSAEnumProtocolsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumProtocolsA(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveWSAEnumProtocolsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpiProtocols, protocolBuffer, bufferLength);
}
/// @brief Dynamic wrapper for `WSAEnumProtocolsW` (ord=66 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSAEnumProtocolsW = std::int32_t(CBNT_WINAPI*)(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnWSAEnumProtocolsW, LoadError> ResolveWSAEnumProtocolsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEnumProtocolsW>(s_cache, ModuleName, "WSAEnumProtocolsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEnumProtocolsW(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveWSAEnumProtocolsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpiProtocols, protocolBuffer, bufferLength);
}
/// @brief Dynamic wrapper for `WSAEventSelect` (ord=67 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAEventSelect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* hEventObject, std::int32_t lNetworkEvents);
[[nodiscard]] inline std::expected<TFnWSAEventSelect, LoadError> ResolveWSAEventSelect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAEventSelect>(s_cache, ModuleName, "WSAEventSelect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAEventSelect(std::uintptr_t s, void* hEventObject, std::int32_t lNetworkEvents) noexcept
{
    const auto fn = ResolveWSAEventSelect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hEventObject, lNetworkEvents);
}
/// @brief Dynamic wrapper for `WSAGetLastError` (ord=111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSAGetLastError = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSAGetLastError, LoadError> ResolveWSAGetLastError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetLastError>(s_cache, ModuleName, "WSAGetLastError");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetLastError() noexcept
{
    const auto fn = ResolveWSAGetLastError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSAGetOverlappedResult` (ord=68 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSAGetOverlappedResult = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* overlapped, std::uint32_t* transfer, std::int32_t fWait, std::uint32_t* flags);
[[nodiscard]] inline std::expected<TFnWSAGetOverlappedResult, LoadError> ResolveWSAGetOverlappedResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetOverlappedResult>(s_cache, ModuleName, "WSAGetOverlappedResult");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetOverlappedResult(std::uintptr_t s, void* overlapped, std::uint32_t* transfer, std::int32_t fWait, std::uint32_t* flags) noexcept
{
    const auto fn = ResolveWSAGetOverlappedResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, overlapped, transfer, fWait, flags);
}
/// @brief Dynamic wrapper for `WSAGetQOSByName` (ord=69 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSAGetQOSByName = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* QOSName, void* context);
[[nodiscard]] inline std::expected<TFnWSAGetQOSByName, LoadError> ResolveWSAGetQOSByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetQOSByName>(s_cache, ModuleName, "WSAGetQOSByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetQOSByName(std::uintptr_t s, void* QOSName, void* context) noexcept
{
    const auto fn = ResolveWSAGetQOSByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, QOSName, context);
}
/// @brief Dynamic wrapper for `WSAGetServiceClassInfoA` (ord=70 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSAGetServiceClassInfoA = std::int32_t(CBNT_WINAPI*)(void* providerId, void* serviceClassId, std::uint32_t* bufSize, void* serviceClassInfo);
[[nodiscard]] inline std::expected<TFnWSAGetServiceClassInfoA, LoadError> ResolveWSAGetServiceClassInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetServiceClassInfoA>(s_cache, ModuleName, "WSAGetServiceClassInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetServiceClassInfoA(void* providerId, void* serviceClassId, std::uint32_t* bufSize, void* serviceClassInfo) noexcept
{
    const auto fn = ResolveWSAGetServiceClassInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, serviceClassId, bufSize, serviceClassInfo);
}
/// @brief Dynamic wrapper for `WSAGetServiceClassInfoW` (ord=71 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSAGetServiceClassInfoW = std::int32_t(CBNT_WINAPI*)(void* providerId, void* serviceClassId, std::uint32_t* bufSize, void* serviceClassInfo);
[[nodiscard]] inline std::expected<TFnWSAGetServiceClassInfoW, LoadError> ResolveWSAGetServiceClassInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetServiceClassInfoW>(s_cache, ModuleName, "WSAGetServiceClassInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetServiceClassInfoW(void* providerId, void* serviceClassId, std::uint32_t* bufSize, void* serviceClassInfo) noexcept
{
    const auto fn = ResolveWSAGetServiceClassInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, serviceClassId, bufSize, serviceClassInfo);
}
/// @brief Dynamic wrapper for `WSAGetServiceClassNameByClassIdA` (ord=72 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSAGetServiceClassNameByClassIdA = std::int32_t(CBNT_WINAPI*)(void* serviceClassId, char* serviceClassName, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnWSAGetServiceClassNameByClassIdA, LoadError> ResolveWSAGetServiceClassNameByClassIdA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetServiceClassNameByClassIdA>(s_cache, ModuleName, "WSAGetServiceClassNameByClassIdA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetServiceClassNameByClassIdA(void* serviceClassId, char* serviceClassName, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveWSAGetServiceClassNameByClassIdA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceClassId, serviceClassName, bufferLength);
}
/// @brief Dynamic wrapper for `WSAGetServiceClassNameByClassIdW` (ord=73 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSAGetServiceClassNameByClassIdW = std::int32_t(CBNT_WINAPI*)(void* serviceClassId, wchar_t* serviceClassName, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnWSAGetServiceClassNameByClassIdW, LoadError> ResolveWSAGetServiceClassNameByClassIdW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAGetServiceClassNameByClassIdW>(s_cache, ModuleName, "WSAGetServiceClassNameByClassIdW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAGetServiceClassNameByClassIdW(void* serviceClassId, wchar_t* serviceClassName, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveWSAGetServiceClassNameByClassIdW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceClassId, serviceClassName, bufferLength);
}
/// @brief Dynamic wrapper for `WSAHtonl` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAHtonl = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t hostlong, std::uint32_t* lpnetlong);
[[nodiscard]] inline std::expected<TFnWSAHtonl, LoadError> ResolveWSAHtonl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAHtonl>(s_cache, ModuleName, "WSAHtonl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAHtonl(std::uintptr_t s, std::uint32_t hostlong, std::uint32_t* lpnetlong) noexcept
{
    const auto fn = ResolveWSAHtonl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hostlong, lpnetlong);
}
/// @brief Dynamic wrapper for `WSAHtons` (ord=75 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAHtons = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint16_t hostshort, std::uint16_t* lpnetshort);
[[nodiscard]] inline std::expected<TFnWSAHtons, LoadError> ResolveWSAHtons() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAHtons>(s_cache, ModuleName, "WSAHtons");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAHtons(std::uintptr_t s, std::uint16_t hostshort, std::uint16_t* lpnetshort) noexcept
{
    const auto fn = ResolveWSAHtons();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hostshort, lpnetshort);
}
/// @brief Dynamic wrapper for `WSAInstallServiceClassA` (ord=76 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSAInstallServiceClassA = std::int32_t(CBNT_WINAPI*)(void* serviceClassInfo);
[[nodiscard]] inline std::expected<TFnWSAInstallServiceClassA, LoadError> ResolveWSAInstallServiceClassA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAInstallServiceClassA>(s_cache, ModuleName, "WSAInstallServiceClassA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAInstallServiceClassA(void* serviceClassInfo) noexcept
{
    const auto fn = ResolveWSAInstallServiceClassA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceClassInfo);
}
/// @brief Dynamic wrapper for `WSAInstallServiceClassW` (ord=77 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSAInstallServiceClassW = std::int32_t(CBNT_WINAPI*)(void* serviceClassInfo);
[[nodiscard]] inline std::expected<TFnWSAInstallServiceClassW, LoadError> ResolveWSAInstallServiceClassW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAInstallServiceClassW>(s_cache, ModuleName, "WSAInstallServiceClassW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAInstallServiceClassW(void* serviceClassInfo) noexcept
{
    const auto fn = ResolveWSAInstallServiceClassW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceClassInfo);
}
/// @brief Dynamic wrapper for `WSAIoctl` (ord=78 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnWSAIoctl = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t dwIoControlCode, void* inBuffer, std::uint32_t cbInBuffer, void* outBuffer, std::uint32_t cbOutBuffer, std::uint32_t* bytesReturned, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSAIoctl, LoadError> ResolveWSAIoctl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAIoctl>(s_cache, ModuleName, "WSAIoctl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAIoctl(std::uintptr_t s, std::uint32_t dwIoControlCode, void* inBuffer, std::uint32_t cbInBuffer, void* outBuffer, std::uint32_t cbOutBuffer, std::uint32_t* bytesReturned, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSAIoctl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, dwIoControlCode, inBuffer, cbInBuffer, outBuffer, cbOutBuffer, bytesReturned, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSAIsBlocking` (ord=114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSAIsBlocking = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSAIsBlocking, LoadError> ResolveWSAIsBlocking() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAIsBlocking>(s_cache, ModuleName, "WSAIsBlocking");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAIsBlocking() noexcept
{
    const auto fn = ResolveWSAIsBlocking();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSAJoinLeaf` (ord=79 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnWSAJoinLeaf = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t s, const void* name, std::int32_t namelen, void* callerData, void* calleeData, void* context, void* context2, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWSAJoinLeaf, LoadError> ResolveWSAJoinLeaf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAJoinLeaf>(s_cache, ModuleName, "WSAJoinLeaf");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSAJoinLeaf(std::uintptr_t s, const void* name, std::int32_t namelen, void* callerData, void* calleeData, void* context, void* context2, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWSAJoinLeaf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, name, namelen, callerData, calleeData, context, context2, dwFlags);
}
/// @brief Dynamic wrapper for `WSALookupServiceBeginA` (ord=80 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSALookupServiceBeginA = std::int32_t(CBNT_WINAPI*)(void* lpqsRestrictions, std::uint32_t dwControlFlags, HANDLE* lphLookup);
[[nodiscard]] inline std::expected<TFnWSALookupServiceBeginA, LoadError> ResolveWSALookupServiceBeginA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSALookupServiceBeginA>(s_cache, ModuleName, "WSALookupServiceBeginA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSALookupServiceBeginA(void* lpqsRestrictions, std::uint32_t dwControlFlags, HANDLE* lphLookup) noexcept
{
    const auto fn = ResolveWSALookupServiceBeginA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpqsRestrictions, dwControlFlags, lphLookup);
}
/// @brief Dynamic wrapper for `WSALookupServiceBeginW` (ord=81 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSALookupServiceBeginW = std::int32_t(CBNT_WINAPI*)(void* lpqsRestrictions, std::uint32_t dwControlFlags, HANDLE* lphLookup);
[[nodiscard]] inline std::expected<TFnWSALookupServiceBeginW, LoadError> ResolveWSALookupServiceBeginW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSALookupServiceBeginW>(s_cache, ModuleName, "WSALookupServiceBeginW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSALookupServiceBeginW(void* lpqsRestrictions, std::uint32_t dwControlFlags, HANDLE* lphLookup) noexcept
{
    const auto fn = ResolveWSALookupServiceBeginW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpqsRestrictions, dwControlFlags, lphLookup);
}
/// @brief Dynamic wrapper for `WSALookupServiceEnd` (ord=82 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSALookupServiceEnd = std::int32_t(CBNT_WINAPI*)(HANDLE hLookup);
[[nodiscard]] inline std::expected<TFnWSALookupServiceEnd, LoadError> ResolveWSALookupServiceEnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSALookupServiceEnd>(s_cache, ModuleName, "WSALookupServiceEnd");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSALookupServiceEnd(HANDLE hLookup) noexcept
{
    const auto fn = ResolveWSALookupServiceEnd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLookup);
}
/// @brief Dynamic wrapper for `WSALookupServiceNextA` (ord=83 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSALookupServiceNextA = std::int32_t(CBNT_WINAPI*)(HANDLE hLookup, std::uint32_t dwControlFlags, std::uint32_t* bufferLength, void* lpqsResults);
[[nodiscard]] inline std::expected<TFnWSALookupServiceNextA, LoadError> ResolveWSALookupServiceNextA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSALookupServiceNextA>(s_cache, ModuleName, "WSALookupServiceNextA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSALookupServiceNextA(HANDLE hLookup, std::uint32_t dwControlFlags, std::uint32_t* bufferLength, void* lpqsResults) noexcept
{
    const auto fn = ResolveWSALookupServiceNextA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLookup, dwControlFlags, bufferLength, lpqsResults);
}
/// @brief Dynamic wrapper for `WSALookupServiceNextW` (ord=84 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSALookupServiceNextW = std::int32_t(CBNT_WINAPI*)(HANDLE hLookup, std::uint32_t dwControlFlags, std::uint32_t* bufferLength, void* lpqsResults);
[[nodiscard]] inline std::expected<TFnWSALookupServiceNextW, LoadError> ResolveWSALookupServiceNextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSALookupServiceNextW>(s_cache, ModuleName, "WSALookupServiceNextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSALookupServiceNextW(HANDLE hLookup, std::uint32_t dwControlFlags, std::uint32_t* bufferLength, void* lpqsResults) noexcept
{
    const auto fn = ResolveWSALookupServiceNextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLookup, dwControlFlags, bufferLength, lpqsResults);
}
/// @brief Dynamic wrapper for `WSANSPIoctl` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnWSANSPIoctl = std::int32_t(CBNT_WINAPI*)(HANDLE hLookup, std::uint32_t dwControlCode, void* inBuffer, std::uint32_t cbInBuffer, void* outBuffer, std::uint32_t cbOutBuffer, std::uint32_t* bytesReturned, void* completion);
[[nodiscard]] inline std::expected<TFnWSANSPIoctl, LoadError> ResolveWSANSPIoctl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSANSPIoctl>(s_cache, ModuleName, "WSANSPIoctl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSANSPIoctl(HANDLE hLookup, std::uint32_t dwControlCode, void* inBuffer, std::uint32_t cbInBuffer, void* outBuffer, std::uint32_t cbOutBuffer, std::uint32_t* bytesReturned, void* completion) noexcept
{
    const auto fn = ResolveWSANSPIoctl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLookup, dwControlCode, inBuffer, cbInBuffer, outBuffer, cbOutBuffer, bytesReturned, completion);
}
/// @brief Dynamic wrapper for `WSANtohl` (ord=86 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSANtohl = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t netlong, std::uint32_t* lphostlong);
[[nodiscard]] inline std::expected<TFnWSANtohl, LoadError> ResolveWSANtohl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSANtohl>(s_cache, ModuleName, "WSANtohl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSANtohl(std::uintptr_t s, std::uint32_t netlong, std::uint32_t* lphostlong) noexcept
{
    const auto fn = ResolveWSANtohl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, netlong, lphostlong);
}
/// @brief Dynamic wrapper for `WSANtohs` (ord=87 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSANtohs = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint16_t netshort, std::uint16_t* lphostshort);
[[nodiscard]] inline std::expected<TFnWSANtohs, LoadError> ResolveWSANtohs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSANtohs>(s_cache, ModuleName, "WSANtohs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSANtohs(std::uintptr_t s, std::uint16_t netshort, std::uint16_t* lphostshort) noexcept
{
    const auto fn = ResolveWSANtohs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, netshort, lphostshort);
}
/// @brief Dynamic wrapper for `WSAPoll` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAPoll = std::int32_t(CBNT_WINAPI*)(void* fdArray, std::uint32_t fds, std::int32_t timeout);
[[nodiscard]] inline std::expected<TFnWSAPoll, LoadError> ResolveWSAPoll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAPoll>(s_cache, ModuleName, "WSAPoll");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAPoll(void* fdArray, std::uint32_t fds, std::int32_t timeout) noexcept
{
    const auto fn = ResolveWSAPoll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fdArray, fds, timeout);
}
/// @brief Dynamic wrapper for `WSAProviderCompleteAsyncCall` (ord=89 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSAProviderCompleteAsyncCall = std::int32_t(CBNT_WINAPI*)(HANDLE hAsyncCall, std::int32_t iRetCode);
[[nodiscard]] inline std::expected<TFnWSAProviderCompleteAsyncCall, LoadError> ResolveWSAProviderCompleteAsyncCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAProviderCompleteAsyncCall>(s_cache, ModuleName, "WSAProviderCompleteAsyncCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAProviderCompleteAsyncCall(HANDLE hAsyncCall, std::int32_t iRetCode) noexcept
{
    const auto fn = ResolveWSAProviderCompleteAsyncCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsyncCall, iRetCode);
}
/// @brief Dynamic wrapper for `WSAProviderConfigChange` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSAProviderConfigChange = std::int32_t(CBNT_WINAPI*)(HANDLE* notificationHandle, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSAProviderConfigChange, LoadError> ResolveWSAProviderConfigChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAProviderConfigChange>(s_cache, ModuleName, "WSAProviderConfigChange");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAProviderConfigChange(HANDLE* notificationHandle, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSAProviderConfigChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(notificationHandle, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSARecv` (ord=91 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWSARecv = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesRecvd, std::uint32_t* flags, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSARecv, LoadError> ResolveWSARecv() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSARecv>(s_cache, ModuleName, "WSARecv");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSARecv(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesRecvd, std::uint32_t* flags, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSARecv();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buffers, dwBufferCount, numberOfBytesRecvd, flags, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSARecvDisconnect` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSARecvDisconnect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* inboundDisconnectData);
[[nodiscard]] inline std::expected<TFnWSARecvDisconnect, LoadError> ResolveWSARecvDisconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSARecvDisconnect>(s_cache, ModuleName, "WSARecvDisconnect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSARecvDisconnect(std::uintptr_t s, void* inboundDisconnectData) noexcept
{
    const auto fn = ResolveWSARecvDisconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, inboundDisconnectData);
}
/// @brief Dynamic wrapper for `WSARecvFrom` (ord=93 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnWSARecvFrom = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesRecvd, std::uint32_t* flags, void* from, std::int32_t* fromlen, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSARecvFrom, LoadError> ResolveWSARecvFrom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSARecvFrom>(s_cache, ModuleName, "WSARecvFrom");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSARecvFrom(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesRecvd, std::uint32_t* flags, void* from, std::int32_t* fromlen, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSARecvFrom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buffers, dwBufferCount, numberOfBytesRecvd, flags, from, fromlen, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSARemoveServiceClass` (ord=94 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSARemoveServiceClass = std::int32_t(CBNT_WINAPI*)(void* serviceClassId);
[[nodiscard]] inline std::expected<TFnWSARemoveServiceClass, LoadError> ResolveWSARemoveServiceClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSARemoveServiceClass>(s_cache, ModuleName, "WSARemoveServiceClass");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSARemoveServiceClass(void* serviceClassId) noexcept
{
    const auto fn = ResolveWSARemoveServiceClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceClassId);
}
/// @brief Dynamic wrapper for `WSAResetEvent` (ord=95 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSAResetEvent = std::int32_t(CBNT_WINAPI*)(void* hEvent);
[[nodiscard]] inline std::expected<TFnWSAResetEvent, LoadError> ResolveWSAResetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAResetEvent>(s_cache, ModuleName, "WSAResetEvent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAResetEvent(void* hEvent) noexcept
{
    const auto fn = ResolveWSAResetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEvent);
}
/// @brief Dynamic wrapper for `WSASend` (ord=96 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWSASend = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesSent, std::uint32_t dwFlags, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSASend, LoadError> ResolveWSASend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASend>(s_cache, ModuleName, "WSASend");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASend(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesSent, std::uint32_t dwFlags, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSASend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buffers, dwBufferCount, numberOfBytesSent, dwFlags, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSASendDisconnect` (ord=97 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSASendDisconnect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* outboundDisconnectData);
[[nodiscard]] inline std::expected<TFnWSASendDisconnect, LoadError> ResolveWSASendDisconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASendDisconnect>(s_cache, ModuleName, "WSASendDisconnect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASendDisconnect(std::uintptr_t s, void* outboundDisconnectData) noexcept
{
    const auto fn = ResolveWSASendDisconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, outboundDisconnectData);
}
/// @brief Dynamic wrapper for `WSASendMsg` (ord=98 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSASendMsg = std::int32_t(CBNT_WINAPI*)(std::uintptr_t handle, void* msg, std::uint32_t dwFlags, std::uint32_t* numberOfBytesSent, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSASendMsg, LoadError> ResolveWSASendMsg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASendMsg>(s_cache, ModuleName, "WSASendMsg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASendMsg(std::uintptr_t handle, void* msg, std::uint32_t dwFlags, std::uint32_t* numberOfBytesSent, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSASendMsg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, msg, dwFlags, numberOfBytesSent, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSASendTo` (ord=99 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnWSASendTo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesSent, std::uint32_t dwFlags, const void* to, std::int32_t iTolen, void* overlapped, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWSASendTo, LoadError> ResolveWSASendTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASendTo>(s_cache, ModuleName, "WSASendTo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASendTo(std::uintptr_t s, void* buffers, std::uint32_t dwBufferCount, std::uint32_t* numberOfBytesSent, std::uint32_t dwFlags, const void* to, std::int32_t iTolen, void* overlapped, void* completionRoutine) noexcept
{
    const auto fn = ResolveWSASendTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buffers, dwBufferCount, numberOfBytesSent, dwFlags, to, iTolen, overlapped, completionRoutine);
}
/// @brief Dynamic wrapper for `WSASetBlockingHook` (ord=109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSASetBlockingHook = void*(CBNT_WINAPI*)(void* blockFunc);
[[nodiscard]] inline std::expected<TFnWSASetBlockingHook, LoadError> ResolveWSASetBlockingHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASetBlockingHook>(s_cache, ModuleName, "WSASetBlockingHook");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWSASetBlockingHook(void* blockFunc) noexcept
{
    const auto fn = ResolveWSASetBlockingHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(blockFunc);
}
/// @brief Dynamic wrapper for `WSASetEvent` (ord=100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSASetEvent = std::int32_t(CBNT_WINAPI*)(void* hEvent);
[[nodiscard]] inline std::expected<TFnWSASetEvent, LoadError> ResolveWSASetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASetEvent>(s_cache, ModuleName, "WSASetEvent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASetEvent(void* hEvent) noexcept
{
    const auto fn = ResolveWSASetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEvent);
}
/// @brief Dynamic wrapper for `WSASetLastError` (ord=112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSASetLastError = void(CBNT_WINAPI*)(std::int32_t iError);
[[nodiscard]] inline std::expected<TFnWSASetLastError, LoadError> ResolveWSASetLastError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASetLastError>(s_cache, ModuleName, "WSASetLastError");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWSASetLastError(std::int32_t iError) noexcept
{
    const auto fn = ResolveWSASetLastError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(iError);
    return {};
}
/// @brief Dynamic wrapper for `WSASetServiceA` (ord=117 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSASetServiceA = std::int32_t(CBNT_WINAPI*)(void* lpqsRegInfo, std::uint32_t essoperation, std::uint32_t dwControlFlags);
[[nodiscard]] inline std::expected<TFnWSASetServiceA, LoadError> ResolveWSASetServiceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASetServiceA>(s_cache, ModuleName, "WSASetServiceA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASetServiceA(void* lpqsRegInfo, std::uint32_t essoperation, std::uint32_t dwControlFlags) noexcept
{
    const auto fn = ResolveWSASetServiceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpqsRegInfo, essoperation, dwControlFlags);
}
/// @brief Dynamic wrapper for `WSASetServiceW` (ord=118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWSASetServiceW = std::int32_t(CBNT_WINAPI*)(void* lpqsRegInfo, std::uint32_t essoperation, std::uint32_t dwControlFlags);
[[nodiscard]] inline std::expected<TFnWSASetServiceW, LoadError> ResolveWSASetServiceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASetServiceW>(s_cache, ModuleName, "WSASetServiceW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSASetServiceW(void* lpqsRegInfo, std::uint32_t essoperation, std::uint32_t dwControlFlags) noexcept
{
    const auto fn = ResolveWSASetServiceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpqsRegInfo, essoperation, dwControlFlags);
}
/// @brief Dynamic wrapper for `WSASocketA` (ord=119 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSASocketA = std::uintptr_t(CBNT_WINAPI*)(std::int32_t af, std::int32_t type, std::int32_t protocol, void* protocolInfo, std::uint32_t g, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWSASocketA, LoadError> ResolveWSASocketA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASocketA>(s_cache, ModuleName, "WSASocketA");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSASocketA(std::int32_t af, std::int32_t type, std::int32_t protocol, void* protocolInfo, std::uint32_t g, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWSASocketA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(af, type, protocol, protocolInfo, g, dwFlags);
}
/// @brief Dynamic wrapper for `WSASocketW` (ord=120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSASocketW = std::uintptr_t(CBNT_WINAPI*)(std::int32_t af, std::int32_t type, std::int32_t protocol, void* protocolInfo, std::uint32_t g, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWSASocketW, LoadError> ResolveWSASocketW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSASocketW>(s_cache, ModuleName, "WSASocketW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSASocketW(std::int32_t af, std::int32_t type, std::int32_t protocol, void* protocolInfo, std::uint32_t g, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWSASocketW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(af, type, protocol, protocolInfo, g, dwFlags);
}
/// @brief Dynamic wrapper for `WSAStartup` (ord=115 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSAStartup = std::int32_t(CBNT_WINAPI*)(std::uint16_t wVersionRequired, void* WSAData);
[[nodiscard]] inline std::expected<TFnWSAStartup, LoadError> ResolveWSAStartup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAStartup>(s_cache, ModuleName, "WSAStartup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAStartup(std::uint16_t wVersionRequired, void* WSAData) noexcept
{
    const auto fn = ResolveWSAStartup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wVersionRequired, WSAData);
}
/// @brief Dynamic wrapper for `WSAStringToAddressA` (ord=121 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSAStringToAddressA = std::int32_t(CBNT_WINAPI*)(char* addressString, std::int32_t addressFamily, void* protocolInfo, void* address, std::int32_t* addressLength);
[[nodiscard]] inline std::expected<TFnWSAStringToAddressA, LoadError> ResolveWSAStringToAddressA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAStringToAddressA>(s_cache, ModuleName, "WSAStringToAddressA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAStringToAddressA(char* addressString, std::int32_t addressFamily, void* protocolInfo, void* address, std::int32_t* addressLength) noexcept
{
    const auto fn = ResolveWSAStringToAddressA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, addressFamily, protocolInfo, address, addressLength);
}
/// @brief Dynamic wrapper for `WSAStringToAddressW` (ord=122 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSAStringToAddressW = std::int32_t(CBNT_WINAPI*)(wchar_t* addressString, std::int32_t addressFamily, void* protocolInfo, void* address, std::int32_t* addressLength);
[[nodiscard]] inline std::expected<TFnWSAStringToAddressW, LoadError> ResolveWSAStringToAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAStringToAddressW>(s_cache, ModuleName, "WSAStringToAddressW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAStringToAddressW(wchar_t* addressString, std::int32_t addressFamily, void* protocolInfo, void* address, std::int32_t* addressLength) noexcept
{
    const auto fn = ResolveWSAStringToAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, addressFamily, protocolInfo, address, addressLength);
}
/// @brief Dynamic wrapper for `WSAUnadvertiseProvider` (ord=123 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSAUnadvertiseProvider = std::int32_t(CBNT_WINAPI*)(const void* puuidProviderId);
[[nodiscard]] inline std::expected<TFnWSAUnadvertiseProvider, LoadError> ResolveWSAUnadvertiseProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAUnadvertiseProvider>(s_cache, ModuleName, "WSAUnadvertiseProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAUnadvertiseProvider(const void* puuidProviderId) noexcept
{
    const auto fn = ResolveWSAUnadvertiseProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(puuidProviderId);
}
/// @brief Dynamic wrapper for `WSAUnhookBlockingHook` (ord=110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWSAUnhookBlockingHook = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWSAUnhookBlockingHook, LoadError> ResolveWSAUnhookBlockingHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAUnhookBlockingHook>(s_cache, ModuleName, "WSAUnhookBlockingHook");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSAUnhookBlockingHook() noexcept
{
    const auto fn = ResolveWSAUnhookBlockingHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WSAWaitForMultipleEvents` (ord=124 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSAWaitForMultipleEvents = std::uint32_t(CBNT_WINAPI*)(std::uint32_t cEvents, const void* lphEvents, std::int32_t fWaitAll, std::uint32_t dwTimeout, std::int32_t fAlertable);
[[nodiscard]] inline std::expected<TFnWSAWaitForMultipleEvents, LoadError> ResolveWSAWaitForMultipleEvents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSAWaitForMultipleEvents>(s_cache, ModuleName, "WSAWaitForMultipleEvents");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWSAWaitForMultipleEvents(std::uint32_t cEvents, const void* lphEvents, std::int32_t fWaitAll, std::uint32_t dwTimeout, std::int32_t fAlertable) noexcept
{
    const auto fn = ResolveWSAWaitForMultipleEvents();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cEvents, lphEvents, fWaitAll, dwTimeout, fAlertable);
}
/// @brief Dynamic wrapper for `WSApSetPostRoutine` (ord=125 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWSApSetPostRoutine = std::uintptr_t(CBNT_WINAPI*)(void* callback1);
[[nodiscard]] inline std::expected<TFnWSApSetPostRoutine, LoadError> ResolveWSApSetPostRoutine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSApSetPostRoutine>(s_cache, ModuleName, "WSApSetPostRoutine");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSApSetPostRoutine(void* callback1) noexcept
{
    const auto fn = ResolveWSApSetPostRoutine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback1);
}
/// @brief Dynamic wrapper for `WSCDeinstallProvider` (ord=126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSCDeinstallProvider = std::int32_t(CBNT_WINAPI*)(void* providerId, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCDeinstallProvider, LoadError> ResolveWSCDeinstallProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCDeinstallProvider>(s_cache, ModuleName, "WSCDeinstallProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCDeinstallProvider(void* providerId, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCDeinstallProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, outInt);
}
/// @brief Dynamic wrapper for `WSCDeinstallProvider32` (ord=127 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCDeinstallProvider32 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCDeinstallProvider32, LoadError> ResolveWSCDeinstallProvider32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCDeinstallProvider32>(s_cache, ModuleName, "WSCDeinstallProvider32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCDeinstallProvider32(void* providerId, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCDeinstallProvider32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, outInt);
}
/// @brief Dynamic wrapper for `WSCDeinstallProviderEx` (ord=128 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSCDeinstallProviderEx = std::uintptr_t(CBNT_WINAPI*)(void* providerId, std::int32_t* outInt, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCDeinstallProviderEx, LoadError> ResolveWSCDeinstallProviderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCDeinstallProviderEx>(s_cache, ModuleName, "WSCDeinstallProviderEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCDeinstallProviderEx(void* providerId, std::int32_t* outInt, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCDeinstallProviderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, outInt, contextValue);
}
/// @brief Dynamic wrapper for `WSCEnableNSProvider` (ord=129 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSCEnableNSProvider = std::int32_t(CBNT_WINAPI*)(void* providerId, std::int32_t fEnable);
[[nodiscard]] inline std::expected<TFnWSCEnableNSProvider, LoadError> ResolveWSCEnableNSProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnableNSProvider>(s_cache, ModuleName, "WSCEnableNSProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnableNSProvider(void* providerId, std::int32_t fEnable) noexcept
{
    const auto fn = ResolveWSCEnableNSProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, fEnable);
}
/// @brief Dynamic wrapper for `WSCEnableNSProvider32` (ord=130 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCEnableNSProvider32 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::int32_t fEnable);
[[nodiscard]] inline std::expected<TFnWSCEnableNSProvider32, LoadError> ResolveWSCEnableNSProvider32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnableNSProvider32>(s_cache, ModuleName, "WSCEnableNSProvider32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnableNSProvider32(void* providerId, std::int32_t fEnable) noexcept
{
    const auto fn = ResolveWSCEnableNSProvider32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, fEnable);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=131 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCEnumNameSpaceProviders32 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* nspBuffer);
[[nodiscard]] inline std::expected<TFnWSCEnumNameSpaceProviders32, LoadError> ResolveWSCEnumNameSpaceProviders32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnumNameSpaceProviders32>(s_cache, ModuleName, "WSCEnumNameSpaceProviders32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnumNameSpaceProviders32(std::uint32_t* bufferLength, void* nspBuffer) noexcept
{
    const auto fn = ResolveWSCEnumNameSpaceProviders32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, nspBuffer);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=132 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCEnumNameSpaceProvidersEx32 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* bufferLength, void* nspBuffer);
[[nodiscard]] inline std::expected<TFnWSCEnumNameSpaceProvidersEx32, LoadError> ResolveWSCEnumNameSpaceProvidersEx32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnumNameSpaceProvidersEx32>(s_cache, ModuleName, "WSCEnumNameSpaceProvidersEx32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnumNameSpaceProvidersEx32(std::uint32_t* bufferLength, void* nspBuffer) noexcept
{
    const auto fn = ResolveWSCEnumNameSpaceProvidersEx32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, nspBuffer);
}
/// @brief Dynamic wrapper for `WSCEnumProtocols` (ord=133 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSCEnumProtocols = std::int32_t(CBNT_WINAPI*)(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCEnumProtocols, LoadError> ResolveWSCEnumProtocols() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnumProtocols>(s_cache, ModuleName, "WSCEnumProtocols");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnumProtocols(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCEnumProtocols();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpiProtocols, protocolBuffer, bufferLength, outInt);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=134 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCEnumProtocols32 = std::int32_t(CBNT_WINAPI*)(std::int32_t* protocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* errNo);
[[nodiscard]] inline std::expected<TFnWSCEnumProtocols32, LoadError> ResolveWSCEnumProtocols32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnumProtocols32>(s_cache, ModuleName, "WSCEnumProtocols32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCEnumProtocols32(std::int32_t* protocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* errNo) noexcept
{
    const auto fn = ResolveWSCEnumProtocols32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protocols, protocolBuffer, bufferLength, errNo);
}
/// @brief Dynamic wrapper for `WSCEnumProtocolsEx` (ord=135 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWSCEnumProtocolsEx = std::uintptr_t(CBNT_WINAPI*)(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* outInt, void* context);
[[nodiscard]] inline std::expected<TFnWSCEnumProtocolsEx, LoadError> ResolveWSCEnumProtocolsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCEnumProtocolsEx>(s_cache, ModuleName, "WSCEnumProtocolsEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCEnumProtocolsEx(std::int32_t* lpiProtocols, void* protocolBuffer, std::uint32_t* bufferLength, std::int32_t* outInt, void* context) noexcept
{
    const auto fn = ResolveWSCEnumProtocolsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpiProtocols, protocolBuffer, bufferLength, outInt, context);
}
/// @brief Dynamic wrapper for `WSCGetApplicationCategory` (ord=136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSCGetApplicationCategory = std::int32_t(CBNT_WINAPI*)(const wchar_t* path, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t* pPermittedLspCategories, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCGetApplicationCategory, LoadError> ResolveWSCGetApplicationCategory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetApplicationCategory>(s_cache, ModuleName, "WSCGetApplicationCategory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCGetApplicationCategory(const wchar_t* path, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t* pPermittedLspCategories, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCGetApplicationCategory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path, pathLength, extra, extraLength, pPermittedLspCategories, outInt);
}
/// @brief Dynamic wrapper for `WSCGetApplicationCategoryEx` (ord=137 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWSCGetApplicationCategoryEx = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* src, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t* pPermittedLspCategories, std::int32_t* outInt, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCGetApplicationCategoryEx, LoadError> ResolveWSCGetApplicationCategoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetApplicationCategoryEx>(s_cache, ModuleName, "WSCGetApplicationCategoryEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCGetApplicationCategoryEx(const wchar_t* src, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t* pPermittedLspCategories, std::int32_t* outInt, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCGetApplicationCategoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, pathLength, extra, extraLength, pPermittedLspCategories, outInt, contextValue);
}
/// @brief Dynamic wrapper for `WSCGetProviderInfo` (ord=138 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWSCGetProviderInfo = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t* infoSize, std::uint32_t flags, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCGetProviderInfo, LoadError> ResolveWSCGetProviderInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetProviderInfo>(s_cache, ModuleName, "WSCGetProviderInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCGetProviderInfo(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t* infoSize, std::uint32_t flags, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCGetProviderInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, infoType, info, infoSize, flags, outInt);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=139 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCGetProviderInfo32 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::int32_t infoType, std::uint8_t* info, std::size_t* infoSize, std::uint32_t flags, std::int32_t* errNo);
[[nodiscard]] inline std::expected<TFnWSCGetProviderInfo32, LoadError> ResolveWSCGetProviderInfo32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetProviderInfo32>(s_cache, ModuleName, "WSCGetProviderInfo32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCGetProviderInfo32(void* providerId, std::int32_t infoType, std::uint8_t* info, std::size_t* infoSize, std::uint32_t flags, std::int32_t* errNo) noexcept
{
    const auto fn = ResolveWSCGetProviderInfo32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, infoType, info, infoSize, flags, errNo);
}
/// @brief Dynamic wrapper for `WSCGetProviderPath` (ord=140 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWSCGetProviderPath = std::int32_t(CBNT_WINAPI*)(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCGetProviderPath, LoadError> ResolveWSCGetProviderPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetProviderPath>(s_cache, ModuleName, "WSCGetProviderPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCGetProviderPath(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCGetProviderPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, providerDllPathLen, outInt);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=141 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCGetProviderPath32 = std::int32_t(CBNT_WINAPI*)(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, std::int32_t* errNo);
[[nodiscard]] inline std::expected<TFnWSCGetProviderPath32, LoadError> ResolveWSCGetProviderPath32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCGetProviderPath32>(s_cache, ModuleName, "WSCGetProviderPath32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCGetProviderPath32(void* providerId, wchar_t* providerDllPath, std::int32_t* providerDllPathLen, std::int32_t* errNo) noexcept
{
    const auto fn = ResolveWSCGetProviderPath32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, providerDllPathLen, errNo);
}
/// @brief Dynamic wrapper for `WSCInstallNameSpace` (ord=142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSCInstallNameSpace = std::int32_t(CBNT_WINAPI*)(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId);
[[nodiscard]] inline std::expected<TFnWSCInstallNameSpace, LoadError> ResolveWSCInstallNameSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallNameSpace>(s_cache, ModuleName, "WSCInstallNameSpace");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallNameSpace(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId) noexcept
{
    const auto fn = ResolveWSCInstallNameSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, pathName, dwNameSpace, dwVersion, providerId);
}
/// @brief Dynamic wrapper for `WSCInstallNameSpace32` (ord=143 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCInstallNameSpace32 = std::int32_t(CBNT_WINAPI*)(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId);
[[nodiscard]] inline std::expected<TFnWSCInstallNameSpace32, LoadError> ResolveWSCInstallNameSpace32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallNameSpace32>(s_cache, ModuleName, "WSCInstallNameSpace32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallNameSpace32(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId) noexcept
{
    const auto fn = ResolveWSCInstallNameSpace32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, pathName, dwNameSpace, dwVersion, providerId);
}
/// @brief Dynamic wrapper for `WSCInstallNameSpaceEx` (ord=144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSCInstallNameSpaceEx = std::int32_t(CBNT_WINAPI*)(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific);
[[nodiscard]] inline std::expected<TFnWSCInstallNameSpaceEx, LoadError> ResolveWSCInstallNameSpaceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallNameSpaceEx>(s_cache, ModuleName, "WSCInstallNameSpaceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallNameSpaceEx(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific) noexcept
{
    const auto fn = ResolveWSCInstallNameSpaceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, pathName, dwNameSpace, dwVersion, providerId, providerSpecific);
}
/// @brief Dynamic wrapper for `WSCInstallNameSpaceEx2` (ord=145 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWSCInstallNameSpaceEx2 = std::int32_t(CBNT_WINAPI*)(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCInstallNameSpaceEx2, LoadError> ResolveWSCInstallNameSpaceEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallNameSpaceEx2>(s_cache, ModuleName, "WSCInstallNameSpaceEx2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallNameSpaceEx2(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCInstallNameSpaceEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, pathName, dwNameSpace, dwVersion, providerId, providerSpecific, contextValue);
}
/// @brief Dynamic wrapper for `WSCInstallNameSpaceEx32` (ord=146 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCInstallNameSpaceEx32 = std::int32_t(CBNT_WINAPI*)(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific);
[[nodiscard]] inline std::expected<TFnWSCInstallNameSpaceEx32, LoadError> ResolveWSCInstallNameSpaceEx32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallNameSpaceEx32>(s_cache, ModuleName, "WSCInstallNameSpaceEx32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallNameSpaceEx32(wchar_t* identifier, wchar_t* pathName, std::uint32_t dwNameSpace, std::uint32_t dwVersion, void* providerId, void* providerSpecific) noexcept
{
    const auto fn = ResolveWSCInstallNameSpaceEx32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, pathName, dwNameSpace, dwVersion, providerId, providerSpecific);
}
/// @brief Dynamic wrapper for `WSCInstallProvider` (ord=147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSCInstallProvider = std::int32_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCInstallProvider, LoadError> ResolveWSCInstallProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallProvider>(s_cache, ModuleName, "WSCInstallProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallProvider(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCInstallProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outInt);
}
/// @brief Dynamic wrapper for `WSCInstallProvider64_32` (ord=148 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCInstallProvider64_32 = std::int32_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCInstallProvider64_32, LoadError> ResolveWSCInstallProvider64_32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallProvider64_32>(s_cache, ModuleName, "WSCInstallProvider64_32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallProvider64_32(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCInstallProvider64_32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outInt);
}
/// @brief Official Win11 SDK um/ws2spi.h (#if defined(_WIN64)). (ord=149 | minBuild=26100 | abi=manual_oracle_verified)
using TFnWSCInstallProviderAndChains64_32 = std::int32_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, const wchar_t* providerDllPath32, const wchar_t* lspName, std::uint32_t serviceFlags, void* protocolInfoList, std::uint32_t numberOfEntries, std::uint32_t* catalogEntryId, std::int32_t* errNo);
[[nodiscard]] inline std::expected<TFnWSCInstallProviderAndChains64_32, LoadError> ResolveWSCInstallProviderAndChains64_32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallProviderAndChains64_32>(s_cache, ModuleName, "WSCInstallProviderAndChains64_32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCInstallProviderAndChains64_32(void* providerId, const wchar_t* providerDllPath, const wchar_t* providerDllPath32, const wchar_t* lspName, std::uint32_t serviceFlags, void* protocolInfoList, std::uint32_t numberOfEntries, std::uint32_t* catalogEntryId, std::int32_t* errNo) noexcept
{
    const auto fn = ResolveWSCInstallProviderAndChains64_32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, providerDllPath32, lspName, serviceFlags, protocolInfoList, numberOfEntries, catalogEntryId, errNo);
}
/// @brief Dynamic wrapper for `WSCInstallProviderEx` (ord=150 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWSCInstallProviderEx = std::uintptr_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::uint32_t* outValue, std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFnWSCInstallProviderEx, LoadError> ResolveWSCInstallProviderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCInstallProviderEx>(s_cache, ModuleName, "WSCInstallProviderEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCInstallProviderEx(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::uint32_t* outValue, std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = ResolveWSCInstallProviderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outValue, contextValue, context);
}
/// @brief Dynamic wrapper for `WSCSetApplicationCategory` (ord=152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWSCSetApplicationCategory = std::int32_t(CBNT_WINAPI*)(const wchar_t* path, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t permittedLspCategories, std::uint32_t* pPrevPermLspCat, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCSetApplicationCategory, LoadError> ResolveWSCSetApplicationCategory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCSetApplicationCategory>(s_cache, ModuleName, "WSCSetApplicationCategory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCSetApplicationCategory(const wchar_t* path, std::uint32_t pathLength, const wchar_t* extra, std::uint32_t extraLength, std::uint32_t permittedLspCategories, std::uint32_t* pPrevPermLspCat, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCSetApplicationCategory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path, pathLength, extra, extraLength, permittedLspCategories, pPrevPermLspCat, outInt);
}
/// @brief Dynamic wrapper for `WSCSetApplicationCategoryEx` (ord=153 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnWSCSetApplicationCategoryEx = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* src, std::uint32_t pathLength, std::uint8_t* data, std::uint32_t extraLength, std::uint32_t permittedLspCategories, std::uint32_t* pPrevPermLspCat, std::int32_t* outInt, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCSetApplicationCategoryEx, LoadError> ResolveWSCSetApplicationCategoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCSetApplicationCategoryEx>(s_cache, ModuleName, "WSCSetApplicationCategoryEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCSetApplicationCategoryEx(const wchar_t* src, std::uint32_t pathLength, std::uint8_t* data, std::uint32_t extraLength, std::uint32_t permittedLspCategories, std::uint32_t* pPrevPermLspCat, std::int32_t* outInt, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCSetApplicationCategoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, pathLength, data, extraLength, permittedLspCategories, pPrevPermLspCat, outInt, contextValue);
}
/// @brief Dynamic wrapper for `WSCSetProviderInfo` (ord=154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWSCSetProviderInfo = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t infoSize, std::uint32_t flags, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCSetProviderInfo, LoadError> ResolveWSCSetProviderInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCSetProviderInfo>(s_cache, ModuleName, "WSCSetProviderInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCSetProviderInfo(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t infoSize, std::uint32_t flags, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCSetProviderInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, infoType, info, infoSize, flags, outInt);
}
/// @brief Dynamic wrapper for `WSCSetProviderInfo32` (ord=155 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCSetProviderInfo32 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t infoSize, std::uint32_t flags, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCSetProviderInfo32, LoadError> ResolveWSCSetProviderInfo32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCSetProviderInfo32>(s_cache, ModuleName, "WSCSetProviderInfo32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCSetProviderInfo32(void* providerId, std::uint32_t infoType, std::uint8_t* info, std::size_t infoSize, std::uint32_t flags, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCSetProviderInfo32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, infoType, info, infoSize, flags, outInt);
}
/// @brief Dynamic wrapper for `WSCUnInstallNameSpace` (ord=156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWSCUnInstallNameSpace = std::int32_t(CBNT_WINAPI*)(void* providerId);
[[nodiscard]] inline std::expected<TFnWSCUnInstallNameSpace, LoadError> ResolveWSCUnInstallNameSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUnInstallNameSpace>(s_cache, ModuleName, "WSCUnInstallNameSpace");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCUnInstallNameSpace(void* providerId) noexcept
{
    const auto fn = ResolveWSCUnInstallNameSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId);
}
/// @brief Dynamic wrapper for `WSCUnInstallNameSpace32` (ord=157 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCUnInstallNameSpace32 = std::int32_t(CBNT_WINAPI*)(void* providerId);
[[nodiscard]] inline std::expected<TFnWSCUnInstallNameSpace32, LoadError> ResolveWSCUnInstallNameSpace32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUnInstallNameSpace32>(s_cache, ModuleName, "WSCUnInstallNameSpace32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCUnInstallNameSpace32(void* providerId) noexcept
{
    const auto fn = ResolveWSCUnInstallNameSpace32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId);
}
/// @brief Dynamic wrapper for `WSCUnInstallNameSpaceEx2` (ord=158 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWSCUnInstallNameSpaceEx2 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCUnInstallNameSpaceEx2, LoadError> ResolveWSCUnInstallNameSpaceEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUnInstallNameSpaceEx2>(s_cache, ModuleName, "WSCUnInstallNameSpaceEx2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCUnInstallNameSpaceEx2(void* providerId, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCUnInstallNameSpaceEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, contextValue);
}
/// @brief Dynamic wrapper for `WSCUpdateProvider` (ord=159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWSCUpdateProvider = std::int32_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCUpdateProvider, LoadError> ResolveWSCUpdateProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUpdateProvider>(s_cache, ModuleName, "WSCUpdateProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCUpdateProvider(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCUpdateProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outInt);
}
/// @brief Dynamic wrapper for `WSCUpdateProvider32` (ord=160 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCUpdateProvider32 = std::int32_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWSCUpdateProvider32, LoadError> ResolveWSCUpdateProvider32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUpdateProvider32>(s_cache, ModuleName, "WSCUpdateProvider32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCUpdateProvider32(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWSCUpdateProvider32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outInt);
}
/// @brief Dynamic wrapper for `WSCUpdateProviderEx` (ord=161 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWSCUpdateProviderEx = std::uintptr_t(CBNT_WINAPI*)(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::uint32_t* outValue, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnWSCUpdateProviderEx, LoadError> ResolveWSCUpdateProviderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCUpdateProviderEx>(s_cache, ModuleName, "WSCUpdateProviderEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCUpdateProviderEx(void* providerId, const wchar_t* providerDllPath, void* protocolInfoList, std::uint32_t dwNumberOfEntries, std::uint32_t* outValue, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveWSCUpdateProviderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, providerDllPath, protocolInfoList, dwNumberOfEntries, outValue, inputWords);
}
/// @brief Dynamic wrapper for `WSCWriteNameSpaceOrder` (ord=162 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSCWriteNameSpaceOrder = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uint32_t dwNumberOfEntries);
[[nodiscard]] inline std::expected<TFnWSCWriteNameSpaceOrder, LoadError> ResolveWSCWriteNameSpaceOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCWriteNameSpaceOrder>(s_cache, ModuleName, "WSCWriteNameSpaceOrder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCWriteNameSpaceOrder(void* providerId, std::uint32_t dwNumberOfEntries) noexcept
{
    const auto fn = ResolveWSCWriteNameSpaceOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, dwNumberOfEntries);
}
/// @brief Dynamic wrapper for `WSCWriteNameSpaceOrder32` (ord=163 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCWriteNameSpaceOrder32 = std::int32_t(CBNT_WINAPI*)(void* providerId, std::uint32_t dwNumberOfEntries);
[[nodiscard]] inline std::expected<TFnWSCWriteNameSpaceOrder32, LoadError> ResolveWSCWriteNameSpaceOrder32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCWriteNameSpaceOrder32>(s_cache, ModuleName, "WSCWriteNameSpaceOrder32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCWriteNameSpaceOrder32(void* providerId, std::uint32_t dwNumberOfEntries) noexcept
{
    const auto fn = ResolveWSCWriteNameSpaceOrder32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, dwNumberOfEntries);
}
/// @brief Dynamic wrapper for `WSCWriteProviderOrder` (ord=164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWSCWriteProviderOrder = std::int32_t(CBNT_WINAPI*)(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries);
[[nodiscard]] inline std::expected<TFnWSCWriteProviderOrder, LoadError> ResolveWSCWriteProviderOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCWriteProviderOrder>(s_cache, ModuleName, "WSCWriteProviderOrder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCWriteProviderOrder(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries) noexcept
{
    const auto fn = ResolveWSCWriteProviderOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpwdCatalogEntryId, dwNumberOfEntries);
}
/// @brief Dynamic wrapper for `WSCWriteProviderOrder32` (ord=165 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnWSCWriteProviderOrder32 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries);
[[nodiscard]] inline std::expected<TFnWSCWriteProviderOrder32, LoadError> ResolveWSCWriteProviderOrder32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCWriteProviderOrder32>(s_cache, ModuleName, "WSCWriteProviderOrder32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWSCWriteProviderOrder32(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries) noexcept
{
    const auto fn = ResolveWSCWriteProviderOrder32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpwdCatalogEntryId, dwNumberOfEntries);
}
/// @brief Dynamic wrapper for `WSCWriteProviderOrderEx` (ord=166 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWSCWriteProviderOrderEx = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWSCWriteProviderOrderEx, LoadError> ResolveWSCWriteProviderOrderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWSCWriteProviderOrderEx>(s_cache, ModuleName, "WSCWriteProviderOrderEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWSCWriteProviderOrderEx(std::uint32_t* lpwdCatalogEntryId, std::uint32_t dwNumberOfEntries, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWSCWriteProviderOrderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpwdCatalogEntryId, dwNumberOfEntries, contextValue);
}
/// @brief Dynamic wrapper for `WahCloseApcHelper` (ord=167 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahCloseApcHelper = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWahCloseApcHelper, LoadError> ResolveWahCloseApcHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCloseApcHelper>(s_cache, ModuleName, "WahCloseApcHelper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCloseApcHelper(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWahCloseApcHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `WahCloseHandleHelper` (ord=168 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahCloseHandleHelper = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t dwData);
[[nodiscard]] inline std::expected<TFnWahCloseHandleHelper, LoadError> ResolveWahCloseHandleHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCloseHandleHelper>(s_cache, ModuleName, "WahCloseHandleHelper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCloseHandleHelper(std::uintptr_t dwData) noexcept
{
    const auto fn = ResolveWahCloseHandleHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwData);
}
/// @brief Dynamic wrapper for `WahCloseNotificationHandleHelper` (ord=169 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahCloseNotificationHandleHelper = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnWahCloseNotificationHandleHelper, LoadError> ResolveWahCloseNotificationHandleHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCloseNotificationHandleHelper>(s_cache, ModuleName, "WahCloseNotificationHandleHelper");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWahCloseNotificationHandleHelper(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveWahCloseNotificationHandleHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `WahCloseSocketHandle` (ord=170 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahCloseSocketHandle = std::uint32_t(CBNT_WINAPI*)(HANDLE* outHandle, HANDLE handle);
[[nodiscard]] inline std::expected<TFnWahCloseSocketHandle, LoadError> ResolveWahCloseSocketHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCloseSocketHandle>(s_cache, ModuleName, "WahCloseSocketHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCloseSocketHandle(HANDLE* outHandle, HANDLE handle) noexcept
{
    const auto fn = ResolveWahCloseSocketHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outHandle, handle);
}
/// @brief Dynamic wrapper for `WahCloseThread` (ord=171 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahCloseThread = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* threadId);
[[nodiscard]] inline std::expected<TFnWahCloseThread, LoadError> ResolveWahCloseThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCloseThread>(s_cache, ModuleName, "WahCloseThread");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCloseThread(std::uintptr_t contextValue, void* threadId) noexcept
{
    const auto fn = ResolveWahCloseThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, threadId);
}
/// @brief Dynamic wrapper for `WahCompleteRequest` (ord=172 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWahCompleteRequest = std::uint32_t(CBNT_WINAPI*)(HANDLE* outHandle, HANDLE fileHandle, void* apcContext, std::uint32_t dwError, std::uint32_t cbTransferred);
[[nodiscard]] inline std::expected<TFnWahCompleteRequest, LoadError> ResolveWahCompleteRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCompleteRequest>(s_cache, ModuleName, "WahCompleteRequest");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCompleteRequest(HANDLE* outHandle, HANDLE fileHandle, void* apcContext, std::uint32_t dwError, std::uint32_t cbTransferred) noexcept
{
    const auto fn = ResolveWahCompleteRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outHandle, fileHandle, apcContext, dwError, cbTransferred);
}
/// @brief Dynamic wrapper for `WahCreateHandleContextTable` (ord=173 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahCreateHandleContextTable = std::uint32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnWahCreateHandleContextTable, LoadError> ResolveWahCreateHandleContextTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCreateHandleContextTable>(s_cache, ModuleName, "WahCreateHandleContextTable");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCreateHandleContextTable(void* context) noexcept
{
    const auto fn = ResolveWahCreateHandleContextTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `WahCreateNotificationHandle` (ord=174 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahCreateNotificationHandle = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, HANDLE* fileHandle);
[[nodiscard]] inline std::expected<TFnWahCreateNotificationHandle, LoadError> ResolveWahCreateNotificationHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCreateNotificationHandle>(s_cache, ModuleName, "WahCreateNotificationHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWahCreateNotificationHandle(const std::uint16_t* inputWords, HANDLE* fileHandle) noexcept
{
    const auto fn = ResolveWahCreateNotificationHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, fileHandle);
}
/// @brief Dynamic wrapper for `WahCreateSocketHandle` (ord=175 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahCreateSocketHandle = std::uint32_t(CBNT_WINAPI*)(HANDLE* outHandle, HANDLE* fileHandle);
[[nodiscard]] inline std::expected<TFnWahCreateSocketHandle, LoadError> ResolveWahCreateSocketHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahCreateSocketHandle>(s_cache, ModuleName, "WahCreateSocketHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahCreateSocketHandle(HANDLE* outHandle, HANDLE* fileHandle) noexcept
{
    const auto fn = ResolveWahCreateSocketHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outHandle, fileHandle);
}
/// @brief Dynamic wrapper for `WahDestroyHandleContextTable` (ord=176 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahDestroyHandleContextTable = std::uint32_t(CBNT_WINAPI*)(void* hMem);
[[nodiscard]] inline std::expected<TFnWahDestroyHandleContextTable, LoadError> ResolveWahDestroyHandleContextTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahDestroyHandleContextTable>(s_cache, ModuleName, "WahDestroyHandleContextTable");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahDestroyHandleContextTable(void* hMem) noexcept
{
    const auto fn = ResolveWahDestroyHandleContextTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem);
}
/// @brief Dynamic wrapper for `WahDisableNonIFSHandleSupport` (ord=177 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnWahDisableNonIFSHandleSupport = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWahDisableNonIFSHandleSupport, LoadError> ResolveWahDisableNonIFSHandleSupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahDisableNonIFSHandleSupport>(s_cache, ModuleName, "WahDisableNonIFSHandleSupport");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahDisableNonIFSHandleSupport() noexcept
{
    const auto fn = ResolveWahDisableNonIFSHandleSupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WahEnableNonIFSHandleSupport` (ord=178 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnWahEnableNonIFSHandleSupport = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWahEnableNonIFSHandleSupport, LoadError> ResolveWahEnableNonIFSHandleSupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahEnableNonIFSHandleSupport>(s_cache, ModuleName, "WahEnableNonIFSHandleSupport");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahEnableNonIFSHandleSupport() noexcept
{
    const auto fn = ResolveWahEnableNonIFSHandleSupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WahEnumerateHandleContexts` (ord=179 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWahEnumerateHandleContexts = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue, void* callback2, void* context);
[[nodiscard]] inline std::expected<TFnWahEnumerateHandleContexts, LoadError> ResolveWahEnumerateHandleContexts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahEnumerateHandleContexts>(s_cache, ModuleName, "WahEnumerateHandleContexts");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWahEnumerateHandleContexts(std::uint32_t* outValue, void* callback2, void* context) noexcept
{
    const auto fn = ResolveWahEnumerateHandleContexts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, callback2, context);
}
/// @brief Dynamic wrapper for `WahInsertHandleContext` (ord=180 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahInsertHandleContext = void*(CBNT_WINAPI*)(std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnWahInsertHandleContext, LoadError> ResolveWahInsertHandleContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahInsertHandleContext>(s_cache, ModuleName, "WahInsertHandleContext");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWahInsertHandleContext(std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveWahInsertHandleContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, context);
}
/// @brief Dynamic wrapper for `WahNotifyAllProcesses` (ord=181 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahNotifyAllProcesses = std::uint32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnWahNotifyAllProcesses, LoadError> ResolveWahNotifyAllProcesses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahNotifyAllProcesses>(s_cache, ModuleName, "WahNotifyAllProcesses");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahNotifyAllProcesses(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveWahNotifyAllProcesses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `WahOpenApcHelper` (ord=182 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahOpenApcHelper = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnWahOpenApcHelper, LoadError> ResolveWahOpenApcHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahOpenApcHelper>(s_cache, ModuleName, "WahOpenApcHelper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahOpenApcHelper(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveWahOpenApcHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief Dynamic wrapper for `WahOpenCurrentThread` (ord=183 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahOpenCurrentThread = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, HANDLE* targetHandle);
[[nodiscard]] inline std::expected<TFnWahOpenCurrentThread, LoadError> ResolveWahOpenCurrentThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahOpenCurrentThread>(s_cache, ModuleName, "WahOpenCurrentThread");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahOpenCurrentThread(std::uintptr_t contextValue, HANDLE* targetHandle) noexcept
{
    const auto fn = ResolveWahOpenCurrentThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, targetHandle);
}
/// @brief Dynamic wrapper for `WahOpenHandleHelper` (ord=184 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahOpenHandleHelper = std::uint32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnWahOpenHandleHelper, LoadError> ResolveWahOpenHandleHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahOpenHandleHelper>(s_cache, ModuleName, "WahOpenHandleHelper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahOpenHandleHelper(void** outPointer) noexcept
{
    const auto fn = ResolveWahOpenHandleHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Dynamic wrapper for `WahOpenNotificationHandleHelper` (ord=185 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWahOpenNotificationHandleHelper = std::uint32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnWahOpenNotificationHandleHelper, LoadError> ResolveWahOpenNotificationHandleHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahOpenNotificationHandleHelper>(s_cache, ModuleName, "WahOpenNotificationHandleHelper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahOpenNotificationHandleHelper(void** outPointer) noexcept
{
    const auto fn = ResolveWahOpenNotificationHandleHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Dynamic wrapper for `WahQueueUserApc` (ord=186 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWahQueueUserApc = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, HANDLE* outHandle, void* pfnAPC, std::uintptr_t dwData);
[[nodiscard]] inline std::expected<TFnWahQueueUserApc, LoadError> ResolveWahQueueUserApc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahQueueUserApc>(s_cache, ModuleName, "WahQueueUserApc");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahQueueUserApc(std::uintptr_t contextValue, HANDLE* outHandle, void* pfnAPC, std::uintptr_t dwData) noexcept
{
    const auto fn = ResolveWahQueueUserApc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outHandle, pfnAPC, dwData);
}
/// @brief Dynamic wrapper for `WahReferenceContextByHandle` (ord=187 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahReferenceContextByHandle = char**(CBNT_WINAPI*)(std::uint32_t* outValue, std::uintptr_t proposedHandle);
[[nodiscard]] inline std::expected<TFnWahReferenceContextByHandle, LoadError> ResolveWahReferenceContextByHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahReferenceContextByHandle>(s_cache, ModuleName, "WahReferenceContextByHandle");
}
[[nodiscard]] inline std::expected<char**, LoadError> InvokeWahReferenceContextByHandle(std::uint32_t* outValue, std::uintptr_t proposedHandle) noexcept
{
    const auto fn = ResolveWahReferenceContextByHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, proposedHandle);
}
/// @brief Dynamic wrapper for `WahRemoveHandleContext` (ord=188 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahRemoveHandleContext = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue, char** outBuffer);
[[nodiscard]] inline std::expected<TFnWahRemoveHandleContext, LoadError> ResolveWahRemoveHandleContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahRemoveHandleContext>(s_cache, ModuleName, "WahRemoveHandleContext");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWahRemoveHandleContext(std::uint32_t* outValue, char** outBuffer) noexcept
{
    const auto fn = ResolveWahRemoveHandleContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outBuffer);
}
/// @brief Dynamic wrapper for `WahWaitForNotification` (ord=189 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWahWaitForNotification = std::uint32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, HANDLE handle, void* apcContext, void* completionRoutine);
[[nodiscard]] inline std::expected<TFnWahWaitForNotification, LoadError> ResolveWahWaitForNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahWaitForNotification>(s_cache, ModuleName, "WahWaitForNotification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahWaitForNotification(const std::uint16_t* inputWords, HANDLE handle, void* apcContext, void* completionRoutine) noexcept
{
    const auto fn = ResolveWahWaitForNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, handle, apcContext, completionRoutine);
}
/// @brief Dynamic wrapper for `WahWriteLSPEvent` (ord=190 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWahWriteLSPEvent = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnWahWriteLSPEvent, LoadError> ResolveWahWriteLSPEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWahWriteLSPEvent>(s_cache, ModuleName, "WahWriteLSPEvent");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWahWriteLSPEvent(std::uintptr_t contextValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveWahWriteLSPEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags);
}
/// @brief Dynamic wrapper for `__WSAFDIsSet` (ord=151 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFn_WSAFDIsSet = std::int32_t(CBNT_WINAPI*)(std::uintptr_t fd, void* context);
[[nodiscard]] inline std::expected<TFn_WSAFDIsSet, LoadError> Resolve_WSAFDIsSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFn_WSAFDIsSet>(s_cache, ModuleName, "__WSAFDIsSet");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invoke_WSAFDIsSet(std::uintptr_t fd, void* context) noexcept
{
    const auto fn = Resolve_WSAFDIsSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fd, context);
}
/// @brief Dynamic wrapper for `accept` (ord=1 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnaccept = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t s, void* addr, std::int32_t* addrlen);
[[nodiscard]] inline std::expected<TFnaccept, LoadError> Resolveaccept() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnaccept>(s_cache, ModuleName, "accept");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> Invokeaccept(std::uintptr_t s, void* addr, std::int32_t* addrlen) noexcept
{
    const auto fn = Resolveaccept();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, addr, addrlen);
}
/// @brief Dynamic wrapper for `bind` (ord=2 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnbind = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const void* addr, std::int32_t namelen);
[[nodiscard]] inline std::expected<TFnbind, LoadError> Resolvebind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnbind>(s_cache, ModuleName, "bind");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokebind(std::uintptr_t s, const void* addr, std::int32_t namelen) noexcept
{
    const auto fn = Resolvebind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, addr, namelen);
}
/// @brief Dynamic wrapper for `closesocket` (ord=3 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnclosesocket = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s);
[[nodiscard]] inline std::expected<TFnclosesocket, LoadError> Resolveclosesocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnclosesocket>(s_cache, ModuleName, "closesocket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeclosesocket(std::uintptr_t s) noexcept
{
    const auto fn = Resolveclosesocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s);
}
/// @brief Dynamic wrapper for `connect` (ord=4 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnconnect = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const void* name, std::int32_t namelen);
[[nodiscard]] inline std::expected<TFnconnect, LoadError> Resolveconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnconnect>(s_cache, ModuleName, "connect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeconnect(std::uintptr_t s, const void* name, std::int32_t namelen) noexcept
{
    const auto fn = Resolveconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, name, namelen);
}
/// @brief Dynamic wrapper for `freeaddrinfo` (ord=191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnfreeaddrinfo = void(CBNT_WINAPI*)(void* pAddrInfo);
[[nodiscard]] inline std::expected<TFnfreeaddrinfo, LoadError> Resolvefreeaddrinfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnfreeaddrinfo>(s_cache, ModuleName, "freeaddrinfo");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokefreeaddrinfo(void* pAddrInfo) noexcept
{
    const auto fn = Resolvefreeaddrinfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pAddrInfo);
    return {};
}
/// @brief Dynamic wrapper for `getaddrinfo` (ord=192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFngetaddrinfo = std::int32_t(CBNT_WINAPI*)(const char* pNodeName, const char* pServiceName, const void* pHints, void* ppResult);
[[nodiscard]] inline std::expected<TFngetaddrinfo, LoadError> Resolvegetaddrinfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetaddrinfo>(s_cache, ModuleName, "getaddrinfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegetaddrinfo(const char* pNodeName, const char* pServiceName, const void* pHints, void* ppResult) noexcept
{
    const auto fn = Resolvegetaddrinfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNodeName, pServiceName, pHints, ppResult);
}
/// @brief Dynamic wrapper for `gethostbyaddr` (ord=51 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFngethostbyaddr = void*(CBNT_WINAPI*)(const char* addr, std::int32_t len, std::int32_t type);
[[nodiscard]] inline std::expected<TFngethostbyaddr, LoadError> Resolvegethostbyaddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngethostbyaddr>(s_cache, ModuleName, "gethostbyaddr");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegethostbyaddr(const char* addr, std::int32_t len, std::int32_t type) noexcept
{
    const auto fn = Resolvegethostbyaddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, len, type);
}
/// @brief Dynamic wrapper for `gethostbyname` (ord=52 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFngethostbyname = void*(CBNT_WINAPI*)(const char* name);
[[nodiscard]] inline std::expected<TFngethostbyname, LoadError> Resolvegethostbyname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngethostbyname>(s_cache, ModuleName, "gethostbyname");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegethostbyname(const char* name) noexcept
{
    const auto fn = Resolvegethostbyname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name);
}
/// @brief Dynamic wrapper for `gethostname` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFngethostname = std::int32_t(CBNT_WINAPI*)(char* name, std::int32_t namelen);
[[nodiscard]] inline std::expected<TFngethostname, LoadError> Resolvegethostname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngethostname>(s_cache, ModuleName, "gethostname");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegethostname(char* name, std::int32_t namelen) noexcept
{
    const auto fn = Resolvegethostname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, namelen);
}
/// @brief Dynamic wrapper for `getnameinfo` (ord=193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFngetnameinfo = std::int32_t(CBNT_WINAPI*)(const void* pSockaddr, std::int32_t sockaddrLength, const void* pNodeBuffer, std::uint32_t nodeBufferSize, const void* pServiceBuffer, std::uint32_t serviceBufferSize, std::int32_t flags);
[[nodiscard]] inline std::expected<TFngetnameinfo, LoadError> Resolvegetnameinfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetnameinfo>(s_cache, ModuleName, "getnameinfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegetnameinfo(const void* pSockaddr, std::int32_t sockaddrLength, const void* pNodeBuffer, std::uint32_t nodeBufferSize, const void* pServiceBuffer, std::uint32_t serviceBufferSize, std::int32_t flags) noexcept
{
    const auto fn = Resolvegetnameinfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSockaddr, sockaddrLength, pNodeBuffer, nodeBufferSize, pServiceBuffer, serviceBufferSize, flags);
}
/// @brief Dynamic wrapper for `getpeername` (ord=5 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFngetpeername = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* name, std::int32_t* namelen);
[[nodiscard]] inline std::expected<TFngetpeername, LoadError> Resolvegetpeername() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetpeername>(s_cache, ModuleName, "getpeername");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegetpeername(std::uintptr_t s, void* name, std::int32_t* namelen) noexcept
{
    const auto fn = Resolvegetpeername();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, name, namelen);
}
/// @brief Dynamic wrapper for `getprotobyname` (ord=53 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFngetprotobyname = void*(CBNT_WINAPI*)(const char* name);
[[nodiscard]] inline std::expected<TFngetprotobyname, LoadError> Resolvegetprotobyname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetprotobyname>(s_cache, ModuleName, "getprotobyname");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegetprotobyname(const char* name) noexcept
{
    const auto fn = Resolvegetprotobyname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name);
}
/// @brief Dynamic wrapper for `getprotobynumber` (ord=54 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFngetprotobynumber = void*(CBNT_WINAPI*)(std::int32_t proto);
[[nodiscard]] inline std::expected<TFngetprotobynumber, LoadError> Resolvegetprotobynumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetprotobynumber>(s_cache, ModuleName, "getprotobynumber");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegetprotobynumber(std::int32_t proto) noexcept
{
    const auto fn = Resolvegetprotobynumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(proto);
}
/// @brief Dynamic wrapper for `getservbyname` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFngetservbyname = void*(CBNT_WINAPI*)(const char* name, const char* proto);
[[nodiscard]] inline std::expected<TFngetservbyname, LoadError> Resolvegetservbyname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetservbyname>(s_cache, ModuleName, "getservbyname");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegetservbyname(const char* name, const char* proto) noexcept
{
    const auto fn = Resolvegetservbyname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, proto);
}
/// @brief Dynamic wrapper for `getservbyport` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFngetservbyport = void*(CBNT_WINAPI*)(std::int32_t port, const char* proto);
[[nodiscard]] inline std::expected<TFngetservbyport, LoadError> Resolvegetservbyport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetservbyport>(s_cache, ModuleName, "getservbyport");
}
[[nodiscard]] inline std::expected<void*, LoadError> Invokegetservbyport(std::int32_t port, const char* proto) noexcept
{
    const auto fn = Resolvegetservbyport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(port, proto);
}
/// @brief Dynamic wrapper for `getsockname` (ord=6 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFngetsockname = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, void* name, std::int32_t* namelen);
[[nodiscard]] inline std::expected<TFngetsockname, LoadError> Resolvegetsockname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetsockname>(s_cache, ModuleName, "getsockname");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegetsockname(std::uintptr_t s, void* name, std::int32_t* namelen) noexcept
{
    const auto fn = Resolvegetsockname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, name, namelen);
}
/// @brief Dynamic wrapper for `getsockopt` (ord=7 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFngetsockopt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::int32_t level, std::int32_t optname, char* optval, std::int32_t* optlen);
[[nodiscard]] inline std::expected<TFngetsockopt, LoadError> Resolvegetsockopt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFngetsockopt>(s_cache, ModuleName, "getsockopt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokegetsockopt(std::uintptr_t s, std::int32_t level, std::int32_t optname, char* optval, std::int32_t* optlen) noexcept
{
    const auto fn = Resolvegetsockopt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, level, optname, optval, optlen);
}
/// @brief Dynamic wrapper for `htonl` (ord=8 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnhtonl = std::uint32_t(CBNT_WINAPI*)(std::uint32_t hostlong);
[[nodiscard]] inline std::expected<TFnhtonl, LoadError> Resolvehtonl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnhtonl>(s_cache, ModuleName, "htonl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> Invokehtonl(std::uint32_t hostlong) noexcept
{
    const auto fn = Resolvehtonl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostlong);
}
/// @brief Dynamic wrapper for `htons` (ord=9 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnhtons = std::uint16_t(CBNT_WINAPI*)(std::uint16_t hostshort);
[[nodiscard]] inline std::expected<TFnhtons, LoadError> Resolvehtons() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnhtons>(s_cache, ModuleName, "htons");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> Invokehtons(std::uint16_t hostshort) noexcept
{
    const auto fn = Resolvehtons();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostshort);
}
/// @brief Dynamic wrapper for `inet_addr` (ord=11 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFninet_addr = std::uint32_t(CBNT_WINAPI*)(const char* cp);
[[nodiscard]] inline std::expected<TFninet_addr, LoadError> Resolveinet_addr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFninet_addr>(s_cache, ModuleName, "inet_addr");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> Invokeinet_addr(const char* cp) noexcept
{
    const auto fn = Resolveinet_addr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cp);
}
/// @brief Dynamic wrapper for `inet_ntoa` (ord=12 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFninet_ntoa = char*(CBNT_WINAPI*)(std::uint32_t in);
[[nodiscard]] inline std::expected<TFninet_ntoa, LoadError> Resolveinet_ntoa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFninet_ntoa>(s_cache, ModuleName, "inet_ntoa");
}
[[nodiscard]] inline std::expected<char*, LoadError> Invokeinet_ntoa(std::uint32_t in) noexcept
{
    const auto fn = Resolveinet_ntoa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(in);
}
/// @brief Dynamic wrapper for `inet_ntop` (ord=194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFninet_ntop = const char*(CBNT_WINAPI*)(std::int32_t family, const void* pAddr, char* pStringBuf, std::size_t stringBufSize);
[[nodiscard]] inline std::expected<TFninet_ntop, LoadError> Resolveinet_ntop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFninet_ntop>(s_cache, ModuleName, "inet_ntop");
}
[[nodiscard]] inline std::expected<const char*, LoadError> Invokeinet_ntop(std::int32_t family, const void* pAddr, char* pStringBuf, std::size_t stringBufSize) noexcept
{
    const auto fn = Resolveinet_ntop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(family, pAddr, pStringBuf, stringBufSize);
}
/// @brief Dynamic wrapper for `inet_pton` (ord=195 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFninet_pton = std::int32_t(CBNT_WINAPI*)(std::int32_t family, const char* pszAddrString, void* pAddrBuf);
[[nodiscard]] inline std::expected<TFninet_pton, LoadError> Resolveinet_pton() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFninet_pton>(s_cache, ModuleName, "inet_pton");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeinet_pton(std::int32_t family, const char* pszAddrString, void* pAddrBuf) noexcept
{
    const auto fn = Resolveinet_pton();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(family, pszAddrString, pAddrBuf);
}
/// @brief Dynamic wrapper for `ioctlsocket` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnioctlsocket = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::int32_t cmd, std::uint32_t* argp);
[[nodiscard]] inline std::expected<TFnioctlsocket, LoadError> Resolveioctlsocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnioctlsocket>(s_cache, ModuleName, "ioctlsocket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeioctlsocket(std::uintptr_t s, std::int32_t cmd, std::uint32_t* argp) noexcept
{
    const auto fn = Resolveioctlsocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, cmd, argp);
}
/// @brief Dynamic wrapper for `listen` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnlisten = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::int32_t backlog);
[[nodiscard]] inline std::expected<TFnlisten, LoadError> Resolvelisten() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnlisten>(s_cache, ModuleName, "listen");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokelisten(std::uintptr_t s, std::int32_t backlog) noexcept
{
    const auto fn = Resolvelisten();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, backlog);
}
/// @brief Dynamic wrapper for `ntohl` (ord=14 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnntohl = std::uint32_t(CBNT_WINAPI*)(std::uint32_t netlong);
[[nodiscard]] inline std::expected<TFnntohl, LoadError> Resolventohl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnntohl>(s_cache, ModuleName, "ntohl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> Invokentohl(std::uint32_t netlong) noexcept
{
    const auto fn = Resolventohl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(netlong);
}
/// @brief Dynamic wrapper for `ntohs` (ord=15 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnntohs = std::uint16_t(CBNT_WINAPI*)(std::uint16_t netshort);
[[nodiscard]] inline std::expected<TFnntohs, LoadError> Resolventohs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnntohs>(s_cache, ModuleName, "ntohs");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> Invokentohs(std::uint16_t netshort) noexcept
{
    const auto fn = Resolventohs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(netshort);
}
/// @brief Dynamic wrapper for `recv` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnrecv = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, char* buf, std::int32_t len, std::int32_t flags);
[[nodiscard]] inline std::expected<TFnrecv, LoadError> Resolverecv() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnrecv>(s_cache, ModuleName, "recv");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokerecv(std::uintptr_t s, char* buf, std::int32_t len, std::int32_t flags) noexcept
{
    const auto fn = Resolverecv();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buf, len, flags);
}
/// @brief Dynamic wrapper for `recvfrom` (ord=17 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnrecvfrom = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, char* buf, std::int32_t len, std::int32_t flags, void* from, std::int32_t* fromlen);
[[nodiscard]] inline std::expected<TFnrecvfrom, LoadError> Resolverecvfrom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnrecvfrom>(s_cache, ModuleName, "recvfrom");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokerecvfrom(std::uintptr_t s, char* buf, std::int32_t len, std::int32_t flags, void* from, std::int32_t* fromlen) noexcept
{
    const auto fn = Resolverecvfrom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buf, len, flags, from, fromlen);
}
/// @brief Dynamic wrapper for `select` (ord=18 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnselect = std::int32_t(CBNT_WINAPI*)(std::int32_t nfds, void* readfds, void* writefds, void* exceptfds, const void* timeout);
[[nodiscard]] inline std::expected<TFnselect, LoadError> Resolveselect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnselect>(s_cache, ModuleName, "select");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeselect(std::int32_t nfds, void* readfds, void* writefds, void* exceptfds, const void* timeout) noexcept
{
    const auto fn = Resolveselect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nfds, readfds, writefds, exceptfds, timeout);
}
/// @brief Dynamic wrapper for `send` (ord=19 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnsend = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const char* buf, std::int32_t len, std::int32_t flags);
[[nodiscard]] inline std::expected<TFnsend, LoadError> Resolvesend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsend>(s_cache, ModuleName, "send");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokesend(std::uintptr_t s, const char* buf, std::int32_t len, std::int32_t flags) noexcept
{
    const auto fn = Resolvesend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buf, len, flags);
}
/// @brief Dynamic wrapper for `sendto` (ord=20 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnsendto = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, const char* buf, std::int32_t len, std::int32_t flags, const void* to, std::int32_t tolen);
[[nodiscard]] inline std::expected<TFnsendto, LoadError> Resolvesendto() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsendto>(s_cache, ModuleName, "sendto");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokesendto(std::uintptr_t s, const char* buf, std::int32_t len, std::int32_t flags, const void* to, std::int32_t tolen) noexcept
{
    const auto fn = Resolvesendto();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, buf, len, flags, to, tolen);
}
/// @brief Dynamic wrapper for `setsockopt` (ord=21 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnsetsockopt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::int32_t level, std::int32_t optname, const char* optval, std::int32_t optlen);
[[nodiscard]] inline std::expected<TFnsetsockopt, LoadError> Resolvesetsockopt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsetsockopt>(s_cache, ModuleName, "setsockopt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokesetsockopt(std::uintptr_t s, std::int32_t level, std::int32_t optname, const char* optval, std::int32_t optlen) noexcept
{
    const auto fn = Resolvesetsockopt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, level, optname, optval, optlen);
}
/// @brief Dynamic wrapper for `shutdown` (ord=22 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnshutdown = std::int32_t(CBNT_WINAPI*)(std::uintptr_t s, std::int32_t how);
[[nodiscard]] inline std::expected<TFnshutdown, LoadError> Resolveshutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnshutdown>(s_cache, ModuleName, "shutdown");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokeshutdown(std::uintptr_t s, std::int32_t how) noexcept
{
    const auto fn = Resolveshutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, how);
}
/// @brief Dynamic wrapper for `socket` (ord=23 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnsocket = std::uintptr_t(CBNT_WINAPI*)(std::int32_t af, std::int32_t type, std::int32_t protocol);
[[nodiscard]] inline std::expected<TFnsocket, LoadError> Resolvesocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsocket>(s_cache, ModuleName, "socket");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> Invokesocket(std::int32_t af, std::int32_t type, std::int32_t protocol) noexcept
{
    const auto fn = Resolvesocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(af, type, protocol);
}
} // namespace CbNt::Layers::Ws2_32
// clang-format on
