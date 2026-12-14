#pragma once
// clang-format off

/// @file RpcRt4Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for rpcrt4.dll.
/// @note Microsoft RPC runtime (NDR marshaling, ALPC/TCP bindings, UUIDs).
///       Total exports: 557 | Typed wrappers: 549/549 (100.0%: 549 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 530 | Data: 8 | Untyped: 0 | Forwarded: 3 | Undocumented: 548 | Added in 26340: 0.

#include "LayerCommon.h"

#include <rpc.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::RpcRt4
{
inline constexpr const wchar_t* ModuleName = L"rpcrt4.dll";
inline constexpr std::string_view ModuleId = "rpcrt4";
inline constexpr std::size_t kExportCount = 557U;
inline constexpr std::size_t kTypedWrapperCount = 549U;
inline constexpr std::size_t kSemanticTypedCount = 549U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 530U;
inline constexpr std::size_t kDataExportCount = 8U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 3U;
inline constexpr std::size_t kUndocumentedCount = 548U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 557U> kExports{{
    ExportDescriptor{ "", 1000U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "CStdStubBuffer_AddRef", 1022U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_Connect", 1023U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_CountRefs", 1024U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_DebugServerQueryInterface", 1025U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_DebugServerRelease", 1026U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_Disconnect", 1027U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_Invoke", 1028U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdStubBuffer_IsIIDSupported", 1029U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_QueryInterface", 1030U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CreateProxyFromTypeInfo", 1031U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CreateStubFromTypeInfo", 1032U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DceErrorInqTextA", 1033U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DceErrorInqTextW", 1034U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DllGetClassObject", 1035U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DllRegisterServer", 1036U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "IUnknown_AddRef_Proxy", 1037U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IUnknown_QueryInterface_Proxy", 1038U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "IUnknown_Release_Proxy", 1039U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcAllocate", 1040U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcAsyncAbortCall", 1041U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcAsyncSetHandle", 1042U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBCacheAllocate", 1043U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcBCacheFree", 1044U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcBindingCopy", 1045U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingCreateNP", 1046U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcBindingHandleToAsyncHandle", 1047U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqClientTokenAttributes", 1048U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcBindingInqCurrentModifiedId", 1001U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqDynamicEndpoint", 1049U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "RPCRT4.I_RpcBindingInqDynamicEndpointW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqDynamicEndpointA", 1050U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqDynamicEndpointW", 1051U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqLocalClientPID", 1052U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqMarshalledTargetInfo", 1053U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcBindingInqSecurityContext", 1054U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqSecurityContextKeyInfo", 1055U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqTransportType", 1056U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingInqWireIdForSnego", 1057U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingIsClientLocal", 1058U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingIsServerLocal", 1059U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcBindingSetPrivateOption", 1060U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcBindingToStaticStringBindingW", 1061U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcCertProcessAndProvision", 1062U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcClearMutex", 1063U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcCompleteAndFree", 1064U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcDeleteMutex", 1065U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcEnableWmiTrace", 1066U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcExceptionFilter", 1067U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcFilterDCOMActivation", 1068U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcFixTransferSyntax", 1002U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "I_RpcFree", 1069U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcFreeBuffer", 1070U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcFreePipeBuffer", 1071U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcFreeSystemHandle", 1072U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcFreeSystemHandleCollection", 1073U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "I_RpcFwThisIsTheManager", 1003U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbCppOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcGetBuffer", 1074U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcGetBufferWithObject", 1075U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcGetCurrentCallHandle", 1076U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcGetDefaultSD", 1077U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcGetExtendedError", 1078U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcGetPortAllocationData", 1079U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcGetSystemHandle", 1080U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcIfInqTransferSyntaxes", 1081U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcInitFwImports", 1004U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcInitHttpImports", 1005U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcInitImports", 1006U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcInitNdrImports", 1007U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcLogEvent", 1082U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "I_RpcMapWin32Status", 1083U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcMarshalBindingHandleAndInterfaceForNDF", 1084U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "I_RpcMgmtEnableDedicatedThreadPool", 1085U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcMgmtQueryDedicatedThreadPool", 1008U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbCppOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcNDRCGetWireRepresentation", 1086U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcNDRSContextEmergencyCleanup", 1087U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcNegotiateTransferSyntax", 1088U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcNsBindingSetEntryName", 1089U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "RPCRT4.I_RpcNsBindingSetEntryNameW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcNsBindingSetEntryNameA", 1090U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcNsBindingSetEntryNameW", 1091U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcNsInterfaceExported", 1092U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcNsInterfaceUnexported", 1093U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcOpenClientProcess", 1094U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcOpenClientThread", 1009U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcParseSecurity", 1095U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcPauseExecution", 1096U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcReallocPipeBuffer", 1097U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcReceive", 1098U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcRecordCalloutFailure", 1099U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcRequestMutex", 1100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcSNCHOption", 1101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcSend", 1102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcSendReceive", 1103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcServerAllocateIpPort", 1104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcServerCheckClientRestriction", 1105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcServerDisableExceptionFilter", 1106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcServerGetAssociationID", 1107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcServerInqAddressChangeFn", 1108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcServerInqLocalConnAddress", 1109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcServerInqRemoteConnAddress", 1110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcServerInqTransportType", 1111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcServerIsClientDisconnected", 1112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcServerRegisterForwardFunction", 1113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcServerSetAddressChangeFn", 1114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcServerStartService", 1115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcServerSubscribeForDisconnectNotification", 1116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcServerSubscribeForDisconnectNotification2", 1117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcServerTurnOnOffKeepalives", 1010U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcServerUnsubscribeForDisconnectNotification", 1118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcServerUseProtseq2A", 1119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcServerUseProtseq2W", 1120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcServerUseProtseqEp2A", 1121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "I_RpcServerUseProtseqEp2W", 1122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "I_RpcSessionStrictContextHandle", 1123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcSetDCOMAppId", 1124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcSetSystemHandle", 1125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "I_RpcSsDontSerializeContext", 1126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcSystemFunction001", 1127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_RpcSystemHandleTypeSpecificWork", 1128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcTransConnectionAllocatePacket", 1129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcTransConnectionFreePacket", 1130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcTransConnectionReallocPacket", 1131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcTransDatagramAllocate", 1132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcTransDatagramAllocate2", 1133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "I_RpcTransDatagramFree", 1134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcTransGetThreadEvent", 1135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcTransGetThreadEventThreadOptional", 1136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcTransIoCancelled", 1137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "I_RpcTransServerNewConnection", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_RpcTurnOnEEInfoPropagation", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "I_RpcVerifierCorruptionExpected", 1011U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbCppOracleVerified, 0, false },
    ExportDescriptor{ "I_UuidCreate", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "MesBufferHandleReset", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "MesDecodeBufferHandleCreate", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "MesDecodeIncrementalHandleCreate", 1143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "MesEncodeDynBufferHandleCreate", 1144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "MesEncodeFixedBufferHandleCreate", 1145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "MesEncodeIncrementalHandleCreate", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "MesHandleFree", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "MesIncrementalHandleReset", 1148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "MesInqProcEncodingId", 1149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NDRCContextBinding", 1150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NDRCContextMarshall", 1151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NDRCContextUnmarshall", 1152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NDRSContextMarshall", 1153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NDRSContextMarshall2", 1154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NDRSContextMarshallEx", 1155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NDRSContextUnmarshall", 1156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NDRSContextUnmarshall2", 1157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NDRSContextUnmarshallEx", 1158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "Ndr64AsyncClientCall", 1159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkVariadic, -1, true },
    ExportDescriptor{ "Ndr64AsyncServerCall64", 1160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "Ndr64AsyncServerCallAll", 1161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "Ndr64DcomAsyncClientCall", 1162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkVariadic, -1, true },
    ExportDescriptor{ "Ndr64DcomAsyncStubCall", 1163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrAllocate", 1164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrAsyncClientCall", 1165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkVariadic, 0, true },
    ExportDescriptor{ "NdrAsyncServerCall", 1166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrByteCountPointerBufferSize", 1167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrByteCountPointerFree", 1168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrByteCountPointerMarshall", 1169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrByteCountPointerUnmarshall", 1170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrCStdStubBuffer2_Release", 1171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrCStdStubBuffer_Release", 1172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrClearOutParameters", 1173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrClientCall2", 1174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkVariadic, -1, true },
    ExportDescriptor{ "NdrClientCall3", 1175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkVariadic, -1, true },
    ExportDescriptor{ "NdrClientContextMarshall", 1176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrClientContextUnmarshall", 1177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrClientInitialize", 1178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrClientInitializeNew", 1179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrComplexArrayBufferSize", 1180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexArrayFree", 1181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexArrayMarshall", 1182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexArrayMemorySize", 1183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrComplexArrayUnmarshall", 1184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrComplexStructBufferSize", 1185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexStructFree", 1186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexStructMarshall", 1187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrComplexStructMemorySize", 1188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrComplexStructUnmarshall", 1189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrConformantArrayBufferSize", 1190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantArrayFree", 1191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantArrayMarshall", 1192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantArrayMemorySize", 1193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConformantArrayUnmarshall", 1194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrConformantStringBufferSize", 1195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantStringMarshall", 1196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantStringMemorySize", 1197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConformantStringUnmarshall", 1198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrConformantStructBufferSize", 1199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantStructFree", 1200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantStructMarshall", 1201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantStructMemorySize", 1202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConformantStructUnmarshall", 1203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrConformantVaryingArrayBufferSize", 1204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingArrayFree", 1205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingArrayMarshall", 1206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingArrayMemorySize", 1207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConformantVaryingArrayUnmarshall", 1208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrConformantVaryingStructBufferSize", 1209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingStructFree", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingStructMarshall", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConformantVaryingStructMemorySize", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConformantVaryingStructUnmarshall", 1213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrContextHandleInitialize", 1214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrContextHandleSize", 1215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrConvert", 1216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrConvert2", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrCorrelationFree", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrCorrelationInitialize", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrCorrelationPass", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrCreateServerInterfaceFromStub", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrDcomAsyncClientCall", 1222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkVariadic, 0, true },
    ExportDescriptor{ "NdrDcomAsyncStubCall", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrDllCanUnloadNow", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrDllGetClassObject", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NdrDllRegisterProxy", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrDllUnregisterProxy", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrEncapsulatedUnionBufferSize", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrEncapsulatedUnionFree", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrEncapsulatedUnionMarshall", 1230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrEncapsulatedUnionMemorySize", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrEncapsulatedUnionUnmarshall", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrFixedArrayBufferSize", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrFixedArrayFree", 1234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrFixedArrayMarshall", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrFixedArrayMemorySize", 1236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrFixedArrayUnmarshall", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrFreeBuffer", 1238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrFullPointerFree", 1012U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "NdrFullPointerInsertRefId", 1013U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "NdrFullPointerQueryPointer", 1014U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "NdrFullPointerQueryRefId", 1015U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "NdrFullPointerXlatFree", 1239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrFullPointerXlatInit", 1240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrGetBaseInterfaceFromStub", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrGetBuffer", 1242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrGetDcomProtocolVersion", 1243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrGetSimpleTypeBufferAlignment", 1244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "NdrGetSimpleTypeBufferSize", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "NdrGetSimpleTypeMemorySize", 1246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NdrGetTypeFlags", 1247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "NdrGetUserMarshalInfo", 1248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrInterfacePointerBufferSize", 1249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrInterfacePointerFree", 1250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrInterfacePointerMarshall", 1251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrInterfacePointerMemorySize", 1252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrInterfacePointerUnmarshall", 1253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMapCommAndFaultStatus", 1254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMesProcEncodeDecode", 1255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "NdrMesProcEncodeDecode2", 1256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "NdrMesProcEncodeDecode3", 1257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, true },
    ExportDescriptor{ "NdrMesSimpleTypeAlignSize", 1258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrMesSimpleTypeAlignSizeAll", 1259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesSimpleTypeDecode", 1260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrMesSimpleTypeDecodeAll", 1261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesSimpleTypeEncode", 1262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMesSimpleTypeEncodeAll", 1263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesTypeAlignSize", 1264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMesTypeAlignSize2", 1265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NdrMesTypeAlignSize3", 1266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesTypeDecode", 1267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMesTypeDecode2", 1268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NdrMesTypeDecode3", 1269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesTypeEncode", 1270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrMesTypeEncode2", 1271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NdrMesTypeEncode3", 1272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrMesTypeFree2", 1273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NdrMesTypeFree3", 1274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrNonConformantStringBufferSize", 1275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNonConformantStringMarshall", 1276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNonConformantStringMemorySize", 1277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrNonConformantStringUnmarshall", 1278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrNonEncapsulatedUnionBufferSize", 1279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNonEncapsulatedUnionFree", 1280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNonEncapsulatedUnionMarshall", 1281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNonEncapsulatedUnionMemorySize", 1282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrNonEncapsulatedUnionUnmarshall", 1283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrNsGetBuffer", 1284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrNsSendReceive", 1285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrOleAllocate", 1286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrOleFree", 1287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrOutInit", 1288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrPartialIgnoreClientBufferSize", 1289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrPartialIgnoreClientMarshall", 1290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrPartialIgnoreServerInitialize", 1291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrPartialIgnoreServerUnmarshall", 1292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrPointerBufferSize", 1293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrPointerFree", 1294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrPointerMarshall", 1295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrPointerMemorySize", 1296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrPointerUnmarshall", 1297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrProxyErrorHandler", 1298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrProxyFreeBuffer", 1299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrProxyGetBuffer", 1300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrProxyInitialize", 1301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NdrProxySendReceive", 1302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrRangeUnmarshall", 1303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrRpcSmClientAllocate", 1304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSmClientFree", 1305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSmSetClientToOsf", 1306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSsDefaultAllocate", 1307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSsDefaultFree", 1308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSsDisableAllocate", 1309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrRpcSsEnableAllocate", 1310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrSendReceive", 1311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrServerCall2", 1312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrServerCallAll", 1313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrServerCallNdr64", 1314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrServerContextMarshall", 1315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrServerContextNewMarshall", 1316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrServerContextNewUnmarshall", 1317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrServerContextUnmarshall", 1318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NdrServerInitialize", 1319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrServerInitializeMarshall", 1320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrServerInitializeNew", 1321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrServerInitializePartial", 1322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrServerInitializeUnmarshall", 1323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrSimpleStructBufferSize", 1324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrSimpleStructFree", 1325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrSimpleStructMarshall", 1326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrSimpleStructMemorySize", 1327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrSimpleStructUnmarshall", 1328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrSimpleTypeMarshall", 1329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrSimpleTypeUnmarshall", 1330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrStubCall2", 1331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrStubCall3", 1332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrStubForwardingFunction", 1333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NdrStubGetBuffer", 1334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrStubInitialize", 1335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrStubInitializeMarshall", 1336U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "NdrTypeFlags", 1337U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "NdrTypeFree", 1338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrTypeMarshall", 1339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrTypeSize", 1340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrTypeUnmarshall", 1341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NdrUnmarshallBasetypeInline", 1342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrUserMarshalBufferSize", 1343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrUserMarshalFree", 1344U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrUserMarshalMarshall", 1345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrUserMarshalMemorySize", 1346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NdrUserMarshalSimpleTypeConvert", 1347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrUserMarshalUnmarshall", 1348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrVaryingArrayBufferSize", 1349U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrVaryingArrayFree", 1350U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrVaryingArrayMarshall", 1351U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrVaryingArrayMemorySize", 1352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrVaryingArrayUnmarshall", 1353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrXmitOrRepAsBufferSize", 1354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrXmitOrRepAsFree", 1355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrXmitOrRepAsMarshall", 1356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NdrXmitOrRepAsMemorySize", 1357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NdrXmitOrRepAsUnmarshall", 1358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrpClientCall2", 1016U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrpCreateProxy", 1359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NdrpCreateStub", 1360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrpGetProcFormatString", 1361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "NdrpGetTypeFormatString", 1362U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrpGetTypeGenCookie", 1363U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NdrpMemoryIncrement", 1364U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NdrpReleaseTypeFormatString", 1365U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NdrpReleaseTypeGenCookie", 1366U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NdrpVarVtOfTypeDesc", 1367U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RpcAsyncAbortCall", 1368U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcAsyncCancelCall", 1369U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcAsyncCompleteCall", 1370U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcAsyncGetCallStatus", 1371U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcAsyncInitializeHandle", 1372U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcAsyncRegisterInfo", 1373U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcBindingBind", 1374U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcBindingCopy", 1375U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingCreateA", 1376U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcBindingCreateW", 1377U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcBindingFree", 1378U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcBindingFromStringBindingA", 1379U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingFromStringBindingW", 1380U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingInqAuthClientA", 1381U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingInqAuthClientExA", 1382U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RpcBindingInqAuthClientExW", 1383U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RpcBindingInqAuthClientW", 1384U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingInqAuthInfoA", 1385U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingInqAuthInfoExA", 1386U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "RpcBindingInqAuthInfoExW", 1387U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "RpcBindingInqAuthInfoW", 1388U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingInqMaxCalls", 1389U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingInqObject", 1390U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingInqOption", 1391U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcBindingReset", 1392U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcBindingServerFromClient", 1393U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingSetAuthInfoA", 1394U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingSetAuthInfoExA", 1395U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RpcBindingSetAuthInfoExW", 1396U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RpcBindingSetAuthInfoW", 1397U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcBindingSetObject", 1398U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingSetOption", 1399U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcBindingToStringBindingA", 1400U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingToStringBindingW", 1401U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcBindingUnbind", 1402U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcBindingVectorFree", 1403U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcCancelThread", 1404U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcCancelThreadEx", 1405U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcCertGeneratePrincipalNameA", 1406U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcCertGeneratePrincipalNameW", 1407U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcCertMatchPrincipalName", 1017U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "RpcEpRegisterA", 1408U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcEpRegisterNoReplaceA", 1409U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcEpRegisterNoReplaceW", 1410U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcEpRegisterW", 1411U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcEpResolveBinding", 1412U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcEpUnregister", 1413U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcErrorAddRecord", 1414U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcErrorClearInformation", 1415U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcErrorEndEnumeration", 1416U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcErrorGetNextRecord", 1417U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcErrorGetNumberOfRecords", 1418U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcErrorLoadErrorInfo", 1419U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcErrorResetEnumeration", 1420U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcErrorSaveErrorInfo", 1421U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RpcErrorStartEnumeration", 1422U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcExceptionFilter", 1423U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcFreeAuthorizationContext", 1424U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcGetAuthorizationContextForClient", 1425U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "RpcIfIdVectorFree", 1426U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcIfInqId", 1427U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcImpersonateClient", 1428U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcImpersonateClient2", 1429U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcImpersonateClientContainer", 1430U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtEnableIdleCleanup", 1431U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcMgmtEpEltInqBegin", 1432U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcMgmtEpEltInqDone", 1433U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtEpEltInqNextA", 1434U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcMgmtEpEltInqNextW", 1435U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcMgmtEpUnregister", 1436U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcMgmtInqComTimeout", 1437U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcMgmtInqDefaultProtectLevel", 1438U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcMgmtInqIfIds", 1439U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcMgmtInqServerPrincNameA", 1440U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcMgmtInqServerPrincNameW", 1441U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcMgmtInqStats", 1442U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcMgmtIsServerListening", 1443U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtSetAuthorizationFn", 1444U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtSetCancelTimeout", 1445U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtSetComTimeout", 1446U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcMgmtSetServerStackSize", 1447U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtStatsVectorFree", 1448U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtStopServerListening", 1449U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcMgmtWaitServerListen", 1450U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcNetworkInqProtseqsA", 1451U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcNetworkInqProtseqsW", 1452U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcNetworkIsProtseqValidA", 1453U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcNetworkIsProtseqValidW", 1454U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcNsBindingInqEntryNameA", 1455U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcNsBindingInqEntryNameW", 1456U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcObjectInqType", 1457U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcObjectSetInqFn", 1458U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcObjectSetType", 1459U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcProtseqVectorFreeA", 1460U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcProtseqVectorFreeW", 1461U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcRaiseException", 1462U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcRevertContainerImpersonation", 1463U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcRevertToSelf", 1464U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcRevertToSelfEx", 1465U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerCompleteSecurityCallback", 1466U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqBindingHandle", 1467U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerInqBindings", 1468U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerInqBindingsEx", 1469U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqCallAttributesA", 1470U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqCallAttributesW", 1471U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqDefaultPrincNameA", 1472U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqDefaultPrincNameW", 1473U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInqIf", 1474U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerInterfaceGroupActivate", 1475U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerInterfaceGroupClose", 1476U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerInterfaceGroupCreateA", 1477U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "RpcServerInterfaceGroupCreateW", 1478U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "RpcServerInterfaceGroupDeactivate", 1479U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerInterfaceGroupInqBindings", 1480U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerListen", 1481U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerRegisterAuthInfoA", 1482U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerRegisterAuthInfoW", 1483U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerRegisterIf", 1484U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerRegisterIf2", 1485U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RpcServerRegisterIf3", 1486U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "RpcServerRegisterIfEx", 1487U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcServerSubscribeForNotification", 1488U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerTestCancel", 1489U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcServerUnregisterIf", 1490U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUnregisterIfEx", 1491U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUnsubscribeForNotification", 1492U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUseAllProtseqs", 1493U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcServerUseAllProtseqsEx", 1494U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUseAllProtseqsIf", 1495U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUseAllProtseqsIfEx", 1496U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqA", 1497U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerUseProtseqEpA", 1498U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqEpExA", 1499U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcServerUseProtseqEpExW", 1500U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcServerUseProtseqEpW", 1501U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqExA", 1502U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqExW", 1503U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqIfA", 1504U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqIfExA", 1505U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcServerUseProtseqIfExW", 1506U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RpcServerUseProtseqIfW", 1507U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcServerUseProtseqW", 1508U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RpcServerYield", 1509U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSmAllocate", 1510U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSmClientFree", 1511U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSmDestroyClientContext", 1512U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSmDisableAllocate", 1513U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSmEnableAllocate", 1514U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSmFree", 1515U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSmGetThreadHandle", 1516U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSmSetClientAllocFree", 1517U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSmSetThreadHandle", 1518U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSmSwapClientAllocFree", 1519U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcSsAllocate", 1520U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSsContextLockExclusive", 1521U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSsContextLockShared", 1522U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSsDestroyClientContext", 1523U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSsDisableAllocate", 1524U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSsDontSerializeContext", 1525U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "RPCRT4.I_RpcSsDontSerializeContext", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSsEnableAllocate", 1526U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSsFree", 1527U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSsGetContextBinding", 1528U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSsGetThreadHandle", 1529U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcSsSetClientAllocFree", 1530U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RpcSsSetThreadHandle", 1531U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcSsSwapClientAllocFree", 1532U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RpcStringBindingComposeA", 1533U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcStringBindingComposeW", 1534U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcStringBindingParseA", 1535U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcStringBindingParseW", 1536U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RpcStringFreeA", 1537U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcStringFreeW", 1538U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RpcTestCancel", 1539U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RpcUserFree", 1540U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SimpleTypeAlignment", 1541U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "SimpleTypeBufferSize", 1542U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "SimpleTypeMemorySize", 1543U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "TowerConstruct", 1544U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "TowerExplode", 1545U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "UuidCompare", 1546U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UuidCreate", 1547U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UuidCreateNil", 1548U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UuidCreateSequential", 1549U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UuidEqual", 1550U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UuidFromStringA", 1551U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UuidFromStringW", 1552U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UuidHash", 1553U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UuidIsNil", 1554U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UuidToStringA", 1555U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UuidToStringW", 1556U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "pfnFreeRoutines", 1018U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, 0, false },
    ExportDescriptor{ "pfnMarshallRoutines", 1019U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, 0, false },
    ExportDescriptor{ "pfnSizeRoutines", 1020U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, 0, false },
    ExportDescriptor{ "pfnUnmarshallRoutines", 1021U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, 0, false },
}};

/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=1000 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_1000 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_1000, LoadError> ResolveOrdinal_1000() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1000>(s_cache, ModuleName, 1000U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_1000() noexcept
{
    const auto fn = ResolveOrdinal_1000();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CStdStubBuffer_AddRef` (ord=1022 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_Connect` (ord=1023 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_CountRefs` (ord=1024 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_DebugServerQueryInterface` (ord=1025 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_DebugServerRelease` (ord=1026 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_Disconnect` (ord=1027 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_Invoke` (ord=1028 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCStdStubBuffer_Invoke = std::int32_t(CBNT_WINAPI*)(void* stubBuffer, void* pRpcMsg, void* pRpcChannelBuffer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_Invoke, LoadError> ResolveCStdStubBuffer_Invoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_Invoke>(s_cache, ModuleName, "CStdStubBuffer_Invoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer_Invoke(void* stubBuffer, void* pRpcMsg, void* pRpcChannelBuffer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_Invoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer, pRpcMsg, pRpcChannelBuffer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_IsIIDSupported` (ord=1029 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CStdStubBuffer_QueryInterface` (ord=1030 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CreateProxyFromTypeInfo` (ord=1031 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCreateProxyFromTypeInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5);
[[nodiscard]] inline std::expected<TFnCreateProxyFromTypeInfo, LoadError> ResolveCreateProxyFromTypeInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateProxyFromTypeInfo>(s_cache, ModuleName, "CreateProxyFromTypeInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateProxyFromTypeInfo(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5) noexcept
{
    const auto fn = ResolveCreateProxyFromTypeInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4, contextValue5);
}
/// @brief Dynamic wrapper for `CreateStubFromTypeInfo` (ord=1032 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateStubFromTypeInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnCreateStubFromTypeInfo, LoadError> ResolveCreateStubFromTypeInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStubFromTypeInfo>(s_cache, ModuleName, "CreateStubFromTypeInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStubFromTypeInfo(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveCreateStubFromTypeInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4);
}
/// @brief Dynamic wrapper for `DceErrorInqTextA` (ord=1033 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDceErrorInqTextA = std::int32_t(CBNT_WINAPI*)(std::int32_t rpcStatus, std::uint8_t* errorText);
[[nodiscard]] inline std::expected<TFnDceErrorInqTextA, LoadError> ResolveDceErrorInqTextA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDceErrorInqTextA>(s_cache, ModuleName, "DceErrorInqTextA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDceErrorInqTextA(std::int32_t rpcStatus, std::uint8_t* errorText) noexcept
{
    const auto fn = ResolveDceErrorInqTextA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcStatus, errorText);
}
/// @brief Dynamic wrapper for `DceErrorInqTextW` (ord=1034 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDceErrorInqTextW = std::int32_t(CBNT_WINAPI*)(std::int32_t rpcStatus, std::uint16_t* errorText);
[[nodiscard]] inline std::expected<TFnDceErrorInqTextW, LoadError> ResolveDceErrorInqTextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDceErrorInqTextW>(s_cache, ModuleName, "DceErrorInqTextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDceErrorInqTextW(std::int32_t rpcStatus, std::uint16_t* errorText) noexcept
{
    const auto fn = ResolveDceErrorInqTextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcStatus, errorText);
}
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=1035 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `DllRegisterServer` (ord=1036 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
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
/// @brief Dynamic wrapper for `IUnknown_AddRef_Proxy` (ord=1037 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIUnknown_AddRef_Proxy = std::uint32_t(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnIUnknown_AddRef_Proxy, LoadError> ResolveIUnknown_AddRef_Proxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_AddRef_Proxy>(s_cache, ModuleName, "IUnknown_AddRef_Proxy");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeIUnknown_AddRef_Proxy(void* objectContext) noexcept
{
    const auto fn = ResolveIUnknown_AddRef_Proxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext);
}
/// @brief Dynamic wrapper for `IUnknown_QueryInterface_Proxy` (ord=1038 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnIUnknown_QueryInterface_Proxy = std::int32_t(CBNT_WINAPI*)(void* objectContext, const void* riid, void** ppvObject);
[[nodiscard]] inline std::expected<TFnIUnknown_QueryInterface_Proxy, LoadError> ResolveIUnknown_QueryInterface_Proxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_QueryInterface_Proxy>(s_cache, ModuleName, "IUnknown_QueryInterface_Proxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_QueryInterface_Proxy(void* objectContext, const void* riid, void** ppvObject) noexcept
{
    const auto fn = ResolveIUnknown_QueryInterface_Proxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, riid, ppvObject);
}
/// @brief Dynamic wrapper for `IUnknown_Release_Proxy` (ord=1039 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIUnknown_Release_Proxy = std::uint32_t(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnIUnknown_Release_Proxy, LoadError> ResolveIUnknown_Release_Proxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_Release_Proxy>(s_cache, ModuleName, "IUnknown_Release_Proxy");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeIUnknown_Release_Proxy(void* targetObject) noexcept
{
    const auto fn = ResolveIUnknown_Release_Proxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject);
}
/// @brief Dynamic wrapper for `I_RpcAllocate` (ord=1040 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcAllocate = void*(CBNT_WINAPI*)(std::uint32_t size);
[[nodiscard]] inline std::expected<TFnI_RpcAllocate, LoadError> ResolveI_RpcAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcAllocate>(s_cache, ModuleName, "I_RpcAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcAllocate(std::uint32_t size) noexcept
{
    const auto fn = ResolveI_RpcAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `I_RpcAsyncAbortCall` (ord=1041 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcAsyncAbortCall = std::int32_t(CBNT_WINAPI*)(void* pAsync, std::uint32_t exceptionCode);
[[nodiscard]] inline std::expected<TFnI_RpcAsyncAbortCall, LoadError> ResolveI_RpcAsyncAbortCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcAsyncAbortCall>(s_cache, ModuleName, "I_RpcAsyncAbortCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcAsyncAbortCall(void* pAsync, std::uint32_t exceptionCode) noexcept
{
    const auto fn = ResolveI_RpcAsyncAbortCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, exceptionCode);
}
/// @brief Dynamic wrapper for `I_RpcAsyncSetHandle` (ord=1042 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcAsyncSetHandle = std::int32_t(CBNT_WINAPI*)(void* message, void* pAsync);
[[nodiscard]] inline std::expected<TFnI_RpcAsyncSetHandle, LoadError> ResolveI_RpcAsyncSetHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcAsyncSetHandle>(s_cache, ModuleName, "I_RpcAsyncSetHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcAsyncSetHandle(void* message, void* pAsync) noexcept
{
    const auto fn = ResolveI_RpcAsyncSetHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, pAsync);
}
/// @brief Dynamic wrapper for `I_RpcBCacheAllocate` (ord=1043 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_RpcBCacheAllocate = void*(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_RpcBCacheAllocate, LoadError> ResolveI_RpcBCacheAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBCacheAllocate>(s_cache, ModuleName, "I_RpcBCacheAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcBCacheAllocate(std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_RpcBCacheAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=1044 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnI_RpcBCacheFree = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnI_RpcBCacheFree, LoadError> ResolveI_RpcBCacheFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBCacheFree>(s_cache, ModuleName, "I_RpcBCacheFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcBCacheFree(void* context) noexcept
{
    const auto fn = ResolveI_RpcBCacheFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcBindingCopy` (ord=1045 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingCopy = std::int32_t(CBNT_WINAPI*)(void* sourceBinding, void* destinationBinding);
[[nodiscard]] inline std::expected<TFnI_RpcBindingCopy, LoadError> ResolveI_RpcBindingCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingCopy>(s_cache, ModuleName, "I_RpcBindingCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingCopy(void* sourceBinding, void* destinationBinding) noexcept
{
    const auto fn = ResolveI_RpcBindingCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceBinding, destinationBinding);
}
/// @brief Dynamic wrapper for `I_RpcBindingCreateNP` (ord=1046 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcBindingCreateNP = std::int32_t(CBNT_WINAPI*)(std::uint16_t* serverName, std::uint16_t* serviceName, std::uint16_t* networkOptions, void* binding);
[[nodiscard]] inline std::expected<TFnI_RpcBindingCreateNP, LoadError> ResolveI_RpcBindingCreateNP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingCreateNP>(s_cache, ModuleName, "I_RpcBindingCreateNP");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingCreateNP(std::uint16_t* serverName, std::uint16_t* serviceName, std::uint16_t* networkOptions, void* binding) noexcept
{
    const auto fn = ResolveI_RpcBindingCreateNP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverName, serviceName, networkOptions, binding);
}
/// @brief Dynamic wrapper for `I_RpcBindingHandleToAsyncHandle` (ord=1047 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingHandleToAsyncHandle = std::int32_t(CBNT_WINAPI*)(void* binding, void** asyncHandle);
[[nodiscard]] inline std::expected<TFnI_RpcBindingHandleToAsyncHandle, LoadError> ResolveI_RpcBindingHandleToAsyncHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingHandleToAsyncHandle>(s_cache, ModuleName, "I_RpcBindingHandleToAsyncHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingHandleToAsyncHandle(void* binding, void** asyncHandle) noexcept
{
    const auto fn = ResolveI_RpcBindingHandleToAsyncHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, asyncHandle);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqClientTokenAttributes` (ord=1048 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcBindingInqClientTokenAttributes = std::int32_t(CBNT_WINAPI*)(void* binding, LUID* tokenId, LUID* authenticationId, LUID* modifiedId);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqClientTokenAttributes, LoadError> ResolveI_RpcBindingInqClientTokenAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqClientTokenAttributes>(s_cache, ModuleName, "I_RpcBindingInqClientTokenAttributes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqClientTokenAttributes(void* binding, LUID* tokenId, LUID* authenticationId, LUID* modifiedId) noexcept
{
    const auto fn = ResolveI_RpcBindingInqClientTokenAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, tokenId, authenticationId, modifiedId);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqCurrentModifiedId` (ord=1001 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqCurrentModifiedId = std::uintptr_t(CBNT_WINAPI*)(HANDLE* threadContext, void* context);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqCurrentModifiedId, LoadError> ResolveI_RpcBindingInqCurrentModifiedId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqCurrentModifiedId>(s_cache, ModuleName, "I_RpcBindingInqCurrentModifiedId");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcBindingInqCurrentModifiedId(HANDLE* threadContext, void* context) noexcept
{
    const auto fn = ResolveI_RpcBindingInqCurrentModifiedId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadContext, context);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqDynamicEndpoint` (ord=1049 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=RPCRT4.I_RpcBindingInqDynamicEndpointW).
using TFnI_RpcBindingInqDynamicEndpoint = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t** dynamicEndpoint);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqDynamicEndpoint, LoadError> ResolveI_RpcBindingInqDynamicEndpoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqDynamicEndpoint>(s_cache, ModuleName, "I_RpcBindingInqDynamicEndpoint");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqDynamicEndpoint(void* binding, std::uint8_t** dynamicEndpoint) noexcept
{
    const auto fn = ResolveI_RpcBindingInqDynamicEndpoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, dynamicEndpoint);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqDynamicEndpointA` (ord=1050 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqDynamicEndpointA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t** dynamicEndpoint);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqDynamicEndpointA, LoadError> ResolveI_RpcBindingInqDynamicEndpointA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqDynamicEndpointA>(s_cache, ModuleName, "I_RpcBindingInqDynamicEndpointA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqDynamicEndpointA(void* binding, std::uint8_t** dynamicEndpoint) noexcept
{
    const auto fn = ResolveI_RpcBindingInqDynamicEndpointA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, dynamicEndpoint);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqDynamicEndpointW` (ord=1051 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqDynamicEndpointW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t** dynamicEndpoint);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqDynamicEndpointW, LoadError> ResolveI_RpcBindingInqDynamicEndpointW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqDynamicEndpointW>(s_cache, ModuleName, "I_RpcBindingInqDynamicEndpointW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqDynamicEndpointW(void* binding, std::uint16_t** dynamicEndpoint) noexcept
{
    const auto fn = ResolveI_RpcBindingInqDynamicEndpointW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, dynamicEndpoint);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqLocalClientPID` (ord=1052 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqLocalClientPID = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* pid);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqLocalClientPID, LoadError> ResolveI_RpcBindingInqLocalClientPID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqLocalClientPID>(s_cache, ModuleName, "I_RpcBindingInqLocalClientPID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqLocalClientPID(void* binding, std::uint32_t* pid) noexcept
{
    const auto fn = ResolveI_RpcBindingInqLocalClientPID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, pid);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqMarshalledTargetInfo` (ord=1053 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcBindingInqMarshalledTargetInfo = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* marshalledTargetInfoSize, std::uint8_t** marshalledTargetInfo);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqMarshalledTargetInfo, LoadError> ResolveI_RpcBindingInqMarshalledTargetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqMarshalledTargetInfo>(s_cache, ModuleName, "I_RpcBindingInqMarshalledTargetInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqMarshalledTargetInfo(void* binding, std::uint32_t* marshalledTargetInfoSize, std::uint8_t** marshalledTargetInfo) noexcept
{
    const auto fn = ResolveI_RpcBindingInqMarshalledTargetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, marshalledTargetInfoSize, marshalledTargetInfo);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqSecurityContext` (ord=1054 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqSecurityContext = std::int32_t(CBNT_WINAPI*)(void* binding, void** securityContextHandle);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqSecurityContext, LoadError> ResolveI_RpcBindingInqSecurityContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqSecurityContext>(s_cache, ModuleName, "I_RpcBindingInqSecurityContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqSecurityContext(void* binding, void** securityContextHandle) noexcept
{
    const auto fn = ResolveI_RpcBindingInqSecurityContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, securityContextHandle);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqSecurityContextKeyInfo` (ord=1055 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqSecurityContextKeyInfo = std::int32_t(CBNT_WINAPI*)(void* binding, void* keyInfo);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqSecurityContextKeyInfo, LoadError> ResolveI_RpcBindingInqSecurityContextKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqSecurityContextKeyInfo>(s_cache, ModuleName, "I_RpcBindingInqSecurityContextKeyInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqSecurityContextKeyInfo(void* binding, void* keyInfo) noexcept
{
    const auto fn = ResolveI_RpcBindingInqSecurityContextKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, keyInfo);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqTransportType` (ord=1056 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqTransportType = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* type);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqTransportType, LoadError> ResolveI_RpcBindingInqTransportType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqTransportType>(s_cache, ModuleName, "I_RpcBindingInqTransportType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqTransportType(void* binding, std::uint32_t* type) noexcept
{
    const auto fn = ResolveI_RpcBindingInqTransportType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, type);
}
/// @brief Dynamic wrapper for `I_RpcBindingInqWireIdForSnego` (ord=1057 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingInqWireIdForSnego = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t* wireId);
[[nodiscard]] inline std::expected<TFnI_RpcBindingInqWireIdForSnego, LoadError> ResolveI_RpcBindingInqWireIdForSnego() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingInqWireIdForSnego>(s_cache, ModuleName, "I_RpcBindingInqWireIdForSnego");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingInqWireIdForSnego(void* binding, std::uint8_t* wireId) noexcept
{
    const auto fn = ResolveI_RpcBindingInqWireIdForSnego();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, wireId);
}
/// @brief Dynamic wrapper for `I_RpcBindingIsClientLocal` (ord=1058 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingIsClientLocal = std::int32_t(CBNT_WINAPI*)(void* bindingHandle, std::uint32_t* clientLocalFlag);
[[nodiscard]] inline std::expected<TFnI_RpcBindingIsClientLocal, LoadError> ResolveI_RpcBindingIsClientLocal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingIsClientLocal>(s_cache, ModuleName, "I_RpcBindingIsClientLocal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingIsClientLocal(void* bindingHandle, std::uint32_t* clientLocalFlag) noexcept
{
    const auto fn = ResolveI_RpcBindingIsClientLocal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, clientLocalFlag);
}
/// @brief Dynamic wrapper for `I_RpcBindingIsServerLocal` (ord=1059 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingIsServerLocal = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* serverLocalFlag);
[[nodiscard]] inline std::expected<TFnI_RpcBindingIsServerLocal, LoadError> ResolveI_RpcBindingIsServerLocal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingIsServerLocal>(s_cache, ModuleName, "I_RpcBindingIsServerLocal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingIsServerLocal(void* binding, std::uint32_t* serverLocalFlag) noexcept
{
    const auto fn = ResolveI_RpcBindingIsServerLocal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverLocalFlag);
}
/// @brief Dynamic wrapper for `I_RpcBindingSetPrivateOption` (ord=1060 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcBindingSetPrivateOption = std::int32_t(CBNT_WINAPI*)(void* hBinding, std::uint32_t option, std::uintptr_t optionValue);
[[nodiscard]] inline std::expected<TFnI_RpcBindingSetPrivateOption, LoadError> ResolveI_RpcBindingSetPrivateOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingSetPrivateOption>(s_cache, ModuleName, "I_RpcBindingSetPrivateOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingSetPrivateOption(void* hBinding, std::uint32_t option, std::uintptr_t optionValue) noexcept
{
    const auto fn = ResolveI_RpcBindingSetPrivateOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBinding, option, optionValue);
}
/// @brief Dynamic wrapper for `I_RpcBindingToStaticStringBindingW` (ord=1061 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcBindingToStaticStringBindingW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t** stringBinding);
[[nodiscard]] inline std::expected<TFnI_RpcBindingToStaticStringBindingW, LoadError> ResolveI_RpcBindingToStaticStringBindingW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcBindingToStaticStringBindingW>(s_cache, ModuleName, "I_RpcBindingToStaticStringBindingW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcBindingToStaticStringBindingW(void* binding, std::uint16_t** stringBinding) noexcept
{
    const auto fn = ResolveI_RpcBindingToStaticStringBindingW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, stringBinding);
}
/// @brief Dynamic wrapper for `I_RpcCertProcessAndProvision` (ord=1062 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnI_RpcCertProcessAndProvision = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnI_RpcCertProcessAndProvision, LoadError> ResolveI_RpcCertProcessAndProvision() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcCertProcessAndProvision>(s_cache, ModuleName, "I_RpcCertProcessAndProvision");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcCertProcessAndProvision(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveI_RpcCertProcessAndProvision();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, outQword);
}
/// @brief Dynamic wrapper for `I_RpcClearMutex` (ord=1063 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcClearMutex = void(CBNT_WINAPI*)(void* mutex);
[[nodiscard]] inline std::expected<TFnI_RpcClearMutex, LoadError> ResolveI_RpcClearMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcClearMutex>(s_cache, ModuleName, "I_RpcClearMutex");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcClearMutex(void* mutex) noexcept
{
    const auto fn = ResolveI_RpcClearMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mutex);
    return {};
}
/// @brief RPC internal completion/free helper (12B stdcall). (ord=1064 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnI_RpcCompleteAndFree = std::int32_t(CBNT_WINAPI*)(void* buffer, std::uint32_t status, void* context);
[[nodiscard]] inline std::expected<TFnI_RpcCompleteAndFree, LoadError> ResolveI_RpcCompleteAndFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcCompleteAndFree>(s_cache, ModuleName, "I_RpcCompleteAndFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcCompleteAndFree(void* buffer, std::uint32_t status, void* context) noexcept
{
    const auto fn = ResolveI_RpcCompleteAndFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, status, context);
}
/// @brief Dynamic wrapper for `I_RpcDeleteMutex` (ord=1065 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcDeleteMutex = void(CBNT_WINAPI*)(void* mutex);
[[nodiscard]] inline std::expected<TFnI_RpcDeleteMutex, LoadError> ResolveI_RpcDeleteMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcDeleteMutex>(s_cache, ModuleName, "I_RpcDeleteMutex");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcDeleteMutex(void* mutex) noexcept
{
    const auto fn = ResolveI_RpcDeleteMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mutex);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcEnableWmiTrace` (ord=1066 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnI_RpcEnableWmiTrace = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnI_RpcEnableWmiTrace, LoadError> ResolveI_RpcEnableWmiTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcEnableWmiTrace>(s_cache, ModuleName, "I_RpcEnableWmiTrace");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcEnableWmiTrace(std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveI_RpcEnableWmiTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outQword);
}
/// @brief Dynamic wrapper for `I_RpcExceptionFilter` (ord=1067 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcExceptionFilter = std::int32_t(CBNT_WINAPI*)(std::uint32_t exceptionCode);
[[nodiscard]] inline std::expected<TFnI_RpcExceptionFilter, LoadError> ResolveI_RpcExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcExceptionFilter>(s_cache, ModuleName, "I_RpcExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcExceptionFilter(std::uint32_t exceptionCode) noexcept
{
    const auto fn = ResolveI_RpcExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionCode);
}
/// @brief Dynamic wrapper for `I_RpcFilterDCOMActivation` (ord=1068 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnI_RpcFilterDCOMActivation = std::uint32_t(CBNT_WINAPI*)(void* context, void* context2, std::uint16_t codeUnit, std::uint16_t* outputWords, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnI_RpcFilterDCOMActivation, LoadError> ResolveI_RpcFilterDCOMActivation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFilterDCOMActivation>(s_cache, ModuleName, "I_RpcFilterDCOMActivation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_RpcFilterDCOMActivation(void* context, void* context2, std::uint16_t codeUnit, std::uint16_t* outputWords, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveI_RpcFilterDCOMActivation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, codeUnit, outputWords, outInt);
}
/// @brief Binary-audited x64 `rpcrt4!I_RpcFixTransferSyntax(PRPC_MESSAGE)` (1 pointer arg, void return). (ord=1002 | minBuild=26100 | abi=manual_oracle_verified)
using TFnI_RpcFixTransferSyntax = void(CBNT_WINAPI*)(void* rpcMessage);
[[nodiscard]] inline std::expected<TFnI_RpcFixTransferSyntax, LoadError> ResolveI_RpcFixTransferSyntax() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFixTransferSyntax>(s_cache, ModuleName, "I_RpcFixTransferSyntax");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcFixTransferSyntax(void* rpcMessage) noexcept
{
    const auto fn = ResolveI_RpcFixTransferSyntax();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcMessage);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcFree` (ord=1069 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcFree = void(CBNT_WINAPI*)(void* object);
[[nodiscard]] inline std::expected<TFnI_RpcFree, LoadError> ResolveI_RpcFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFree>(s_cache, ModuleName, "I_RpcFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcFree(void* object) noexcept
{
    const auto fn = ResolveI_RpcFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(object);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcFreeBuffer` (ord=1070 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcFreeBuffer = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcFreeBuffer, LoadError> ResolveI_RpcFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFreeBuffer>(s_cache, ModuleName, "I_RpcFreeBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcFreeBuffer(void* message) noexcept
{
    const auto fn = ResolveI_RpcFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcFreePipeBuffer` (ord=1071 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcFreePipeBuffer = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcFreePipeBuffer, LoadError> ResolveI_RpcFreePipeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFreePipeBuffer>(s_cache, ModuleName, "I_RpcFreePipeBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcFreePipeBuffer(void* message) noexcept
{
    const auto fn = ResolveI_RpcFreePipeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcFreeSystemHandle` (ord=1072 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcFreeSystemHandle = void(CBNT_WINAPI*)(std::uint8_t type, void* handle);
[[nodiscard]] inline std::expected<TFnI_RpcFreeSystemHandle, LoadError> ResolveI_RpcFreeSystemHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFreeSystemHandle>(s_cache, ModuleName, "I_RpcFreeSystemHandle");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcFreeSystemHandle(std::uint8_t type, void* handle) noexcept
{
    const auto fn = ResolveI_RpcFreeSystemHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(type, handle);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcFreeSystemHandleCollection` (ord=1073 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnI_RpcFreeSystemHandleCollection = std::uint32_t(CBNT_WINAPI*)(void* callObj, std::uint32_t freeFlags);
[[nodiscard]] inline std::expected<TFnI_RpcFreeSystemHandleCollection, LoadError> ResolveI_RpcFreeSystemHandleCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFreeSystemHandleCollection>(s_cache, ModuleName, "I_RpcFreeSystemHandleCollection");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_RpcFreeSystemHandleCollection(void* callObj, std::uint32_t freeFlags) noexcept
{
    const auto fn = ResolveI_RpcFreeSystemHandleCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callObj, freeFlags);
}
/// @brief Dynamic wrapper for `I_RpcFwThisIsTheManager` (ord=1003 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=0B).
using TFnI_RpcFwThisIsTheManager = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcFwThisIsTheManager, LoadError> ResolveI_RpcFwThisIsTheManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcFwThisIsTheManager>(s_cache, ModuleName, "I_RpcFwThisIsTheManager");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcFwThisIsTheManager() noexcept
{
    const auto fn = ResolveI_RpcFwThisIsTheManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `I_RpcGetBuffer` (ord=1074 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcGetBuffer = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcGetBuffer, LoadError> ResolveI_RpcGetBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetBuffer>(s_cache, ModuleName, "I_RpcGetBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcGetBuffer(void* message) noexcept
{
    const auto fn = ResolveI_RpcGetBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcGetBufferWithObject` (ord=1075 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcGetBufferWithObject = std::int32_t(CBNT_WINAPI*)(void* message, GUID* objectUuid);
[[nodiscard]] inline std::expected<TFnI_RpcGetBufferWithObject, LoadError> ResolveI_RpcGetBufferWithObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetBufferWithObject>(s_cache, ModuleName, "I_RpcGetBufferWithObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcGetBufferWithObject(void* message, GUID* objectUuid) noexcept
{
    const auto fn = ResolveI_RpcGetBufferWithObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, objectUuid);
}
/// @brief Dynamic wrapper for `I_RpcGetCurrentCallHandle` (ord=1076 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcGetCurrentCallHandle = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcGetCurrentCallHandle, LoadError> ResolveI_RpcGetCurrentCallHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetCurrentCallHandle>(s_cache, ModuleName, "I_RpcGetCurrentCallHandle");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcGetCurrentCallHandle() noexcept
{
    const auto fn = ResolveI_RpcGetCurrentCallHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcGetDefaultSD` (ord=1077 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcGetDefaultSD = std::int32_t(CBNT_WINAPI*)(void** ppSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnI_RpcGetDefaultSD, LoadError> ResolveI_RpcGetDefaultSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetDefaultSD>(s_cache, ModuleName, "I_RpcGetDefaultSD");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcGetDefaultSD(void** ppSecurityDescriptor) noexcept
{
    const auto fn = ResolveI_RpcGetDefaultSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppSecurityDescriptor);
}
/// @brief Dynamic wrapper for `I_RpcGetExtendedError` (ord=1078 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcGetExtendedError = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcGetExtendedError, LoadError> ResolveI_RpcGetExtendedError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetExtendedError>(s_cache, ModuleName, "I_RpcGetExtendedError");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcGetExtendedError() noexcept
{
    const auto fn = ResolveI_RpcGetExtendedError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcGetPortAllocationData` (ord=1079 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_RpcGetPortAllocationData = void(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_RpcGetPortAllocationData, LoadError> ResolveI_RpcGetPortAllocationData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetPortAllocationData>(s_cache, ModuleName, "I_RpcGetPortAllocationData");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcGetPortAllocationData(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_RpcGetPortAllocationData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcGetSystemHandle` (ord=1080 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnI_RpcGetSystemHandle = std::int32_t(CBNT_WINAPI*)(std::uint8_t* pMemory, std::uint8_t type, std::uint32_t accessMask, std::uint32_t handleIndex, void* callObj);
[[nodiscard]] inline std::expected<TFnI_RpcGetSystemHandle, LoadError> ResolveI_RpcGetSystemHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcGetSystemHandle>(s_cache, ModuleName, "I_RpcGetSystemHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcGetSystemHandle(std::uint8_t* pMemory, std::uint8_t type, std::uint32_t accessMask, std::uint32_t handleIndex, void* callObj) noexcept
{
    const auto fn = ResolveI_RpcGetSystemHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pMemory, type, accessMask, handleIndex, callObj);
}
/// @brief Dynamic wrapper for `I_RpcIfInqTransferSyntaxes` (ord=1081 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcIfInqTransferSyntaxes = std::int32_t(CBNT_WINAPI*)(void* rpcIfHandle, void* transferSyntaxes, std::uint32_t transferSyntaxSize, std::uint32_t* transferSyntaxCount);
[[nodiscard]] inline std::expected<TFnI_RpcIfInqTransferSyntaxes, LoadError> ResolveI_RpcIfInqTransferSyntaxes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcIfInqTransferSyntaxes>(s_cache, ModuleName, "I_RpcIfInqTransferSyntaxes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcIfInqTransferSyntaxes(void* rpcIfHandle, void* transferSyntaxes, std::uint32_t transferSyntaxSize, std::uint32_t* transferSyntaxCount) noexcept
{
    const auto fn = ResolveI_RpcIfInqTransferSyntaxes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcIfHandle, transferSyntaxes, transferSyntaxSize, transferSyntaxCount);
}
/// @brief Dynamic wrapper for `I_RpcInitFwImports` (ord=1004 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnI_RpcInitFwImports = void(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnI_RpcInitFwImports, LoadError> ResolveI_RpcInitFwImports() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcInitFwImports>(s_cache, ModuleName, "I_RpcInitFwImports");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcInitFwImports(void* objectContext) noexcept
{
    const auto fn = ResolveI_RpcInitFwImports();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcInitHttpImports` (ord=1005 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnI_RpcInitHttpImports = void(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnI_RpcInitHttpImports, LoadError> ResolveI_RpcInitHttpImports() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcInitHttpImports>(s_cache, ModuleName, "I_RpcInitHttpImports");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcInitHttpImports(void* objectContext) noexcept
{
    const auto fn = ResolveI_RpcInitHttpImports();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcInitImports` (ord=1006 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnI_RpcInitImports = void(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnI_RpcInitImports, LoadError> ResolveI_RpcInitImports() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcInitImports>(s_cache, ModuleName, "I_RpcInitImports");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcInitImports(void* objectContext) noexcept
{
    const auto fn = ResolveI_RpcInitImports();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcInitNdrImports` (ord=1007 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnI_RpcInitNdrImports = void(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnI_RpcInitNdrImports, LoadError> ResolveI_RpcInitNdrImports() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcInitNdrImports>(s_cache, ModuleName, "I_RpcInitNdrImports");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcInitNdrImports(void** outPointer) noexcept
{
    const auto fn = ResolveI_RpcInitNdrImports();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outPointer);
    return {};
}
/// @brief RPC ETW/debug event logger (28B stdcall). (ord=1082 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnI_RpcLogEvent = void(CBNT_WINAPI*)(std::uint8_t subject, std::uint8_t verb, void* subjectPointer, void* objectPointer, std::uintptr_t data, std::int32_t eventType, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_RpcLogEvent, LoadError> ResolveI_RpcLogEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcLogEvent>(s_cache, ModuleName, "I_RpcLogEvent");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcLogEvent(std::uint8_t subject, std::uint8_t verb, void* subjectPointer, void* objectPointer, std::uintptr_t data, std::int32_t eventType, std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_RpcLogEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(subject, verb, subjectPointer, objectPointer, data, eventType, flags);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcMapWin32Status` (ord=1083 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcMapWin32Status = std::int32_t(CBNT_WINAPI*)(std::int32_t status);
[[nodiscard]] inline std::expected<TFnI_RpcMapWin32Status, LoadError> ResolveI_RpcMapWin32Status() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcMapWin32Status>(s_cache, ModuleName, "I_RpcMapWin32Status");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcMapWin32Status(std::int32_t status) noexcept
{
    const auto fn = ResolveI_RpcMapWin32Status();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(status);
}
/// @brief RPC NDF diagnostic marshaling helper (24B stdcall). (ord=1084 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnI_RpcMarshalBindingHandleAndInterfaceForNDF = std::int32_t(CBNT_WINAPI*)(void* bindingHandle, const void* interfaceId, std::uint32_t flags, void* buffer, std::uint32_t* bufferBytes, void* reserved);
[[nodiscard]] inline std::expected<TFnI_RpcMarshalBindingHandleAndInterfaceForNDF, LoadError> ResolveI_RpcMarshalBindingHandleAndInterfaceForNDF() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcMarshalBindingHandleAndInterfaceForNDF>(s_cache, ModuleName, "I_RpcMarshalBindingHandleAndInterfaceForNDF");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(void* bindingHandle, const void* interfaceId, std::uint32_t flags, void* buffer, std::uint32_t* bufferBytes, void* reserved) noexcept
{
    const auto fn = ResolveI_RpcMarshalBindingHandleAndInterfaceForNDF();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, interfaceId, flags, buffer, bufferBytes, reserved);
}
/// @brief Dynamic wrapper for `I_RpcMgmtEnableDedicatedThreadPool` (ord=1085 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcMgmtEnableDedicatedThreadPool = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcMgmtEnableDedicatedThreadPool, LoadError> ResolveI_RpcMgmtEnableDedicatedThreadPool() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcMgmtEnableDedicatedThreadPool>(s_cache, ModuleName, "I_RpcMgmtEnableDedicatedThreadPool");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcMgmtEnableDedicatedThreadPool() noexcept
{
    const auto fn = ResolveI_RpcMgmtEnableDedicatedThreadPool();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcMgmtQueryDedicatedThreadPool` (ord=1008 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=0B).
using TFnI_RpcMgmtQueryDedicatedThreadPool = std::uint8_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcMgmtQueryDedicatedThreadPool, LoadError> ResolveI_RpcMgmtQueryDedicatedThreadPool() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcMgmtQueryDedicatedThreadPool>(s_cache, ModuleName, "I_RpcMgmtQueryDedicatedThreadPool");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeI_RpcMgmtQueryDedicatedThreadPool() noexcept
{
    const auto fn = ResolveI_RpcMgmtQueryDedicatedThreadPool();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcNDRCGetWireRepresentation` (ord=1086 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnI_RpcNDRCGetWireRepresentation = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnI_RpcNDRCGetWireRepresentation, LoadError> ResolveI_RpcNDRCGetWireRepresentation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNDRCGetWireRepresentation>(s_cache, ModuleName, "I_RpcNDRCGetWireRepresentation");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcNDRCGetWireRepresentation(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveI_RpcNDRCGetWireRepresentation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `I_RpcNDRSContextEmergencyCleanup` (ord=1087 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcNDRSContextEmergencyCleanup = void(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnI_RpcNDRSContextEmergencyCleanup, LoadError> ResolveI_RpcNDRSContextEmergencyCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNDRSContextEmergencyCleanup>(s_cache, ModuleName, "I_RpcNDRSContextEmergencyCleanup");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcNDRSContextEmergencyCleanup(void* context, void* context2) noexcept
{
    const auto fn = ResolveI_RpcNDRSContextEmergencyCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcNegotiateTransferSyntax` (ord=1088 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcNegotiateTransferSyntax = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcNegotiateTransferSyntax, LoadError> ResolveI_RpcNegotiateTransferSyntax() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNegotiateTransferSyntax>(s_cache, ModuleName, "I_RpcNegotiateTransferSyntax");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNegotiateTransferSyntax(void* message) noexcept
{
    const auto fn = ResolveI_RpcNegotiateTransferSyntax();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcNsBindingSetEntryName` (ord=1089 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=RPCRT4.I_RpcNsBindingSetEntryNameW).
using TFnI_RpcNsBindingSetEntryName = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName);
[[nodiscard]] inline std::expected<TFnI_RpcNsBindingSetEntryName, LoadError> ResolveI_RpcNsBindingSetEntryName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNsBindingSetEntryName>(s_cache, ModuleName, "I_RpcNsBindingSetEntryName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNsBindingSetEntryName(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName) noexcept
{
    const auto fn = ResolveI_RpcNsBindingSetEntryName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, entryNameSyntax, entryName);
}
/// @brief Dynamic wrapper for `I_RpcNsBindingSetEntryNameA` (ord=1090 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcNsBindingSetEntryNameA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName);
[[nodiscard]] inline std::expected<TFnI_RpcNsBindingSetEntryNameA, LoadError> ResolveI_RpcNsBindingSetEntryNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNsBindingSetEntryNameA>(s_cache, ModuleName, "I_RpcNsBindingSetEntryNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNsBindingSetEntryNameA(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName) noexcept
{
    const auto fn = ResolveI_RpcNsBindingSetEntryNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, entryNameSyntax, entryName);
}
/// @brief Dynamic wrapper for `I_RpcNsBindingSetEntryNameW` (ord=1091 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcNsBindingSetEntryNameW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t entryNameSyntax, std::uint16_t* entryName);
[[nodiscard]] inline std::expected<TFnI_RpcNsBindingSetEntryNameW, LoadError> ResolveI_RpcNsBindingSetEntryNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNsBindingSetEntryNameW>(s_cache, ModuleName, "I_RpcNsBindingSetEntryNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNsBindingSetEntryNameW(void* binding, std::uint32_t entryNameSyntax, std::uint16_t* entryName) noexcept
{
    const auto fn = ResolveI_RpcNsBindingSetEntryNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, entryNameSyntax, entryName);
}
/// @brief Dynamic wrapper for `I_RpcNsInterfaceExported` (ord=1092 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcNsInterfaceExported = std::int32_t(CBNT_WINAPI*)(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation);
[[nodiscard]] inline std::expected<TFnI_RpcNsInterfaceExported, LoadError> ResolveI_RpcNsInterfaceExported() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNsInterfaceExported>(s_cache, ModuleName, "I_RpcNsInterfaceExported");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNsInterfaceExported(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation) noexcept
{
    const auto fn = ResolveI_RpcNsInterfaceExported();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(entryNameSyntax, entryName, rpcInterfaceInformation);
}
/// @brief Dynamic wrapper for `I_RpcNsInterfaceUnexported` (ord=1093 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcNsInterfaceUnexported = std::int32_t(CBNT_WINAPI*)(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation);
[[nodiscard]] inline std::expected<TFnI_RpcNsInterfaceUnexported, LoadError> ResolveI_RpcNsInterfaceUnexported() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcNsInterfaceUnexported>(s_cache, ModuleName, "I_RpcNsInterfaceUnexported");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcNsInterfaceUnexported(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation) noexcept
{
    const auto fn = ResolveI_RpcNsInterfaceUnexported();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(entryNameSyntax, entryName, rpcInterfaceInformation);
}
/// @brief Dynamic wrapper for `I_RpcOpenClientProcess` (ord=1094 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcOpenClientProcess = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t desiredAccess, void** clientProcess);
[[nodiscard]] inline std::expected<TFnI_RpcOpenClientProcess, LoadError> ResolveI_RpcOpenClientProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcOpenClientProcess>(s_cache, ModuleName, "I_RpcOpenClientProcess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcOpenClientProcess(void* binding, std::uint32_t desiredAccess, void** clientProcess) noexcept
{
    const auto fn = ResolveI_RpcOpenClientProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, desiredAccess, clientProcess);
}
/// @brief Dynamic wrapper for `I_RpcOpenClientThread` (ord=1009 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnI_RpcOpenClientThread = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnI_RpcOpenClientThread, LoadError> ResolveI_RpcOpenClientThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcOpenClientThread>(s_cache, ModuleName, "I_RpcOpenClientThread");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcOpenClientThread(void* context, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveI_RpcOpenClientThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, outPointer);
}
/// @brief Dynamic wrapper for `I_RpcParseSecurity` (ord=1095 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcParseSecurity = void*(CBNT_WINAPI*)(const wchar_t* str1, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_RpcParseSecurity, LoadError> ResolveI_RpcParseSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcParseSecurity>(s_cache, ModuleName, "I_RpcParseSecurity");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcParseSecurity(const wchar_t* str1, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_RpcParseSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str1, contextValue);
}
/// @brief Dynamic wrapper for `I_RpcPauseExecution` (ord=1096 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcPauseExecution = void(CBNT_WINAPI*)(std::uint32_t milliseconds);
[[nodiscard]] inline std::expected<TFnI_RpcPauseExecution, LoadError> ResolveI_RpcPauseExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcPauseExecution>(s_cache, ModuleName, "I_RpcPauseExecution");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcPauseExecution(std::uint32_t milliseconds) noexcept
{
    const auto fn = ResolveI_RpcPauseExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(milliseconds);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcReallocPipeBuffer` (ord=1097 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcReallocPipeBuffer = std::int32_t(CBNT_WINAPI*)(void* message, std::uint32_t newSize);
[[nodiscard]] inline std::expected<TFnI_RpcReallocPipeBuffer, LoadError> ResolveI_RpcReallocPipeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcReallocPipeBuffer>(s_cache, ModuleName, "I_RpcReallocPipeBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcReallocPipeBuffer(void* message, std::uint32_t newSize) noexcept
{
    const auto fn = ResolveI_RpcReallocPipeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, newSize);
}
/// @brief Dynamic wrapper for `I_RpcReceive` (ord=1098 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcReceive = std::int32_t(CBNT_WINAPI*)(void* message, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnI_RpcReceive, LoadError> ResolveI_RpcReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcReceive>(s_cache, ModuleName, "I_RpcReceive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcReceive(void* message, std::uint32_t size) noexcept
{
    const auto fn = ResolveI_RpcReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, size);
}
/// @brief Dynamic wrapper for `I_RpcRecordCalloutFailure` (ord=1099 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcRecordCalloutFailure = void(CBNT_WINAPI*)(std::int32_t rpcStatus, void* callOutState, std::uint16_t* dllName);
[[nodiscard]] inline std::expected<TFnI_RpcRecordCalloutFailure, LoadError> ResolveI_RpcRecordCalloutFailure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcRecordCalloutFailure>(s_cache, ModuleName, "I_RpcRecordCalloutFailure");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcRecordCalloutFailure(std::int32_t rpcStatus, void* callOutState, std::uint16_t* dllName) noexcept
{
    const auto fn = ResolveI_RpcRecordCalloutFailure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcStatus, callOutState, dllName);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcRequestMutex` (ord=1100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcRequestMutex = void(CBNT_WINAPI*)(void* mutex);
[[nodiscard]] inline std::expected<TFnI_RpcRequestMutex, LoadError> ResolveI_RpcRequestMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcRequestMutex>(s_cache, ModuleName, "I_RpcRequestMutex");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcRequestMutex(void* mutex) noexcept
{
    const auto fn = ResolveI_RpcRequestMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mutex);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcSNCHOption` (ord=1101 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcSNCHOption = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnI_RpcSNCHOption, LoadError> ResolveI_RpcSNCHOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSNCHOption>(s_cache, ModuleName, "I_RpcSNCHOption");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_RpcSNCHOption(std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveI_RpcSNCHOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context);
}
/// @brief Dynamic wrapper for `I_RpcSend` (ord=1102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcSend = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcSend, LoadError> ResolveI_RpcSend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSend>(s_cache, ModuleName, "I_RpcSend");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcSend(void* message) noexcept
{
    const auto fn = ResolveI_RpcSend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcSendReceive` (ord=1103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcSendReceive = std::int32_t(CBNT_WINAPI*)(void* message);
[[nodiscard]] inline std::expected<TFnI_RpcSendReceive, LoadError> ResolveI_RpcSendReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSendReceive>(s_cache, ModuleName, "I_RpcSendReceive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcSendReceive(void* message) noexcept
{
    const auto fn = ResolveI_RpcSendReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message);
}
/// @brief Dynamic wrapper for `I_RpcServerAllocateIpPort` (ord=1104 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcServerAllocateIpPort = std::int32_t(CBNT_WINAPI*)(char ch, std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnI_RpcServerAllocateIpPort, LoadError> ResolveI_RpcServerAllocateIpPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerAllocateIpPort>(s_cache, ModuleName, "I_RpcServerAllocateIpPort");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerAllocateIpPort(char ch, std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveI_RpcServerAllocateIpPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch, outputWords);
}
/// @brief Dynamic wrapper for `I_RpcServerCheckClientRestriction` (ord=1105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcServerCheckClientRestriction = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnI_RpcServerCheckClientRestriction, LoadError> ResolveI_RpcServerCheckClientRestriction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerCheckClientRestriction>(s_cache, ModuleName, "I_RpcServerCheckClientRestriction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerCheckClientRestriction(void* context) noexcept
{
    const auto fn = ResolveI_RpcServerCheckClientRestriction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `I_RpcServerDisableExceptionFilter` (ord=1106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcServerDisableExceptionFilter = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcServerDisableExceptionFilter, LoadError> ResolveI_RpcServerDisableExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerDisableExceptionFilter>(s_cache, ModuleName, "I_RpcServerDisableExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerDisableExceptionFilter() noexcept
{
    const auto fn = ResolveI_RpcServerDisableExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcServerGetAssociationID` (ord=1107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcServerGetAssociationID = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* associationID);
[[nodiscard]] inline std::expected<TFnI_RpcServerGetAssociationID, LoadError> ResolveI_RpcServerGetAssociationID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerGetAssociationID>(s_cache, ModuleName, "I_RpcServerGetAssociationID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerGetAssociationID(void* binding, std::uint32_t* associationID) noexcept
{
    const auto fn = ResolveI_RpcServerGetAssociationID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, associationID);
}
/// @brief Dynamic wrapper for `I_RpcServerInqAddressChangeFn` (ord=1108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcServerInqAddressChangeFn = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcServerInqAddressChangeFn, LoadError> ResolveI_RpcServerInqAddressChangeFn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerInqAddressChangeFn>(s_cache, ModuleName, "I_RpcServerInqAddressChangeFn");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcServerInqAddressChangeFn() noexcept
{
    const auto fn = ResolveI_RpcServerInqAddressChangeFn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcServerInqLocalConnAddress` (ord=1109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcServerInqLocalConnAddress = std::int32_t(CBNT_WINAPI*)(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat);
[[nodiscard]] inline std::expected<TFnI_RpcServerInqLocalConnAddress, LoadError> ResolveI_RpcServerInqLocalConnAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerInqLocalConnAddress>(s_cache, ModuleName, "I_RpcServerInqLocalConnAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerInqLocalConnAddress(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat) noexcept
{
    const auto fn = ResolveI_RpcServerInqLocalConnAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, buffer, bufferSize, addressFormat);
}
/// @brief Dynamic wrapper for `I_RpcServerInqRemoteConnAddress` (ord=1110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcServerInqRemoteConnAddress = std::int32_t(CBNT_WINAPI*)(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat);
[[nodiscard]] inline std::expected<TFnI_RpcServerInqRemoteConnAddress, LoadError> ResolveI_RpcServerInqRemoteConnAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerInqRemoteConnAddress>(s_cache, ModuleName, "I_RpcServerInqRemoteConnAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerInqRemoteConnAddress(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat) noexcept
{
    const auto fn = ResolveI_RpcServerInqRemoteConnAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, buffer, bufferSize, addressFormat);
}
/// @brief Dynamic wrapper for `I_RpcServerInqTransportType` (ord=1111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcServerInqTransportType = std::int32_t(CBNT_WINAPI*)(std::uint32_t* type);
[[nodiscard]] inline std::expected<TFnI_RpcServerInqTransportType, LoadError> ResolveI_RpcServerInqTransportType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerInqTransportType>(s_cache, ModuleName, "I_RpcServerInqTransportType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerInqTransportType(std::uint32_t* type) noexcept
{
    const auto fn = ResolveI_RpcServerInqTransportType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(type);
}
/// @brief Dynamic wrapper for `I_RpcServerIsClientDisconnected` (ord=1112 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcServerIsClientDisconnected = std::uintptr_t(CBNT_WINAPI*)(HANDLE* outHandle, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_RpcServerIsClientDisconnected, LoadError> ResolveI_RpcServerIsClientDisconnected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerIsClientDisconnected>(s_cache, ModuleName, "I_RpcServerIsClientDisconnected");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcServerIsClientDisconnected(HANDLE* outHandle, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_RpcServerIsClientDisconnected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outHandle, contextValue);
}
/// @brief Dynamic wrapper for `I_RpcServerRegisterForwardFunction` (ord=1113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcServerRegisterForwardFunction = std::int32_t(CBNT_WINAPI*)(void* pForwardFunction);
[[nodiscard]] inline std::expected<TFnI_RpcServerRegisterForwardFunction, LoadError> ResolveI_RpcServerRegisterForwardFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerRegisterForwardFunction>(s_cache, ModuleName, "I_RpcServerRegisterForwardFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerRegisterForwardFunction(void* pForwardFunction) noexcept
{
    const auto fn = ResolveI_RpcServerRegisterForwardFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pForwardFunction);
}
/// @brief Dynamic wrapper for `I_RpcServerSetAddressChangeFn` (ord=1114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_RpcServerSetAddressChangeFn = std::int32_t(CBNT_WINAPI*)(void* pAddressChangeFn);
[[nodiscard]] inline std::expected<TFnI_RpcServerSetAddressChangeFn, LoadError> ResolveI_RpcServerSetAddressChangeFn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerSetAddressChangeFn>(s_cache, ModuleName, "I_RpcServerSetAddressChangeFn");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerSetAddressChangeFn(void* pAddressChangeFn) noexcept
{
    const auto fn = ResolveI_RpcServerSetAddressChangeFn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAddressChangeFn);
}
/// @brief Dynamic wrapper for `I_RpcServerStartService` (ord=1115 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcServerStartService = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint16_t* endpoint, void* ifSpec);
[[nodiscard]] inline std::expected<TFnI_RpcServerStartService, LoadError> ResolveI_RpcServerStartService() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerStartService>(s_cache, ModuleName, "I_RpcServerStartService");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerStartService(std::uint16_t* protseq, std::uint16_t* endpoint, void* ifSpec) noexcept
{
    const auto fn = ResolveI_RpcServerStartService();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, endpoint, ifSpec);
}
/// @brief Dynamic wrapper for `I_RpcServerSubscribeForDisconnectNotification` (ord=1116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnI_RpcServerSubscribeForDisconnectNotification = std::int32_t(CBNT_WINAPI*)(void* binding, void* hEvent);
[[nodiscard]] inline std::expected<TFnI_RpcServerSubscribeForDisconnectNotification, LoadError> ResolveI_RpcServerSubscribeForDisconnectNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerSubscribeForDisconnectNotification>(s_cache, ModuleName, "I_RpcServerSubscribeForDisconnectNotification");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerSubscribeForDisconnectNotification(void* binding, void* hEvent) noexcept
{
    const auto fn = ResolveI_RpcServerSubscribeForDisconnectNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, hEvent);
}
/// @brief Dynamic wrapper for `I_RpcServerSubscribeForDisconnectNotification2` (ord=1117 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_RpcServerSubscribeForDisconnectNotification2 = std::int32_t(CBNT_WINAPI*)(void* binding, void* hEvent, GUID* subscriptionId);
[[nodiscard]] inline std::expected<TFnI_RpcServerSubscribeForDisconnectNotification2, LoadError> ResolveI_RpcServerSubscribeForDisconnectNotification2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerSubscribeForDisconnectNotification2>(s_cache, ModuleName, "I_RpcServerSubscribeForDisconnectNotification2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerSubscribeForDisconnectNotification2(void* binding, void* hEvent, GUID* subscriptionId) noexcept
{
    const auto fn = ResolveI_RpcServerSubscribeForDisconnectNotification2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, hEvent, subscriptionId);
}
/// @brief Dynamic wrapper for `I_RpcServerTurnOnOffKeepalives` (ord=1010 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnI_RpcServerTurnOnOffKeepalives = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnI_RpcServerTurnOnOffKeepalives, LoadError> ResolveI_RpcServerTurnOnOffKeepalives() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerTurnOnOffKeepalives>(s_cache, ModuleName, "I_RpcServerTurnOnOffKeepalives");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerTurnOnOffKeepalives(void* context, std::int32_t value, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveI_RpcServerTurnOnOffKeepalives();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, flags, flags2);
}
/// @brief Dynamic wrapper for `I_RpcServerUnsubscribeForDisconnectNotification` (ord=1118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnI_RpcServerUnsubscribeForDisconnectNotification = std::int32_t(CBNT_WINAPI*)(void* binding, GUID subscriptionId);
[[nodiscard]] inline std::expected<TFnI_RpcServerUnsubscribeForDisconnectNotification, LoadError> ResolveI_RpcServerUnsubscribeForDisconnectNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerUnsubscribeForDisconnectNotification>(s_cache, ModuleName, "I_RpcServerUnsubscribeForDisconnectNotification");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerUnsubscribeForDisconnectNotification(void* binding, GUID subscriptionId) noexcept
{
    const auto fn = ResolveI_RpcServerUnsubscribeForDisconnectNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, subscriptionId);
}
/// @brief Dynamic wrapper for `I_RpcServerUseProtseq2A` (ord=1119 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnI_RpcServerUseProtseq2A = std::int32_t(CBNT_WINAPI*)(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnI_RpcServerUseProtseq2A, LoadError> ResolveI_RpcServerUseProtseq2A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerUseProtseq2A>(s_cache, ModuleName, "I_RpcServerUseProtseq2A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerUseProtseq2A(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveI_RpcServerUseProtseq2A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(networkAddress, protseq, maxCalls, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `I_RpcServerUseProtseq2W` (ord=1120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnI_RpcServerUseProtseq2W = std::int32_t(CBNT_WINAPI*)(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnI_RpcServerUseProtseq2W, LoadError> ResolveI_RpcServerUseProtseq2W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerUseProtseq2W>(s_cache, ModuleName, "I_RpcServerUseProtseq2W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerUseProtseq2W(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveI_RpcServerUseProtseq2W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(networkAddress, protseq, maxCalls, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `I_RpcServerUseProtseqEp2A` (ord=1121 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnI_RpcServerUseProtseqEp2A = std::int32_t(CBNT_WINAPI*)(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnI_RpcServerUseProtseqEp2A, LoadError> ResolveI_RpcServerUseProtseqEp2A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerUseProtseqEp2A>(s_cache, ModuleName, "I_RpcServerUseProtseqEp2A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerUseProtseqEp2A(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveI_RpcServerUseProtseqEp2A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(networkAddress, protseq, maxCalls, endpoint, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `I_RpcServerUseProtseqEp2W` (ord=1122 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnI_RpcServerUseProtseqEp2W = std::int32_t(CBNT_WINAPI*)(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnI_RpcServerUseProtseqEp2W, LoadError> ResolveI_RpcServerUseProtseqEp2W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcServerUseProtseqEp2W>(s_cache, ModuleName, "I_RpcServerUseProtseqEp2W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcServerUseProtseqEp2W(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveI_RpcServerUseProtseqEp2W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(networkAddress, protseq, maxCalls, endpoint, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `I_RpcSessionStrictContextHandle` (ord=1123 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcSessionStrictContextHandle = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcSessionStrictContextHandle, LoadError> ResolveI_RpcSessionStrictContextHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSessionStrictContextHandle>(s_cache, ModuleName, "I_RpcSessionStrictContextHandle");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcSessionStrictContextHandle() noexcept
{
    const auto fn = ResolveI_RpcSessionStrictContextHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `I_RpcSetDCOMAppId` (ord=1124 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_RpcSetDCOMAppId = void(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnI_RpcSetDCOMAppId, LoadError> ResolveI_RpcSetDCOMAppId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSetDCOMAppId>(s_cache, ModuleName, "I_RpcSetDCOMAppId");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcSetDCOMAppId(void* objectContext) noexcept
{
    const auto fn = ResolveI_RpcSetDCOMAppId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcSetSystemHandle` (ord=1125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnI_RpcSetSystemHandle = std::int32_t(CBNT_WINAPI*)(void* handle, std::uint8_t type, std::uint32_t accessMask, void* callObj, std::uint32_t* handleIndex);
[[nodiscard]] inline std::expected<TFnI_RpcSetSystemHandle, LoadError> ResolveI_RpcSetSystemHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSetSystemHandle>(s_cache, ModuleName, "I_RpcSetSystemHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcSetSystemHandle(void* handle, std::uint8_t type, std::uint32_t accessMask, void* callObj, std::uint32_t* handleIndex) noexcept
{
    const auto fn = ResolveI_RpcSetSystemHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, type, accessMask, callObj, handleIndex);
}
/// @brief Dynamic wrapper for `I_RpcSsDontSerializeContext` (ord=1126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcSsDontSerializeContext = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcSsDontSerializeContext, LoadError> ResolveI_RpcSsDontSerializeContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSsDontSerializeContext>(s_cache, ModuleName, "I_RpcSsDontSerializeContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcSsDontSerializeContext() noexcept
{
    const auto fn = ResolveI_RpcSsDontSerializeContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `I_RpcSystemFunction001` (ord=1127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_RpcSystemFunction001 = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, std::uint64_t* outQword, void** outPointer);
[[nodiscard]] inline std::expected<TFnI_RpcSystemFunction001, LoadError> ResolveI_RpcSystemFunction001() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSystemFunction001>(s_cache, ModuleName, "I_RpcSystemFunction001");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_RpcSystemFunction001(std::int32_t value, std::uint64_t* outQword, void** outPointer) noexcept
{
    const auto fn = ResolveI_RpcSystemFunction001();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outQword, outPointer);
}
/// @brief Dynamic wrapper for `I_RpcSystemHandleTypeSpecificWork` (ord=1128 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnI_RpcSystemHandleTypeSpecificWork = std::int32_t(CBNT_WINAPI*)(void* handle, std::uint8_t actualType, std::uint8_t idlType, std::uint32_t marshalDirection);
[[nodiscard]] inline std::expected<TFnI_RpcSystemHandleTypeSpecificWork, LoadError> ResolveI_RpcSystemHandleTypeSpecificWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcSystemHandleTypeSpecificWork>(s_cache, ModuleName, "I_RpcSystemHandleTypeSpecificWork");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcSystemHandleTypeSpecificWork(void* handle, std::uint8_t actualType, std::uint8_t idlType, std::uint32_t marshalDirection) noexcept
{
    const auto fn = ResolveI_RpcSystemHandleTypeSpecificWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, actualType, idlType, marshalDirection);
}
/// @brief Dynamic wrapper for `I_RpcTransConnectionAllocatePacket` (ord=1129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_RpcTransConnectionAllocatePacket = std::uint8_t*(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_RpcTransConnectionAllocatePacket, LoadError> ResolveI_RpcTransConnectionAllocatePacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransConnectionAllocatePacket>(s_cache, ModuleName, "I_RpcTransConnectionAllocatePacket");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeI_RpcTransConnectionAllocatePacket(void* objectContext, std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_RpcTransConnectionAllocatePacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags);
}
/// @brief RPC transport packet free helper (8B stdcall). (ord=1130 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnI_RpcTransConnectionFreePacket = void(CBNT_WINAPI*)(void* connection, void* packet);
[[nodiscard]] inline std::expected<TFnI_RpcTransConnectionFreePacket, LoadError> ResolveI_RpcTransConnectionFreePacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransConnectionFreePacket>(s_cache, ModuleName, "I_RpcTransConnectionFreePacket");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_RpcTransConnectionFreePacket(void* connection, void* packet) noexcept
{
    const auto fn = ResolveI_RpcTransConnectionFreePacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(connection, packet);
    return {};
}
/// @brief Dynamic wrapper for `I_RpcTransConnectionReallocPacket` (ord=1131 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnI_RpcTransConnectionReallocPacket = std::uint32_t(CBNT_WINAPI*)(void* objectContext, void** outPointer, std::uint32_t flags, std::size_t size);
[[nodiscard]] inline std::expected<TFnI_RpcTransConnectionReallocPacket, LoadError> ResolveI_RpcTransConnectionReallocPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransConnectionReallocPacket>(s_cache, ModuleName, "I_RpcTransConnectionReallocPacket");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_RpcTransConnectionReallocPacket(void* objectContext, void** outPointer, std::uint32_t flags, std::size_t size) noexcept
{
    const auto fn = ResolveI_RpcTransConnectionReallocPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outPointer, flags, size);
}
/// @brief Exact x86 ABI verified via RpcRT4.Lib:_I_RpcTransDatagramAllocate@16. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 16 & Build 26340 body. (ord=1132 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnI_RpcTransDatagramAllocate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnI_RpcTransDatagramAllocate, LoadError> ResolveI_RpcTransDatagramAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransDatagramAllocate>(s_cache, ModuleName, "I_RpcTransDatagramAllocate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcTransDatagramAllocate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveI_RpcTransDatagramAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Exact x86 ABI verified via RpcRT4.Lib:_I_RpcTransDatagramAllocate2@16. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 16 & Build 26340 body. (ord=1133 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnI_RpcTransDatagramAllocate2 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnI_RpcTransDatagramAllocate2, LoadError> ResolveI_RpcTransDatagramAllocate2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransDatagramAllocate2>(s_cache, ModuleName, "I_RpcTransDatagramAllocate2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcTransDatagramAllocate2(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveI_RpcTransDatagramAllocate2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Exact x86 ABI verified via RpcRT4.Lib:_I_RpcTransDatagramFree@8. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 8 & Build 26340 body. (ord=1134 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnI_RpcTransDatagramFree = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnI_RpcTransDatagramFree, LoadError> ResolveI_RpcTransDatagramFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransDatagramFree>(s_cache, ModuleName, "I_RpcTransDatagramFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcTransDatagramFree(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveI_RpcTransDatagramFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `I_RpcTransGetThreadEvent` (ord=1135 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnI_RpcTransGetThreadEvent = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcTransGetThreadEvent, LoadError> ResolveI_RpcTransGetThreadEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransGetThreadEvent>(s_cache, ModuleName, "I_RpcTransGetThreadEvent");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcTransGetThreadEvent() noexcept
{
    const auto fn = ResolveI_RpcTransGetThreadEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcTransGetThreadEventThreadOptional` (ord=1136 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnI_RpcTransGetThreadEventThreadOptional = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcTransGetThreadEventThreadOptional, LoadError> ResolveI_RpcTransGetThreadEventThreadOptional() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransGetThreadEventThreadOptional>(s_cache, ModuleName, "I_RpcTransGetThreadEventThreadOptional");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RpcTransGetThreadEventThreadOptional() noexcept
{
    const auto fn = ResolveI_RpcTransGetThreadEventThreadOptional();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief RPC transport stub returning RPC_S_CALL_CANCELLED/1725 (8B stdcall). (ord=1137 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnI_RpcTransIoCancelled = std::int32_t(CBNT_WINAPI*)(void* connection, std::uint32_t* outBytes);
[[nodiscard]] inline std::expected<TFnI_RpcTransIoCancelled, LoadError> ResolveI_RpcTransIoCancelled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransIoCancelled>(s_cache, ModuleName, "I_RpcTransIoCancelled");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcTransIoCancelled(void* connection, std::uint32_t* outBytes) noexcept
{
    const auto fn = ResolveI_RpcTransIoCancelled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connection, outBytes);
}
/// @brief Dynamic wrapper for `I_RpcTransServerNewConnection` (ord=1138 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_RpcTransServerNewConnection = void*(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_RpcTransServerNewConnection, LoadError> ResolveI_RpcTransServerNewConnection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTransServerNewConnection>(s_cache, ModuleName, "I_RpcTransServerNewConnection");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_RpcTransServerNewConnection(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_RpcTransServerNewConnection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `I_RpcTurnOnEEInfoPropagation` (ord=1139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnI_RpcTurnOnEEInfoPropagation = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcTurnOnEEInfoPropagation, LoadError> ResolveI_RpcTurnOnEEInfoPropagation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcTurnOnEEInfoPropagation>(s_cache, ModuleName, "I_RpcTurnOnEEInfoPropagation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcTurnOnEEInfoPropagation() noexcept
{
    const auto fn = ResolveI_RpcTurnOnEEInfoPropagation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_RpcVerifierCorruptionExpected` (ord=1011 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=0B).
using TFnI_RpcVerifierCorruptionExpected = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_RpcVerifierCorruptionExpected, LoadError> ResolveI_RpcVerifierCorruptionExpected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RpcVerifierCorruptionExpected>(s_cache, ModuleName, "I_RpcVerifierCorruptionExpected");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_RpcVerifierCorruptionExpected() noexcept
{
    const auto fn = ResolveI_RpcVerifierCorruptionExpected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_UuidCreate` (ord=1140 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_UuidCreate = std::int32_t(CBNT_WINAPI*)(GUID* uuid);
[[nodiscard]] inline std::expected<TFnI_UuidCreate, LoadError> ResolveI_UuidCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_UuidCreate>(s_cache, ModuleName, "I_UuidCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_UuidCreate(GUID* uuid) noexcept
{
    const auto fn = ResolveI_UuidCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid);
}
/// @brief Dynamic wrapper for `MesBufferHandleReset` (ord=1141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnMesBufferHandleReset = std::int32_t(CBNT_WINAPI*)(void* handle, std::uint32_t handleStyle, std::uint32_t operation, char** pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize);
[[nodiscard]] inline std::expected<TFnMesBufferHandleReset, LoadError> ResolveMesBufferHandleReset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesBufferHandleReset>(s_cache, ModuleName, "MesBufferHandleReset");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesBufferHandleReset(void* handle, std::uint32_t handleStyle, std::uint32_t operation, char** pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize) noexcept
{
    const auto fn = ResolveMesBufferHandleReset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, handleStyle, operation, pBuffer, bufferSize, pEncodedSize);
}
/// @brief Dynamic wrapper for `MesDecodeBufferHandleCreate` (ord=1142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnMesDecodeBufferHandleCreate = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t bufferSize, void* pHandle);
[[nodiscard]] inline std::expected<TFnMesDecodeBufferHandleCreate, LoadError> ResolveMesDecodeBufferHandleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesDecodeBufferHandleCreate>(s_cache, ModuleName, "MesDecodeBufferHandleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesDecodeBufferHandleCreate(char* buffer, std::uint32_t bufferSize, void* pHandle) noexcept
{
    const auto fn = ResolveMesDecodeBufferHandleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, bufferSize, pHandle);
}
/// @brief Dynamic wrapper for `MesDecodeIncrementalHandleCreate` (ord=1143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnMesDecodeIncrementalHandleCreate = std::int32_t(CBNT_WINAPI*)(void* userState, void* readFn, void* pHandle);
[[nodiscard]] inline std::expected<TFnMesDecodeIncrementalHandleCreate, LoadError> ResolveMesDecodeIncrementalHandleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesDecodeIncrementalHandleCreate>(s_cache, ModuleName, "MesDecodeIncrementalHandleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesDecodeIncrementalHandleCreate(void* userState, void* readFn, void* pHandle) noexcept
{
    const auto fn = ResolveMesDecodeIncrementalHandleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userState, readFn, pHandle);
}
/// @brief Dynamic wrapper for `MesEncodeDynBufferHandleCreate` (ord=1144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnMesEncodeDynBufferHandleCreate = std::int32_t(CBNT_WINAPI*)(char** pBuffer, std::uint32_t* pEncodedSize, void* pHandle);
[[nodiscard]] inline std::expected<TFnMesEncodeDynBufferHandleCreate, LoadError> ResolveMesEncodeDynBufferHandleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesEncodeDynBufferHandleCreate>(s_cache, ModuleName, "MesEncodeDynBufferHandleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesEncodeDynBufferHandleCreate(char** pBuffer, std::uint32_t* pEncodedSize, void* pHandle) noexcept
{
    const auto fn = ResolveMesEncodeDynBufferHandleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pBuffer, pEncodedSize, pHandle);
}
/// @brief Dynamic wrapper for `MesEncodeFixedBufferHandleCreate` (ord=1145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnMesEncodeFixedBufferHandleCreate = std::int32_t(CBNT_WINAPI*)(char* pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize, void* pHandle);
[[nodiscard]] inline std::expected<TFnMesEncodeFixedBufferHandleCreate, LoadError> ResolveMesEncodeFixedBufferHandleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesEncodeFixedBufferHandleCreate>(s_cache, ModuleName, "MesEncodeFixedBufferHandleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesEncodeFixedBufferHandleCreate(char* pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize, void* pHandle) noexcept
{
    const auto fn = ResolveMesEncodeFixedBufferHandleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pBuffer, bufferSize, pEncodedSize, pHandle);
}
/// @brief Dynamic wrapper for `MesEncodeIncrementalHandleCreate` (ord=1146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnMesEncodeIncrementalHandleCreate = std::int32_t(CBNT_WINAPI*)(void* userState, void* allocFn, void* writeFn, void* pHandle);
[[nodiscard]] inline std::expected<TFnMesEncodeIncrementalHandleCreate, LoadError> ResolveMesEncodeIncrementalHandleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesEncodeIncrementalHandleCreate>(s_cache, ModuleName, "MesEncodeIncrementalHandleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesEncodeIncrementalHandleCreate(void* userState, void* allocFn, void* writeFn, void* pHandle) noexcept
{
    const auto fn = ResolveMesEncodeIncrementalHandleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userState, allocFn, writeFn, pHandle);
}
/// @brief Dynamic wrapper for `MesHandleFree` (ord=1147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnMesHandleFree = std::int32_t(CBNT_WINAPI*)(void* handle);
[[nodiscard]] inline std::expected<TFnMesHandleFree, LoadError> ResolveMesHandleFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesHandleFree>(s_cache, ModuleName, "MesHandleFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesHandleFree(void* handle) noexcept
{
    const auto fn = ResolveMesHandleFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}
/// @brief Dynamic wrapper for `MesIncrementalHandleReset` (ord=1148 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnMesIncrementalHandleReset = std::int32_t(CBNT_WINAPI*)(void* handle, void* userState, void* allocFn, void* writeFn, void* readFn, std::uint32_t operation);
[[nodiscard]] inline std::expected<TFnMesIncrementalHandleReset, LoadError> ResolveMesIncrementalHandleReset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesIncrementalHandleReset>(s_cache, ModuleName, "MesIncrementalHandleReset");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesIncrementalHandleReset(void* handle, void* userState, void* allocFn, void* writeFn, void* readFn, std::uint32_t operation) noexcept
{
    const auto fn = ResolveMesIncrementalHandleReset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, userState, allocFn, writeFn, readFn, operation);
}
/// @brief Dynamic wrapper for `MesInqProcEncodingId` (ord=1149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnMesInqProcEncodingId = std::int32_t(CBNT_WINAPI*)(void* handle, void* pInterfaceId, std::uint32_t* pProcNum);
[[nodiscard]] inline std::expected<TFnMesInqProcEncodingId, LoadError> ResolveMesInqProcEncodingId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMesInqProcEncodingId>(s_cache, ModuleName, "MesInqProcEncodingId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMesInqProcEncodingId(void* handle, void* pInterfaceId, std::uint32_t* pProcNum) noexcept
{
    const auto fn = ResolveMesInqProcEncodingId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, pInterfaceId, pProcNum);
}
/// @brief Dynamic wrapper for `NDRCContextBinding` (ord=1150 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNDRCContextBinding = void*(CBNT_WINAPI*)(void* CContext);
[[nodiscard]] inline std::expected<TFnNDRCContextBinding, LoadError> ResolveNDRCContextBinding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRCContextBinding>(s_cache, ModuleName, "NDRCContextBinding");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNDRCContextBinding(void* CContext) noexcept
{
    const auto fn = ResolveNDRCContextBinding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(CContext);
}
/// @brief Dynamic wrapper for `NDRCContextMarshall` (ord=1151 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNDRCContextMarshall = void(CBNT_WINAPI*)(void* CContext, void* pBuff);
[[nodiscard]] inline std::expected<TFnNDRCContextMarshall, LoadError> ResolveNDRCContextMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRCContextMarshall>(s_cache, ModuleName, "NDRCContextMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNDRCContextMarshall(void* CContext, void* pBuff) noexcept
{
    const auto fn = ResolveNDRCContextMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(CContext, pBuff);
    return {};
}
/// @brief Dynamic wrapper for `NDRCContextUnmarshall` (ord=1152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNDRCContextUnmarshall = void(CBNT_WINAPI*)(void* pCContext, void* hBinding, void* pBuff, std::uint32_t dataRepresentation);
[[nodiscard]] inline std::expected<TFnNDRCContextUnmarshall, LoadError> ResolveNDRCContextUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRCContextUnmarshall>(s_cache, ModuleName, "NDRCContextUnmarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNDRCContextUnmarshall(void* pCContext, void* hBinding, void* pBuff, std::uint32_t dataRepresentation) noexcept
{
    const auto fn = ResolveNDRCContextUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pCContext, hBinding, pBuff, dataRepresentation);
    return {};
}
/// @brief Dynamic wrapper for `NDRSContextMarshall` (ord=1153 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNDRSContextMarshall = void(CBNT_WINAPI*)(void* CContext, void* pBuff, void* userRunDownIn);
[[nodiscard]] inline std::expected<TFnNDRSContextMarshall, LoadError> ResolveNDRSContextMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextMarshall>(s_cache, ModuleName, "NDRSContextMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNDRSContextMarshall(void* CContext, void* pBuff, void* userRunDownIn) noexcept
{
    const auto fn = ResolveNDRSContextMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(CContext, pBuff, userRunDownIn);
    return {};
}
/// @brief Dynamic wrapper for `NDRSContextMarshall2` (ord=1154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNDRSContextMarshall2 = void(CBNT_WINAPI*)(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn, void* ctxGuard, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnNDRSContextMarshall2, LoadError> ResolveNDRSContextMarshall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextMarshall2>(s_cache, ModuleName, "NDRSContextMarshall2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNDRSContextMarshall2(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn, void* ctxGuard, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNDRSContextMarshall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bindingHandle, CContext, pBuff, userRunDownIn, ctxGuard, flags);
    return {};
}
/// @brief Dynamic wrapper for `NDRSContextMarshallEx` (ord=1155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNDRSContextMarshallEx = void(CBNT_WINAPI*)(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn);
[[nodiscard]] inline std::expected<TFnNDRSContextMarshallEx, LoadError> ResolveNDRSContextMarshallEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextMarshallEx>(s_cache, ModuleName, "NDRSContextMarshallEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNDRSContextMarshallEx(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn) noexcept
{
    const auto fn = ResolveNDRSContextMarshallEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bindingHandle, CContext, pBuff, userRunDownIn);
    return {};
}
/// @brief Dynamic wrapper for `NDRSContextUnmarshall` (ord=1156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNDRSContextUnmarshall = void*(CBNT_WINAPI*)(void* pBuff, std::uint32_t dataRepresentation);
[[nodiscard]] inline std::expected<TFnNDRSContextUnmarshall, LoadError> ResolveNDRSContextUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextUnmarshall>(s_cache, ModuleName, "NDRSContextUnmarshall");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNDRSContextUnmarshall(void* pBuff, std::uint32_t dataRepresentation) noexcept
{
    const auto fn = ResolveNDRSContextUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pBuff, dataRepresentation);
}
/// @brief Dynamic wrapper for `NDRSContextUnmarshall2` (ord=1157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNDRSContextUnmarshall2 = void*(CBNT_WINAPI*)(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation, void* ctxGuard, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnNDRSContextUnmarshall2, LoadError> ResolveNDRSContextUnmarshall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextUnmarshall2>(s_cache, ModuleName, "NDRSContextUnmarshall2");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNDRSContextUnmarshall2(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation, void* ctxGuard, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNDRSContextUnmarshall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, pBuff, dataRepresentation, ctxGuard, flags);
}
/// @brief Dynamic wrapper for `NDRSContextUnmarshallEx` (ord=1158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNDRSContextUnmarshallEx = void*(CBNT_WINAPI*)(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation);
[[nodiscard]] inline std::expected<TFnNDRSContextUnmarshallEx, LoadError> ResolveNDRSContextUnmarshallEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNDRSContextUnmarshallEx>(s_cache, ModuleName, "NDRSContextUnmarshallEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNDRSContextUnmarshallEx(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation) noexcept
{
    const auto fn = ResolveNDRSContextUnmarshallEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, pBuff, dataRepresentation);
}
/// @brief Dynamic wrapper for `Ndr64AsyncClientCall` (ord=1159 | minBuild=26100 | abi=sdk_variadic).
using TFnNdr64AsyncClientCall = std::intptr_t(__cdecl*)(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...);
[[nodiscard]] inline std::expected<TFnNdr64AsyncClientCall, LoadError> ResolveNdr64AsyncClientCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdr64AsyncClientCall>(s_cache, ModuleName, "Ndr64AsyncClientCall");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdr64AsyncClientCall(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdr64AsyncClientCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyInfo, nProcNum, pReturnValue, extraArgs...);
}
/// @brief Dynamic wrapper for `Ndr64AsyncServerCall64` (ord=1160 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdr64AsyncServerCall64 = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdr64AsyncServerCall64, LoadError> ResolveNdr64AsyncServerCall64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdr64AsyncServerCall64>(s_cache, ModuleName, "Ndr64AsyncServerCall64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdr64AsyncServerCall64(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdr64AsyncServerCall64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `Ndr64AsyncServerCallAll` (ord=1161 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdr64AsyncServerCallAll = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdr64AsyncServerCallAll, LoadError> ResolveNdr64AsyncServerCallAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdr64AsyncServerCallAll>(s_cache, ModuleName, "Ndr64AsyncServerCallAll");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdr64AsyncServerCallAll(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdr64AsyncServerCallAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `Ndr64DcomAsyncClientCall` (ord=1162 | minBuild=26100 | abi=sdk_variadic).
using TFnNdr64DcomAsyncClientCall = std::intptr_t(__cdecl*)(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...);
[[nodiscard]] inline std::expected<TFnNdr64DcomAsyncClientCall, LoadError> ResolveNdr64DcomAsyncClientCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdr64DcomAsyncClientCall>(s_cache, ModuleName, "Ndr64DcomAsyncClientCall");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdr64DcomAsyncClientCall(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdr64DcomAsyncClientCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyInfo, nProcNum, pReturnValue, extraArgs...);
}
/// @brief Dynamic wrapper for `Ndr64DcomAsyncStubCall` (ord=1163 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdr64DcomAsyncStubCall = std::int32_t(CBNT_WINAPI*)(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase);
[[nodiscard]] inline std::expected<TFnNdr64DcomAsyncStubCall, LoadError> ResolveNdr64DcomAsyncStubCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdr64DcomAsyncStubCall>(s_cache, ModuleName, "Ndr64DcomAsyncStubCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdr64DcomAsyncStubCall(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase) noexcept
{
    const auto fn = ResolveNdr64DcomAsyncStubCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pThis, pChannel, pRpcMsg, pdwStubPhase);
}
/// @brief Dynamic wrapper for `NdrAllocate` (ord=1164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrAllocate = void*(CBNT_WINAPI*)(void* pStubMsg, std::size_t len);
[[nodiscard]] inline std::expected<TFnNdrAllocate, LoadError> ResolveNdrAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrAllocate>(s_cache, ModuleName, "NdrAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrAllocate(void* pStubMsg, std::size_t len) noexcept
{
    const auto fn = ResolveNdrAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, len);
}
/// @brief Dynamic wrapper for `NdrAsyncClientCall` (ord=1165 | minBuild=26100 | abi=sdk_variadic | syswow64Ret=0B).
using TFnNdrAsyncClientCall = std::intptr_t(__cdecl*)(void* pStubDescriptor, const std::uint8_t* pFormat, ...);
[[nodiscard]] inline std::expected<TFnNdrAsyncClientCall, LoadError> ResolveNdrAsyncClientCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrAsyncClientCall>(s_cache, ModuleName, "NdrAsyncClientCall");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrAsyncClientCall(void* pStubDescriptor, const std::uint8_t* pFormat, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrAsyncClientCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubDescriptor, pFormat, extraArgs...);
}
/// @brief Dynamic wrapper for `NdrAsyncServerCall` (ord=1166 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrAsyncServerCall = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdrAsyncServerCall, LoadError> ResolveNdrAsyncServerCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrAsyncServerCall>(s_cache, ModuleName, "NdrAsyncServerCall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrAsyncServerCall(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdrAsyncServerCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrByteCountPointerBufferSize` (ord=1167 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrByteCountPointerBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrByteCountPointerBufferSize, LoadError> ResolveNdrByteCountPointerBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrByteCountPointerBufferSize>(s_cache, ModuleName, "NdrByteCountPointerBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrByteCountPointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrByteCountPointerBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrByteCountPointerFree` (ord=1168 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrByteCountPointerFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrByteCountPointerFree, LoadError> ResolveNdrByteCountPointerFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrByteCountPointerFree>(s_cache, ModuleName, "NdrByteCountPointerFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrByteCountPointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrByteCountPointerFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrByteCountPointerMarshall` (ord=1169 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrByteCountPointerMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrByteCountPointerMarshall, LoadError> ResolveNdrByteCountPointerMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrByteCountPointerMarshall>(s_cache, ModuleName, "NdrByteCountPointerMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrByteCountPointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrByteCountPointerMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrByteCountPointerUnmarshall` (ord=1170 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrByteCountPointerUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrByteCountPointerUnmarshall, LoadError> ResolveNdrByteCountPointerUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrByteCountPointerUnmarshall>(s_cache, ModuleName, "NdrByteCountPointerUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrByteCountPointerUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrByteCountPointerUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrCStdStubBuffer2_Release` (ord=1171 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `NdrCStdStubBuffer_Release` (ord=1172 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `NdrClearOutParameters` (ord=1173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrClearOutParameters = void(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat, void* argAddr);
[[nodiscard]] inline std::expected<TFnNdrClearOutParameters, LoadError> ResolveNdrClearOutParameters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClearOutParameters>(s_cache, ModuleName, "NdrClearOutParameters");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrClearOutParameters(void* pStubMsg, const std::uint8_t* pFormat, void* argAddr) noexcept
{
    const auto fn = ResolveNdrClearOutParameters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pFormat, argAddr);
    return {};
}
/// @brief Dynamic wrapper for `NdrClientCall2` (ord=1174 | minBuild=26100 | abi=sdk_variadic).
using TFnNdrClientCall2 = std::intptr_t(__cdecl*)(void* pStubDescriptor, const std::uint8_t* pFormat, ...);
[[nodiscard]] inline std::expected<TFnNdrClientCall2, LoadError> ResolveNdrClientCall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientCall2>(s_cache, ModuleName, "NdrClientCall2");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrClientCall2(void* pStubDescriptor, const std::uint8_t* pFormat, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrClientCall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubDescriptor, pFormat, extraArgs...);
}
/// @brief Dynamic wrapper for `NdrClientCall3` (ord=1175 | minBuild=26100 | abi=sdk_variadic).
using TFnNdrClientCall3 = std::intptr_t(__cdecl*)(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...);
[[nodiscard]] inline std::expected<TFnNdrClientCall3, LoadError> ResolveNdrClientCall3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientCall3>(s_cache, ModuleName, "NdrClientCall3");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrClientCall3(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrClientCall3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyInfo, nProcNum, pReturnValue, extraArgs...);
}
/// @brief Dynamic wrapper for `NdrClientContextMarshall` (ord=1176 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrClientContextMarshall = void(CBNT_WINAPI*)(void* pStubMsg, void* contextHandle, std::int32_t fCheck);
[[nodiscard]] inline std::expected<TFnNdrClientContextMarshall, LoadError> ResolveNdrClientContextMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientContextMarshall>(s_cache, ModuleName, "NdrClientContextMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrClientContextMarshall(void* pStubMsg, void* contextHandle, std::int32_t fCheck) noexcept
{
    const auto fn = ResolveNdrClientContextMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, contextHandle, fCheck);
    return {};
}
/// @brief Dynamic wrapper for `NdrClientContextUnmarshall` (ord=1177 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrClientContextUnmarshall = void(CBNT_WINAPI*)(void* pStubMsg, void* pContextHandle, void* bindHandle);
[[nodiscard]] inline std::expected<TFnNdrClientContextUnmarshall, LoadError> ResolveNdrClientContextUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientContextUnmarshall>(s_cache, ModuleName, "NdrClientContextUnmarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrClientContextUnmarshall(void* pStubMsg, void* pContextHandle, void* bindHandle) noexcept
{
    const auto fn = ResolveNdrClientContextUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pContextHandle, bindHandle);
    return {};
}
/// @brief Dynamic wrapper for `NdrClientInitialize` (ord=1178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrClientInitialize = void(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum);
[[nodiscard]] inline std::expected<TFnNdrClientInitialize, LoadError> ResolveNdrClientInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientInitialize>(s_cache, ModuleName, "NdrClientInitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrClientInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum) noexcept
{
    const auto fn = ResolveNdrClientInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg, pStubMsg, pStubDescriptor, procNum);
    return {};
}
/// @brief Dynamic wrapper for `NdrClientInitializeNew` (ord=1179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrClientInitializeNew = void(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum);
[[nodiscard]] inline std::expected<TFnNdrClientInitializeNew, LoadError> ResolveNdrClientInitializeNew() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrClientInitializeNew>(s_cache, ModuleName, "NdrClientInitializeNew");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrClientInitializeNew(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum) noexcept
{
    const auto fn = ResolveNdrClientInitializeNew();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg, pStubMsg, pStubDescriptor, procNum);
    return {};
}
/// @brief Dynamic wrapper for `NdrComplexArrayBufferSize` (ord=1180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexArrayBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexArrayBufferSize, LoadError> ResolveNdrComplexArrayBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexArrayBufferSize>(s_cache, ModuleName, "NdrComplexArrayBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrComplexArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexArrayBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrComplexArrayFree` (ord=1181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexArrayFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexArrayFree, LoadError> ResolveNdrComplexArrayFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexArrayFree>(s_cache, ModuleName, "NdrComplexArrayFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrComplexArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexArrayFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrComplexArrayMarshall` (ord=1182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexArrayMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexArrayMarshall, LoadError> ResolveNdrComplexArrayMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexArrayMarshall>(s_cache, ModuleName, "NdrComplexArrayMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrComplexArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexArrayMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrComplexArrayMemorySize` (ord=1183 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrComplexArrayMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexArrayMemorySize, LoadError> ResolveNdrComplexArrayMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexArrayMemorySize>(s_cache, ModuleName, "NdrComplexArrayMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrComplexArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexArrayMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrComplexArrayUnmarshall` (ord=1184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrComplexArrayUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrComplexArrayUnmarshall, LoadError> ResolveNdrComplexArrayUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexArrayUnmarshall>(s_cache, ModuleName, "NdrComplexArrayUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrComplexArrayUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrComplexArrayUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrComplexStructBufferSize` (ord=1185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexStructBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexStructBufferSize, LoadError> ResolveNdrComplexStructBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexStructBufferSize>(s_cache, ModuleName, "NdrComplexStructBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrComplexStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexStructBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrComplexStructFree` (ord=1186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexStructFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexStructFree, LoadError> ResolveNdrComplexStructFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexStructFree>(s_cache, ModuleName, "NdrComplexStructFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrComplexStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexStructFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrComplexStructMarshall` (ord=1187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrComplexStructMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexStructMarshall, LoadError> ResolveNdrComplexStructMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexStructMarshall>(s_cache, ModuleName, "NdrComplexStructMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrComplexStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexStructMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrComplexStructMemorySize` (ord=1188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrComplexStructMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrComplexStructMemorySize, LoadError> ResolveNdrComplexStructMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexStructMemorySize>(s_cache, ModuleName, "NdrComplexStructMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrComplexStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrComplexStructMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrComplexStructUnmarshall` (ord=1189 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrComplexStructUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrComplexStructUnmarshall, LoadError> ResolveNdrComplexStructUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrComplexStructUnmarshall>(s_cache, ModuleName, "NdrComplexStructUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrComplexStructUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrComplexStructUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrConformantArrayBufferSize` (ord=1190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantArrayBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantArrayBufferSize, LoadError> ResolveNdrConformantArrayBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantArrayBufferSize>(s_cache, ModuleName, "NdrConformantArrayBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantArrayBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantArrayFree` (ord=1191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantArrayFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantArrayFree, LoadError> ResolveNdrConformantArrayFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantArrayFree>(s_cache, ModuleName, "NdrConformantArrayFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantArrayFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantArrayMarshall` (ord=1192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantArrayMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantArrayMarshall, LoadError> ResolveNdrConformantArrayMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantArrayMarshall>(s_cache, ModuleName, "NdrConformantArrayMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantArrayMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantArrayMemorySize` (ord=1193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConformantArrayMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantArrayMemorySize, LoadError> ResolveNdrConformantArrayMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantArrayMemorySize>(s_cache, ModuleName, "NdrConformantArrayMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrConformantArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantArrayMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantArrayUnmarshall` (ord=1194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrConformantArrayUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrConformantArrayUnmarshall, LoadError> ResolveNdrConformantArrayUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantArrayUnmarshall>(s_cache, ModuleName, "NdrConformantArrayUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantArrayUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrConformantArrayUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrConformantStringBufferSize` (ord=1195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantStringBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStringBufferSize, LoadError> ResolveNdrConformantStringBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStringBufferSize>(s_cache, ModuleName, "NdrConformantStringBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantStringBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStringBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantStringMarshall` (ord=1196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantStringMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStringMarshall, LoadError> ResolveNdrConformantStringMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStringMarshall>(s_cache, ModuleName, "NdrConformantStringMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantStringMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStringMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantStringMemorySize` (ord=1197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConformantStringMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStringMemorySize, LoadError> ResolveNdrConformantStringMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStringMemorySize>(s_cache, ModuleName, "NdrConformantStringMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrConformantStringMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStringMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantStringUnmarshall` (ord=1198 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrConformantStringUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrConformantStringUnmarshall, LoadError> ResolveNdrConformantStringUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStringUnmarshall>(s_cache, ModuleName, "NdrConformantStringUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantStringUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrConformantStringUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrConformantStructBufferSize` (ord=1199 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantStructBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStructBufferSize, LoadError> ResolveNdrConformantStructBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStructBufferSize>(s_cache, ModuleName, "NdrConformantStructBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStructBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantStructFree` (ord=1200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantStructFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStructFree, LoadError> ResolveNdrConformantStructFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStructFree>(s_cache, ModuleName, "NdrConformantStructFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStructFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantStructMarshall` (ord=1201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantStructMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStructMarshall, LoadError> ResolveNdrConformantStructMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStructMarshall>(s_cache, ModuleName, "NdrConformantStructMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStructMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantStructMemorySize` (ord=1202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConformantStructMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantStructMemorySize, LoadError> ResolveNdrConformantStructMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStructMemorySize>(s_cache, ModuleName, "NdrConformantStructMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrConformantStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantStructMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantStructUnmarshall` (ord=1203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrConformantStructUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrConformantStructUnmarshall, LoadError> ResolveNdrConformantStructUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantStructUnmarshall>(s_cache, ModuleName, "NdrConformantStructUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantStructUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrConformantStructUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingArrayBufferSize` (ord=1204 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingArrayBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingArrayBufferSize, LoadError> ResolveNdrConformantVaryingArrayBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingArrayBufferSize>(s_cache, ModuleName, "NdrConformantVaryingArrayBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantVaryingArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingArrayBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantVaryingArrayFree` (ord=1205 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingArrayFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingArrayFree, LoadError> ResolveNdrConformantVaryingArrayFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingArrayFree>(s_cache, ModuleName, "NdrConformantVaryingArrayFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantVaryingArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingArrayFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantVaryingArrayMarshall` (ord=1206 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingArrayMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingArrayMarshall, LoadError> ResolveNdrConformantVaryingArrayMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingArrayMarshall>(s_cache, ModuleName, "NdrConformantVaryingArrayMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantVaryingArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingArrayMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingArrayMemorySize` (ord=1207 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConformantVaryingArrayMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingArrayMemorySize, LoadError> ResolveNdrConformantVaryingArrayMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingArrayMemorySize>(s_cache, ModuleName, "NdrConformantVaryingArrayMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrConformantVaryingArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingArrayMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingArrayUnmarshall` (ord=1208 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrConformantVaryingArrayUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingArrayUnmarshall, LoadError> ResolveNdrConformantVaryingArrayUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingArrayUnmarshall>(s_cache, ModuleName, "NdrConformantVaryingArrayUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantVaryingArrayUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrConformantVaryingArrayUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingStructBufferSize` (ord=1209 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingStructBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingStructBufferSize, LoadError> ResolveNdrConformantVaryingStructBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingStructBufferSize>(s_cache, ModuleName, "NdrConformantVaryingStructBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantVaryingStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingStructBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantVaryingStructFree` (ord=1210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingStructFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingStructFree, LoadError> ResolveNdrConformantVaryingStructFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingStructFree>(s_cache, ModuleName, "NdrConformantVaryingStructFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConformantVaryingStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingStructFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConformantVaryingStructMarshall` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConformantVaryingStructMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingStructMarshall, LoadError> ResolveNdrConformantVaryingStructMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingStructMarshall>(s_cache, ModuleName, "NdrConformantVaryingStructMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantVaryingStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingStructMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingStructMemorySize` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConformantVaryingStructMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingStructMemorySize, LoadError> ResolveNdrConformantVaryingStructMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingStructMemorySize>(s_cache, ModuleName, "NdrConformantVaryingStructMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrConformantVaryingStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConformantVaryingStructMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrConformantVaryingStructUnmarshall` (ord=1213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrConformantVaryingStructUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrConformantVaryingStructUnmarshall, LoadError> ResolveNdrConformantVaryingStructUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConformantVaryingStructUnmarshall>(s_cache, ModuleName, "NdrConformantVaryingStructUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrConformantVaryingStructUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrConformantVaryingStructUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrContextHandleInitialize` (ord=1214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrContextHandleInitialize = void*(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrContextHandleInitialize, LoadError> ResolveNdrContextHandleInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrContextHandleInitialize>(s_cache, ModuleName, "NdrContextHandleInitialize");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrContextHandleInitialize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrContextHandleInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrContextHandleSize` (ord=1215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrContextHandleSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrContextHandleSize, LoadError> ResolveNdrContextHandleSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrContextHandleSize>(s_cache, ModuleName, "NdrContextHandleSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrContextHandleSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrContextHandleSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConvert` (ord=1216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrConvert = void(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrConvert, LoadError> ResolveNdrConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConvert>(s_cache, ModuleName, "NdrConvert");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConvert(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrConvert2` (ord=1217 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrConvert2 = void(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat, std::int32_t numberParams);
[[nodiscard]] inline std::expected<TFnNdrConvert2, LoadError> ResolveNdrConvert2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrConvert2>(s_cache, ModuleName, "NdrConvert2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrConvert2(void* pStubMsg, const std::uint8_t* pFormat, std::int32_t numberParams) noexcept
{
    const auto fn = ResolveNdrConvert2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pFormat, numberParams);
    return {};
}
/// @brief Dynamic wrapper for `NdrCorrelationFree` (ord=1218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrCorrelationFree = void(CBNT_WINAPI*)(void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrCorrelationFree, LoadError> ResolveNdrCorrelationFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCorrelationFree>(s_cache, ModuleName, "NdrCorrelationFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrCorrelationFree(void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrCorrelationFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrCorrelationInitialize` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrCorrelationInitialize = void(CBNT_WINAPI*)(void* pStubMsg, void* pMemory, std::uint32_t cacheSize, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnNdrCorrelationInitialize, LoadError> ResolveNdrCorrelationInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCorrelationInitialize>(s_cache, ModuleName, "NdrCorrelationInitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrCorrelationInitialize(void* pStubMsg, void* pMemory, std::uint32_t cacheSize, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNdrCorrelationInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, cacheSize, flags);
    return {};
}
/// @brief Dynamic wrapper for `NdrCorrelationPass` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrCorrelationPass = void(CBNT_WINAPI*)(void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrCorrelationPass, LoadError> ResolveNdrCorrelationPass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCorrelationPass>(s_cache, ModuleName, "NdrCorrelationPass");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrCorrelationPass(void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrCorrelationPass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrCreateServerInterfaceFromStub` (ord=1221 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrCreateServerInterfaceFromStub = std::int32_t(CBNT_WINAPI*)(void* pStub, void* pServerIf);
[[nodiscard]] inline std::expected<TFnNdrCreateServerInterfaceFromStub, LoadError> ResolveNdrCreateServerInterfaceFromStub() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCreateServerInterfaceFromStub>(s_cache, ModuleName, "NdrCreateServerInterfaceFromStub");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrCreateServerInterfaceFromStub(void* pStub, void* pServerIf) noexcept
{
    const auto fn = ResolveNdrCreateServerInterfaceFromStub();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStub, pServerIf);
}
/// @brief Dynamic wrapper for `NdrDcomAsyncClientCall` (ord=1222 | minBuild=26100 | abi=sdk_variadic | syswow64Ret=0B).
using TFnNdrDcomAsyncClientCall = std::intptr_t(__cdecl*)(void* pStubDescriptor, const std::uint8_t* pFormat, ...);
[[nodiscard]] inline std::expected<TFnNdrDcomAsyncClientCall, LoadError> ResolveNdrDcomAsyncClientCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDcomAsyncClientCall>(s_cache, ModuleName, "NdrDcomAsyncClientCall");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrDcomAsyncClientCall(void* pStubDescriptor, const std::uint8_t* pFormat, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrDcomAsyncClientCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubDescriptor, pFormat, extraArgs...);
}
/// @brief Dynamic wrapper for `NdrDcomAsyncStubCall` (ord=1223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrDcomAsyncStubCall = std::int32_t(CBNT_WINAPI*)(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase);
[[nodiscard]] inline std::expected<TFnNdrDcomAsyncStubCall, LoadError> ResolveNdrDcomAsyncStubCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDcomAsyncStubCall>(s_cache, ModuleName, "NdrDcomAsyncStubCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrDcomAsyncStubCall(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase) noexcept
{
    const auto fn = ResolveNdrDcomAsyncStubCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pThis, pChannel, pRpcMsg, pdwStubPhase);
}
/// @brief Dynamic wrapper for `NdrDllCanUnloadNow` (ord=1224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrDllCanUnloadNow = std::int32_t(CBNT_WINAPI*)(void* pPSFactoryBuffer);
[[nodiscard]] inline std::expected<TFnNdrDllCanUnloadNow, LoadError> ResolveNdrDllCanUnloadNow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDllCanUnloadNow>(s_cache, ModuleName, "NdrDllCanUnloadNow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrDllCanUnloadNow(void* pPSFactoryBuffer) noexcept
{
    const auto fn = ResolveNdrDllCanUnloadNow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pPSFactoryBuffer);
}
/// @brief Dynamic wrapper for `NdrDllGetClassObject` (ord=1225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNdrDllGetClassObject = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, const GUID* riid, void** ppv, void** pProxyFileList, const GUID* pclsid, void* pPSFactoryBuffer);
[[nodiscard]] inline std::expected<TFnNdrDllGetClassObject, LoadError> ResolveNdrDllGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDllGetClassObject>(s_cache, ModuleName, "NdrDllGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrDllGetClassObject(const GUID* rclsid, const GUID* riid, void** ppv, void** pProxyFileList, const GUID* pclsid, void* pPSFactoryBuffer) noexcept
{
    const auto fn = ResolveNdrDllGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, ppv, pProxyFileList, pclsid, pPSFactoryBuffer);
}
/// @brief Dynamic wrapper for `NdrDllRegisterProxy` (ord=1226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrDllRegisterProxy = std::int32_t(CBNT_WINAPI*)(HMODULE hDll, void** pProxyFileList, const GUID* pclsid);
[[nodiscard]] inline std::expected<TFnNdrDllRegisterProxy, LoadError> ResolveNdrDllRegisterProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDllRegisterProxy>(s_cache, ModuleName, "NdrDllRegisterProxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrDllRegisterProxy(HMODULE hDll, void** pProxyFileList, const GUID* pclsid) noexcept
{
    const auto fn = ResolveNdrDllRegisterProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDll, pProxyFileList, pclsid);
}
/// @brief Dynamic wrapper for `NdrDllUnregisterProxy` (ord=1227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrDllUnregisterProxy = std::int32_t(CBNT_WINAPI*)(HMODULE hDll, void** pProxyFileList, const GUID* pclsid);
[[nodiscard]] inline std::expected<TFnNdrDllUnregisterProxy, LoadError> ResolveNdrDllUnregisterProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrDllUnregisterProxy>(s_cache, ModuleName, "NdrDllUnregisterProxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrDllUnregisterProxy(HMODULE hDll, void** pProxyFileList, const GUID* pclsid) noexcept
{
    const auto fn = ResolveNdrDllUnregisterProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDll, pProxyFileList, pclsid);
}
/// @brief Dynamic wrapper for `NdrEncapsulatedUnionBufferSize` (ord=1228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrEncapsulatedUnionBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrEncapsulatedUnionBufferSize, LoadError> ResolveNdrEncapsulatedUnionBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrEncapsulatedUnionBufferSize>(s_cache, ModuleName, "NdrEncapsulatedUnionBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrEncapsulatedUnionBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrEncapsulatedUnionBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrEncapsulatedUnionFree` (ord=1229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrEncapsulatedUnionFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrEncapsulatedUnionFree, LoadError> ResolveNdrEncapsulatedUnionFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrEncapsulatedUnionFree>(s_cache, ModuleName, "NdrEncapsulatedUnionFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrEncapsulatedUnionFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrEncapsulatedUnionFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrEncapsulatedUnionMarshall` (ord=1230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrEncapsulatedUnionMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrEncapsulatedUnionMarshall, LoadError> ResolveNdrEncapsulatedUnionMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrEncapsulatedUnionMarshall>(s_cache, ModuleName, "NdrEncapsulatedUnionMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrEncapsulatedUnionMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrEncapsulatedUnionMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrEncapsulatedUnionMemorySize` (ord=1231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrEncapsulatedUnionMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrEncapsulatedUnionMemorySize, LoadError> ResolveNdrEncapsulatedUnionMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrEncapsulatedUnionMemorySize>(s_cache, ModuleName, "NdrEncapsulatedUnionMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrEncapsulatedUnionMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrEncapsulatedUnionMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrEncapsulatedUnionUnmarshall` (ord=1232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrEncapsulatedUnionUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrEncapsulatedUnionUnmarshall, LoadError> ResolveNdrEncapsulatedUnionUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrEncapsulatedUnionUnmarshall>(s_cache, ModuleName, "NdrEncapsulatedUnionUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrEncapsulatedUnionUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrEncapsulatedUnionUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrFixedArrayBufferSize` (ord=1233 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrFixedArrayBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrFixedArrayBufferSize, LoadError> ResolveNdrFixedArrayBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFixedArrayBufferSize>(s_cache, ModuleName, "NdrFixedArrayBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrFixedArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrFixedArrayBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrFixedArrayFree` (ord=1234 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrFixedArrayFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrFixedArrayFree, LoadError> ResolveNdrFixedArrayFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFixedArrayFree>(s_cache, ModuleName, "NdrFixedArrayFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrFixedArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrFixedArrayFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrFixedArrayMarshall` (ord=1235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrFixedArrayMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrFixedArrayMarshall, LoadError> ResolveNdrFixedArrayMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFixedArrayMarshall>(s_cache, ModuleName, "NdrFixedArrayMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrFixedArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrFixedArrayMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrFixedArrayMemorySize` (ord=1236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrFixedArrayMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrFixedArrayMemorySize, LoadError> ResolveNdrFixedArrayMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFixedArrayMemorySize>(s_cache, ModuleName, "NdrFixedArrayMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrFixedArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrFixedArrayMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrFixedArrayUnmarshall` (ord=1237 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrFixedArrayUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrFixedArrayUnmarshall, LoadError> ResolveNdrFixedArrayUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFixedArrayUnmarshall>(s_cache, ModuleName, "NdrFixedArrayUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrFixedArrayUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrFixedArrayUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrFreeBuffer` (ord=1238 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrFreeBuffer = void(CBNT_WINAPI*)(void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrFreeBuffer, LoadError> ResolveNdrFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFreeBuffer>(s_cache, ModuleName, "NdrFreeBuffer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrFreeBuffer(void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrFullPointerFree` (ord=1012 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnNdrFullPointerFree = std::int32_t(CBNT_WINAPI*)(void* targetObject, void* context);
[[nodiscard]] inline std::expected<TFnNdrFullPointerFree, LoadError> ResolveNdrFullPointerFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerFree>(s_cache, ModuleName, "NdrFullPointerFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrFullPointerFree(void* targetObject, void* context) noexcept
{
    const auto fn = ResolveNdrFullPointerFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject, context);
}
/// @brief Dynamic wrapper for `NdrFullPointerInsertRefId` (ord=1013 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnNdrFullPointerInsertRefId = void(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, std::uint8_t* outputBytes, void* context);
[[nodiscard]] inline std::expected<TFnNdrFullPointerInsertRefId, LoadError> ResolveNdrFullPointerInsertRefId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerInsertRefId>(s_cache, ModuleName, "NdrFullPointerInsertRefId");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrFullPointerInsertRefId(void* objectContext, std::uint32_t flags, std::uint8_t* outputBytes, void* context) noexcept
{
    const auto fn = ResolveNdrFullPointerInsertRefId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, flags, outputBytes, context);
    return {};
}
/// @brief Dynamic wrapper for `NdrFullPointerQueryPointer` (ord=1014 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnNdrFullPointerQueryPointer = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, std::uint8_t* outputBytes, std::uint8_t byteValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnNdrFullPointerQueryPointer, LoadError> ResolveNdrFullPointerQueryPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerQueryPointer>(s_cache, ModuleName, "NdrFullPointerQueryPointer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrFullPointerQueryPointer(void* objectContext, void* context, std::uint8_t* outputBytes, std::uint8_t byteValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveNdrFullPointerQueryPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, outputBytes, byteValue, outValue);
}
/// @brief Dynamic wrapper for `NdrFullPointerQueryRefId` (ord=1015 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnNdrFullPointerQueryRefId = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, std::uint8_t byteValue, void** outPointer, void** outPointer2);
[[nodiscard]] inline std::expected<TFnNdrFullPointerQueryRefId, LoadError> ResolveNdrFullPointerQueryRefId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerQueryRefId>(s_cache, ModuleName, "NdrFullPointerQueryRefId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrFullPointerQueryRefId(void* objectContext, std::uint32_t flags, std::uint8_t byteValue, void** outPointer, void** outPointer2) noexcept
{
    const auto fn = ResolveNdrFullPointerQueryRefId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, byteValue, outPointer, outPointer2);
}
/// @brief Dynamic wrapper for `NdrFullPointerXlatFree` (ord=1239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrFullPointerXlatFree = void(CBNT_WINAPI*)(void* pXlatTables);
[[nodiscard]] inline std::expected<TFnNdrFullPointerXlatFree, LoadError> ResolveNdrFullPointerXlatFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerXlatFree>(s_cache, ModuleName, "NdrFullPointerXlatFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrFullPointerXlatFree(void* pXlatTables) noexcept
{
    const auto fn = ResolveNdrFullPointerXlatFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pXlatTables);
    return {};
}
/// @brief Dynamic wrapper for `NdrFullPointerXlatInit` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrFullPointerXlatInit = void*(CBNT_WINAPI*)(std::uint32_t numberOfPointers, std::uint32_t xlatSide);
[[nodiscard]] inline std::expected<TFnNdrFullPointerXlatInit, LoadError> ResolveNdrFullPointerXlatInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrFullPointerXlatInit>(s_cache, ModuleName, "NdrFullPointerXlatInit");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrFullPointerXlatInit(std::uint32_t numberOfPointers, std::uint32_t xlatSide) noexcept
{
    const auto fn = ResolveNdrFullPointerXlatInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numberOfPointers, xlatSide);
}
/// @brief Dynamic wrapper for `NdrGetBaseInterfaceFromStub` (ord=1241 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrGetBaseInterfaceFromStub = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnNdrGetBaseInterfaceFromStub, LoadError> ResolveNdrGetBaseInterfaceFromStub() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetBaseInterfaceFromStub>(s_cache, ModuleName, "NdrGetBaseInterfaceFromStub");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrGetBaseInterfaceFromStub(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveNdrGetBaseInterfaceFromStub();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `NdrGetBuffer` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrGetBuffer = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint32_t bufferLength, void* handle);
[[nodiscard]] inline std::expected<TFnNdrGetBuffer, LoadError> ResolveNdrGetBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetBuffer>(s_cache, ModuleName, "NdrGetBuffer");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrGetBuffer(void* pStubMsg, std::uint32_t bufferLength, void* handle) noexcept
{
    const auto fn = ResolveNdrGetBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, bufferLength, handle);
}
/// @brief Dynamic wrapper for `NdrGetDcomProtocolVersion` (ord=1243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrGetDcomProtocolVersion = std::int32_t(CBNT_WINAPI*)(void* pStubMsg, void* pVersion);
[[nodiscard]] inline std::expected<TFnNdrGetDcomProtocolVersion, LoadError> ResolveNdrGetDcomProtocolVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetDcomProtocolVersion>(s_cache, ModuleName, "NdrGetDcomProtocolVersion");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrGetDcomProtocolVersion(void* pStubMsg, void* pVersion) noexcept
{
    const auto fn = ResolveNdrGetDcomProtocolVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pVersion);
}
/// @brief Dynamic wrapper for `NdrGetSimpleTypeBufferAlignment` (ord=1244 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnNdrGetSimpleTypeBufferAlignment = std::uint8_t(CBNT_WINAPI*)(std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnNdrGetSimpleTypeBufferAlignment, LoadError> ResolveNdrGetSimpleTypeBufferAlignment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetSimpleTypeBufferAlignment>(s_cache, ModuleName, "NdrGetSimpleTypeBufferAlignment");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeNdrGetSimpleTypeBufferAlignment(std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveNdrGetSimpleTypeBufferAlignment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue);
}
/// @brief Dynamic wrapper for `NdrGetSimpleTypeBufferSize` (ord=1245 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnNdrGetSimpleTypeBufferSize = std::uint8_t(CBNT_WINAPI*)(std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnNdrGetSimpleTypeBufferSize, LoadError> ResolveNdrGetSimpleTypeBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetSimpleTypeBufferSize>(s_cache, ModuleName, "NdrGetSimpleTypeBufferSize");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeNdrGetSimpleTypeBufferSize(std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveNdrGetSimpleTypeBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue);
}
/// @brief Dynamic wrapper for `NdrGetSimpleTypeMemorySize` (ord=1246 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNdrGetSimpleTypeMemorySize = std::size_t(CBNT_WINAPI*)(std::size_t count);
[[nodiscard]] inline std::expected<TFnNdrGetSimpleTypeMemorySize, LoadError> ResolveNdrGetSimpleTypeMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetSimpleTypeMemorySize>(s_cache, ModuleName, "NdrGetSimpleTypeMemorySize");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrGetSimpleTypeMemorySize(std::size_t count) noexcept
{
    const auto fn = ResolveNdrGetSimpleTypeMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count);
}
/// @brief Dynamic wrapper for `NdrGetTypeFlags` (ord=1247 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnNdrGetTypeFlags = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnNdrGetTypeFlags, LoadError> ResolveNdrGetTypeFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetTypeFlags>(s_cache, ModuleName, "NdrGetTypeFlags");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNdrGetTypeFlags(std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveNdrGetTypeFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue);
}
/// @brief Dynamic wrapper for `NdrGetUserMarshalInfo` (ord=1248 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrGetUserMarshalInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pFlags, std::uint32_t informationLevel, void* pMarshalInfo);
[[nodiscard]] inline std::expected<TFnNdrGetUserMarshalInfo, LoadError> ResolveNdrGetUserMarshalInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrGetUserMarshalInfo>(s_cache, ModuleName, "NdrGetUserMarshalInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrGetUserMarshalInfo(std::uint32_t* pFlags, std::uint32_t informationLevel, void* pMarshalInfo) noexcept
{
    const auto fn = ResolveNdrGetUserMarshalInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pFlags, informationLevel, pMarshalInfo);
}
/// @brief Dynamic wrapper for `NdrInterfacePointerBufferSize` (ord=1249 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrInterfacePointerBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrInterfacePointerBufferSize, LoadError> ResolveNdrInterfacePointerBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrInterfacePointerBufferSize>(s_cache, ModuleName, "NdrInterfacePointerBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrInterfacePointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrInterfacePointerBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrInterfacePointerFree` (ord=1250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrInterfacePointerFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrInterfacePointerFree, LoadError> ResolveNdrInterfacePointerFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrInterfacePointerFree>(s_cache, ModuleName, "NdrInterfacePointerFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrInterfacePointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrInterfacePointerFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrInterfacePointerMarshall` (ord=1251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrInterfacePointerMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrInterfacePointerMarshall, LoadError> ResolveNdrInterfacePointerMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrInterfacePointerMarshall>(s_cache, ModuleName, "NdrInterfacePointerMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrInterfacePointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrInterfacePointerMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrInterfacePointerMemorySize` (ord=1252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrInterfacePointerMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrInterfacePointerMemorySize, LoadError> ResolveNdrInterfacePointerMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrInterfacePointerMemorySize>(s_cache, ModuleName, "NdrInterfacePointerMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrInterfacePointerMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrInterfacePointerMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrInterfacePointerUnmarshall` (ord=1253 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrInterfacePointerUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrInterfacePointerUnmarshall, LoadError> ResolveNdrInterfacePointerUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrInterfacePointerUnmarshall>(s_cache, ModuleName, "NdrInterfacePointerUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrInterfacePointerUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrInterfacePointerUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrMapCommAndFaultStatus` (ord=1254 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrMapCommAndFaultStatus = std::int32_t(CBNT_WINAPI*)(void* pStubMsg, std::uint32_t* pCommStatus, std::uint32_t* pFaultStatus, std::int32_t status);
[[nodiscard]] inline std::expected<TFnNdrMapCommAndFaultStatus, LoadError> ResolveNdrMapCommAndFaultStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMapCommAndFaultStatus>(s_cache, ModuleName, "NdrMapCommAndFaultStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrMapCommAndFaultStatus(void* pStubMsg, std::uint32_t* pCommStatus, std::uint32_t* pFaultStatus, std::int32_t status) noexcept
{
    const auto fn = ResolveNdrMapCommAndFaultStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pCommStatus, pFaultStatus, status);
}
/// @brief Official Win11 SDK um/Midles.h variadic serialization API (`_NdrMesProcEncodeDecode`). (ord=1255 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnNdrMesProcEncodeDecode = void(__cdecl*)(void* handle, const void* stubDesc, const std::uint8_t* formatString, ...);
[[nodiscard]] inline std::expected<TFnNdrMesProcEncodeDecode, LoadError> ResolveNdrMesProcEncodeDecode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesProcEncodeDecode>(s_cache, ModuleName, "NdrMesProcEncodeDecode");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesProcEncodeDecode(void* handle, const void* stubDesc, const std::uint8_t* formatString, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrMesProcEncodeDecode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, stubDesc, formatString, extraArgs...);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h variadic CLIENT_CALL_RETURN API (`_NdrMesProcEncodeDecode2`). (ord=1256 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnNdrMesProcEncodeDecode2 = std::intptr_t(__cdecl*)(void* handle, const void* stubDesc, const std::uint8_t* formatString, ...);
[[nodiscard]] inline std::expected<TFnNdrMesProcEncodeDecode2, LoadError> ResolveNdrMesProcEncodeDecode2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesProcEncodeDecode2>(s_cache, ModuleName, "NdrMesProcEncodeDecode2");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrMesProcEncodeDecode2(void* handle, const void* stubDesc, const std::uint8_t* formatString, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrMesProcEncodeDecode2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, stubDesc, formatString, extraArgs...);
}
/// @brief Official Win11 SDK um/Midles.h NDR64 variadic serialization API. (ord=1257 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesProcEncodeDecode3 = std::intptr_t(__cdecl*)(void* handle, const void* proxyInfo, std::uint32_t procNum, void* returnValue, ...);
[[nodiscard]] inline std::expected<TFnNdrMesProcEncodeDecode3, LoadError> ResolveNdrMesProcEncodeDecode3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesProcEncodeDecode3>(s_cache, ModuleName, "NdrMesProcEncodeDecode3");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrMesProcEncodeDecode3(void* handle, const void* proxyInfo, std::uint32_t procNum, void* returnValue, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveNdrMesProcEncodeDecode3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, proxyInfo, procNum, returnValue, extraArgs...);
}
/// @brief Dynamic wrapper for `NdrMesSimpleTypeAlignSize` (ord=1258 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrMesSimpleTypeAlignSize = std::size_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeAlignSize, LoadError> ResolveNdrMesSimpleTypeAlignSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeAlignSize>(s_cache, ModuleName, "NdrMesSimpleTypeAlignSize");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrMesSimpleTypeAlignSize(void* context) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeAlignSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1259 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesSimpleTypeAlignSizeAll = std::size_t(CBNT_WINAPI*)(void* handle, const void* proxyInfo);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeAlignSizeAll, LoadError> ResolveNdrMesSimpleTypeAlignSizeAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeAlignSizeAll>(s_cache, ModuleName, "NdrMesSimpleTypeAlignSizeAll");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrMesSimpleTypeAlignSizeAll(void* handle, const void* proxyInfo) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeAlignSizeAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, proxyInfo);
}
/// @brief Dynamic wrapper for `NdrMesSimpleTypeDecode` (ord=1260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrMesSimpleTypeDecode = void(CBNT_WINAPI*)(void* handle, void* pObject, std::int16_t size);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeDecode, LoadError> ResolveNdrMesSimpleTypeDecode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeDecode>(s_cache, ModuleName, "NdrMesSimpleTypeDecode");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesSimpleTypeDecode(void* handle, void* pObject, std::int16_t size) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeDecode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pObject, size);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1261 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesSimpleTypeDecodeAll = void(CBNT_WINAPI*)(void* handle, const void* proxyInfo, void* object, std::int16_t size);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeDecodeAll, LoadError> ResolveNdrMesSimpleTypeDecodeAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeDecodeAll>(s_cache, ModuleName, "NdrMesSimpleTypeDecodeAll");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesSimpleTypeDecodeAll(void* handle, const void* proxyInfo, void* object, std::int16_t size) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeDecodeAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, proxyInfo, object, size);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesSimpleTypeEncode` (ord=1262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrMesSimpleTypeEncode = void(CBNT_WINAPI*)(void* handle, const void* pStubDesc, const void* pObject, std::int16_t size);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeEncode, LoadError> ResolveNdrMesSimpleTypeEncode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeEncode>(s_cache, ModuleName, "NdrMesSimpleTypeEncode");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesSimpleTypeEncode(void* handle, const void* pStubDesc, const void* pObject, std::int16_t size) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeEncode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pStubDesc, pObject, size);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1263 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesSimpleTypeEncodeAll = void(CBNT_WINAPI*)(void* handle, const void* proxyInfo, const void* object, std::int16_t size);
[[nodiscard]] inline std::expected<TFnNdrMesSimpleTypeEncodeAll, LoadError> ResolveNdrMesSimpleTypeEncodeAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesSimpleTypeEncodeAll>(s_cache, ModuleName, "NdrMesSimpleTypeEncodeAll");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesSimpleTypeEncodeAll(void* handle, const void* proxyInfo, const void* object, std::int16_t size) noexcept
{
    const auto fn = ResolveNdrMesSimpleTypeEncodeAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, proxyInfo, object, size);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesTypeAlignSize` (ord=1264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrMesTypeAlignSize = std::size_t(CBNT_WINAPI*)(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeAlignSize, LoadError> ResolveNdrMesTypeAlignSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeAlignSize>(s_cache, ModuleName, "NdrMesTypeAlignSize");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrMesTypeAlignSize(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeAlignSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, pStubDesc, pFormatString, pObject);
}
/// @brief Dynamic wrapper for `NdrMesTypeAlignSize2` (ord=1265 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNdrMesTypeAlignSize2 = std::size_t(CBNT_WINAPI*)(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeAlignSize2, LoadError> ResolveNdrMesTypeAlignSize2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeAlignSize2>(s_cache, ModuleName, "NdrMesTypeAlignSize2");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrMesTypeAlignSize2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeAlignSize2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, pPicklingInfo, pStubDesc, pFormatString, pObject);
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1266 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesTypeAlignSize3 = std::size_t(CBNT_WINAPI*)(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object);
[[nodiscard]] inline std::expected<TFnNdrMesTypeAlignSize3, LoadError> ResolveNdrMesTypeAlignSize3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeAlignSize3>(s_cache, ModuleName, "NdrMesTypeAlignSize3");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrMesTypeAlignSize3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object) noexcept
{
    const auto fn = ResolveNdrMesTypeAlignSize3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, picklingInfo, proxyInfo, arrTypeOffset, typeIndex, object);
}
/// @brief Dynamic wrapper for `NdrMesTypeDecode` (ord=1267 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrMesTypeDecode = void(CBNT_WINAPI*)(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeDecode, LoadError> ResolveNdrMesTypeDecode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeDecode>(s_cache, ModuleName, "NdrMesTypeDecode");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeDecode(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeDecode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pStubDesc, pFormatString, pObject);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesTypeDecode2` (ord=1268 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNdrMesTypeDecode2 = void(CBNT_WINAPI*)(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeDecode2, LoadError> ResolveNdrMesTypeDecode2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeDecode2>(s_cache, ModuleName, "NdrMesTypeDecode2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeDecode2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeDecode2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pPicklingInfo, pStubDesc, pFormatString, pObject);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1269 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesTypeDecode3 = void(CBNT_WINAPI*)(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object);
[[nodiscard]] inline std::expected<TFnNdrMesTypeDecode3, LoadError> ResolveNdrMesTypeDecode3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeDecode3>(s_cache, ModuleName, "NdrMesTypeDecode3");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeDecode3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object) noexcept
{
    const auto fn = ResolveNdrMesTypeDecode3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, picklingInfo, proxyInfo, arrTypeOffset, typeIndex, object);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesTypeEncode` (ord=1270 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrMesTypeEncode = void(CBNT_WINAPI*)(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeEncode, LoadError> ResolveNdrMesTypeEncode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeEncode>(s_cache, ModuleName, "NdrMesTypeEncode");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeEncode(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeEncode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pStubDesc, pFormatString, pObject);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesTypeEncode2` (ord=1271 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNdrMesTypeEncode2 = void(CBNT_WINAPI*)(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeEncode2, LoadError> ResolveNdrMesTypeEncode2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeEncode2>(s_cache, ModuleName, "NdrMesTypeEncode2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeEncode2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeEncode2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pPicklingInfo, pStubDesc, pFormatString, pObject);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1272 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesTypeEncode3 = void(CBNT_WINAPI*)(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object);
[[nodiscard]] inline std::expected<TFnNdrMesTypeEncode3, LoadError> ResolveNdrMesTypeEncode3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeEncode3>(s_cache, ModuleName, "NdrMesTypeEncode3");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeEncode3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object) noexcept
{
    const auto fn = ResolveNdrMesTypeEncode3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, picklingInfo, proxyInfo, arrTypeOffset, typeIndex, object);
    return {};
}
/// @brief Dynamic wrapper for `NdrMesTypeFree2` (ord=1273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNdrMesTypeFree2 = void(CBNT_WINAPI*)(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject);
[[nodiscard]] inline std::expected<TFnNdrMesTypeFree2, LoadError> ResolveNdrMesTypeFree2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeFree2>(s_cache, ModuleName, "NdrMesTypeFree2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeFree2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject) noexcept
{
    const auto fn = ResolveNdrMesTypeFree2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, pPicklingInfo, pStubDesc, pFormatString, pObject);
    return {};
}
/// @brief Official Win11 SDK um/Midles.h NDR64 API. (ord=1274 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrMesTypeFree3 = void(CBNT_WINAPI*)(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object);
[[nodiscard]] inline std::expected<TFnNdrMesTypeFree3, LoadError> ResolveNdrMesTypeFree3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrMesTypeFree3>(s_cache, ModuleName, "NdrMesTypeFree3");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrMesTypeFree3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object) noexcept
{
    const auto fn = ResolveNdrMesTypeFree3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, picklingInfo, proxyInfo, arrTypeOffset, typeIndex, object);
    return {};
}
/// @brief Dynamic wrapper for `NdrNonConformantStringBufferSize` (ord=1275 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNonConformantStringBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonConformantStringBufferSize, LoadError> ResolveNdrNonConformantStringBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonConformantStringBufferSize>(s_cache, ModuleName, "NdrNonConformantStringBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrNonConformantStringBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonConformantStringBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrNonConformantStringMarshall` (ord=1276 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNonConformantStringMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonConformantStringMarshall, LoadError> ResolveNdrNonConformantStringMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonConformantStringMarshall>(s_cache, ModuleName, "NdrNonConformantStringMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNonConformantStringMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonConformantStringMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrNonConformantStringMemorySize` (ord=1277 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrNonConformantStringMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonConformantStringMemorySize, LoadError> ResolveNdrNonConformantStringMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonConformantStringMemorySize>(s_cache, ModuleName, "NdrNonConformantStringMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrNonConformantStringMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonConformantStringMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrNonConformantStringUnmarshall` (ord=1278 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrNonConformantStringUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrNonConformantStringUnmarshall, LoadError> ResolveNdrNonConformantStringUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonConformantStringUnmarshall>(s_cache, ModuleName, "NdrNonConformantStringUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNonConformantStringUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrNonConformantStringUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrNonEncapsulatedUnionBufferSize` (ord=1279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNonEncapsulatedUnionBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonEncapsulatedUnionBufferSize, LoadError> ResolveNdrNonEncapsulatedUnionBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonEncapsulatedUnionBufferSize>(s_cache, ModuleName, "NdrNonEncapsulatedUnionBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrNonEncapsulatedUnionBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonEncapsulatedUnionBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrNonEncapsulatedUnionFree` (ord=1280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNonEncapsulatedUnionFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonEncapsulatedUnionFree, LoadError> ResolveNdrNonEncapsulatedUnionFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonEncapsulatedUnionFree>(s_cache, ModuleName, "NdrNonEncapsulatedUnionFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrNonEncapsulatedUnionFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonEncapsulatedUnionFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrNonEncapsulatedUnionMarshall` (ord=1281 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNonEncapsulatedUnionMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonEncapsulatedUnionMarshall, LoadError> ResolveNdrNonEncapsulatedUnionMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonEncapsulatedUnionMarshall>(s_cache, ModuleName, "NdrNonEncapsulatedUnionMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNonEncapsulatedUnionMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonEncapsulatedUnionMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrNonEncapsulatedUnionMemorySize` (ord=1282 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrNonEncapsulatedUnionMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrNonEncapsulatedUnionMemorySize, LoadError> ResolveNdrNonEncapsulatedUnionMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonEncapsulatedUnionMemorySize>(s_cache, ModuleName, "NdrNonEncapsulatedUnionMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrNonEncapsulatedUnionMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrNonEncapsulatedUnionMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrNonEncapsulatedUnionUnmarshall` (ord=1283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrNonEncapsulatedUnionUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrNonEncapsulatedUnionUnmarshall, LoadError> ResolveNdrNonEncapsulatedUnionUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNonEncapsulatedUnionUnmarshall>(s_cache, ModuleName, "NdrNonEncapsulatedUnionUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNonEncapsulatedUnionUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrNonEncapsulatedUnionUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrNsGetBuffer` (ord=1284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNsGetBuffer = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint32_t bufferLength, void* handle);
[[nodiscard]] inline std::expected<TFnNdrNsGetBuffer, LoadError> ResolveNdrNsGetBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNsGetBuffer>(s_cache, ModuleName, "NdrNsGetBuffer");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNsGetBuffer(void* pStubMsg, std::uint32_t bufferLength, void* handle) noexcept
{
    const auto fn = ResolveNdrNsGetBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, bufferLength, handle);
}
/// @brief Dynamic wrapper for `NdrNsSendReceive` (ord=1285 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrNsSendReceive = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pBufferEnd, void* pAutoHandle);
[[nodiscard]] inline std::expected<TFnNdrNsSendReceive, LoadError> ResolveNdrNsSendReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrNsSendReceive>(s_cache, ModuleName, "NdrNsSendReceive");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrNsSendReceive(void* pStubMsg, std::uint8_t* pBufferEnd, void* pAutoHandle) noexcept
{
    const auto fn = ResolveNdrNsSendReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pBufferEnd, pAutoHandle);
}
/// @brief Dynamic wrapper for `NdrOleAllocate` (ord=1286 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrOleAllocate = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnNdrOleAllocate, LoadError> ResolveNdrOleAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrOleAllocate>(s_cache, ModuleName, "NdrOleAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrOleAllocate(std::size_t size) noexcept
{
    const auto fn = ResolveNdrOleAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `NdrOleFree` (ord=1287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrOleFree = void(CBNT_WINAPI*)(void* nodeToFree);
[[nodiscard]] inline std::expected<TFnNdrOleFree, LoadError> ResolveNdrOleFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrOleFree>(s_cache, ModuleName, "NdrOleFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrOleFree(void* nodeToFree) noexcept
{
    const auto fn = ResolveNdrOleFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(nodeToFree);
    return {};
}
/// @brief Dynamic wrapper for `NdrOutInit` (ord=1288 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrOutInit = void(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat, void** ppMemory);
[[nodiscard]] inline std::expected<TFnNdrOutInit, LoadError> ResolveNdrOutInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrOutInit>(s_cache, ModuleName, "NdrOutInit");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrOutInit(void* pStubMsg, const std::uint8_t* pFormat, void** ppMemory) noexcept
{
    const auto fn = ResolveNdrOutInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pFormat, ppMemory);
    return {};
}
/// @brief Dynamic wrapper for `NdrPartialIgnoreClientBufferSize` (ord=1289 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrPartialIgnoreClientBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, void* pMemory);
[[nodiscard]] inline std::expected<TFnNdrPartialIgnoreClientBufferSize, LoadError> ResolveNdrPartialIgnoreClientBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPartialIgnoreClientBufferSize>(s_cache, ModuleName, "NdrPartialIgnoreClientBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPartialIgnoreClientBufferSize(void* pStubMsg, void* pMemory) noexcept
{
    const auto fn = ResolveNdrPartialIgnoreClientBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory);
    return {};
}
/// @brief Dynamic wrapper for `NdrPartialIgnoreClientMarshall` (ord=1290 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrPartialIgnoreClientMarshall = void(CBNT_WINAPI*)(void* pStubMsg, void* pMemory);
[[nodiscard]] inline std::expected<TFnNdrPartialIgnoreClientMarshall, LoadError> ResolveNdrPartialIgnoreClientMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPartialIgnoreClientMarshall>(s_cache, ModuleName, "NdrPartialIgnoreClientMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPartialIgnoreClientMarshall(void* pStubMsg, void* pMemory) noexcept
{
    const auto fn = ResolveNdrPartialIgnoreClientMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory);
    return {};
}
/// @brief Dynamic wrapper for `NdrPartialIgnoreServerInitialize` (ord=1291 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrPartialIgnoreServerInitialize = void(CBNT_WINAPI*)(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrPartialIgnoreServerInitialize, LoadError> ResolveNdrPartialIgnoreServerInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPartialIgnoreServerInitialize>(s_cache, ModuleName, "NdrPartialIgnoreServerInitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPartialIgnoreServerInitialize(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrPartialIgnoreServerInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, ppMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrPartialIgnoreServerUnmarshall` (ord=1292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrPartialIgnoreServerUnmarshall = void(CBNT_WINAPI*)(void* pStubMsg, void** ppMemory);
[[nodiscard]] inline std::expected<TFnNdrPartialIgnoreServerUnmarshall, LoadError> ResolveNdrPartialIgnoreServerUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPartialIgnoreServerUnmarshall>(s_cache, ModuleName, "NdrPartialIgnoreServerUnmarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPartialIgnoreServerUnmarshall(void* pStubMsg, void** ppMemory) noexcept
{
    const auto fn = ResolveNdrPartialIgnoreServerUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, ppMemory);
    return {};
}
/// @brief Dynamic wrapper for `NdrPointerBufferSize` (ord=1293 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrPointerBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrPointerBufferSize, LoadError> ResolveNdrPointerBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPointerBufferSize>(s_cache, ModuleName, "NdrPointerBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrPointerBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrPointerFree` (ord=1294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrPointerFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrPointerFree, LoadError> ResolveNdrPointerFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPointerFree>(s_cache, ModuleName, "NdrPointerFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrPointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrPointerFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrPointerMarshall` (ord=1295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrPointerMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrPointerMarshall, LoadError> ResolveNdrPointerMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPointerMarshall>(s_cache, ModuleName, "NdrPointerMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrPointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrPointerMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrPointerMemorySize` (ord=1296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrPointerMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrPointerMemorySize, LoadError> ResolveNdrPointerMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPointerMemorySize>(s_cache, ModuleName, "NdrPointerMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrPointerMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrPointerMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrPointerUnmarshall` (ord=1297 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrPointerUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrPointerUnmarshall, LoadError> ResolveNdrPointerUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrPointerUnmarshall>(s_cache, ModuleName, "NdrPointerUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrPointerUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrPointerUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrProxyErrorHandler` (ord=1298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrProxyErrorHandler = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwExceptionCode);
[[nodiscard]] inline std::expected<TFnNdrProxyErrorHandler, LoadError> ResolveNdrProxyErrorHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyErrorHandler>(s_cache, ModuleName, "NdrProxyErrorHandler");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrProxyErrorHandler(std::uint32_t dwExceptionCode) noexcept
{
    const auto fn = ResolveNdrProxyErrorHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwExceptionCode);
}
/// @brief Dynamic wrapper for `NdrProxyFreeBuffer` (ord=1299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrProxyFreeBuffer = void(CBNT_WINAPI*)(void* targetObject, void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrProxyFreeBuffer, LoadError> ResolveNdrProxyFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyFreeBuffer>(s_cache, ModuleName, "NdrProxyFreeBuffer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyFreeBuffer(void* targetObject, void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrProxyFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetObject, pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrProxyGetBuffer` (ord=1300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrProxyGetBuffer = void(CBNT_WINAPI*)(void* objectContext, void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrProxyGetBuffer, LoadError> ResolveNdrProxyGetBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyGetBuffer>(s_cache, ModuleName, "NdrProxyGetBuffer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyGetBuffer(void* objectContext, void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrProxyGetBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrProxyInitialize` (ord=1301 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNdrProxyInitialize = void(CBNT_WINAPI*)(void* objectContext, void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum);
[[nodiscard]] inline std::expected<TFnNdrProxyInitialize, LoadError> ResolveNdrProxyInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyInitialize>(s_cache, ModuleName, "NdrProxyInitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyInitialize(void* objectContext, void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum) noexcept
{
    const auto fn = ResolveNdrProxyInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, pRpcMsg, pStubMsg, pStubDescriptor, procNum);
    return {};
}
/// @brief Dynamic wrapper for `NdrProxySendReceive` (ord=1302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrProxySendReceive = void(CBNT_WINAPI*)(void* context, void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrProxySendReceive, LoadError> ResolveNdrProxySendReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxySendReceive>(s_cache, ModuleName, "NdrProxySendReceive");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxySendReceive(void* context, void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrProxySendReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrRangeUnmarshall` (ord=1303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrRangeUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrRangeUnmarshall, LoadError> ResolveNdrRangeUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRangeUnmarshall>(s_cache, ModuleName, "NdrRangeUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrRangeUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrRangeUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrRpcSmClientAllocate` (ord=1304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSmClientAllocate = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnNdrRpcSmClientAllocate, LoadError> ResolveNdrRpcSmClientAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSmClientAllocate>(s_cache, ModuleName, "NdrRpcSmClientAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrRpcSmClientAllocate(std::size_t size) noexcept
{
    const auto fn = ResolveNdrRpcSmClientAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `NdrRpcSmClientFree` (ord=1305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSmClientFree = void(CBNT_WINAPI*)(void* nodeToFree);
[[nodiscard]] inline std::expected<TFnNdrRpcSmClientFree, LoadError> ResolveNdrRpcSmClientFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSmClientFree>(s_cache, ModuleName, "NdrRpcSmClientFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrRpcSmClientFree(void* nodeToFree) noexcept
{
    const auto fn = ResolveNdrRpcSmClientFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(nodeToFree);
    return {};
}
/// @brief Dynamic wrapper for `NdrRpcSmSetClientToOsf` (ord=1306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSmSetClientToOsf = void(CBNT_WINAPI*)(void* pMessage);
[[nodiscard]] inline std::expected<TFnNdrRpcSmSetClientToOsf, LoadError> ResolveNdrRpcSmSetClientToOsf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSmSetClientToOsf>(s_cache, ModuleName, "NdrRpcSmSetClientToOsf");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrRpcSmSetClientToOsf(void* pMessage) noexcept
{
    const auto fn = ResolveNdrRpcSmSetClientToOsf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pMessage);
    return {};
}
/// @brief Dynamic wrapper for `NdrRpcSsDefaultAllocate` (ord=1307 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSsDefaultAllocate = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnNdrRpcSsDefaultAllocate, LoadError> ResolveNdrRpcSsDefaultAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSsDefaultAllocate>(s_cache, ModuleName, "NdrRpcSsDefaultAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrRpcSsDefaultAllocate(std::size_t size) noexcept
{
    const auto fn = ResolveNdrRpcSsDefaultAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `NdrRpcSsDefaultFree` (ord=1308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSsDefaultFree = void(CBNT_WINAPI*)(void* nodeToFree);
[[nodiscard]] inline std::expected<TFnNdrRpcSsDefaultFree, LoadError> ResolveNdrRpcSsDefaultFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSsDefaultFree>(s_cache, ModuleName, "NdrRpcSsDefaultFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrRpcSsDefaultFree(void* nodeToFree) noexcept
{
    const auto fn = ResolveNdrRpcSsDefaultFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(nodeToFree);
    return {};
}
/// @brief Dynamic wrapper for `NdrRpcSsDisableAllocate` (ord=1309 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSsDisableAllocate = void(CBNT_WINAPI*)(void* pMessage);
[[nodiscard]] inline std::expected<TFnNdrRpcSsDisableAllocate, LoadError> ResolveNdrRpcSsDisableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSsDisableAllocate>(s_cache, ModuleName, "NdrRpcSsDisableAllocate");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrRpcSsDisableAllocate(void* pMessage) noexcept
{
    const auto fn = ResolveNdrRpcSsDisableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pMessage);
    return {};
}
/// @brief Dynamic wrapper for `NdrRpcSsEnableAllocate` (ord=1310 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrRpcSsEnableAllocate = void(CBNT_WINAPI*)(void* pMessage);
[[nodiscard]] inline std::expected<TFnNdrRpcSsEnableAllocate, LoadError> ResolveNdrRpcSsEnableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrRpcSsEnableAllocate>(s_cache, ModuleName, "NdrRpcSsEnableAllocate");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrRpcSsEnableAllocate(void* pMessage) noexcept
{
    const auto fn = ResolveNdrRpcSsEnableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pMessage);
    return {};
}
/// @brief Dynamic wrapper for `NdrSendReceive` (ord=1311 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrSendReceive = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pBufferEnd);
[[nodiscard]] inline std::expected<TFnNdrSendReceive, LoadError> ResolveNdrSendReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSendReceive>(s_cache, ModuleName, "NdrSendReceive");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrSendReceive(void* pStubMsg, std::uint8_t* pBufferEnd) noexcept
{
    const auto fn = ResolveNdrSendReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pBufferEnd);
}
/// @brief Dynamic wrapper for `NdrServerCall2` (ord=1312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrServerCall2 = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdrServerCall2, LoadError> ResolveNdrServerCall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerCall2>(s_cache, ModuleName, "NdrServerCall2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerCall2(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdrServerCall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerCallAll` (ord=1313 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrServerCallAll = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdrServerCallAll, LoadError> ResolveNdrServerCallAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerCallAll>(s_cache, ModuleName, "NdrServerCallAll");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerCallAll(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdrServerCallAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerCallNdr64` (ord=1314 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrServerCallNdr64 = void(CBNT_WINAPI*)(void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdrServerCallNdr64, LoadError> ResolveNdrServerCallNdr64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerCallNdr64>(s_cache, ModuleName, "NdrServerCallNdr64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerCallNdr64(void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdrServerCallNdr64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerContextMarshall` (ord=1315 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrServerContextMarshall = void(CBNT_WINAPI*)(void* pStubMsg, void* contextHandle, void* rundownRoutine);
[[nodiscard]] inline std::expected<TFnNdrServerContextMarshall, LoadError> ResolveNdrServerContextMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerContextMarshall>(s_cache, ModuleName, "NdrServerContextMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerContextMarshall(void* pStubMsg, void* contextHandle, void* rundownRoutine) noexcept
{
    const auto fn = ResolveNdrServerContextMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, contextHandle, rundownRoutine);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerContextNewMarshall` (ord=1316 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrServerContextNewMarshall = void(CBNT_WINAPI*)(void* pStubMsg, void* contextHandle, void* rundownRoutine, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrServerContextNewMarshall, LoadError> ResolveNdrServerContextNewMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerContextNewMarshall>(s_cache, ModuleName, "NdrServerContextNewMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerContextNewMarshall(void* pStubMsg, void* contextHandle, void* rundownRoutine, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrServerContextNewMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, contextHandle, rundownRoutine, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerContextNewUnmarshall` (ord=1317 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrServerContextNewUnmarshall = void*(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrServerContextNewUnmarshall, LoadError> ResolveNdrServerContextNewUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerContextNewUnmarshall>(s_cache, ModuleName, "NdrServerContextNewUnmarshall");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrServerContextNewUnmarshall(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrServerContextNewUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrServerContextUnmarshall` (ord=1318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNdrServerContextUnmarshall = void*(CBNT_WINAPI*)(void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrServerContextUnmarshall, LoadError> ResolveNdrServerContextUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerContextUnmarshall>(s_cache, ModuleName, "NdrServerContextUnmarshall");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeNdrServerContextUnmarshall(void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrServerContextUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg);
}
/// @brief Dynamic wrapper for `NdrServerInitialize` (ord=1319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrServerInitialize = std::uint8_t*(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor);
[[nodiscard]] inline std::expected<TFnNdrServerInitialize, LoadError> ResolveNdrServerInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerInitialize>(s_cache, ModuleName, "NdrServerInitialize");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrServerInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor) noexcept
{
    const auto fn = ResolveNdrServerInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRpcMsg, pStubMsg, pStubDescriptor);
}
/// @brief Dynamic wrapper for `NdrServerInitializeMarshall` (ord=1320 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrServerInitializeMarshall = void(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrServerInitializeMarshall, LoadError> ResolveNdrServerInitializeMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerInitializeMarshall>(s_cache, ModuleName, "NdrServerInitializeMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerInitializeMarshall(void* pRpcMsg, void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrServerInitializeMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg, pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerInitializeNew` (ord=1321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrServerInitializeNew = std::uint8_t*(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor);
[[nodiscard]] inline std::expected<TFnNdrServerInitializeNew, LoadError> ResolveNdrServerInitializeNew() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerInitializeNew>(s_cache, ModuleName, "NdrServerInitializeNew");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrServerInitializeNew(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor) noexcept
{
    const auto fn = ResolveNdrServerInitializeNew();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRpcMsg, pStubMsg, pStubDescriptor);
}
/// @brief Dynamic wrapper for `NdrServerInitializePartial` (ord=1322 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrServerInitializePartial = void(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t requestedBufferSize);
[[nodiscard]] inline std::expected<TFnNdrServerInitializePartial, LoadError> ResolveNdrServerInitializePartial() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerInitializePartial>(s_cache, ModuleName, "NdrServerInitializePartial");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrServerInitializePartial(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t requestedBufferSize) noexcept
{
    const auto fn = ResolveNdrServerInitializePartial();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg, pStubMsg, pStubDescriptor, requestedBufferSize);
    return {};
}
/// @brief Dynamic wrapper for `NdrServerInitializeUnmarshall` (ord=1323 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrServerInitializeUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, void* pStubDescriptor, void* pRpcMsg);
[[nodiscard]] inline std::expected<TFnNdrServerInitializeUnmarshall, LoadError> ResolveNdrServerInitializeUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrServerInitializeUnmarshall>(s_cache, ModuleName, "NdrServerInitializeUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrServerInitializeUnmarshall(void* pStubMsg, void* pStubDescriptor, void* pRpcMsg) noexcept
{
    const auto fn = ResolveNdrServerInitializeUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pStubDescriptor, pRpcMsg);
}
/// @brief Dynamic wrapper for `NdrSimpleStructBufferSize` (ord=1324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrSimpleStructBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrSimpleStructBufferSize, LoadError> ResolveNdrSimpleStructBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleStructBufferSize>(s_cache, ModuleName, "NdrSimpleStructBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrSimpleStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrSimpleStructBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrSimpleStructFree` (ord=1325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrSimpleStructFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrSimpleStructFree, LoadError> ResolveNdrSimpleStructFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleStructFree>(s_cache, ModuleName, "NdrSimpleStructFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrSimpleStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrSimpleStructFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrSimpleStructMarshall` (ord=1326 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrSimpleStructMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrSimpleStructMarshall, LoadError> ResolveNdrSimpleStructMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleStructMarshall>(s_cache, ModuleName, "NdrSimpleStructMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrSimpleStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrSimpleStructMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrSimpleStructMemorySize` (ord=1327 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrSimpleStructMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrSimpleStructMemorySize, LoadError> ResolveNdrSimpleStructMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleStructMemorySize>(s_cache, ModuleName, "NdrSimpleStructMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrSimpleStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrSimpleStructMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrSimpleStructUnmarshall` (ord=1328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrSimpleStructUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrSimpleStructUnmarshall, LoadError> ResolveNdrSimpleStructUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleStructUnmarshall>(s_cache, ModuleName, "NdrSimpleStructUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrSimpleStructUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrSimpleStructUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrSimpleTypeMarshall` (ord=1329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrSimpleTypeMarshall = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar);
[[nodiscard]] inline std::expected<TFnNdrSimpleTypeMarshall, LoadError> ResolveNdrSimpleTypeMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleTypeMarshall>(s_cache, ModuleName, "NdrSimpleTypeMarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrSimpleTypeMarshall(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar) noexcept
{
    const auto fn = ResolveNdrSimpleTypeMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, formatChar);
    return {};
}
/// @brief Dynamic wrapper for `NdrSimpleTypeUnmarshall` (ord=1330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrSimpleTypeUnmarshall = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar);
[[nodiscard]] inline std::expected<TFnNdrSimpleTypeUnmarshall, LoadError> ResolveNdrSimpleTypeUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrSimpleTypeUnmarshall>(s_cache, ModuleName, "NdrSimpleTypeUnmarshall");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrSimpleTypeUnmarshall(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar) noexcept
{
    const auto fn = ResolveNdrSimpleTypeUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, formatChar);
    return {};
}
/// @brief Dynamic wrapper for `NdrStubCall2` (ord=1331 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrStubCall2 = std::int32_t(CBNT_WINAPI*)(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase);
[[nodiscard]] inline std::expected<TFnNdrStubCall2, LoadError> ResolveNdrStubCall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubCall2>(s_cache, ModuleName, "NdrStubCall2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrStubCall2(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase) noexcept
{
    const auto fn = ResolveNdrStubCall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pThis, pChannel, pRpcMsg, pdwStubPhase);
}
/// @brief Dynamic wrapper for `NdrStubCall3` (ord=1332 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrStubCall3 = std::int32_t(CBNT_WINAPI*)(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase);
[[nodiscard]] inline std::expected<TFnNdrStubCall3, LoadError> ResolveNdrStubCall3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubCall3>(s_cache, ModuleName, "NdrStubCall3");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrStubCall3(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase) noexcept
{
    const auto fn = ResolveNdrStubCall3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pThis, pChannel, pRpcMsg, pdwStubPhase);
}
/// @brief Dynamic wrapper for `NdrStubForwardingFunction` (ord=1333 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNdrStubForwardingFunction = void(CBNT_WINAPI*)(void* context, void* pChannel, void* pmsg, std::uint32_t* pdwStubPhase);
[[nodiscard]] inline std::expected<TFnNdrStubForwardingFunction, LoadError> ResolveNdrStubForwardingFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubForwardingFunction>(s_cache, ModuleName, "NdrStubForwardingFunction");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrStubForwardingFunction(void* context, void* pChannel, void* pmsg, std::uint32_t* pdwStubPhase) noexcept
{
    const auto fn = ResolveNdrStubForwardingFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, pChannel, pmsg, pdwStubPhase);
    return {};
}
/// @brief Dynamic wrapper for `NdrStubGetBuffer` (ord=1334 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrStubGetBuffer = void(CBNT_WINAPI*)(void* objectContext, void* pRpcChannelBuffer, void* pStubMsg);
[[nodiscard]] inline std::expected<TFnNdrStubGetBuffer, LoadError> ResolveNdrStubGetBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubGetBuffer>(s_cache, ModuleName, "NdrStubGetBuffer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrStubGetBuffer(void* objectContext, void* pRpcChannelBuffer, void* pStubMsg) noexcept
{
    const auto fn = ResolveNdrStubGetBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, pRpcChannelBuffer, pStubMsg);
    return {};
}
/// @brief Dynamic wrapper for `NdrStubInitialize` (ord=1335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrStubInitialize = void(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, void* pRpcChannelBuffer);
[[nodiscard]] inline std::expected<TFnNdrStubInitialize, LoadError> ResolveNdrStubInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubInitialize>(s_cache, ModuleName, "NdrStubInitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrStubInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, void* pRpcChannelBuffer) noexcept
{
    const auto fn = ResolveNdrStubInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRpcMsg, pStubMsg, pStubDescriptor, pRpcChannelBuffer);
    return {};
}
/// @brief Dynamic wrapper for `NdrStubInitializeMarshall` (ord=1336 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnNdrStubInitializeMarshall = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnNdrStubInitializeMarshall, LoadError> ResolveNdrStubInitializeMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrStubInitializeMarshall>(s_cache, ModuleName, "NdrStubInitializeMarshall");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNdrStubInitializeMarshall(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveNdrStubInitializeMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `NdrTypeFlags` (ord=1337 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveNdrTypeFlagsData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "NdrTypeFlags");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveNdrTypeFlagsAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "NdrTypeFlags");
}
/// @brief Dynamic wrapper for `NdrTypeFree` (ord=1338 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrTypeFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrTypeFree, LoadError> ResolveNdrTypeFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrTypeFree>(s_cache, ModuleName, "NdrTypeFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrTypeFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrTypeFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrTypeMarshall` (ord=1339 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrTypeMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrTypeMarshall, LoadError> ResolveNdrTypeMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrTypeMarshall>(s_cache, ModuleName, "NdrTypeMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrTypeMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrTypeMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrTypeSize` (ord=1340 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrTypeSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrTypeSize, LoadError> ResolveNdrTypeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrTypeSize>(s_cache, ModuleName, "NdrTypeSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrTypeSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrTypeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrTypeUnmarshall` (ord=1341 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNdrTypeUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrTypeUnmarshall, LoadError> ResolveNdrTypeUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrTypeUnmarshall>(s_cache, ModuleName, "NdrTypeUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrTypeUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrTypeUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrUnmarshallBasetypeInline` (ord=1342 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrUnmarshallBasetypeInline = std::uintptr_t(CBNT_WINAPI*)(void* pStubMsg, std::uint32_t* outValue, std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnNdrUnmarshallBasetypeInline, LoadError> ResolveNdrUnmarshallBasetypeInline() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUnmarshallBasetypeInline>(s_cache, ModuleName, "NdrUnmarshallBasetypeInline");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNdrUnmarshallBasetypeInline(void* pStubMsg, std::uint32_t* outValue, std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveNdrUnmarshallBasetypeInline();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, outValue, byteValue);
}
/// @brief Dynamic wrapper for `NdrUserMarshalBufferSize` (ord=1343 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrUserMarshalBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalBufferSize, LoadError> ResolveNdrUserMarshalBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalBufferSize>(s_cache, ModuleName, "NdrUserMarshalBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrUserMarshalBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrUserMarshalBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrUserMarshalFree` (ord=1344 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrUserMarshalFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalFree, LoadError> ResolveNdrUserMarshalFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalFree>(s_cache, ModuleName, "NdrUserMarshalFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrUserMarshalFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrUserMarshalFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrUserMarshalMarshall` (ord=1345 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrUserMarshalMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalMarshall, LoadError> ResolveNdrUserMarshalMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalMarshall>(s_cache, ModuleName, "NdrUserMarshalMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrUserMarshalMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrUserMarshalMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrUserMarshalMemorySize` (ord=1346 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnNdrUserMarshalMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalMemorySize, LoadError> ResolveNdrUserMarshalMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalMemorySize>(s_cache, ModuleName, "NdrUserMarshalMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrUserMarshalMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrUserMarshalMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrUserMarshalSimpleTypeConvert` (ord=1347 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrUserMarshalSimpleTypeConvert = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* pFlags, std::uint8_t* pBuffer, std::uint8_t formatChar);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalSimpleTypeConvert, LoadError> ResolveNdrUserMarshalSimpleTypeConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalSimpleTypeConvert>(s_cache, ModuleName, "NdrUserMarshalSimpleTypeConvert");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrUserMarshalSimpleTypeConvert(std::uint32_t* pFlags, std::uint8_t* pBuffer, std::uint8_t formatChar) noexcept
{
    const auto fn = ResolveNdrUserMarshalSimpleTypeConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pFlags, pBuffer, formatChar);
}
/// @brief Dynamic wrapper for `NdrUserMarshalUnmarshall` (ord=1348 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrUserMarshalUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrUserMarshalUnmarshall, LoadError> ResolveNdrUserMarshalUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrUserMarshalUnmarshall>(s_cache, ModuleName, "NdrUserMarshalUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrUserMarshalUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrUserMarshalUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrVaryingArrayBufferSize` (ord=1349 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrVaryingArrayBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrVaryingArrayBufferSize, LoadError> ResolveNdrVaryingArrayBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrVaryingArrayBufferSize>(s_cache, ModuleName, "NdrVaryingArrayBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrVaryingArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrVaryingArrayBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrVaryingArrayFree` (ord=1350 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrVaryingArrayFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrVaryingArrayFree, LoadError> ResolveNdrVaryingArrayFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrVaryingArrayFree>(s_cache, ModuleName, "NdrVaryingArrayFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrVaryingArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrVaryingArrayFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrVaryingArrayMarshall` (ord=1351 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrVaryingArrayMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrVaryingArrayMarshall, LoadError> ResolveNdrVaryingArrayMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrVaryingArrayMarshall>(s_cache, ModuleName, "NdrVaryingArrayMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrVaryingArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrVaryingArrayMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrVaryingArrayMemorySize` (ord=1352 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrVaryingArrayMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrVaryingArrayMemorySize, LoadError> ResolveNdrVaryingArrayMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrVaryingArrayMemorySize>(s_cache, ModuleName, "NdrVaryingArrayMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrVaryingArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrVaryingArrayMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrVaryingArrayUnmarshall` (ord=1353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrVaryingArrayUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrVaryingArrayUnmarshall, LoadError> ResolveNdrVaryingArrayUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrVaryingArrayUnmarshall>(s_cache, ModuleName, "NdrVaryingArrayUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrVaryingArrayUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrVaryingArrayUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Dynamic wrapper for `NdrXmitOrRepAsBufferSize` (ord=1354 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrXmitOrRepAsBufferSize = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrXmitOrRepAsBufferSize, LoadError> ResolveNdrXmitOrRepAsBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrXmitOrRepAsBufferSize>(s_cache, ModuleName, "NdrXmitOrRepAsBufferSize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrXmitOrRepAsBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrXmitOrRepAsBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrXmitOrRepAsFree` (ord=1355 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrXmitOrRepAsFree = void(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrXmitOrRepAsFree, LoadError> ResolveNdrXmitOrRepAsFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrXmitOrRepAsFree>(s_cache, ModuleName, "NdrXmitOrRepAsFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrXmitOrRepAsFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrXmitOrRepAsFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pStubMsg, pMemory, pFormat);
    return {};
}
/// @brief Dynamic wrapper for `NdrXmitOrRepAsMarshall` (ord=1356 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNdrXmitOrRepAsMarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrXmitOrRepAsMarshall, LoadError> ResolveNdrXmitOrRepAsMarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrXmitOrRepAsMarshall>(s_cache, ModuleName, "NdrXmitOrRepAsMarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrXmitOrRepAsMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrXmitOrRepAsMarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrXmitOrRepAsMemorySize` (ord=1357 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNdrXmitOrRepAsMemorySize = std::uint32_t(CBNT_WINAPI*)(void* pStubMsg, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrXmitOrRepAsMemorySize, LoadError> ResolveNdrXmitOrRepAsMemorySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrXmitOrRepAsMemorySize>(s_cache, ModuleName, "NdrXmitOrRepAsMemorySize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrXmitOrRepAsMemorySize(void* pStubMsg, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrXmitOrRepAsMemorySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pFormat);
}
/// @brief Dynamic wrapper for `NdrXmitOrRepAsUnmarshall` (ord=1358 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNdrXmitOrRepAsUnmarshall = std::uint8_t*(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc);
[[nodiscard]] inline std::expected<TFnNdrXmitOrRepAsUnmarshall, LoadError> ResolveNdrXmitOrRepAsUnmarshall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrXmitOrRepAsUnmarshall>(s_cache, ModuleName, "NdrXmitOrRepAsUnmarshall");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeNdrXmitOrRepAsUnmarshall(void* pStubMsg, std::uint8_t** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc) noexcept
{
    const auto fn = ResolveNdrXmitOrRepAsUnmarshall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, ppMemory, pFormat, fMustAlloc);
}
/// @brief Binary-audited x64 `rpcrt4!NdrpClientCall2` (`rcx`, `rdx`, `r8`, `r9b` -> CLIENT_CALL_RETURN). (ord=1016 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrpClientCall2 = std::intptr_t(CBNT_WINAPI*)(const void* stubDescriptor, const std::uint8_t* format, std::uint8_t* startOfStack, std::uint8_t useOldWay);
[[nodiscard]] inline std::expected<TFnNdrpClientCall2, LoadError> ResolveNdrpClientCall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpClientCall2>(s_cache, ModuleName, "NdrpClientCall2");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeNdrpClientCall2(const void* stubDescriptor, const std::uint8_t* format, std::uint8_t* startOfStack, std::uint8_t useOldWay) noexcept
{
    const auto fn = ResolveNdrpClientCall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubDescriptor, format, startOfStack, useOldWay);
}
/// @brief Dynamic wrapper for `NdrpCreateProxy` (ord=1359 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNdrpCreateProxy = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnNdrpCreateProxy, LoadError> ResolveNdrpCreateProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpCreateProxy>(s_cache, ModuleName, "NdrpCreateProxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpCreateProxy(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveNdrpCreateProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4);
}
/// @brief Dynamic wrapper for `NdrpCreateStub` (ord=1360 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrpCreateStub = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnNdrpCreateStub, LoadError> ResolveNdrpCreateStub() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpCreateStub>(s_cache, ModuleName, "NdrpCreateStub");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpCreateStub(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveNdrpCreateStub();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `NdrpGetProcFormatString` (ord=1361 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnNdrpGetProcFormatString = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint16_t codeUnit, std::uintptr_t contextValue4, std::uintptr_t contextValue5);
[[nodiscard]] inline std::expected<TFnNdrpGetProcFormatString, LoadError> ResolveNdrpGetProcFormatString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpGetProcFormatString>(s_cache, ModuleName, "NdrpGetProcFormatString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpGetProcFormatString(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint16_t codeUnit, std::uintptr_t contextValue4, std::uintptr_t contextValue5) noexcept
{
    const auto fn = ResolveNdrpGetProcFormatString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, codeUnit, contextValue4, contextValue5);
}
/// @brief Dynamic wrapper for `NdrpGetTypeFormatString` (ord=1362 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrpGetTypeFormatString = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnNdrpGetTypeFormatString, LoadError> ResolveNdrpGetTypeFormatString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpGetTypeFormatString>(s_cache, ModuleName, "NdrpGetTypeFormatString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpGetTypeFormatString(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveNdrpGetTypeFormatString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `NdrpGetTypeGenCookie` (ord=1363 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNdrpGetTypeGenCookie = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnNdrpGetTypeGenCookie, LoadError> ResolveNdrpGetTypeGenCookie() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpGetTypeGenCookie>(s_cache, ModuleName, "NdrpGetTypeGenCookie");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpGetTypeGenCookie(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveNdrpGetTypeGenCookie();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `NdrpMemoryIncrement` (ord=1364 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrpMemoryIncrement = std::size_t(CBNT_WINAPI*)(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat);
[[nodiscard]] inline std::expected<TFnNdrpMemoryIncrement, LoadError> ResolveNdrpMemoryIncrement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpMemoryIncrement>(s_cache, ModuleName, "NdrpMemoryIncrement");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeNdrpMemoryIncrement(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat) noexcept
{
    const auto fn = ResolveNdrpMemoryIncrement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStubMsg, pMemory, pFormat);
}
/// @brief Dynamic wrapper for `NdrpReleaseTypeFormatString` (ord=1365 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNdrpReleaseTypeFormatString = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnNdrpReleaseTypeFormatString, LoadError> ResolveNdrpReleaseTypeFormatString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpReleaseTypeFormatString>(s_cache, ModuleName, "NdrpReleaseTypeFormatString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpReleaseTypeFormatString(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveNdrpReleaseTypeFormatString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `NdrpReleaseTypeGenCookie` (ord=1366 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNdrpReleaseTypeGenCookie = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnNdrpReleaseTypeGenCookie, LoadError> ResolveNdrpReleaseTypeGenCookie() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpReleaseTypeGenCookie>(s_cache, ModuleName, "NdrpReleaseTypeGenCookie");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpReleaseTypeGenCookie(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveNdrpReleaseTypeGenCookie();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `NdrpVarVtOfTypeDesc` (ord=1367 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNdrpVarVtOfTypeDesc = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnNdrpVarVtOfTypeDesc, LoadError> ResolveNdrpVarVtOfTypeDesc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpVarVtOfTypeDesc>(s_cache, ModuleName, "NdrpVarVtOfTypeDesc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrpVarVtOfTypeDesc(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveNdrpVarVtOfTypeDesc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `RpcAsyncAbortCall` (ord=1368 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcAsyncAbortCall = std::int32_t(CBNT_WINAPI*)(void* pAsync, std::uint32_t exceptionCode);
[[nodiscard]] inline std::expected<TFnRpcAsyncAbortCall, LoadError> ResolveRpcAsyncAbortCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncAbortCall>(s_cache, ModuleName, "RpcAsyncAbortCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncAbortCall(void* pAsync, std::uint32_t exceptionCode) noexcept
{
    const auto fn = ResolveRpcAsyncAbortCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, exceptionCode);
}
/// @brief Dynamic wrapper for `RpcAsyncCancelCall` (ord=1369 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcAsyncCancelCall = std::int32_t(CBNT_WINAPI*)(void* pAsync, std::int32_t fAbort);
[[nodiscard]] inline std::expected<TFnRpcAsyncCancelCall, LoadError> ResolveRpcAsyncCancelCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncCancelCall>(s_cache, ModuleName, "RpcAsyncCancelCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncCancelCall(void* pAsync, std::int32_t fAbort) noexcept
{
    const auto fn = ResolveRpcAsyncCancelCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, fAbort);
}
/// @brief Dynamic wrapper for `RpcAsyncCompleteCall` (ord=1370 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcAsyncCompleteCall = std::int32_t(CBNT_WINAPI*)(void* pAsync, void* reply);
[[nodiscard]] inline std::expected<TFnRpcAsyncCompleteCall, LoadError> ResolveRpcAsyncCompleteCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncCompleteCall>(s_cache, ModuleName, "RpcAsyncCompleteCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncCompleteCall(void* pAsync, void* reply) noexcept
{
    const auto fn = ResolveRpcAsyncCompleteCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, reply);
}
/// @brief Dynamic wrapper for `RpcAsyncGetCallStatus` (ord=1371 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcAsyncGetCallStatus = std::int32_t(CBNT_WINAPI*)(void* pAsync);
[[nodiscard]] inline std::expected<TFnRpcAsyncGetCallStatus, LoadError> ResolveRpcAsyncGetCallStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncGetCallStatus>(s_cache, ModuleName, "RpcAsyncGetCallStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncGetCallStatus(void* pAsync) noexcept
{
    const auto fn = ResolveRpcAsyncGetCallStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync);
}
/// @brief Dynamic wrapper for `RpcAsyncInitializeHandle` (ord=1372 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcAsyncInitializeHandle = std::int32_t(CBNT_WINAPI*)(void* pAsync, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnRpcAsyncInitializeHandle, LoadError> ResolveRpcAsyncInitializeHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncInitializeHandle>(s_cache, ModuleName, "RpcAsyncInitializeHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncInitializeHandle(void* pAsync, std::uint32_t size) noexcept
{
    const auto fn = ResolveRpcAsyncInitializeHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, size);
}
/// @brief Dynamic wrapper for `RpcAsyncRegisterInfo` (ord=1373 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcAsyncRegisterInfo = std::int32_t(CBNT_WINAPI*)(void* pAsync);
[[nodiscard]] inline std::expected<TFnRpcAsyncRegisterInfo, LoadError> ResolveRpcAsyncRegisterInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcAsyncRegisterInfo>(s_cache, ModuleName, "RpcAsyncRegisterInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcAsyncRegisterInfo(void* pAsync) noexcept
{
    const auto fn = ResolveRpcAsyncRegisterInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync);
}
/// @brief Dynamic wrapper for `RpcBindingBind` (ord=1374 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcBindingBind = std::int32_t(CBNT_WINAPI*)(void* pAsync, void* binding, void* ifSpec);
[[nodiscard]] inline std::expected<TFnRpcBindingBind, LoadError> ResolveRpcBindingBind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingBind>(s_cache, ModuleName, "RpcBindingBind");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingBind(void* pAsync, void* binding, void* ifSpec) noexcept
{
    const auto fn = ResolveRpcBindingBind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAsync, binding, ifSpec);
}
/// @brief Dynamic wrapper for `RpcBindingCopy` (ord=1375 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingCopy = std::int32_t(CBNT_WINAPI*)(void* sourceBinding, void* destinationBinding);
[[nodiscard]] inline std::expected<TFnRpcBindingCopy, LoadError> ResolveRpcBindingCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingCopy>(s_cache, ModuleName, "RpcBindingCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingCopy(void* sourceBinding, void* destinationBinding) noexcept
{
    const auto fn = ResolveRpcBindingCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceBinding, destinationBinding);
}
/// @brief Dynamic wrapper for `RpcBindingCreateA` (ord=1376 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcBindingCreateA = std::int32_t(CBNT_WINAPI*)(void* context, void* security, void* options, void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingCreateA, LoadError> ResolveRpcBindingCreateA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingCreateA>(s_cache, ModuleName, "RpcBindingCreateA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingCreateA(void* context, void* security, void* options, void* binding) noexcept
{
    const auto fn = ResolveRpcBindingCreateA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, security, options, binding);
}
/// @brief Dynamic wrapper for `RpcBindingCreateW` (ord=1377 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcBindingCreateW = std::int32_t(CBNT_WINAPI*)(void* context, void* security, void* options, void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingCreateW, LoadError> ResolveRpcBindingCreateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingCreateW>(s_cache, ModuleName, "RpcBindingCreateW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingCreateW(void* context, void* security, void* options, void* binding) noexcept
{
    const auto fn = ResolveRpcBindingCreateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, security, options, binding);
}
/// @brief Dynamic wrapper for `RpcBindingFree` (ord=1378 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcBindingFree = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingFree, LoadError> ResolveRpcBindingFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingFree>(s_cache, ModuleName, "RpcBindingFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingFree(void* binding) noexcept
{
    const auto fn = ResolveRpcBindingFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Dynamic wrapper for `RpcBindingFromStringBindingA` (ord=1379 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingFromStringBindingA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* stringBinding, void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingFromStringBindingA, LoadError> ResolveRpcBindingFromStringBindingA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingFromStringBindingA>(s_cache, ModuleName, "RpcBindingFromStringBindingA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingFromStringBindingA(std::uint8_t* stringBinding, void* binding) noexcept
{
    const auto fn = ResolveRpcBindingFromStringBindingA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringBinding, binding);
}
/// @brief Dynamic wrapper for `RpcBindingFromStringBindingW` (ord=1380 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingFromStringBindingW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* stringBinding, void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingFromStringBindingW, LoadError> ResolveRpcBindingFromStringBindingW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingFromStringBindingW>(s_cache, ModuleName, "RpcBindingFromStringBindingW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingFromStringBindingW(std::uint16_t* stringBinding, void* binding) noexcept
{
    const auto fn = ResolveRpcBindingFromStringBindingW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringBinding, binding);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthClientA` (ord=1381 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingInqAuthClientA = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthClientA, LoadError> ResolveRpcBindingInqAuthClientA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthClientA>(s_cache, ModuleName, "RpcBindingInqAuthClientA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthClientA(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthClientA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, privs, serverPrincName, authnLevel, authnSvc, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthClientExA` (ord=1382 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRpcBindingInqAuthClientExA = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* privs, std::uint8_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthClientExA, LoadError> ResolveRpcBindingInqAuthClientExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthClientExA>(s_cache, ModuleName, "RpcBindingInqAuthClientExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthClientExA(void* clientBinding, void* privs, std::uint8_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthClientExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, privs, serverPrincName, authnLevel, authnSvc, authzSvc, flags);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthClientExW` (ord=1383 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRpcBindingInqAuthClientExW = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* privs, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthClientExW, LoadError> ResolveRpcBindingInqAuthClientExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthClientExW>(s_cache, ModuleName, "RpcBindingInqAuthClientExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthClientExW(void* clientBinding, void* privs, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthClientExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, privs, serverPrincName, authnLevel, authnSvc, authzSvc, flags);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthClientW` (ord=1384 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingInqAuthClientW = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* privs, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthClientW, LoadError> ResolveRpcBindingInqAuthClientW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthClientW>(s_cache, ModuleName, "RpcBindingInqAuthClientW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthClientW(void* clientBinding, void* privs, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthClientW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, privs, serverPrincName, authnLevel, authnSvc, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthInfoA` (ord=1385 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingInqAuthInfoA = std::int32_t(CBNT_WINAPI*)(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthInfoA, LoadError> ResolveRpcBindingInqAuthInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthInfoA>(s_cache, ModuleName, "RpcBindingInqAuthInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthInfoA(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthInfoExA` (ord=1386 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnRpcBindingInqAuthInfoExA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthInfoExA, LoadError> ResolveRpcBindingInqAuthInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthInfoExA>(s_cache, ModuleName, "RpcBindingInqAuthInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthInfoExA(void* binding, std::uint8_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc, rpcQosVersion, securityQOS);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthInfoExW` (ord=1387 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnRpcBindingInqAuthInfoExW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthInfoExW, LoadError> ResolveRpcBindingInqAuthInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthInfoExW>(s_cache, ModuleName, "RpcBindingInqAuthInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthInfoExW(void* binding, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc, rpcQosVersion, securityQOS);
}
/// @brief Dynamic wrapper for `RpcBindingInqAuthInfoW` (ord=1388 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingInqAuthInfoW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingInqAuthInfoW, LoadError> ResolveRpcBindingInqAuthInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqAuthInfoW>(s_cache, ModuleName, "RpcBindingInqAuthInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqAuthInfoW(void* binding, std::uint16_t** serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingInqAuthInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingInqMaxCalls` (ord=1389 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingInqMaxCalls = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* maxCalls);
[[nodiscard]] inline std::expected<TFnRpcBindingInqMaxCalls, LoadError> ResolveRpcBindingInqMaxCalls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqMaxCalls>(s_cache, ModuleName, "RpcBindingInqMaxCalls");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqMaxCalls(void* binding, std::uint32_t* maxCalls) noexcept
{
    const auto fn = ResolveRpcBindingInqMaxCalls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, maxCalls);
}
/// @brief Dynamic wrapper for `RpcBindingInqObject` (ord=1390 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingInqObject = std::int32_t(CBNT_WINAPI*)(void* binding, GUID* objectUuid);
[[nodiscard]] inline std::expected<TFnRpcBindingInqObject, LoadError> ResolveRpcBindingInqObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqObject>(s_cache, ModuleName, "RpcBindingInqObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqObject(void* binding, GUID* objectUuid) noexcept
{
    const auto fn = ResolveRpcBindingInqObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, objectUuid);
}
/// @brief Dynamic wrapper for `RpcBindingInqOption` (ord=1391 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcBindingInqOption = std::int32_t(CBNT_WINAPI*)(void* hBinding, std::uint32_t option, std::uintptr_t* pOptionValue);
[[nodiscard]] inline std::expected<TFnRpcBindingInqOption, LoadError> ResolveRpcBindingInqOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingInqOption>(s_cache, ModuleName, "RpcBindingInqOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingInqOption(void* hBinding, std::uint32_t option, std::uintptr_t* pOptionValue) noexcept
{
    const auto fn = ResolveRpcBindingInqOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBinding, option, pOptionValue);
}
/// @brief Dynamic wrapper for `RpcBindingReset` (ord=1392 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcBindingReset = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingReset, LoadError> ResolveRpcBindingReset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingReset>(s_cache, ModuleName, "RpcBindingReset");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingReset(void* binding) noexcept
{
    const auto fn = ResolveRpcBindingReset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Dynamic wrapper for `RpcBindingServerFromClient` (ord=1393 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingServerFromClient = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* serverBinding);
[[nodiscard]] inline std::expected<TFnRpcBindingServerFromClient, LoadError> ResolveRpcBindingServerFromClient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingServerFromClient>(s_cache, ModuleName, "RpcBindingServerFromClient");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingServerFromClient(void* clientBinding, void* serverBinding) noexcept
{
    const auto fn = ResolveRpcBindingServerFromClient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, serverBinding);
}
/// @brief Dynamic wrapper for `RpcBindingSetAuthInfoA` (ord=1394 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingSetAuthInfoA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingSetAuthInfoA, LoadError> ResolveRpcBindingSetAuthInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetAuthInfoA>(s_cache, ModuleName, "RpcBindingSetAuthInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetAuthInfoA(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingSetAuthInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingSetAuthInfoExA` (ord=1395 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRpcBindingSetAuthInfoExA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQos);
[[nodiscard]] inline std::expected<TFnRpcBindingSetAuthInfoExA, LoadError> ResolveRpcBindingSetAuthInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetAuthInfoExA>(s_cache, ModuleName, "RpcBindingSetAuthInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetAuthInfoExA(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQos) noexcept
{
    const auto fn = ResolveRpcBindingSetAuthInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc, securityQos);
}
/// @brief Dynamic wrapper for `RpcBindingSetAuthInfoExW` (ord=1396 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRpcBindingSetAuthInfoExW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQOS);
[[nodiscard]] inline std::expected<TFnRpcBindingSetAuthInfoExW, LoadError> ResolveRpcBindingSetAuthInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetAuthInfoExW>(s_cache, ModuleName, "RpcBindingSetAuthInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetAuthInfoExW(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQOS) noexcept
{
    const auto fn = ResolveRpcBindingSetAuthInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc, securityQOS);
}
/// @brief Dynamic wrapper for `RpcBindingSetAuthInfoW` (ord=1397 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcBindingSetAuthInfoW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc);
[[nodiscard]] inline std::expected<TFnRpcBindingSetAuthInfoW, LoadError> ResolveRpcBindingSetAuthInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetAuthInfoW>(s_cache, ModuleName, "RpcBindingSetAuthInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetAuthInfoW(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc) noexcept
{
    const auto fn = ResolveRpcBindingSetAuthInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, serverPrincName, authnLevel, authnSvc, authIdentity, authzSvc);
}
/// @brief Dynamic wrapper for `RpcBindingSetObject` (ord=1398 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingSetObject = std::int32_t(CBNT_WINAPI*)(void* binding, GUID* objectUuid);
[[nodiscard]] inline std::expected<TFnRpcBindingSetObject, LoadError> ResolveRpcBindingSetObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetObject>(s_cache, ModuleName, "RpcBindingSetObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetObject(void* binding, GUID* objectUuid) noexcept
{
    const auto fn = ResolveRpcBindingSetObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, objectUuid);
}
/// @brief Dynamic wrapper for `RpcBindingSetOption` (ord=1399 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcBindingSetOption = std::int32_t(CBNT_WINAPI*)(void* hBinding, std::uint32_t option, std::uintptr_t optionValue);
[[nodiscard]] inline std::expected<TFnRpcBindingSetOption, LoadError> ResolveRpcBindingSetOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingSetOption>(s_cache, ModuleName, "RpcBindingSetOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingSetOption(void* hBinding, std::uint32_t option, std::uintptr_t optionValue) noexcept
{
    const auto fn = ResolveRpcBindingSetOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBinding, option, optionValue);
}
/// @brief Dynamic wrapper for `RpcBindingToStringBindingA` (ord=1400 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingToStringBindingA = std::int32_t(CBNT_WINAPI*)(void* binding, void* stringBinding);
[[nodiscard]] inline std::expected<TFnRpcBindingToStringBindingA, LoadError> ResolveRpcBindingToStringBindingA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingToStringBindingA>(s_cache, ModuleName, "RpcBindingToStringBindingA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingToStringBindingA(void* binding, void* stringBinding) noexcept
{
    const auto fn = ResolveRpcBindingToStringBindingA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, stringBinding);
}
/// @brief Dynamic wrapper for `RpcBindingToStringBindingW` (ord=1401 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcBindingToStringBindingW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint16_t** stringBinding);
[[nodiscard]] inline std::expected<TFnRpcBindingToStringBindingW, LoadError> ResolveRpcBindingToStringBindingW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingToStringBindingW>(s_cache, ModuleName, "RpcBindingToStringBindingW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingToStringBindingW(void* binding, std::uint16_t** stringBinding) noexcept
{
    const auto fn = ResolveRpcBindingToStringBindingW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, stringBinding);
}
/// @brief Dynamic wrapper for `RpcBindingUnbind` (ord=1402 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcBindingUnbind = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcBindingUnbind, LoadError> ResolveRpcBindingUnbind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingUnbind>(s_cache, ModuleName, "RpcBindingUnbind");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcBindingUnbind(void* binding) noexcept
{
    const auto fn = ResolveRpcBindingUnbind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Releases an RPC binding vector and its member binding handles, then clears the caller's pointer. (ord=1403 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnRpcBindingVectorFree = RPC_STATUS(CBNT_WINAPI*)(RPC_BINDING_VECTOR** bindingVector);
[[nodiscard]] inline std::expected<TFnRpcBindingVectorFree, LoadError> ResolveRpcBindingVectorFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcBindingVectorFree>(s_cache, ModuleName, "RpcBindingVectorFree");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcBindingVectorFree(RPC_BINDING_VECTOR** bindingVector) noexcept
{
    const auto fn = ResolveRpcBindingVectorFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingVector);
}
/// @brief Dynamic wrapper for `RpcCancelThread` (ord=1404 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcCancelThread = std::int32_t(CBNT_WINAPI*)(void* thread);
[[nodiscard]] inline std::expected<TFnRpcCancelThread, LoadError> ResolveRpcCancelThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcCancelThread>(s_cache, ModuleName, "RpcCancelThread");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcCancelThread(void* thread) noexcept
{
    const auto fn = ResolveRpcCancelThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(thread);
}
/// @brief Dynamic wrapper for `RpcCancelThreadEx` (ord=1405 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcCancelThreadEx = std::int32_t(CBNT_WINAPI*)(void* thread, std::int32_t timeout);
[[nodiscard]] inline std::expected<TFnRpcCancelThreadEx, LoadError> ResolveRpcCancelThreadEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcCancelThreadEx>(s_cache, ModuleName, "RpcCancelThreadEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcCancelThreadEx(void* thread, std::int32_t timeout) noexcept
{
    const auto fn = ResolveRpcCancelThreadEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(thread, timeout);
}
/// @brief Dynamic wrapper for `RpcCertGeneratePrincipalNameA` (ord=1406 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcCertGeneratePrincipalNameA = std::int32_t(CBNT_WINAPI*)(const void* context, std::uint32_t flags, std::uint8_t** pBuffer);
[[nodiscard]] inline std::expected<TFnRpcCertGeneratePrincipalNameA, LoadError> ResolveRpcCertGeneratePrincipalNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcCertGeneratePrincipalNameA>(s_cache, ModuleName, "RpcCertGeneratePrincipalNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcCertGeneratePrincipalNameA(const void* context, std::uint32_t flags, std::uint8_t** pBuffer) noexcept
{
    const auto fn = ResolveRpcCertGeneratePrincipalNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, pBuffer);
}
/// @brief Dynamic wrapper for `RpcCertGeneratePrincipalNameW` (ord=1407 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcCertGeneratePrincipalNameW = std::int32_t(CBNT_WINAPI*)(const void* context, std::uint32_t flags, std::uint16_t** pBuffer);
[[nodiscard]] inline std::expected<TFnRpcCertGeneratePrincipalNameW, LoadError> ResolveRpcCertGeneratePrincipalNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcCertGeneratePrincipalNameW>(s_cache, ModuleName, "RpcCertGeneratePrincipalNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcCertGeneratePrincipalNameW(const void* context, std::uint32_t flags, std::uint16_t** pBuffer) noexcept
{
    const auto fn = ResolveRpcCertGeneratePrincipalNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, pBuffer);
}
/// @brief Dynamic wrapper for `RpcCertMatchPrincipalName` (ord=1017 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnRpcCertMatchPrincipalName = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnRpcCertMatchPrincipalName, LoadError> ResolveRpcCertMatchPrincipalName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcCertMatchPrincipalName>(s_cache, ModuleName, "RpcCertMatchPrincipalName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcCertMatchPrincipalName(const void* inputBuffer, std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveRpcCertMatchPrincipalName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputWords);
}
/// @brief Dynamic wrapper for `RpcEpRegisterA` (ord=1408 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcEpRegisterA = std::int32_t(CBNT_WINAPI*)(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation);
[[nodiscard]] inline std::expected<TFnRpcEpRegisterA, LoadError> ResolveRpcEpRegisterA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpRegisterA>(s_cache, ModuleName, "RpcEpRegisterA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpRegisterA(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation) noexcept
{
    const auto fn = ResolveRpcEpRegisterA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, bindingVector, uuidVector, annotation);
}
/// @brief Dynamic wrapper for `RpcEpRegisterNoReplaceA` (ord=1409 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcEpRegisterNoReplaceA = std::int32_t(CBNT_WINAPI*)(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation);
[[nodiscard]] inline std::expected<TFnRpcEpRegisterNoReplaceA, LoadError> ResolveRpcEpRegisterNoReplaceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpRegisterNoReplaceA>(s_cache, ModuleName, "RpcEpRegisterNoReplaceA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpRegisterNoReplaceA(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation) noexcept
{
    const auto fn = ResolveRpcEpRegisterNoReplaceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, bindingVector, uuidVector, annotation);
}
/// @brief Dynamic wrapper for `RpcEpRegisterNoReplaceW` (ord=1410 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcEpRegisterNoReplaceW = std::int32_t(CBNT_WINAPI*)(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation);
[[nodiscard]] inline std::expected<TFnRpcEpRegisterNoReplaceW, LoadError> ResolveRpcEpRegisterNoReplaceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpRegisterNoReplaceW>(s_cache, ModuleName, "RpcEpRegisterNoReplaceW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpRegisterNoReplaceW(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation) noexcept
{
    const auto fn = ResolveRpcEpRegisterNoReplaceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, bindingVector, uuidVector, annotation);
}
/// @brief Dynamic wrapper for `RpcEpRegisterW` (ord=1411 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcEpRegisterW = std::int32_t(CBNT_WINAPI*)(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation);
[[nodiscard]] inline std::expected<TFnRpcEpRegisterW, LoadError> ResolveRpcEpRegisterW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpRegisterW>(s_cache, ModuleName, "RpcEpRegisterW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpRegisterW(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation) noexcept
{
    const auto fn = ResolveRpcEpRegisterW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, bindingVector, uuidVector, annotation);
}
/// @brief Dynamic wrapper for `RpcEpResolveBinding` (ord=1412 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcEpResolveBinding = std::int32_t(CBNT_WINAPI*)(void* binding, void* ifSpec);
[[nodiscard]] inline std::expected<TFnRpcEpResolveBinding, LoadError> ResolveRpcEpResolveBinding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpResolveBinding>(s_cache, ModuleName, "RpcEpResolveBinding");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpResolveBinding(void* binding, void* ifSpec) noexcept
{
    const auto fn = ResolveRpcEpResolveBinding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, ifSpec);
}
/// @brief Dynamic wrapper for `RpcEpUnregister` (ord=1413 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcEpUnregister = std::int32_t(CBNT_WINAPI*)(void* ifSpec, void* bindingVector, void* uuidVector);
[[nodiscard]] inline std::expected<TFnRpcEpUnregister, LoadError> ResolveRpcEpUnregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcEpUnregister>(s_cache, ModuleName, "RpcEpUnregister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcEpUnregister(void* ifSpec, void* bindingVector, void* uuidVector) noexcept
{
    const auto fn = ResolveRpcEpUnregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, bindingVector, uuidVector);
}
/// @brief Dynamic wrapper for `RpcErrorAddRecord` (ord=1414 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcErrorAddRecord = std::int32_t(CBNT_WINAPI*)(void* errorInfo);
[[nodiscard]] inline std::expected<TFnRpcErrorAddRecord, LoadError> ResolveRpcErrorAddRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorAddRecord>(s_cache, ModuleName, "RpcErrorAddRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorAddRecord(void* errorInfo) noexcept
{
    const auto fn = ResolveRpcErrorAddRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(errorInfo);
}
/// @brief Dynamic wrapper for `RpcErrorClearInformation` (ord=1415 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcErrorClearInformation = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcErrorClearInformation, LoadError> ResolveRpcErrorClearInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorClearInformation>(s_cache, ModuleName, "RpcErrorClearInformation");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcErrorClearInformation() noexcept
{
    const auto fn = ResolveRpcErrorClearInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RpcErrorEndEnumeration` (ord=1416 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcErrorEndEnumeration = std::int32_t(CBNT_WINAPI*)(void* enumHandle);
[[nodiscard]] inline std::expected<TFnRpcErrorEndEnumeration, LoadError> ResolveRpcErrorEndEnumeration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorEndEnumeration>(s_cache, ModuleName, "RpcErrorEndEnumeration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorEndEnumeration(void* enumHandle) noexcept
{
    const auto fn = ResolveRpcErrorEndEnumeration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle);
}
/// @brief Dynamic wrapper for `RpcErrorGetNextRecord` (ord=1417 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcErrorGetNextRecord = std::int32_t(CBNT_WINAPI*)(void* enumHandle, std::int32_t copyStrings, void* errorInfo);
[[nodiscard]] inline std::expected<TFnRpcErrorGetNextRecord, LoadError> ResolveRpcErrorGetNextRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorGetNextRecord>(s_cache, ModuleName, "RpcErrorGetNextRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorGetNextRecord(void* enumHandle, std::int32_t copyStrings, void* errorInfo) noexcept
{
    const auto fn = ResolveRpcErrorGetNextRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle, copyStrings, errorInfo);
}
/// @brief Dynamic wrapper for `RpcErrorGetNumberOfRecords` (ord=1418 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcErrorGetNumberOfRecords = std::int32_t(CBNT_WINAPI*)(void* enumHandle, std::int32_t* records);
[[nodiscard]] inline std::expected<TFnRpcErrorGetNumberOfRecords, LoadError> ResolveRpcErrorGetNumberOfRecords() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorGetNumberOfRecords>(s_cache, ModuleName, "RpcErrorGetNumberOfRecords");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorGetNumberOfRecords(void* enumHandle, std::int32_t* records) noexcept
{
    const auto fn = ResolveRpcErrorGetNumberOfRecords();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle, records);
}
/// @brief Dynamic wrapper for `RpcErrorLoadErrorInfo` (ord=1419 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcErrorLoadErrorInfo = std::int32_t(CBNT_WINAPI*)(void* errorBlob, std::size_t blobSize, void* enumHandle);
[[nodiscard]] inline std::expected<TFnRpcErrorLoadErrorInfo, LoadError> ResolveRpcErrorLoadErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorLoadErrorInfo>(s_cache, ModuleName, "RpcErrorLoadErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorLoadErrorInfo(void* errorBlob, std::size_t blobSize, void* enumHandle) noexcept
{
    const auto fn = ResolveRpcErrorLoadErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(errorBlob, blobSize, enumHandle);
}
/// @brief Dynamic wrapper for `RpcErrorResetEnumeration` (ord=1420 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcErrorResetEnumeration = std::int32_t(CBNT_WINAPI*)(void* enumHandle);
[[nodiscard]] inline std::expected<TFnRpcErrorResetEnumeration, LoadError> ResolveRpcErrorResetEnumeration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorResetEnumeration>(s_cache, ModuleName, "RpcErrorResetEnumeration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorResetEnumeration(void* enumHandle) noexcept
{
    const auto fn = ResolveRpcErrorResetEnumeration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle);
}
/// @brief Dynamic wrapper for `RpcErrorSaveErrorInfo` (ord=1421 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRpcErrorSaveErrorInfo = std::int32_t(CBNT_WINAPI*)(void* enumHandle, void* errorBlob, std::size_t* blobSize);
[[nodiscard]] inline std::expected<TFnRpcErrorSaveErrorInfo, LoadError> ResolveRpcErrorSaveErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorSaveErrorInfo>(s_cache, ModuleName, "RpcErrorSaveErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorSaveErrorInfo(void* enumHandle, void* errorBlob, std::size_t* blobSize) noexcept
{
    const auto fn = ResolveRpcErrorSaveErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle, errorBlob, blobSize);
}
/// @brief Dynamic wrapper for `RpcErrorStartEnumeration` (ord=1422 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcErrorStartEnumeration = std::int32_t(CBNT_WINAPI*)(void* enumHandle);
[[nodiscard]] inline std::expected<TFnRpcErrorStartEnumeration, LoadError> ResolveRpcErrorStartEnumeration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcErrorStartEnumeration>(s_cache, ModuleName, "RpcErrorStartEnumeration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcErrorStartEnumeration(void* enumHandle) noexcept
{
    const auto fn = ResolveRpcErrorStartEnumeration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumHandle);
}
/// @brief Dynamic wrapper for `RpcExceptionFilter` (ord=1423 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcExceptionFilter = std::int32_t(CBNT_WINAPI*)(std::uint32_t exceptionCode);
[[nodiscard]] inline std::expected<TFnRpcExceptionFilter, LoadError> ResolveRpcExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcExceptionFilter>(s_cache, ModuleName, "RpcExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcExceptionFilter(std::uint32_t exceptionCode) noexcept
{
    const auto fn = ResolveRpcExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionCode);
}
/// @brief Dynamic wrapper for `RpcFreeAuthorizationContext` (ord=1424 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcFreeAuthorizationContext = std::int32_t(CBNT_WINAPI*)(void** pAuthzClientContext);
[[nodiscard]] inline std::expected<TFnRpcFreeAuthorizationContext, LoadError> ResolveRpcFreeAuthorizationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcFreeAuthorizationContext>(s_cache, ModuleName, "RpcFreeAuthorizationContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcFreeAuthorizationContext(void** pAuthzClientContext) noexcept
{
    const auto fn = ResolveRpcFreeAuthorizationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuthzClientContext);
}
/// @brief Dynamic wrapper for `RpcGetAuthorizationContextForClient` (ord=1425 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnRpcGetAuthorizationContextForClient = std::int32_t(CBNT_WINAPI*)(void* clientBinding, std::int32_t impersonateOnReturn, void* reserved1, LARGE_INTEGER* pExpirationTime, LUID reserved2, std::uint32_t reserved3, void* reserved4, void** pAuthzClientContext);
[[nodiscard]] inline std::expected<TFnRpcGetAuthorizationContextForClient, LoadError> ResolveRpcGetAuthorizationContextForClient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcGetAuthorizationContextForClient>(s_cache, ModuleName, "RpcGetAuthorizationContextForClient");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcGetAuthorizationContextForClient(void* clientBinding, std::int32_t impersonateOnReturn, void* reserved1, LARGE_INTEGER* pExpirationTime, LUID reserved2, std::uint32_t reserved3, void* reserved4, void** pAuthzClientContext) noexcept
{
    const auto fn = ResolveRpcGetAuthorizationContextForClient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, impersonateOnReturn, reserved1, pExpirationTime, reserved2, reserved3, reserved4, pAuthzClientContext);
}
/// @brief Dynamic wrapper for `RpcIfIdVectorFree` (ord=1426 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcIfIdVectorFree = std::int32_t(CBNT_WINAPI*)(void** ifIdVector);
[[nodiscard]] inline std::expected<TFnRpcIfIdVectorFree, LoadError> ResolveRpcIfIdVectorFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcIfIdVectorFree>(s_cache, ModuleName, "RpcIfIdVectorFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcIfIdVectorFree(void** ifIdVector) noexcept
{
    const auto fn = ResolveRpcIfIdVectorFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifIdVector);
}
/// @brief Dynamic wrapper for `RpcIfInqId` (ord=1427 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcIfInqId = std::int32_t(CBNT_WINAPI*)(void* rpcIfHandle, void* rpcIfId);
[[nodiscard]] inline std::expected<TFnRpcIfInqId, LoadError> ResolveRpcIfInqId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcIfInqId>(s_cache, ModuleName, "RpcIfInqId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcIfInqId(void* rpcIfHandle, void* rpcIfId) noexcept
{
    const auto fn = ResolveRpcIfInqId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcIfHandle, rpcIfId);
}
/// @brief Dynamic wrapper for `RpcImpersonateClient` (ord=1428 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcImpersonateClient = std::int32_t(CBNT_WINAPI*)(void* bindingHandle);
[[nodiscard]] inline std::expected<TFnRpcImpersonateClient, LoadError> ResolveRpcImpersonateClient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcImpersonateClient>(s_cache, ModuleName, "RpcImpersonateClient");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcImpersonateClient(void* bindingHandle) noexcept
{
    const auto fn = ResolveRpcImpersonateClient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle);
}
/// @brief Dynamic wrapper for `RpcImpersonateClient2` (ord=1429 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcImpersonateClient2 = std::int32_t(CBNT_WINAPI*)(void* bindingHandle);
[[nodiscard]] inline std::expected<TFnRpcImpersonateClient2, LoadError> ResolveRpcImpersonateClient2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcImpersonateClient2>(s_cache, ModuleName, "RpcImpersonateClient2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcImpersonateClient2(void* bindingHandle) noexcept
{
    const auto fn = ResolveRpcImpersonateClient2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle);
}
/// @brief Dynamic wrapper for `RpcImpersonateClientContainer` (ord=1430 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcImpersonateClientContainer = std::int32_t(CBNT_WINAPI*)(void* bindingHandle);
[[nodiscard]] inline std::expected<TFnRpcImpersonateClientContainer, LoadError> ResolveRpcImpersonateClientContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcImpersonateClientContainer>(s_cache, ModuleName, "RpcImpersonateClientContainer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcImpersonateClientContainer(void* bindingHandle) noexcept
{
    const auto fn = ResolveRpcImpersonateClientContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle);
}
/// @brief Dynamic wrapper for `RpcMgmtEnableIdleCleanup` (ord=1431 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcMgmtEnableIdleCleanup = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcMgmtEnableIdleCleanup, LoadError> ResolveRpcMgmtEnableIdleCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEnableIdleCleanup>(s_cache, ModuleName, "RpcMgmtEnableIdleCleanup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEnableIdleCleanup() noexcept
{
    const auto fn = ResolveRpcMgmtEnableIdleCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcMgmtEpEltInqBegin` (ord=1432 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcMgmtEpEltInqBegin = std::int32_t(CBNT_WINAPI*)(void* epBinding, std::uint32_t inquiryType, void* ifId, std::uint32_t versOption, GUID* objectUuid, void* inquiryContext);
[[nodiscard]] inline std::expected<TFnRpcMgmtEpEltInqBegin, LoadError> ResolveRpcMgmtEpEltInqBegin() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEpEltInqBegin>(s_cache, ModuleName, "RpcMgmtEpEltInqBegin");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEpEltInqBegin(void* epBinding, std::uint32_t inquiryType, void* ifId, std::uint32_t versOption, GUID* objectUuid, void* inquiryContext) noexcept
{
    const auto fn = ResolveRpcMgmtEpEltInqBegin();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(epBinding, inquiryType, ifId, versOption, objectUuid, inquiryContext);
}
/// @brief Dynamic wrapper for `RpcMgmtEpEltInqDone` (ord=1433 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtEpEltInqDone = std::int32_t(CBNT_WINAPI*)(void* inquiryContext);
[[nodiscard]] inline std::expected<TFnRpcMgmtEpEltInqDone, LoadError> ResolveRpcMgmtEpEltInqDone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEpEltInqDone>(s_cache, ModuleName, "RpcMgmtEpEltInqDone");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEpEltInqDone(void* inquiryContext) noexcept
{
    const auto fn = ResolveRpcMgmtEpEltInqDone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inquiryContext);
}
/// @brief Dynamic wrapper for `RpcMgmtEpEltInqNextA` (ord=1434 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcMgmtEpEltInqNextA = std::int32_t(CBNT_WINAPI*)(void* inquiryContext, void* ifId, void* binding, GUID* objectUuid, std::uint8_t** annotation);
[[nodiscard]] inline std::expected<TFnRpcMgmtEpEltInqNextA, LoadError> ResolveRpcMgmtEpEltInqNextA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEpEltInqNextA>(s_cache, ModuleName, "RpcMgmtEpEltInqNextA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEpEltInqNextA(void* inquiryContext, void* ifId, void* binding, GUID* objectUuid, std::uint8_t** annotation) noexcept
{
    const auto fn = ResolveRpcMgmtEpEltInqNextA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inquiryContext, ifId, binding, objectUuid, annotation);
}
/// @brief Dynamic wrapper for `RpcMgmtEpEltInqNextW` (ord=1435 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcMgmtEpEltInqNextW = std::int32_t(CBNT_WINAPI*)(void* inquiryContext, void* ifId, void* binding, GUID* objectUuid, std::uint16_t** annotation);
[[nodiscard]] inline std::expected<TFnRpcMgmtEpEltInqNextW, LoadError> ResolveRpcMgmtEpEltInqNextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEpEltInqNextW>(s_cache, ModuleName, "RpcMgmtEpEltInqNextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEpEltInqNextW(void* inquiryContext, void* ifId, void* binding, GUID* objectUuid, std::uint16_t** annotation) noexcept
{
    const auto fn = ResolveRpcMgmtEpEltInqNextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inquiryContext, ifId, binding, objectUuid, annotation);
}
/// @brief Dynamic wrapper for `RpcMgmtEpUnregister` (ord=1436 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcMgmtEpUnregister = std::int32_t(CBNT_WINAPI*)(void* epBinding, void* ifId, void* binding, GUID* objectUuid);
[[nodiscard]] inline std::expected<TFnRpcMgmtEpUnregister, LoadError> ResolveRpcMgmtEpUnregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtEpUnregister>(s_cache, ModuleName, "RpcMgmtEpUnregister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtEpUnregister(void* epBinding, void* ifId, void* binding, GUID* objectUuid) noexcept
{
    const auto fn = ResolveRpcMgmtEpUnregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(epBinding, ifId, binding, objectUuid);
}
/// @brief Dynamic wrapper for `RpcMgmtInqComTimeout` (ord=1437 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcMgmtInqComTimeout = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t* timeout);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqComTimeout, LoadError> ResolveRpcMgmtInqComTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqComTimeout>(s_cache, ModuleName, "RpcMgmtInqComTimeout");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqComTimeout(void* binding, std::uint32_t* timeout) noexcept
{
    const auto fn = ResolveRpcMgmtInqComTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, timeout);
}
/// @brief Dynamic wrapper for `RpcMgmtInqDefaultProtectLevel` (ord=1438 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcMgmtInqDefaultProtectLevel = std::int32_t(CBNT_WINAPI*)(std::uint32_t authnSvc, std::uint32_t* authnLevel);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqDefaultProtectLevel, LoadError> ResolveRpcMgmtInqDefaultProtectLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqDefaultProtectLevel>(s_cache, ModuleName, "RpcMgmtInqDefaultProtectLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqDefaultProtectLevel(std::uint32_t authnSvc, std::uint32_t* authnLevel) noexcept
{
    const auto fn = ResolveRpcMgmtInqDefaultProtectLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(authnSvc, authnLevel);
}
/// @brief Dynamic wrapper for `RpcMgmtInqIfIds` (ord=1439 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcMgmtInqIfIds = std::int32_t(CBNT_WINAPI*)(void* binding, void** ifIdVector);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqIfIds, LoadError> ResolveRpcMgmtInqIfIds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqIfIds>(s_cache, ModuleName, "RpcMgmtInqIfIds");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqIfIds(void* binding, void** ifIdVector) noexcept
{
    const auto fn = ResolveRpcMgmtInqIfIds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, ifIdVector);
}
/// @brief Dynamic wrapper for `RpcMgmtInqServerPrincNameA` (ord=1440 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcMgmtInqServerPrincNameA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t authnSvc, void* serverPrincName);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqServerPrincNameA, LoadError> ResolveRpcMgmtInqServerPrincNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqServerPrincNameA>(s_cache, ModuleName, "RpcMgmtInqServerPrincNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqServerPrincNameA(void* binding, std::uint32_t authnSvc, void* serverPrincName) noexcept
{
    const auto fn = ResolveRpcMgmtInqServerPrincNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, authnSvc, serverPrincName);
}
/// @brief Dynamic wrapper for `RpcMgmtInqServerPrincNameW` (ord=1441 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcMgmtInqServerPrincNameW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t authnSvc, std::uint16_t** serverPrincName);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqServerPrincNameW, LoadError> ResolveRpcMgmtInqServerPrincNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqServerPrincNameW>(s_cache, ModuleName, "RpcMgmtInqServerPrincNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqServerPrincNameW(void* binding, std::uint32_t authnSvc, std::uint16_t** serverPrincName) noexcept
{
    const auto fn = ResolveRpcMgmtInqServerPrincNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, authnSvc, serverPrincName);
}
/// @brief Dynamic wrapper for `RpcMgmtInqStats` (ord=1442 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcMgmtInqStats = std::int32_t(CBNT_WINAPI*)(void* binding, void** statistics);
[[nodiscard]] inline std::expected<TFnRpcMgmtInqStats, LoadError> ResolveRpcMgmtInqStats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtInqStats>(s_cache, ModuleName, "RpcMgmtInqStats");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtInqStats(void* binding, void** statistics) noexcept
{
    const auto fn = ResolveRpcMgmtInqStats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, statistics);
}
/// @brief Dynamic wrapper for `RpcMgmtIsServerListening` (ord=1443 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtIsServerListening = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcMgmtIsServerListening, LoadError> ResolveRpcMgmtIsServerListening() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtIsServerListening>(s_cache, ModuleName, "RpcMgmtIsServerListening");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtIsServerListening(void* binding) noexcept
{
    const auto fn = ResolveRpcMgmtIsServerListening();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Dynamic wrapper for `RpcMgmtSetAuthorizationFn` (ord=1444 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtSetAuthorizationFn = std::int32_t(CBNT_WINAPI*)(void* authorizationFn);
[[nodiscard]] inline std::expected<TFnRpcMgmtSetAuthorizationFn, LoadError> ResolveRpcMgmtSetAuthorizationFn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtSetAuthorizationFn>(s_cache, ModuleName, "RpcMgmtSetAuthorizationFn");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtSetAuthorizationFn(void* authorizationFn) noexcept
{
    const auto fn = ResolveRpcMgmtSetAuthorizationFn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(authorizationFn);
}
/// @brief Dynamic wrapper for `RpcMgmtSetCancelTimeout` (ord=1445 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtSetCancelTimeout = std::int32_t(CBNT_WINAPI*)(std::int32_t timeout);
[[nodiscard]] inline std::expected<TFnRpcMgmtSetCancelTimeout, LoadError> ResolveRpcMgmtSetCancelTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtSetCancelTimeout>(s_cache, ModuleName, "RpcMgmtSetCancelTimeout");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtSetCancelTimeout(std::int32_t timeout) noexcept
{
    const auto fn = ResolveRpcMgmtSetCancelTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeout);
}
/// @brief Dynamic wrapper for `RpcMgmtSetComTimeout` (ord=1446 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcMgmtSetComTimeout = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t timeout);
[[nodiscard]] inline std::expected<TFnRpcMgmtSetComTimeout, LoadError> ResolveRpcMgmtSetComTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtSetComTimeout>(s_cache, ModuleName, "RpcMgmtSetComTimeout");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtSetComTimeout(void* binding, std::uint32_t timeout) noexcept
{
    const auto fn = ResolveRpcMgmtSetComTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, timeout);
}
/// @brief Dynamic wrapper for `RpcMgmtSetServerStackSize` (ord=1447 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtSetServerStackSize = std::int32_t(CBNT_WINAPI*)(std::uint32_t threadStackSize);
[[nodiscard]] inline std::expected<TFnRpcMgmtSetServerStackSize, LoadError> ResolveRpcMgmtSetServerStackSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtSetServerStackSize>(s_cache, ModuleName, "RpcMgmtSetServerStackSize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtSetServerStackSize(std::uint32_t threadStackSize) noexcept
{
    const auto fn = ResolveRpcMgmtSetServerStackSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStackSize);
}
/// @brief Dynamic wrapper for `RpcMgmtStatsVectorFree` (ord=1448 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtStatsVectorFree = std::int32_t(CBNT_WINAPI*)(void** statsVector);
[[nodiscard]] inline std::expected<TFnRpcMgmtStatsVectorFree, LoadError> ResolveRpcMgmtStatsVectorFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtStatsVectorFree>(s_cache, ModuleName, "RpcMgmtStatsVectorFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtStatsVectorFree(void** statsVector) noexcept
{
    const auto fn = ResolveRpcMgmtStatsVectorFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(statsVector);
}
/// @brief Dynamic wrapper for `RpcMgmtStopServerListening` (ord=1449 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcMgmtStopServerListening = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcMgmtStopServerListening, LoadError> ResolveRpcMgmtStopServerListening() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtStopServerListening>(s_cache, ModuleName, "RpcMgmtStopServerListening");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtStopServerListening(void* binding) noexcept
{
    const auto fn = ResolveRpcMgmtStopServerListening();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Dynamic wrapper for `RpcMgmtWaitServerListen` (ord=1450 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcMgmtWaitServerListen = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcMgmtWaitServerListen, LoadError> ResolveRpcMgmtWaitServerListen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcMgmtWaitServerListen>(s_cache, ModuleName, "RpcMgmtWaitServerListen");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcMgmtWaitServerListen() noexcept
{
    const auto fn = ResolveRpcMgmtWaitServerListen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcNetworkInqProtseqsA` (ord=1451 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcNetworkInqProtseqsA = std::int32_t(CBNT_WINAPI*)(void** protseqVector);
[[nodiscard]] inline std::expected<TFnRpcNetworkInqProtseqsA, LoadError> ResolveRpcNetworkInqProtseqsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNetworkInqProtseqsA>(s_cache, ModuleName, "RpcNetworkInqProtseqsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNetworkInqProtseqsA(void** protseqVector) noexcept
{
    const auto fn = ResolveRpcNetworkInqProtseqsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseqVector);
}
/// @brief Dynamic wrapper for `RpcNetworkInqProtseqsW` (ord=1452 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcNetworkInqProtseqsW = std::int32_t(CBNT_WINAPI*)(void** protseqVector);
[[nodiscard]] inline std::expected<TFnRpcNetworkInqProtseqsW, LoadError> ResolveRpcNetworkInqProtseqsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNetworkInqProtseqsW>(s_cache, ModuleName, "RpcNetworkInqProtseqsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNetworkInqProtseqsW(void** protseqVector) noexcept
{
    const auto fn = ResolveRpcNetworkInqProtseqsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseqVector);
}
/// @brief Dynamic wrapper for `RpcNetworkIsProtseqValidA` (ord=1453 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcNetworkIsProtseqValidA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq);
[[nodiscard]] inline std::expected<TFnRpcNetworkIsProtseqValidA, LoadError> ResolveRpcNetworkIsProtseqValidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNetworkIsProtseqValidA>(s_cache, ModuleName, "RpcNetworkIsProtseqValidA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNetworkIsProtseqValidA(std::uint8_t* protseq) noexcept
{
    const auto fn = ResolveRpcNetworkIsProtseqValidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq);
}
/// @brief Dynamic wrapper for `RpcNetworkIsProtseqValidW` (ord=1454 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcNetworkIsProtseqValidW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq);
[[nodiscard]] inline std::expected<TFnRpcNetworkIsProtseqValidW, LoadError> ResolveRpcNetworkIsProtseqValidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNetworkIsProtseqValidW>(s_cache, ModuleName, "RpcNetworkIsProtseqValidW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNetworkIsProtseqValidW(std::uint16_t* protseq) noexcept
{
    const auto fn = ResolveRpcNetworkIsProtseqValidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq);
}
/// @brief Dynamic wrapper for `RpcNsBindingInqEntryNameA` (ord=1455 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcNsBindingInqEntryNameA = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t entryNameSyntax, void* entryName);
[[nodiscard]] inline std::expected<TFnRpcNsBindingInqEntryNameA, LoadError> ResolveRpcNsBindingInqEntryNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNsBindingInqEntryNameA>(s_cache, ModuleName, "RpcNsBindingInqEntryNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNsBindingInqEntryNameA(void* binding, std::uint32_t entryNameSyntax, void* entryName) noexcept
{
    const auto fn = ResolveRpcNsBindingInqEntryNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, entryNameSyntax, entryName);
}
/// @brief Dynamic wrapper for `RpcNsBindingInqEntryNameW` (ord=1456 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcNsBindingInqEntryNameW = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t entryNameSyntax, std::uint16_t** entryName);
[[nodiscard]] inline std::expected<TFnRpcNsBindingInqEntryNameW, LoadError> ResolveRpcNsBindingInqEntryNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcNsBindingInqEntryNameW>(s_cache, ModuleName, "RpcNsBindingInqEntryNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcNsBindingInqEntryNameW(void* binding, std::uint32_t entryNameSyntax, std::uint16_t** entryName) noexcept
{
    const auto fn = ResolveRpcNsBindingInqEntryNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, entryNameSyntax, entryName);
}
/// @brief Dynamic wrapper for `RpcObjectInqType` (ord=1457 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcObjectInqType = std::int32_t(CBNT_WINAPI*)(GUID* objUuid, GUID* typeUuid);
[[nodiscard]] inline std::expected<TFnRpcObjectInqType, LoadError> ResolveRpcObjectInqType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcObjectInqType>(s_cache, ModuleName, "RpcObjectInqType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcObjectInqType(GUID* objUuid, GUID* typeUuid) noexcept
{
    const auto fn = ResolveRpcObjectInqType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objUuid, typeUuid);
}
/// @brief Dynamic wrapper for `RpcObjectSetInqFn` (ord=1458 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcObjectSetInqFn = std::int32_t(CBNT_WINAPI*)(void* inquiryFn);
[[nodiscard]] inline std::expected<TFnRpcObjectSetInqFn, LoadError> ResolveRpcObjectSetInqFn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcObjectSetInqFn>(s_cache, ModuleName, "RpcObjectSetInqFn");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcObjectSetInqFn(void* inquiryFn) noexcept
{
    const auto fn = ResolveRpcObjectSetInqFn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inquiryFn);
}
/// @brief Dynamic wrapper for `RpcObjectSetType` (ord=1459 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcObjectSetType = std::int32_t(CBNT_WINAPI*)(GUID* objUuid, GUID* typeUuid);
[[nodiscard]] inline std::expected<TFnRpcObjectSetType, LoadError> ResolveRpcObjectSetType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcObjectSetType>(s_cache, ModuleName, "RpcObjectSetType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcObjectSetType(GUID* objUuid, GUID* typeUuid) noexcept
{
    const auto fn = ResolveRpcObjectSetType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objUuid, typeUuid);
}
/// @brief Dynamic wrapper for `RpcProtseqVectorFreeA` (ord=1460 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcProtseqVectorFreeA = std::int32_t(CBNT_WINAPI*)(void** protseqVector);
[[nodiscard]] inline std::expected<TFnRpcProtseqVectorFreeA, LoadError> ResolveRpcProtseqVectorFreeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcProtseqVectorFreeA>(s_cache, ModuleName, "RpcProtseqVectorFreeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcProtseqVectorFreeA(void** protseqVector) noexcept
{
    const auto fn = ResolveRpcProtseqVectorFreeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseqVector);
}
/// @brief Dynamic wrapper for `RpcProtseqVectorFreeW` (ord=1461 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcProtseqVectorFreeW = std::int32_t(CBNT_WINAPI*)(void** protseqVector);
[[nodiscard]] inline std::expected<TFnRpcProtseqVectorFreeW, LoadError> ResolveRpcProtseqVectorFreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcProtseqVectorFreeW>(s_cache, ModuleName, "RpcProtseqVectorFreeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcProtseqVectorFreeW(void** protseqVector) noexcept
{
    const auto fn = ResolveRpcProtseqVectorFreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseqVector);
}
/// @brief Dynamic wrapper for `RpcRaiseException` (ord=1462 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcRaiseException = void(CBNT_WINAPI*)(std::int32_t exception);
[[nodiscard]] inline std::expected<TFnRpcRaiseException, LoadError> ResolveRpcRaiseException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcRaiseException>(s_cache, ModuleName, "RpcRaiseException");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcRaiseException(std::int32_t exception) noexcept
{
    const auto fn = ResolveRpcRaiseException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exception);
    return {};
}
/// @brief Dynamic wrapper for `RpcRevertContainerImpersonation` (ord=1463 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcRevertContainerImpersonation = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcRevertContainerImpersonation, LoadError> ResolveRpcRevertContainerImpersonation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcRevertContainerImpersonation>(s_cache, ModuleName, "RpcRevertContainerImpersonation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcRevertContainerImpersonation() noexcept
{
    const auto fn = ResolveRpcRevertContainerImpersonation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcRevertToSelf` (ord=1464 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcRevertToSelf = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcRevertToSelf, LoadError> ResolveRpcRevertToSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcRevertToSelf>(s_cache, ModuleName, "RpcRevertToSelf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcRevertToSelf() noexcept
{
    const auto fn = ResolveRpcRevertToSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcRevertToSelfEx` (ord=1465 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcRevertToSelfEx = std::int32_t(CBNT_WINAPI*)(void* bindingHandle);
[[nodiscard]] inline std::expected<TFnRpcRevertToSelfEx, LoadError> ResolveRpcRevertToSelfEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcRevertToSelfEx>(s_cache, ModuleName, "RpcRevertToSelfEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcRevertToSelfEx(void* bindingHandle) noexcept
{
    const auto fn = ResolveRpcRevertToSelfEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle);
}
/// @brief Dynamic wrapper for `RpcServerCompleteSecurityCallback` (ord=1466 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerCompleteSecurityCallback = std::int32_t(CBNT_WINAPI*)(void* bindingHandle, std::int32_t status);
[[nodiscard]] inline std::expected<TFnRpcServerCompleteSecurityCallback, LoadError> ResolveRpcServerCompleteSecurityCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerCompleteSecurityCallback>(s_cache, ModuleName, "RpcServerCompleteSecurityCallback");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerCompleteSecurityCallback(void* bindingHandle, std::int32_t status) noexcept
{
    const auto fn = ResolveRpcServerCompleteSecurityCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, status);
}
/// @brief Dynamic wrapper for `RpcServerInqBindingHandle` (ord=1467 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcServerInqBindingHandle = std::int32_t(CBNT_WINAPI*)(void* binding);
[[nodiscard]] inline std::expected<TFnRpcServerInqBindingHandle, LoadError> ResolveRpcServerInqBindingHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqBindingHandle>(s_cache, ModuleName, "RpcServerInqBindingHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqBindingHandle(void* binding) noexcept
{
    const auto fn = ResolveRpcServerInqBindingHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding);
}
/// @brief Collects the binding handles on which the current RPC server can receive calls. (ord=1468 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnRpcServerInqBindings = RPC_STATUS(CBNT_WINAPI*)(RPC_BINDING_VECTOR** bindingVector);
[[nodiscard]] inline std::expected<TFnRpcServerInqBindings, LoadError> ResolveRpcServerInqBindings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqBindings>(s_cache, ModuleName, "RpcServerInqBindings");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInqBindings(RPC_BINDING_VECTOR** bindingVector) noexcept
{
    const auto fn = ResolveRpcServerInqBindings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingVector);
}
/// @brief Collects the binding handles on which the current RPC server can receive calls. An optional security descriptor restricts the query. (ord=1469 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B)
using TFnRpcServerInqBindingsEx = RPC_STATUS(CBNT_WINAPI*)(void* securityDescriptor, RPC_BINDING_VECTOR** bindingVector);
[[nodiscard]] inline std::expected<TFnRpcServerInqBindingsEx, LoadError> ResolveRpcServerInqBindingsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqBindingsEx>(s_cache, ModuleName, "RpcServerInqBindingsEx");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInqBindingsEx(void* securityDescriptor, RPC_BINDING_VECTOR** bindingVector) noexcept
{
    const auto fn = ResolveRpcServerInqBindingsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, bindingVector);
}
/// @brief Dynamic wrapper for `RpcServerInqCallAttributesA` (ord=1470 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerInqCallAttributesA = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* rpcCallAttributes);
[[nodiscard]] inline std::expected<TFnRpcServerInqCallAttributesA, LoadError> ResolveRpcServerInqCallAttributesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqCallAttributesA>(s_cache, ModuleName, "RpcServerInqCallAttributesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqCallAttributesA(void* clientBinding, void* rpcCallAttributes) noexcept
{
    const auto fn = ResolveRpcServerInqCallAttributesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, rpcCallAttributes);
}
/// @brief Dynamic wrapper for `RpcServerInqCallAttributesW` (ord=1471 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerInqCallAttributesW = std::int32_t(CBNT_WINAPI*)(void* clientBinding, void* rpcCallAttributes);
[[nodiscard]] inline std::expected<TFnRpcServerInqCallAttributesW, LoadError> ResolveRpcServerInqCallAttributesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqCallAttributesW>(s_cache, ModuleName, "RpcServerInqCallAttributesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqCallAttributesW(void* clientBinding, void* rpcCallAttributes) noexcept
{
    const auto fn = ResolveRpcServerInqCallAttributesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientBinding, rpcCallAttributes);
}
/// @brief Dynamic wrapper for `RpcServerInqDefaultPrincNameA` (ord=1472 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerInqDefaultPrincNameA = std::int32_t(CBNT_WINAPI*)(std::uint32_t authnSvc, void* princName);
[[nodiscard]] inline std::expected<TFnRpcServerInqDefaultPrincNameA, LoadError> ResolveRpcServerInqDefaultPrincNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqDefaultPrincNameA>(s_cache, ModuleName, "RpcServerInqDefaultPrincNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqDefaultPrincNameA(std::uint32_t authnSvc, void* princName) noexcept
{
    const auto fn = ResolveRpcServerInqDefaultPrincNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(authnSvc, princName);
}
/// @brief Dynamic wrapper for `RpcServerInqDefaultPrincNameW` (ord=1473 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerInqDefaultPrincNameW = std::int32_t(CBNT_WINAPI*)(std::uint32_t authnSvc, std::uint16_t** princName);
[[nodiscard]] inline std::expected<TFnRpcServerInqDefaultPrincNameW, LoadError> ResolveRpcServerInqDefaultPrincNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqDefaultPrincNameW>(s_cache, ModuleName, "RpcServerInqDefaultPrincNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqDefaultPrincNameW(std::uint32_t authnSvc, std::uint16_t** princName) noexcept
{
    const auto fn = ResolveRpcServerInqDefaultPrincNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(authnSvc, princName);
}
/// @brief Dynamic wrapper for `RpcServerInqIf` (ord=1474 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerInqIf = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, void** mgrEpv);
[[nodiscard]] inline std::expected<TFnRpcServerInqIf, LoadError> ResolveRpcServerInqIf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInqIf>(s_cache, ModuleName, "RpcServerInqIf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerInqIf(void* ifSpec, GUID* mgrTypeUuid, void** mgrEpv) noexcept
{
    const auto fn = ResolveRpcServerInqIf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, mgrEpv);
}
/// @brief Registers the group's interfaces with the server runtime and starts accepting calls on its endpoints. (ord=1475 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnRpcServerInterfaceGroupActivate = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_GROUP ifGroup);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupActivate, LoadError> ResolveRpcServerInterfaceGroupActivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupActivate>(s_cache, ModuleName, "RpcServerInterfaceGroupActivate");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupActivate(RPC_INTERFACE_GROUP ifGroup) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupActivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifGroup);
}
/// @brief Releases the RPC runtime's group and its endpoint and interface registration data. A successful close invalidates the group handle. (ord=1476 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnRpcServerInterfaceGroupClose = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_GROUP ifGroup);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupClose, LoadError> ResolveRpcServerInterfaceGroupClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupClose>(s_cache, ModuleName, "RpcServerInterfaceGroupClose");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupClose(RPC_INTERFACE_GROUP ifGroup) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifGroup);
}
/// @brief Creates a group of RPC interfaces and endpoints from ANSI templates. Creation does not activate the group. Supply a callback for any finite idle period. (ord=1477 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B)
using TFnRpcServerInterfaceGroupCreateA = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_TEMPLATEA* interfaces, unsigned long numIfs, RPC_ENDPOINT_TEMPLATEA* endpoints, unsigned long numEndpoints, unsigned long idlePeriod, RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN* idleCallbackFn, void* idleCallbackContext, PRPC_INTERFACE_GROUP ifGroup);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupCreateA, LoadError> ResolveRpcServerInterfaceGroupCreateA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupCreateA>(s_cache, ModuleName, "RpcServerInterfaceGroupCreateA");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupCreateA(RPC_INTERFACE_TEMPLATEA* interfaces, unsigned long numIfs, RPC_ENDPOINT_TEMPLATEA* endpoints, unsigned long numEndpoints, unsigned long idlePeriod, RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN* idleCallbackFn, void* idleCallbackContext, PRPC_INTERFACE_GROUP ifGroup) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupCreateA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaces, numIfs, endpoints, numEndpoints, idlePeriod, idleCallbackFn, idleCallbackContext, ifGroup);
}
/// @brief Creates a group of RPC interfaces and endpoints from Unicode templates. Creation does not activate the group. Supply a callback for any finite idle period. (ord=1478 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B)
using TFnRpcServerInterfaceGroupCreateW = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_TEMPLATEW* interfaces, unsigned long numIfs, RPC_ENDPOINT_TEMPLATEW* endpoints, unsigned long numEndpoints, unsigned long idlePeriod, RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN* idleCallbackFn, void* idleCallbackContext, PRPC_INTERFACE_GROUP ifGroup);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupCreateW, LoadError> ResolveRpcServerInterfaceGroupCreateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupCreateW>(s_cache, ModuleName, "RpcServerInterfaceGroupCreateW");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupCreateW(RPC_INTERFACE_TEMPLATEW* interfaces, unsigned long numIfs, RPC_ENDPOINT_TEMPLATEW* endpoints, unsigned long numEndpoints, unsigned long idlePeriod, RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN* idleCallbackFn, void* idleCallbackContext, PRPC_INTERFACE_GROUP ifGroup) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupCreateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaces, numIfs, endpoints, numEndpoints, idlePeriod, idleCallbackFn, idleCallbackContext, ifGroup);
}
/// @brief Stops the server from accepting new calls through the group. The group remains allocated until closed. (ord=1479 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B)
using TFnRpcServerInterfaceGroupDeactivate = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_GROUP ifGroup, unsigned long forceDeactivation);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupDeactivate, LoadError> ResolveRpcServerInterfaceGroupDeactivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupDeactivate>(s_cache, ModuleName, "RpcServerInterfaceGroupDeactivate");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupDeactivate(RPC_INTERFACE_GROUP ifGroup, unsigned long forceDeactivation) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupDeactivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifGroup, forceDeactivation);
}
/// @brief Returns the binding handles associated with the specified RPC interface group. The caller must free the result separately from the group. (ord=1480 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B)
using TFnRpcServerInterfaceGroupInqBindings = RPC_STATUS(CBNT_WINAPI*)(RPC_INTERFACE_GROUP ifGroup, RPC_BINDING_VECTOR** bindingVector);
[[nodiscard]] inline std::expected<TFnRpcServerInterfaceGroupInqBindings, LoadError> ResolveRpcServerInterfaceGroupInqBindings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerInterfaceGroupInqBindings>(s_cache, ModuleName, "RpcServerInterfaceGroupInqBindings");
}
[[nodiscard]] inline std::expected<RPC_STATUS, LoadError> InvokeRpcServerInterfaceGroupInqBindings(RPC_INTERFACE_GROUP ifGroup, RPC_BINDING_VECTOR** bindingVector) noexcept
{
    const auto fn = ResolveRpcServerInterfaceGroupInqBindings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifGroup, bindingVector);
}
/// @brief Dynamic wrapper for `RpcServerListen` (ord=1481 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerListen = std::int32_t(CBNT_WINAPI*)(std::uint32_t minimumCallThreads, std::uint32_t maxCalls, std::uint32_t dontWait);
[[nodiscard]] inline std::expected<TFnRpcServerListen, LoadError> ResolveRpcServerListen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerListen>(s_cache, ModuleName, "RpcServerListen");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerListen(std::uint32_t minimumCallThreads, std::uint32_t maxCalls, std::uint32_t dontWait) noexcept
{
    const auto fn = ResolveRpcServerListen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(minimumCallThreads, maxCalls, dontWait);
}
/// @brief Dynamic wrapper for `RpcServerRegisterAuthInfoA` (ord=1482 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerRegisterAuthInfoA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* context);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterAuthInfoA, LoadError> ResolveRpcServerRegisterAuthInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterAuthInfoA>(s_cache, ModuleName, "RpcServerRegisterAuthInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterAuthInfoA(std::uint8_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* context) noexcept
{
    const auto fn = ResolveRpcServerRegisterAuthInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverPrincName, authnSvc, getKeyFn, context);
}
/// @brief Dynamic wrapper for `RpcServerRegisterAuthInfoW` (ord=1483 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerRegisterAuthInfoW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* context);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterAuthInfoW, LoadError> ResolveRpcServerRegisterAuthInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterAuthInfoW>(s_cache, ModuleName, "RpcServerRegisterAuthInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterAuthInfoW(std::uint16_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* context) noexcept
{
    const auto fn = ResolveRpcServerRegisterAuthInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverPrincName, authnSvc, getKeyFn, context);
}
/// @brief Dynamic wrapper for `RpcServerRegisterIf` (ord=1484 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerRegisterIf = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterIf, LoadError> ResolveRpcServerRegisterIf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterIf>(s_cache, ModuleName, "RpcServerRegisterIf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterIf(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv) noexcept
{
    const auto fn = ResolveRpcServerRegisterIf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, mgrEpv);
}
/// @brief Dynamic wrapper for `RpcServerRegisterIf2` (ord=1485 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRpcServerRegisterIf2 = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallbackFn);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterIf2, LoadError> ResolveRpcServerRegisterIf2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterIf2>(s_cache, ModuleName, "RpcServerRegisterIf2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterIf2(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallbackFn) noexcept
{
    const auto fn = ResolveRpcServerRegisterIf2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, mgrEpv, flags, maxCalls, maxRpcSize, ifCallbackFn);
}
/// @brief Dynamic wrapper for `RpcServerRegisterIf3` (ord=1486 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnRpcServerRegisterIf3 = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallback, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterIf3, LoadError> ResolveRpcServerRegisterIf3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterIf3>(s_cache, ModuleName, "RpcServerRegisterIf3");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterIf3(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallback, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerRegisterIf3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, mgrEpv, flags, maxCalls, maxRpcSize, ifCallback, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerRegisterIfEx` (ord=1487 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcServerRegisterIfEx = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, void* ifCallback);
[[nodiscard]] inline std::expected<TFnRpcServerRegisterIfEx, LoadError> ResolveRpcServerRegisterIfEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerRegisterIfEx>(s_cache, ModuleName, "RpcServerRegisterIfEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerRegisterIfEx(void* ifSpec, GUID* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, void* ifCallback) noexcept
{
    const auto fn = ResolveRpcServerRegisterIfEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, mgrEpv, flags, maxCalls, ifCallback);
}
/// @brief Dynamic wrapper for `RpcServerSubscribeForNotification` (ord=1488 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerSubscribeForNotification = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t notification, std::uint32_t notificationType, void* notificationInfo);
[[nodiscard]] inline std::expected<TFnRpcServerSubscribeForNotification, LoadError> ResolveRpcServerSubscribeForNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerSubscribeForNotification>(s_cache, ModuleName, "RpcServerSubscribeForNotification");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerSubscribeForNotification(void* binding, std::uint32_t notification, std::uint32_t notificationType, void* notificationInfo) noexcept
{
    const auto fn = ResolveRpcServerSubscribeForNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, notification, notificationType, notificationInfo);
}
/// @brief Dynamic wrapper for `RpcServerTestCancel` (ord=1489 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcServerTestCancel = std::int32_t(CBNT_WINAPI*)(void* bindingHandle);
[[nodiscard]] inline std::expected<TFnRpcServerTestCancel, LoadError> ResolveRpcServerTestCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerTestCancel>(s_cache, ModuleName, "RpcServerTestCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerTestCancel(void* bindingHandle) noexcept
{
    const auto fn = ResolveRpcServerTestCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle);
}
/// @brief Dynamic wrapper for `RpcServerUnregisterIf` (ord=1490 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUnregisterIf = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, std::uint32_t waitForCallsToComplete);
[[nodiscard]] inline std::expected<TFnRpcServerUnregisterIf, LoadError> ResolveRpcServerUnregisterIf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUnregisterIf>(s_cache, ModuleName, "RpcServerUnregisterIf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUnregisterIf(void* ifSpec, GUID* mgrTypeUuid, std::uint32_t waitForCallsToComplete) noexcept
{
    const auto fn = ResolveRpcServerUnregisterIf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, waitForCallsToComplete);
}
/// @brief Dynamic wrapper for `RpcServerUnregisterIfEx` (ord=1491 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUnregisterIfEx = std::int32_t(CBNT_WINAPI*)(void* ifSpec, GUID* mgrTypeUuid, std::int32_t rundownContextHandles);
[[nodiscard]] inline std::expected<TFnRpcServerUnregisterIfEx, LoadError> ResolveRpcServerUnregisterIfEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUnregisterIfEx>(s_cache, ModuleName, "RpcServerUnregisterIfEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUnregisterIfEx(void* ifSpec, GUID* mgrTypeUuid, std::int32_t rundownContextHandles) noexcept
{
    const auto fn = ResolveRpcServerUnregisterIfEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, mgrTypeUuid, rundownContextHandles);
}
/// @brief Dynamic wrapper for `RpcServerUnsubscribeForNotification` (ord=1492 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUnsubscribeForNotification = std::int32_t(CBNT_WINAPI*)(void* binding, std::uint32_t notification, std::uint32_t* notificationsQueued);
[[nodiscard]] inline std::expected<TFnRpcServerUnsubscribeForNotification, LoadError> ResolveRpcServerUnsubscribeForNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUnsubscribeForNotification>(s_cache, ModuleName, "RpcServerUnsubscribeForNotification");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUnsubscribeForNotification(void* binding, std::uint32_t notification, std::uint32_t* notificationsQueued) noexcept
{
    const auto fn = ResolveRpcServerUnsubscribeForNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, notification, notificationsQueued);
}
/// @brief Dynamic wrapper for `RpcServerUseAllProtseqs` (ord=1493 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcServerUseAllProtseqs = std::int32_t(CBNT_WINAPI*)(std::uint32_t maxCalls, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseAllProtseqs, LoadError> ResolveRpcServerUseAllProtseqs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseAllProtseqs>(s_cache, ModuleName, "RpcServerUseAllProtseqs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseAllProtseqs(std::uint32_t maxCalls, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseAllProtseqs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxCalls, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseAllProtseqsEx` (ord=1494 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUseAllProtseqsEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t maxCalls, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseAllProtseqsEx, LoadError> ResolveRpcServerUseAllProtseqsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseAllProtseqsEx>(s_cache, ModuleName, "RpcServerUseAllProtseqsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseAllProtseqsEx(std::uint32_t maxCalls, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseAllProtseqsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxCalls, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseAllProtseqsIf` (ord=1495 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUseAllProtseqsIf = std::int32_t(CBNT_WINAPI*)(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseAllProtseqsIf, LoadError> ResolveRpcServerUseAllProtseqsIf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseAllProtseqsIf>(s_cache, ModuleName, "RpcServerUseAllProtseqsIf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseAllProtseqsIf(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseAllProtseqsIf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxCalls, ifSpec, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseAllProtseqsIfEx` (ord=1496 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseAllProtseqsIfEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseAllProtseqsIfEx, LoadError> ResolveRpcServerUseAllProtseqsIfEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseAllProtseqsIfEx>(s_cache, ModuleName, "RpcServerUseAllProtseqsIfEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseAllProtseqsIfEx(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseAllProtseqsIfEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxCalls, ifSpec, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqA` (ord=1497 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUseProtseqA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqA, LoadError> ResolveRpcServerUseProtseqA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqA>(s_cache, ModuleName, "RpcServerUseProtseqA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqA(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqEpA` (ord=1498 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqEpA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqEpA, LoadError> ResolveRpcServerUseProtseqEpA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqEpA>(s_cache, ModuleName, "RpcServerUseProtseqEpA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqEpA(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqEpA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, endpoint, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqEpExA` (ord=1499 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcServerUseProtseqEpExA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqEpExA, LoadError> ResolveRpcServerUseProtseqEpExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqEpExA>(s_cache, ModuleName, "RpcServerUseProtseqEpExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqEpExA(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqEpExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, endpoint, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqEpExW` (ord=1500 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcServerUseProtseqEpExW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqEpExW, LoadError> ResolveRpcServerUseProtseqEpExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqEpExW>(s_cache, ModuleName, "RpcServerUseProtseqEpExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqEpExW(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqEpExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, endpoint, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqEpW` (ord=1501 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqEpW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqEpW, LoadError> ResolveRpcServerUseProtseqEpW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqEpW>(s_cache, ModuleName, "RpcServerUseProtseqEpW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqEpW(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqEpW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, endpoint, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqExA` (ord=1502 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqExA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqExA, LoadError> ResolveRpcServerUseProtseqExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqExA>(s_cache, ModuleName, "RpcServerUseProtseqExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqExA(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqExW` (ord=1503 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqExW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqExW, LoadError> ResolveRpcServerUseProtseqExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqExW>(s_cache, ModuleName, "RpcServerUseProtseqExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqExW(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqIfA` (ord=1504 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqIfA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqIfA, LoadError> ResolveRpcServerUseProtseqIfA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqIfA>(s_cache, ModuleName, "RpcServerUseProtseqIfA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqIfA(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqIfA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, ifSpec, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqIfExA` (ord=1505 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcServerUseProtseqIfExA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqIfExA, LoadError> ResolveRpcServerUseProtseqIfExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqIfExA>(s_cache, ModuleName, "RpcServerUseProtseqIfExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqIfExA(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqIfExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, ifSpec, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqIfExW` (ord=1506 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRpcServerUseProtseqIfExW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqIfExW, LoadError> ResolveRpcServerUseProtseqIfExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqIfExW>(s_cache, ModuleName, "RpcServerUseProtseqIfExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqIfExW(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqIfExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, ifSpec, securityDescriptor, policy);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqIfW` (ord=1507 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcServerUseProtseqIfW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqIfW, LoadError> ResolveRpcServerUseProtseqIfW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqIfW>(s_cache, ModuleName, "RpcServerUseProtseqIfW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqIfW(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqIfW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, ifSpec, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerUseProtseqW` (ord=1508 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRpcServerUseProtseqW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRpcServerUseProtseqW, LoadError> ResolveRpcServerUseProtseqW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerUseProtseqW>(s_cache, ModuleName, "RpcServerUseProtseqW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcServerUseProtseqW(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor) noexcept
{
    const auto fn = ResolveRpcServerUseProtseqW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protseq, maxCalls, securityDescriptor);
}
/// @brief Dynamic wrapper for `RpcServerYield` (ord=1509 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcServerYield = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcServerYield, LoadError> ResolveRpcServerYield() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcServerYield>(s_cache, ModuleName, "RpcServerYield");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcServerYield() noexcept
{
    const auto fn = ResolveRpcServerYield();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RpcSmAllocate` (ord=1510 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSmAllocate = void*(CBNT_WINAPI*)(std::size_t size, std::int32_t* pStatus);
[[nodiscard]] inline std::expected<TFnRpcSmAllocate, LoadError> ResolveRpcSmAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmAllocate>(s_cache, ModuleName, "RpcSmAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRpcSmAllocate(std::size_t size, std::int32_t* pStatus) noexcept
{
    const auto fn = ResolveRpcSmAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size, pStatus);
}
/// @brief Dynamic wrapper for `RpcSmClientFree` (ord=1511 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSmClientFree = std::int32_t(CBNT_WINAPI*)(void* pNodeToFree);
[[nodiscard]] inline std::expected<TFnRpcSmClientFree, LoadError> ResolveRpcSmClientFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmClientFree>(s_cache, ModuleName, "RpcSmClientFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmClientFree(void* pNodeToFree) noexcept
{
    const auto fn = ResolveRpcSmClientFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNodeToFree);
}
/// @brief Dynamic wrapper for `RpcSmDestroyClientContext` (ord=1512 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSmDestroyClientContext = std::int32_t(CBNT_WINAPI*)(void** contextHandle);
[[nodiscard]] inline std::expected<TFnRpcSmDestroyClientContext, LoadError> ResolveRpcSmDestroyClientContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmDestroyClientContext>(s_cache, ModuleName, "RpcSmDestroyClientContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmDestroyClientContext(void** contextHandle) noexcept
{
    const auto fn = ResolveRpcSmDestroyClientContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextHandle);
}
/// @brief Dynamic wrapper for `RpcSmDisableAllocate` (ord=1513 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcSmDisableAllocate = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSmDisableAllocate, LoadError> ResolveRpcSmDisableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmDisableAllocate>(s_cache, ModuleName, "RpcSmDisableAllocate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmDisableAllocate() noexcept
{
    const auto fn = ResolveRpcSmDisableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcSmEnableAllocate` (ord=1514 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcSmEnableAllocate = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSmEnableAllocate, LoadError> ResolveRpcSmEnableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmEnableAllocate>(s_cache, ModuleName, "RpcSmEnableAllocate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmEnableAllocate() noexcept
{
    const auto fn = ResolveRpcSmEnableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcSmFree` (ord=1515 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSmFree = std::int32_t(CBNT_WINAPI*)(void* nodeToFree);
[[nodiscard]] inline std::expected<TFnRpcSmFree, LoadError> ResolveRpcSmFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmFree>(s_cache, ModuleName, "RpcSmFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmFree(void* nodeToFree) noexcept
{
    const auto fn = ResolveRpcSmFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nodeToFree);
}
/// @brief Dynamic wrapper for `RpcSmGetThreadHandle` (ord=1516 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSmGetThreadHandle = void*(CBNT_WINAPI*)(std::int32_t* pStatus);
[[nodiscard]] inline std::expected<TFnRpcSmGetThreadHandle, LoadError> ResolveRpcSmGetThreadHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmGetThreadHandle>(s_cache, ModuleName, "RpcSmGetThreadHandle");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRpcSmGetThreadHandle(std::int32_t* pStatus) noexcept
{
    const auto fn = ResolveRpcSmGetThreadHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStatus);
}
/// @brief Dynamic wrapper for `RpcSmSetClientAllocFree` (ord=1517 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSmSetClientAllocFree = std::int32_t(CBNT_WINAPI*)(void* clientAlloc, void* clientFree);
[[nodiscard]] inline std::expected<TFnRpcSmSetClientAllocFree, LoadError> ResolveRpcSmSetClientAllocFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmSetClientAllocFree>(s_cache, ModuleName, "RpcSmSetClientAllocFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmSetClientAllocFree(void* clientAlloc, void* clientFree) noexcept
{
    const auto fn = ResolveRpcSmSetClientAllocFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientAlloc, clientFree);
}
/// @brief Dynamic wrapper for `RpcSmSetThreadHandle` (ord=1518 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSmSetThreadHandle = std::int32_t(CBNT_WINAPI*)(void* id);
[[nodiscard]] inline std::expected<TFnRpcSmSetThreadHandle, LoadError> ResolveRpcSmSetThreadHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmSetThreadHandle>(s_cache, ModuleName, "RpcSmSetThreadHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmSetThreadHandle(void* id) noexcept
{
    const auto fn = ResolveRpcSmSetThreadHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(id);
}
/// @brief Dynamic wrapper for `RpcSmSwapClientAllocFree` (ord=1519 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcSmSwapClientAllocFree = std::int32_t(CBNT_WINAPI*)(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree);
[[nodiscard]] inline std::expected<TFnRpcSmSwapClientAllocFree, LoadError> ResolveRpcSmSwapClientAllocFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSmSwapClientAllocFree>(s_cache, ModuleName, "RpcSmSwapClientAllocFree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSmSwapClientAllocFree(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree) noexcept
{
    const auto fn = ResolveRpcSmSwapClientAllocFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientAlloc, clientFree, oldClientAlloc, oldClientFree);
}
/// @brief Dynamic wrapper for `RpcSsAllocate` (ord=1520 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSsAllocate = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnRpcSsAllocate, LoadError> ResolveRpcSsAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsAllocate>(s_cache, ModuleName, "RpcSsAllocate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRpcSsAllocate(std::size_t size) noexcept
{
    const auto fn = ResolveRpcSsAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `RpcSsContextLockExclusive` (ord=1521 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSsContextLockExclusive = std::int32_t(CBNT_WINAPI*)(void* serverBindingHandle, void* userContext);
[[nodiscard]] inline std::expected<TFnRpcSsContextLockExclusive, LoadError> ResolveRpcSsContextLockExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsContextLockExclusive>(s_cache, ModuleName, "RpcSsContextLockExclusive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSsContextLockExclusive(void* serverBindingHandle, void* userContext) noexcept
{
    const auto fn = ResolveRpcSsContextLockExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverBindingHandle, userContext);
}
/// @brief Dynamic wrapper for `RpcSsContextLockShared` (ord=1522 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSsContextLockShared = std::int32_t(CBNT_WINAPI*)(void* serverBindingHandle, void* userContext);
[[nodiscard]] inline std::expected<TFnRpcSsContextLockShared, LoadError> ResolveRpcSsContextLockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsContextLockShared>(s_cache, ModuleName, "RpcSsContextLockShared");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSsContextLockShared(void* serverBindingHandle, void* userContext) noexcept
{
    const auto fn = ResolveRpcSsContextLockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverBindingHandle, userContext);
}
/// @brief Dynamic wrapper for `RpcSsDestroyClientContext` (ord=1523 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSsDestroyClientContext = void(CBNT_WINAPI*)(void** contextHandle);
[[nodiscard]] inline std::expected<TFnRpcSsDestroyClientContext, LoadError> ResolveRpcSsDestroyClientContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsDestroyClientContext>(s_cache, ModuleName, "RpcSsDestroyClientContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsDestroyClientContext(void** contextHandle) noexcept
{
    const auto fn = ResolveRpcSsDestroyClientContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextHandle);
    return {};
}
/// @brief Dynamic wrapper for `RpcSsDisableAllocate` (ord=1524 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcSsDisableAllocate = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSsDisableAllocate, LoadError> ResolveRpcSsDisableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsDisableAllocate>(s_cache, ModuleName, "RpcSsDisableAllocate");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsDisableAllocate() noexcept
{
    const auto fn = ResolveRpcSsDisableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RpcSsDontSerializeContext` (ord=1525 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=RPCRT4.I_RpcSsDontSerializeContext).
using TFnRpcSsDontSerializeContext = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSsDontSerializeContext, LoadError> ResolveRpcSsDontSerializeContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsDontSerializeContext>(s_cache, ModuleName, "RpcSsDontSerializeContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsDontSerializeContext() noexcept
{
    const auto fn = ResolveRpcSsDontSerializeContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RpcSsEnableAllocate` (ord=1526 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcSsEnableAllocate = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSsEnableAllocate, LoadError> ResolveRpcSsEnableAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsEnableAllocate>(s_cache, ModuleName, "RpcSsEnableAllocate");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsEnableAllocate() noexcept
{
    const auto fn = ResolveRpcSsEnableAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RpcSsFree` (ord=1527 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSsFree = void(CBNT_WINAPI*)(void* nodeToFree);
[[nodiscard]] inline std::expected<TFnRpcSsFree, LoadError> ResolveRpcSsFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsFree>(s_cache, ModuleName, "RpcSsFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsFree(void* nodeToFree) noexcept
{
    const auto fn = ResolveRpcSsFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(nodeToFree);
    return {};
}
/// @brief Dynamic wrapper for `RpcSsGetContextBinding` (ord=1528 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSsGetContextBinding = std::int32_t(CBNT_WINAPI*)(void* contextHandle, void* binding);
[[nodiscard]] inline std::expected<TFnRpcSsGetContextBinding, LoadError> ResolveRpcSsGetContextBinding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsGetContextBinding>(s_cache, ModuleName, "RpcSsGetContextBinding");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcSsGetContextBinding(void* contextHandle, void* binding) noexcept
{
    const auto fn = ResolveRpcSsGetContextBinding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextHandle, binding);
}
/// @brief Dynamic wrapper for `RpcSsGetThreadHandle` (ord=1529 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcSsGetThreadHandle = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcSsGetThreadHandle, LoadError> ResolveRpcSsGetThreadHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsGetThreadHandle>(s_cache, ModuleName, "RpcSsGetThreadHandle");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRpcSsGetThreadHandle() noexcept
{
    const auto fn = ResolveRpcSsGetThreadHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcSsSetClientAllocFree` (ord=1530 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcSsSetClientAllocFree = void(CBNT_WINAPI*)(void* clientAlloc, void* clientFree);
[[nodiscard]] inline std::expected<TFnRpcSsSetClientAllocFree, LoadError> ResolveRpcSsSetClientAllocFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsSetClientAllocFree>(s_cache, ModuleName, "RpcSsSetClientAllocFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsSetClientAllocFree(void* clientAlloc, void* clientFree) noexcept
{
    const auto fn = ResolveRpcSsSetClientAllocFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(clientAlloc, clientFree);
    return {};
}
/// @brief Dynamic wrapper for `RpcSsSetThreadHandle` (ord=1531 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcSsSetThreadHandle = void(CBNT_WINAPI*)(void* id);
[[nodiscard]] inline std::expected<TFnRpcSsSetThreadHandle, LoadError> ResolveRpcSsSetThreadHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsSetThreadHandle>(s_cache, ModuleName, "RpcSsSetThreadHandle");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsSetThreadHandle(void* id) noexcept
{
    const auto fn = ResolveRpcSsSetThreadHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(id);
    return {};
}
/// @brief Dynamic wrapper for `RpcSsSwapClientAllocFree` (ord=1532 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRpcSsSwapClientAllocFree = void(CBNT_WINAPI*)(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree);
[[nodiscard]] inline std::expected<TFnRpcSsSwapClientAllocFree, LoadError> ResolveRpcSsSwapClientAllocFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcSsSwapClientAllocFree>(s_cache, ModuleName, "RpcSsSwapClientAllocFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcSsSwapClientAllocFree(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree) noexcept
{
    const auto fn = ResolveRpcSsSwapClientAllocFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(clientAlloc, clientFree, oldClientAlloc, oldClientFree);
    return {};
}
/// @brief Dynamic wrapper for `RpcStringBindingComposeA` (ord=1533 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcStringBindingComposeA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* objUuid, std::uint8_t* protSeq, std::uint8_t* networkAddr, std::uint8_t* endpoint, std::uint8_t* options, void* stringBinding);
[[nodiscard]] inline std::expected<TFnRpcStringBindingComposeA, LoadError> ResolveRpcStringBindingComposeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringBindingComposeA>(s_cache, ModuleName, "RpcStringBindingComposeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringBindingComposeA(std::uint8_t* objUuid, std::uint8_t* protSeq, std::uint8_t* networkAddr, std::uint8_t* endpoint, std::uint8_t* options, void* stringBinding) noexcept
{
    const auto fn = ResolveRpcStringBindingComposeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objUuid, protSeq, networkAddr, endpoint, options, stringBinding);
}
/// @brief Dynamic wrapper for `RpcStringBindingComposeW` (ord=1534 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcStringBindingComposeW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* objUuid, std::uint16_t* protSeq, std::uint16_t* networkAddr, std::uint16_t* endpoint, std::uint16_t* options, std::uint16_t** stringBinding);
[[nodiscard]] inline std::expected<TFnRpcStringBindingComposeW, LoadError> ResolveRpcStringBindingComposeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringBindingComposeW>(s_cache, ModuleName, "RpcStringBindingComposeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringBindingComposeW(std::uint16_t* objUuid, std::uint16_t* protSeq, std::uint16_t* networkAddr, std::uint16_t* endpoint, std::uint16_t* options, std::uint16_t** stringBinding) noexcept
{
    const auto fn = ResolveRpcStringBindingComposeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objUuid, protSeq, networkAddr, endpoint, options, stringBinding);
}
/// @brief Dynamic wrapper for `RpcStringBindingParseA` (ord=1535 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcStringBindingParseA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* stringBinding, void* objUuid, void* protseq, void* networkAddr, void* endpoint, void* networkOptions);
[[nodiscard]] inline std::expected<TFnRpcStringBindingParseA, LoadError> ResolveRpcStringBindingParseA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringBindingParseA>(s_cache, ModuleName, "RpcStringBindingParseA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringBindingParseA(std::uint8_t* stringBinding, void* objUuid, void* protseq, void* networkAddr, void* endpoint, void* networkOptions) noexcept
{
    const auto fn = ResolveRpcStringBindingParseA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringBinding, objUuid, protseq, networkAddr, endpoint, networkOptions);
}
/// @brief Dynamic wrapper for `RpcStringBindingParseW` (ord=1536 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRpcStringBindingParseW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* stringBinding, std::uint16_t** objUuid, std::uint16_t** protseq, std::uint16_t** networkAddr, std::uint16_t** endpoint, std::uint16_t** networkOptions);
[[nodiscard]] inline std::expected<TFnRpcStringBindingParseW, LoadError> ResolveRpcStringBindingParseW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringBindingParseW>(s_cache, ModuleName, "RpcStringBindingParseW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringBindingParseW(std::uint16_t* stringBinding, std::uint16_t** objUuid, std::uint16_t** protseq, std::uint16_t** networkAddr, std::uint16_t** endpoint, std::uint16_t** networkOptions) noexcept
{
    const auto fn = ResolveRpcStringBindingParseW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringBinding, objUuid, protseq, networkAddr, endpoint, networkOptions);
}
/// @brief Dynamic wrapper for `RpcStringFreeA` (ord=1537 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcStringFreeA = std::int32_t(CBNT_WINAPI*)(void* string);
[[nodiscard]] inline std::expected<TFnRpcStringFreeA, LoadError> ResolveRpcStringFreeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringFreeA>(s_cache, ModuleName, "RpcStringFreeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringFreeA(void* string) noexcept
{
    const auto fn = ResolveRpcStringFreeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `RpcStringFreeW` (ord=1538 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRpcStringFreeW = std::int32_t(CBNT_WINAPI*)(std::uint16_t** string);
[[nodiscard]] inline std::expected<TFnRpcStringFreeW, LoadError> ResolveRpcStringFreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcStringFreeW>(s_cache, ModuleName, "RpcStringFreeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcStringFreeW(std::uint16_t** string) noexcept
{
    const auto fn = ResolveRpcStringFreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `RpcTestCancel` (ord=1539 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRpcTestCancel = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRpcTestCancel, LoadError> ResolveRpcTestCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcTestCancel>(s_cache, ModuleName, "RpcTestCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcTestCancel() noexcept
{
    const auto fn = ResolveRpcTestCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RpcUserFree` (ord=1540 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRpcUserFree = void(CBNT_WINAPI*)(void* asyncHandle, void* pBuffer);
[[nodiscard]] inline std::expected<TFnRpcUserFree, LoadError> ResolveRpcUserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcUserFree>(s_cache, ModuleName, "RpcUserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRpcUserFree(void* asyncHandle, void* pBuffer) noexcept
{
    const auto fn = ResolveRpcUserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(asyncHandle, pBuffer);
    return {};
}
/// @brief Dynamic wrapper for `SimpleTypeAlignment` (ord=1541 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveSimpleTypeAlignmentData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "SimpleTypeAlignment");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSimpleTypeAlignmentAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SimpleTypeAlignment");
}
/// @brief Dynamic wrapper for `SimpleTypeBufferSize` (ord=1542 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveSimpleTypeBufferSizeData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "SimpleTypeBufferSize");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSimpleTypeBufferSizeAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SimpleTypeBufferSize");
}
/// @brief Dynamic wrapper for `SimpleTypeMemorySize` (ord=1543 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveSimpleTypeMemorySizeData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "SimpleTypeMemorySize");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSimpleTypeMemorySizeAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SimpleTypeMemorySize");
}
/// @brief Dynamic wrapper for `TowerConstruct` (ord=1544 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnTowerConstruct = std::uint32_t(CBNT_WINAPI*)(void* context, void* context2, const wchar_t* str1, std::uint8_t* src, std::uint8_t* outputBytes, char** outBuffer);
[[nodiscard]] inline std::expected<TFnTowerConstruct, LoadError> ResolveTowerConstruct() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTowerConstruct>(s_cache, ModuleName, "TowerConstruct");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTowerConstruct(void* context, void* context2, const wchar_t* str1, std::uint8_t* src, std::uint8_t* outputBytes, char** outBuffer) noexcept
{
    const auto fn = ResolveTowerConstruct();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, str1, src, outputBytes, outBuffer);
}
/// @brief Dynamic wrapper for `TowerExplode` (ord=1545 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnTowerExplode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, void* ifId, void* context, void** outPointer, void** outPointer2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnTowerExplode, LoadError> ResolveTowerExplode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTowerExplode>(s_cache, ModuleName, "TowerExplode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTowerExplode(std::uint32_t* outValue, void* ifId, void* context, void** outPointer, void** outPointer2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveTowerExplode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, ifId, context, outPointer, outPointer2, outQword);
}
/// @brief Dynamic wrapper for `UuidCompare` (ord=1546 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUuidCompare = std::int32_t(CBNT_WINAPI*)(GUID* uuid1, GUID* uuid2, std::int32_t* status);
[[nodiscard]] inline std::expected<TFnUuidCompare, LoadError> ResolveUuidCompare() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidCompare>(s_cache, ModuleName, "UuidCompare");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidCompare(GUID* uuid1, GUID* uuid2, std::int32_t* status) noexcept
{
    const auto fn = ResolveUuidCompare();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid1, uuid2, status);
}
/// @brief Dynamic wrapper for `UuidCreate` (ord=1547 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUuidCreate = std::int32_t(CBNT_WINAPI*)(GUID* uuid);
[[nodiscard]] inline std::expected<TFnUuidCreate, LoadError> ResolveUuidCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidCreate>(s_cache, ModuleName, "UuidCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidCreate(GUID* uuid) noexcept
{
    const auto fn = ResolveUuidCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid);
}
/// @brief Dynamic wrapper for `UuidCreateNil` (ord=1548 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUuidCreateNil = std::int32_t(CBNT_WINAPI*)(GUID* nilUuid);
[[nodiscard]] inline std::expected<TFnUuidCreateNil, LoadError> ResolveUuidCreateNil() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidCreateNil>(s_cache, ModuleName, "UuidCreateNil");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidCreateNil(GUID* nilUuid) noexcept
{
    const auto fn = ResolveUuidCreateNil();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nilUuid);
}
/// @brief Dynamic wrapper for `UuidCreateSequential` (ord=1549 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUuidCreateSequential = std::int32_t(CBNT_WINAPI*)(GUID* uuid);
[[nodiscard]] inline std::expected<TFnUuidCreateSequential, LoadError> ResolveUuidCreateSequential() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidCreateSequential>(s_cache, ModuleName, "UuidCreateSequential");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidCreateSequential(GUID* uuid) noexcept
{
    const auto fn = ResolveUuidCreateSequential();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid);
}
/// @brief Dynamic wrapper for `UuidEqual` (ord=1550 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUuidEqual = std::int32_t(CBNT_WINAPI*)(GUID* uuid1, GUID* uuid2, std::int32_t* status);
[[nodiscard]] inline std::expected<TFnUuidEqual, LoadError> ResolveUuidEqual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidEqual>(s_cache, ModuleName, "UuidEqual");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidEqual(GUID* uuid1, GUID* uuid2, std::int32_t* status) noexcept
{
    const auto fn = ResolveUuidEqual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid1, uuid2, status);
}
/// @brief Dynamic wrapper for `UuidFromStringA` (ord=1551 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidFromStringA = std::int32_t(CBNT_WINAPI*)(std::uint8_t* stringUuid, GUID* uuid);
[[nodiscard]] inline std::expected<TFnUuidFromStringA, LoadError> ResolveUuidFromStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidFromStringA>(s_cache, ModuleName, "UuidFromStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidFromStringA(std::uint8_t* stringUuid, GUID* uuid) noexcept
{
    const auto fn = ResolveUuidFromStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringUuid, uuid);
}
/// @brief Dynamic wrapper for `UuidFromStringW` (ord=1552 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidFromStringW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* stringUuid, GUID* uuid);
[[nodiscard]] inline std::expected<TFnUuidFromStringW, LoadError> ResolveUuidFromStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidFromStringW>(s_cache, ModuleName, "UuidFromStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidFromStringW(std::uint16_t* stringUuid, GUID* uuid) noexcept
{
    const auto fn = ResolveUuidFromStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringUuid, uuid);
}
/// @brief Dynamic wrapper for `UuidHash` (ord=1553 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidHash = std::uint16_t(CBNT_WINAPI*)(GUID* uuid, std::int32_t* status);
[[nodiscard]] inline std::expected<TFnUuidHash, LoadError> ResolveUuidHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidHash>(s_cache, ModuleName, "UuidHash");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeUuidHash(GUID* uuid, std::int32_t* status) noexcept
{
    const auto fn = ResolveUuidHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid, status);
}
/// @brief Dynamic wrapper for `UuidIsNil` (ord=1554 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidIsNil = std::int32_t(CBNT_WINAPI*)(GUID* uuid, std::int32_t* status);
[[nodiscard]] inline std::expected<TFnUuidIsNil, LoadError> ResolveUuidIsNil() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidIsNil>(s_cache, ModuleName, "UuidIsNil");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidIsNil(GUID* uuid, std::int32_t* status) noexcept
{
    const auto fn = ResolveUuidIsNil();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid, status);
}
/// @brief Dynamic wrapper for `UuidToStringA` (ord=1555 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidToStringA = std::int32_t(CBNT_WINAPI*)(const void* uuid, std::uint8_t** stringUuid);
[[nodiscard]] inline std::expected<TFnUuidToStringA, LoadError> ResolveUuidToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidToStringA>(s_cache, ModuleName, "UuidToStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidToStringA(const void* uuid, std::uint8_t** stringUuid) noexcept
{
    const auto fn = ResolveUuidToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid, stringUuid);
}
/// @brief Dynamic wrapper for `UuidToStringW` (ord=1556 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUuidToStringW = std::int32_t(CBNT_WINAPI*)(const void* uuid, std::uint16_t** stringUuid);
[[nodiscard]] inline std::expected<TFnUuidToStringW, LoadError> ResolveUuidToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUuidToStringW>(s_cache, ModuleName, "UuidToStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUuidToStringW(const void* uuid, std::uint16_t** stringUuid) noexcept
{
    const auto fn = ResolveUuidToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uuid, stringUuid);
}
/// @brief Dynamic wrapper for `pfnFreeRoutines` (ord=1018 | minBuild=26100 | abi=pe_data_export | syswow64Ret=0B).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolvepfnFreeRoutinesData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "pfnFreeRoutines");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolvepfnFreeRoutinesAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "pfnFreeRoutines");
}
/// @brief Dynamic wrapper for `pfnMarshallRoutines` (ord=1019 | minBuild=26100 | abi=pe_data_export | syswow64Ret=0B).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolvepfnMarshallRoutinesData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "pfnMarshallRoutines");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolvepfnMarshallRoutinesAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "pfnMarshallRoutines");
}
/// @brief Dynamic wrapper for `pfnSizeRoutines` (ord=1020 | minBuild=26100 | abi=pe_data_export | syswow64Ret=0B).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolvepfnSizeRoutinesData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "pfnSizeRoutines");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolvepfnSizeRoutinesAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "pfnSizeRoutines");
}
/// @brief Dynamic wrapper for `pfnUnmarshallRoutines` (ord=1021 | minBuild=26100 | abi=pe_data_export | syswow64Ret=0B).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolvepfnUnmarshallRoutinesData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "pfnUnmarshallRoutines");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolvepfnUnmarshallRoutinesAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "pfnUnmarshallRoutines");
}
} // namespace CbNt::Layers::RpcRt4
// clang-format on
