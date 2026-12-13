#pragma once
// clang-format off

/// @file Ole32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for ole32.dll.
/// @note COM / OLE runtime layer (above combase.dll + kernelbase.dll).
///       Total exports: 557 | Typed wrappers: 557/557 (100.0%: 557 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 508 | Data: 0 | Untyped: 0 | Forwarded: 297 | Undocumented: 532 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::Ole32
{
inline constexpr const wchar_t* ModuleName = L"ole32.dll";
inline constexpr std::string_view ModuleId = "ole32";
inline constexpr std::size_t kExportCount = 557U;
inline constexpr std::size_t kTypedWrapperCount = 557U;
inline constexpr std::size_t kSemanticTypedCount = 557U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 508U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 297U;
inline constexpr std::size_t kUndocumentedCount = 532U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 557U> kExports{{
    ExportDescriptor{ "", 800U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 801U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 803U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 804U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 820U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 821U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 822U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 823U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "BindMoniker", 836U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CLIPFORMAT_UserFree", 837U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.CLIPFORMAT_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLIPFORMAT_UserFree64", 838U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.CLIPFORMAT_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserFreeExt", 805U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLIPFORMAT_UserMarshal", 839U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserMarshal64", 840U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserMarshalExt", 806U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserSize", 841U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserSize64", 842U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserSizeExt", 807U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserUnmarshal", 843U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserUnmarshal64", 844U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.CLIPFORMAT_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserUnmarshalExt", 808U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLSIDFromOle1Class", 845U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-private-l1-1-1.CLSIDFromOle1Class", "GuidsAndStrings", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CLSIDFromProgID", 846U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CLSIDFromProgID", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLSIDFromProgIDEx", 847U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-2.CLSIDFromProgIDEx", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLSIDFromString", 848U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CLSIDFromString", "GuidAndMemory", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Connect", 849U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Connect", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Disconnect", 850U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Disconnect", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Release", 851U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Release", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_AddRef", 852U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_AddRef", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Connect", 853U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Connect", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Disconnect", 854U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Disconnect", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Invoke", 855U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Invoke", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_QueryInterface", 856U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_QueryInterface", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Release", 857U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Release", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_Connect", 858U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Connect", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer2_CountRefs", 859U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_CountRefs", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_Disconnect", 860U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Disconnect", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_QueryInterface", 861U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_QueryInterface", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CheckInitDde", 862U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CleanROTForApartment", 863U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "ClipboardProcessUninitialize", 809U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "CoAddRefServerProcess", 864U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoAddRefServerProcess", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoAicGetTokenForCOM", 865U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "CoAllowSetForegroundWindow", 866U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoAllowUnmarshalerCLSID", 867U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoAllowUnmarshalerCLSID", "GuidsAndStrings", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoBuildVersion", 868U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoCancelCall", 869U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoCancelCall", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCheckElevationEnabled", 870U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoCopyProxy", 871U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoCopyProxy", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCreateFreeThreadedMarshaler", 872U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoCreateFreeThreadedMarshaler", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCreateGuid", 873U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoCreateGuid", "GuidAndMemory", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoCreateInstance", 874U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 5, true, "api-ms-win-core-com-l1-1-0.CoCreateInstance", "ComRuntime", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CoCreateInstanceEx", 875U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 6, true, "api-ms-win-core-com-l1-1-0.CoCreateInstanceEx", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateInstanceFromApp", 876U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "api-ms-win-core-com-l1-1-0.CoCreateInstanceFromApp", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateObjectInContext", 877U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-com-private-l1-1-1.CoCreateObjectInContext", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CoDeactivateObject", 878U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoDeactivateObject", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoDecodeProxy", 879U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoDecodeProxy", "ComRuntime", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "CoDecrementMTAUsage", 880U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoDecrementMTAUsage", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisableCallCancellation", 881U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoDisableCallCancellation", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisconnectContext", 882U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoDisconnectContext", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisconnectObject", 883U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoDisconnectObject", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoDosDateTimeToFileTime", 884U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoEnableCallCancellation", 885U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoEnableCallCancellation", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoFileTimeNow", 886U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-2.CoFileTimeNow", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoFileTimeToDosDateTime", 887U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoFreeAllLibraries", 888U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoFreeLibrary", 889U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoFreeUnusedLibraries", 890U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoFreeUnusedLibraries", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoFreeUnusedLibrariesEx", 891U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoFreeUnusedLibrariesEx", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetActivationState", 892U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-private-l1-1-1.CoGetActivationState", "ComRuntime", AbiSource::PdbIpiVerified, 24, false },
    ExportDescriptor{ "CoGetApartmentID", 893U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoGetApartmentID", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetApartmentType", 894U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetApartmentType", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallContext", 895U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetCallContext", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallState", 896U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoGetCallState", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallerTID", 897U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoGetCallerTID", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCancelObject", 898U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoGetCancelObject", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetClassObject", 899U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-core-com-l1-1-0.CoGetClassObject", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoGetClassVersion", 900U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-private-l1-1-1.CoGetClassVersion", "ComRuntime", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "CoGetComCatalog", 901U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.GetCatalogHelper", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetContextToken", 902U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoGetContextToken", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCurrentLogicalThreadId", 903U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoGetCurrentLogicalThreadId", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCurrentProcess", 904U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoGetCurrentProcess", "ComCore", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoGetDefaultContext", 905U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoGetDefaultContext", "ComRuntime", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "CoGetInstanceFromFile", 906U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromFile", "ComRuntime", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoGetInstanceFromIStorage", 907U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromIStorage", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CoGetInterceptor", 908U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CoGetInterceptorForOle32", 909U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CoGetInterceptorFromTypeInfo", 910U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoGetInterfaceAndReleaseStream", 911U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoGetInterfaceAndReleaseStream", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetMalloc", 912U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetMalloc", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetMarshalSizeMax", 913U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "api-ms-win-core-com-l1-1-0.CoGetMarshalSizeMax", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoGetModuleType", 914U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoGetModuleType", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetObject", 915U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CoGetObjectContext", 916U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetObjectContext", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetPSClsid", 917U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetPSClsid", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetProcessIdentifier", 918U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoGetProcessIdentifier", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoGetStandardMarshal", 919U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "api-ms-win-core-com-l1-1-0.CoGetStandardMarshal", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoGetStdMarshalEx", 920U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoGetStdMarshalEx", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetSystemSecurityPermissions", 921U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoGetSystemSecurityPermissions", "ComRuntime", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "CoGetSystemWow64DirectoryW", 922U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetTreatAsClass", 923U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoGetTreatAsClass", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoHandlePriorityEventsFromMessagePump", 924U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "COMBASE.#111", "ComRuntime", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "CoImpersonateClient", 925U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoImpersonateClient", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoIncrementMTAUsage", 926U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoIncrementMTAUsage", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoInitialize", 927U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoInitializeEx", 928U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoInitializeEx", "ComCore", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoInitializeSecurity", 929U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 9, true, "api-ms-win-core-com-l1-1-0.CoInitializeSecurity", "ComRuntime", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CoInitializeWOW", 930U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoInstall", 931U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoInvalidateRemoteMachineBindings", 932U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoInvalidateRemoteMachineBindings", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoIsHandlerConnected", 933U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoIsHandlerConnected", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoIsOle1Class", 934U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-3-1.CoIsOle1Class", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoLoadLibrary", 935U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoLockObjectExternal", 936U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoLockObjectExternal", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoMarshalHresult", 937U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoMarshalHresult", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoMarshalInterThreadInterfaceInStream", 938U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoMarshalInterThreadInterfaceInStream", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoMarshalInterface", 939U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "api-ms-win-core-com-l1-1-0.CoMarshalInterface", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoPopServiceDomain", 940U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoPopServiceDomain", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoPushServiceDomain", 941U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoPushServiceDomain", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoQueryAuthenticationServices", 942U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoQueryAuthenticationServices", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoQueryClientBlanket", 943U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "api-ms-win-core-com-l1-1-0.CoQueryClientBlanket", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CoQueryProxyBlanket", 944U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "api-ms-win-core-com-l1-1-0.CoQueryProxyBlanket", "ComRuntime", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoQueryReleaseObject", 945U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoReactivateObject", 946U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoReactivateObject", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterActivationFilter", 947U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoRegisterActivationFilter", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterChannelHook", 948U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.#112", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterClassObject", 949U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-core-com-l1-1-0.CoRegisterClassObject", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoRegisterInitializeSpy", 950U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoRegisterInitializeSpy", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterMallocSpy", 951U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoRegisterMallocSpy", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterMessageFilter", 952U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterPSClsid", 953U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoRegisterPSClsid", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterSurrogate", 954U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoRegisterSurrogate", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterSurrogateEx", 955U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoReleaseMarshalData", 956U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoReleaseMarshalData", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoReleaseServerProcess", 957U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoReleaseServerProcess", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoResumeClassObjects", 958U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoResumeClassObjects", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoRetireServer", 959U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoRetireServer", "ComRuntime", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoRevertToSelf", 960U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoRevertToSelf", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoRevokeClassObject", 961U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoRevokeClassObject", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRevokeInitializeSpy", 962U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoRevokeInitializeSpy", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRevokeMallocSpy", 963U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-private-l1-1-1.CoRevokeMallocSpy", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoSetCancelObject", 964U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoSetCancelObject", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoSetMessageDispatcher", 965U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "COMBASE.#110", "ComRuntime", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoSetProxyBlanket", 966U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "api-ms-win-core-com-l1-1-0.CoSetProxyBlanket", "ComRuntime", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoSetState", 967U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "CoSuspendClassObjects", 968U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoSuspendClassObjects", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoSwitchCallContext", 969U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoSwitchCallContext", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoTaskMemAlloc", 970U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoTaskMemAlloc", "GuidAndMemory", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoTaskMemFree", 971U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.CoTaskMemFree", "GuidAndMemory", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoTaskMemRealloc", 972U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoTaskMemRealloc", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoTestCancel", 973U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoTestCancel", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoTreatAsClass", 974U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-3-1.CoTreatAsClass", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoTryGetInterceptorForAppModelVirtualization", 975U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CoUninitialize", 976U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 0, true, "api-ms-win-core-com-l1-1-0.CoUninitialize", "ComCore", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoUnloadingWOW", 977U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoUnmarshalHresult", 978U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.CoUnmarshalHresult", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoUnmarshalInterface", 979U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CoUnmarshalInterface", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoVrfCheckThreadState", 980U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoVrfCheckThreadState", "ComRuntime", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoVrfGetThreadState", 981U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoVrfGetThreadState", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoVrfReleaseThreadState", 982U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoVrfReleaseThreadState", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoWaitForMultipleHandles", 983U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-core-com-l1-1-0.CoWaitForMultipleHandles", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoWaitForMultipleObjects", 984U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-core-com-l1-1-0.CoWaitForMultipleObjects", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ComPs_NdrDllCanUnloadNow", 985U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ComPs_NdrDllGetClassObject", 986U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ComPs_NdrDllRegisterProxy", 987U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ComPs_NdrDllUnregisterProxy", 988U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CreateAntiMoniker", 989U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CreateBindCtx", 990U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateClassMoniker", 991U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateDataAdviseHolder", 992U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CreateDataCache", 993U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CreateErrorInfo", 994U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.CoCreateErrorInfo", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CreateFileMoniker", 995U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateGenericComposite", 996U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CreateILockBytesOnHGlobal", 997U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CreateItemMoniker", 998U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CreateObjrefMoniker", 999U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateOleAdviseHolder", 1000U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CreatePointerMoniker", 1001U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateStdProgressIndicator", 1002U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CreateStreamOnHGlobal", 1003U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.CreateStreamOnHGlobal", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DcomChannelSetHResult", 1004U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.DcomChannelSetHResult", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DdeBindToObject", 1005U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "DeletePatternAndExtensionTables", 1006U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "DestroyRunningObjectTable", 1007U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "DllDebugObjectRPCHook", 1008U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.DllDebugObjectRPCHook", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DllGetClassObject", 1009U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DllGetClassObjectWOW", 1010U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DllRegisterServer", 1011U, ExportKind::Function, DocStatus::Documented, 26100U, 0, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "DoDragDrop", 1012U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DragDropSetFDT", 1013U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "EnableHookObject", 1014U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.EnableHookObject", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "FindExt", 1015U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "FmtIdToPropStgName", 1016U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "FreePropVariantArray", 1017U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.FreePropVariantArray", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetActiveObjectExt", 1018U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetClassFile", 1019U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetConvertStg", 1020U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetDocumentBitStg", 1021U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "GetErrorInfo", 1022U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoGetErrorInfo", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetHGlobalFromILockBytes", 1023U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetHGlobalFromStream", 1024U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.GetHGlobalFromStream", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetHookInterface", 1025U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-com-private-l1-1-1.GetHookInterface", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "GetObjectFromRotByPath", 1026U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetRunningObjectTable", 1027U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HACCEL_UserFree", 1028U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HACCEL_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HACCEL_UserFree64", 1029U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HACCEL_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserMarshal", 1030U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserMarshal64", 1031U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserSize", 1032U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserSize64", 1033U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserUnmarshal", 1034U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserUnmarshal64", 1035U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HACCEL_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserFree", 1036U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HBITMAP_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HBITMAP_UserFree64", 1037U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HBITMAP_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserMarshal", 1038U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserMarshal64", 1039U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserSize", 1040U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserSize64", 1041U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserUnmarshal", 1042U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserUnmarshal64", 1043U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBITMAP_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBRUSH_UserFree", 1044U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HBRUSH_UserFree", "GeneralExports", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "HBRUSH_UserFree64", 1045U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HBRUSH_UserFree64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserMarshal", 1046U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserMarshal", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserMarshal64", 1047U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserMarshal64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserSize", 1048U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserSize", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserSize64", 1049U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserSize64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserUnmarshal", 1050U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserUnmarshal", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserUnmarshal64", 1051U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HBRUSH_UserUnmarshal64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HDC_UserFree", 1052U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HDC_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HDC_UserFree64", 1053U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HDC_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserMarshal", 1054U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserMarshal64", 1055U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserSize", 1056U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserSize64", 1057U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserUnmarshal", 1058U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserUnmarshal64", 1059U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HDC_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HENHMETAFILE_UserFree", 1060U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "HENHMETAFILE_UserFree64", 1061U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HENHMETAFILE_UserMarshal", 1062U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HENHMETAFILE_UserMarshal64", 1063U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HENHMETAFILE_UserSize", 1064U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HENHMETAFILE_UserSize64", 1065U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HENHMETAFILE_UserUnmarshal", 1066U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HENHMETAFILE_UserUnmarshal64", 1067U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HGLOBAL_UserFree", 1068U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HGLOBAL_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HGLOBAL_UserFree64", 1069U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HGLOBAL_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserMarshal", 1070U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserMarshal64", 1071U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserSize", 1072U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserSize64", 1073U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserUnmarshal", 1074U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserUnmarshal64", 1075U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HGLOBAL_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserFree", 1076U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HICON_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HICON_UserFree64", 1077U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HICON_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserMarshal", 1078U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserMarshal64", 1079U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserSize", 1080U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserSize64", 1081U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserUnmarshal", 1082U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserUnmarshal64", 1083U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HICON_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserFree", 1084U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HMENU_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HMENU_UserFree64", 1085U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HMENU_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserMarshal", 1086U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserMarshal64", 1087U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserSize", 1088U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserSize64", 1089U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserUnmarshal", 1090U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserUnmarshal64", 1091U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMENU_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMETAFILEPICT_UserFree", 1092U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "HMETAFILEPICT_UserFree64", 1093U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILEPICT_UserMarshal", 1094U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILEPICT_UserMarshal64", 1095U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILEPICT_UserSize", 1096U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILEPICT_UserSize64", 1097U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILEPICT_UserUnmarshal", 1098U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILEPICT_UserUnmarshal64", 1099U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILE_UserFree", 1100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "HMETAFILE_UserFree64", 1101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILE_UserMarshal", 1102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILE_UserMarshal64", 1103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILE_UserSize", 1104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILE_UserSize64", 1105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMETAFILE_UserUnmarshal", 1106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "HMETAFILE_UserUnmarshal64", 1107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HMONITOR_UserFree", 1108U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HMONITOR_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HMONITOR_UserFree64", 1109U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HMONITOR_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserMarshal", 1110U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserMarshal64", 1111U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserSize", 1112U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserSize64", 1113U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserUnmarshal", 1114U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserUnmarshal64", 1115U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HMONITOR_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserFree", 1116U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HPALETTE_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HPALETTE_UserFree64", 1117U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HPALETTE_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserFreeExt", 810U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HPALETTE_UserMarshal", 1118U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserMarshal64", 1119U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserMarshalExt", 811U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserSize", 1120U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserSize64", 1121U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserSizeExt", 812U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserUnmarshal", 1122U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserUnmarshal64", 1123U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HPALETTE_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserUnmarshalExt", 813U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserFree", 1124U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HRGN_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HRGN_UserMarshal", 1125U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HRGN_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserSize", 1126U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HRGN_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserUnmarshal", 1127U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HRGN_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserFree", 1128U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HWND_UserFree", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HWND_UserFree64", 1129U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "COMBASE.HWND_UserFree64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserFree64Ext", 814U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HWND_UserFreeExt", 815U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HWND_UserMarshal", 1130U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserMarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserMarshal64", 1131U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserMarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserMarshal64Ext", 816U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HWND_UserMarshalExt", 817U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserSize", 1132U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserSize", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserSize64", 1133U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserSize64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserSize64Ext", 818U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HWND_UserSizeExt", 819U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserUnmarshal", 1134U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserUnmarshal", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserUnmarshal64", 1135U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "COMBASE.HWND_UserUnmarshal64", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserUnmarshal64Ext", 824U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HWND_UserUnmarshalExt", 825U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HkOleRegisterObject", 1136U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-com-private-l1-1-1.HkOleRegisterObject", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "IIDFromString", 1137U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.IIDFromString", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IsAccelerator", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "IsEqualGUID", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GuidsAndStrings", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "IsRoInitializeASTAAllowedInDesktop", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsValidIid", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsValidInterface", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsValidPtrIn", 1143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "IsValidPtrOut", 1144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "MkParseDisplayName", 1145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "MonikerCommonPrefixWith", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "MonikerLoadTypeLib", 826U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "MonikerRelativePathTo", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NdrOleInitializeExtension", 1148U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.NdrOleInitializeExtension", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrProxyForwardingFunction10", 1149U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction10", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction11", 1150U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction11", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction12", 1151U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction12", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction13", 1152U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction13", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction14", 1153U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction14", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction15", 1154U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction15", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction16", 1155U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction16", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction17", 1156U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction17", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction18", 1157U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction18", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction19", 1158U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction19", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction20", 1159U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction20", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction21", 1160U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction21", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction22", 1161U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction22", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction23", 1162U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction23", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction24", 1163U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction24", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction25", 1164U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction25", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction26", 1165U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction26", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction27", 1166U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction27", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction28", 1167U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction28", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction29", 1168U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction29", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction3", 1169U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction3", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction30", 1170U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction30", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction31", 1171U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction31", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction32", 1172U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction32", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction4", 1173U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction4", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction5", 1174U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction5", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction6", 1175U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction6", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction7", 1176U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction7", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction8", 1177U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction8", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction9", 1178U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction9", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "ObjectStublessClient10", 1179U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient10", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient11", 1180U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient11", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient12", 1181U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient12", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient13", 1182U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient13", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient14", 1183U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient14", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient15", 1184U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient15", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient16", 1185U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient16", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient17", 1186U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient17", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient18", 1187U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient18", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient19", 1188U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient19", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient20", 1189U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient20", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient21", 1190U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient21", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient22", 1191U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient22", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient23", 1192U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient23", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient24", 1193U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient24", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient25", 1194U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient25", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient26", 1195U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient26", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient27", 1196U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient27", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient28", 1197U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient28", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient29", 1198U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient29", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient3", 1199U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient3", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient30", 1200U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient30", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient31", 1201U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient31", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient32", 1202U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient32", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient4", 1203U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient4", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient5", 1204U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient5", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient6", 1205U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient6", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient7", 1206U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient7", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient8", 1207U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient8", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient9", 1208U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient9", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Ole32DllGetClassObject", 1209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "OleBuildVersion", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "OleConvertIStorageToOLESTREAM", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleConvertIStorageToOLESTREAMEx", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleConvertOLESTREAMToIStorage", 1213U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleConvertOLESTREAMToIStorage2", 1214U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "OleConvertOLESTREAMToIStorageEx", 1215U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleConvertOLESTREAMToIStorageEx2", 1216U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "OleCreate", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 28, false },
    ExportDescriptor{ "OleCreateDefaultHandler", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "OleCreateEmbeddingHelper", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "OleCreateEx", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "OleCreateFontIndirectExt", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "OleCreateFromData", 1222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleCreateFromDataEx", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "OleCreateFromFile", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 32, false },
    ExportDescriptor{ "OleCreateFromFileEx", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 52, false },
    ExportDescriptor{ "OleCreateLink", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleCreateLinkEx", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "OleCreateLinkFromData", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleCreateLinkFromDataEx", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "OleCreateLinkToFile", 1230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleCreateLinkToFileEx", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "OleCreateMenuDescriptor", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleCreatePictureIndirectExt", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "OleCreatePropertyFrameIndirectExt", 1234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "OleCreateStaticFromData", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "OleDestroyMenuDescriptor", 1236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleDoAutoConvert", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleDraw", 1238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "OleDuplicateData", 1239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleFlushClipboard", 1240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "OleGetAutoConvert", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleGetClipboard", 1242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleGetClipboardWithEnterpriseInfo", 1243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "OleGetIconOfClass", 1244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleGetIconOfFile", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleGetPackageClipboardOwner", 802U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "OleIconToCursorExt", 1246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "OleInitialize", 1247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleInitializeWOW", 1248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "OleIsCurrentClipboard", 1249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleIsRunning", 1250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleLoad", 1251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "OleLoadFromStream", 1252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "OleLoadPictureExt", 1253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "OleLoadPictureFileExt", 1254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::ManualOracleVerified, 32, false },
    ExportDescriptor{ "OleLoadPicturePathExt", 1255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "OleLockRunning", 1256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleMetafilePictFromIconAndLabel", 1257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "OleNoteObjectVisible", 1258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleQueryCreateFromData", 1259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleQueryLinkFromData", 1260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleRegEnumFormatEtc", 1261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleRegEnumVerbs", 1262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleRegGetMiscStatus", 1263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleRegGetUserType", 1264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleReleaseEnumVerbCache", 1265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "OleRun", 1266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleSave", 1267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleSavePictureFileExt", 1268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "OleSaveToStream", 1269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "OleSetAutoConvert", 1270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleSetClipboard", 1271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OleSetContainedObject", 1272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OleSetMenuDescriptor", 1273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "OleTranslateAccelerator", 1274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OleTranslateColorExt", 1275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "OleUninitialize", 1276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "ComRuntime", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "OpenOrCreateStream", 1277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ProgIDFromCLSID", 1278U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.ProgIDFromCLSID", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PropStgNameToFmtId", 1279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PropSysAllocString", 1280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "PropSysFreeString", 1281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "PropVariantChangeType", 1282U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "PropVariantClear", 1283U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 1, true, "api-ms-win-core-com-l1-1-0.PropVariantClear", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PropVariantCopy", 1284U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.PropVariantCopy", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReadClassStg", 1285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReadClassStm", 1286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReadFmtUserTypeStg", 1287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ReadOleStg", 1288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ReadStorageProperties", 827U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReadStringStream", 1289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RegisterActiveObjectExt", 1290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RegisterDragDrop", 1291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReleaseStgMedium", 1292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RevokeActiveObjectExt", 1293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "RevokeDragDrop", 1294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RoGetAgileReference", 1295U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-com-l1-1-1.RoGetAgileReference", "ComRuntime", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "SNB_UserFree", 1296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SNB_UserFree64", 1297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "SNB_UserMarshal", 1298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SNB_UserMarshal64", 1299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "SNB_UserSize", 1300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SNB_UserSize64", 1301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "SNB_UserUnmarshal", 1302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SNB_UserUnmarshal64", 1303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "STGMEDIUM_UserFree", 1304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "STGMEDIUM_UserFree64", 1305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "STGMEDIUM_UserFreeExt", 828U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "STGMEDIUM_UserMarshal", 1306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "STGMEDIUM_UserMarshal64", 1307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "STGMEDIUM_UserMarshalExt", 829U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "STGMEDIUM_UserSize", 1308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "STGMEDIUM_UserSize64", 1309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "STGMEDIUM_UserSizeExt", 830U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "STGMEDIUM_UserUnmarshal", 1310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "STGMEDIUM_UserUnmarshal64", 1311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "STGMEDIUM_UserUnmarshalExt", 831U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SetConvertStg", 1312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetDocumentBitStg", 1313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SetErrorInfo", 1314U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.CoSetErrorInfo", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetOleautModule", 832U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SetWOWThunkGlobalPtr", 1315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "StdTypesGetClassObject", 833U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StdTypesRegisterServer", 834U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "StgConvertPropertyToVariant", 1316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StgConvertVariantToProperty", 1317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "StgCreateDocfile", 1318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StgCreateDocfileOnILockBytes", 1319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StgCreatePropSetStg", 1320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StgCreatePropStg", 1321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "StgCreateStorageEx", 1322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "StgGetIFillLockBytesOnFile", 1323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StgGetIFillLockBytesOnILockBytes", 1324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StgIsStorageFile", 1325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StgIsStorageILockBytes", 1326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StgOpenAsyncDocfileOnIFillLockBytes", 1327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StgOpenPropStg", 1328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "StgOpenStorage", 1329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "StgOpenStorageEx", 1330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "StgOpenStorageOnHandle", 1331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "StgOpenStorageOnILockBytes", 1332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "StgPropertyLengthAsVariant", 1333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StgSetTimes", 1334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StringFromCLSID", 1335U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.StringFromCLSID", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StringFromGUID2", 1336U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 3, true, "api-ms-win-core-com-l1-1-0.StringFromGUID2", "GuidAndMemory", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StringFromIID", 1337U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-l1-1-0.StringFromIID", "GuidsAndStrings", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UpdateDCOMSettings", 1338U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-core-com-private-l1-1-1.UpdateDCOMSettings", "GeneralExports", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "UpdateProcessTracing", 1339U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-com-private-l1-1-1.UpdateProcessTracing", "GeneralExports", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "UtConvertDvtd16toDvtd32", 1340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "UtConvertDvtd32toDvtd16", 1341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "UtGetDvtd16Info", 1342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "UtGetDvtd32Info", 1343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserFree", 1344U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "COMBASE.WdtpInterfacePointer_UserFree", "GeneralExports", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserFree64", 1345U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "COMBASE.WdtpInterfacePointer_UserFree64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserMarshal", 1346U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "COMBASE.WdtpInterfacePointer_UserMarshal", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserMarshal64", 1347U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "COMBASE.WdtpInterfacePointer_UserMarshal64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserSize", 1348U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "COMBASE.WdtpInterfacePointer_UserSize", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserSize64", 1349U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "COMBASE.WdtpInterfacePointer_UserSize64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserUnmarshal", 1350U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "COMBASE.WdtpInterfacePointer_UserUnmarshal", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserUnmarshal64", 1351U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "COMBASE.WdtpInterfacePointer_UserUnmarshal64", "GeneralExports", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WriteClassStg", 1352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WriteClassStm", 1353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WriteFmtUserTypeStg", 1354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "StorageAndMarshaling", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WriteOleStg", 1355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "ComRuntime", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WriteStorageProperties", 835U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WriteStringStream", 1356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "StorageAndMarshaling", AbiSource::CrossDllOracleVerified, 8, false },
}};

/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=800 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_800 = std::int32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_800, LoadError> ResolveOrdinal_800() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_800>(s_cache, ModuleName, 800U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_800(void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_800();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief PDB-named `ole32!OleRundownClipboardBroker` (SysWOW64 `ret 0`, RVA 0x42B20). (ord=801 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_801 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_801, LoadError> ResolveOrdinal_801() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_801>(s_cache, ModuleName, 801U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_801() noexcept
{
    const auto fn = ResolveOrdinal_801();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief PDB-named `ole32!OleInitClipboardBroker` (SysWOW64 `ret 0`, RVA 0x37840). (ord=803 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_803 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_803, LoadError> ResolveOrdinal_803() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_803>(s_cache, ModuleName, 803U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_803() noexcept
{
    const auto fn = ResolveOrdinal_803();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=804 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_804 = std::int32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_804, LoadError> ResolveOrdinal_804() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_804>(s_cache, ModuleName, 804U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_804(void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_804();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=820 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_820 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_820, LoadError> ResolveOrdinal_820() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_820>(s_cache, ModuleName, 820U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_820(HWND window, void* context) noexcept
{
    const auto fn = ResolveOrdinal_820();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=821 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_821 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_821, LoadError> ResolveOrdinal_821() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_821>(s_cache, ModuleName, 821U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_821(void* context) noexcept
{
    const auto fn = ResolveOrdinal_821();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=822 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_822 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_822, LoadError> ResolveOrdinal_822() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_822>(s_cache, ModuleName, 822U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_822(void* context, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_822();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=823 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_823 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, const void* inputBuffer, void** outPointer, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_823, LoadError> ResolveOrdinal_823() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_823>(s_cache, ModuleName, 823U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_823(void* context, std::int32_t value, const void* inputBuffer, void** outPointer, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_823();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, inputBuffer, outPointer, contextValue);
}
/// @brief Dynamic wrapper for `BindMoniker` (ord=836 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBindMoniker = std::int32_t(CBNT_WINAPI*)(void* pmk, std::uint32_t grfOpt, const GUID* iidResult, void** ppvResult);
[[nodiscard]] inline std::expected<TFnBindMoniker, LoadError> ResolveBindMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBindMoniker>(s_cache, ModuleName, "BindMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBindMoniker(void* pmk, std::uint32_t grfOpt, const GUID* iidResult, void** ppvResult) noexcept
{
    const auto fn = ResolveBindMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmk, grfOpt, iidResult, ppvResult);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserFree` (ord=837 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.CLIPFORMAT_UserFree).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserFree64` (ord=838 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.CLIPFORMAT_UserFree64).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserFreeExt` (ord=805 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCLIPFORMAT_UserFreeExt = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserFreeExt, LoadError> ResolveCLIPFORMAT_UserFreeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserFreeExt>(s_cache, ModuleName, "CLIPFORMAT_UserFreeExt");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCLIPFORMAT_UserFreeExt(std::uint32_t* rpcFlags, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserFreeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserMarshal` (ord=839 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.CLIPFORMAT_UserMarshal).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserMarshal64` (ord=840 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.CLIPFORMAT_UserMarshal64).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserMarshalExt` (ord=806 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserMarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserMarshalExt, LoadError> ResolveCLIPFORMAT_UserMarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserMarshalExt>(s_cache, ModuleName, "CLIPFORMAT_UserMarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserMarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserSize` (ord=841 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.CLIPFORMAT_UserSize).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserSize64` (ord=842 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.CLIPFORMAT_UserSize64).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserSizeExt` (ord=807 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserSizeExt = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserSizeExt, LoadError> ResolveCLIPFORMAT_UserSizeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserSizeExt>(s_cache, ModuleName, "CLIPFORMAT_UserSizeExt");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCLIPFORMAT_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserSizeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserUnmarshal` (ord=843 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.CLIPFORMAT_UserUnmarshal).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserUnmarshal64` (ord=844 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.CLIPFORMAT_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `CLIPFORMAT_UserUnmarshalExt` (ord=808 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserUnmarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserUnmarshalExt, LoadError> ResolveCLIPFORMAT_UserUnmarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserUnmarshalExt>(s_cache, ModuleName, "CLIPFORMAT_UserUnmarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserUnmarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLSIDFromOle1Class` (ord=845 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-private-l1-1-1.CLSIDFromOle1Class).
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
/// @brief Dynamic wrapper for `CLSIDFromProgID` (ord=846 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CLSIDFromProgID).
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
/// @brief Dynamic wrapper for `CLSIDFromProgIDEx` (ord=847 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-2.CLSIDFromProgIDEx).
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
/// @brief Dynamic wrapper for `CLSIDFromString` (ord=848 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CLSIDFromString).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Connect` (ord=849 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Connect).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Disconnect` (ord=850 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Disconnect).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Release` (ord=851 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Release).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_AddRef` (ord=852 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_AddRef).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Connect` (ord=853 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Connect).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Disconnect` (ord=854 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Disconnect).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Invoke` (ord=855 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Invoke).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_QueryInterface` (ord=856 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_QueryInterface).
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
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Release` (ord=857 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Release).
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
/// @brief Dynamic wrapper for `CStdStubBuffer2_Connect` (ord=858 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Connect).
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
/// @brief Dynamic wrapper for `CStdStubBuffer2_CountRefs` (ord=859 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_CountRefs).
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
/// @brief Dynamic wrapper for `CStdStubBuffer2_Disconnect` (ord=860 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Disconnect).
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
/// @brief Dynamic wrapper for `CStdStubBuffer2_QueryInterface` (ord=861 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_QueryInterface).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=862 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnCheckInitDde = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnCheckInitDde, LoadError> ResolveCheckInitDde() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCheckInitDde>(s_cache, ModuleName, "CheckInitDde");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCheckInitDde(std::int32_t value) noexcept
{
    const auto fn = ResolveCheckInitDde();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=863 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnCleanROTForApartment = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCleanROTForApartment, LoadError> ResolveCleanROTForApartment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCleanROTForApartment>(s_cache, ModuleName, "CleanROTForApartment");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCleanROTForApartment() noexcept
{
    const auto fn = ResolveCleanROTForApartment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=809 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnClipboardProcessUninitialize = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnClipboardProcessUninitialize, LoadError> ResolveClipboardProcessUninitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnClipboardProcessUninitialize>(s_cache, ModuleName, "ClipboardProcessUninitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeClipboardProcessUninitialize() noexcept
{
    const auto fn = ResolveClipboardProcessUninitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CoAddRefServerProcess` (ord=864 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoAddRefServerProcess).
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
/// @brief Dynamic wrapper for `CoAicGetTokenForCOM` (ord=865 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
using TFnCoAicGetTokenForCOM = std::uintptr_t(CBNT_WINAPI*)(void* hwndParent, const wchar_t* desktop, void* guid, const wchar_t* friendlyName, const wchar_t* serverBinary, const wchar_t* iconReference, const wchar_t* requestorPath, std::uint32_t dwRunLevel, std::uint32_t dwClientFlags, std::int32_t fAdjustTokenSD, HANDLE hTokenIn, void** phNewToken);
[[nodiscard]] inline std::expected<TFnCoAicGetTokenForCOM, LoadError> ResolveCoAicGetTokenForCOM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoAicGetTokenForCOM>(s_cache, ModuleName, "CoAicGetTokenForCOM");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCoAicGetTokenForCOM(void* hwndParent, const wchar_t* desktop, void* guid, const wchar_t* friendlyName, const wchar_t* serverBinary, const wchar_t* iconReference, const wchar_t* requestorPath, std::uint32_t dwRunLevel, std::uint32_t dwClientFlags, std::int32_t fAdjustTokenSD, HANDLE hTokenIn, void** phNewToken) noexcept
{
    const auto fn = ResolveCoAicGetTokenForCOM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, desktop, guid, friendlyName, serverBinary, iconReference, requestorPath, dwRunLevel, dwClientFlags, fAdjustTokenSD, hTokenIn, phNewToken);
}
/// @brief Dynamic wrapper for `CoAllowSetForegroundWindow` (ord=866 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoAllowSetForegroundWindow = std::int32_t(CBNT_WINAPI*)(void* pUnk, void* reserved);
[[nodiscard]] inline std::expected<TFnCoAllowSetForegroundWindow, LoadError> ResolveCoAllowSetForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoAllowSetForegroundWindow>(s_cache, ModuleName, "CoAllowSetForegroundWindow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoAllowSetForegroundWindow(void* pUnk, void* reserved) noexcept
{
    const auto fn = ResolveCoAllowSetForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk, reserved);
}
/// @brief Dynamic wrapper for `CoAllowUnmarshalerCLSID` (ord=867 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoAllowUnmarshalerCLSID).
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
/// @brief Dynamic wrapper for `CoBuildVersion` (ord=868 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoBuildVersion = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoBuildVersion, LoadError> ResolveCoBuildVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoBuildVersion>(s_cache, ModuleName, "CoBuildVersion");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoBuildVersion() noexcept
{
    const auto fn = ResolveCoBuildVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoCancelCall` (ord=869 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoCancelCall).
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
/// @brief Dynamic wrapper for `CoCheckElevationEnabled` (ord=870 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoCheckElevationEnabled = std::uint32_t(CBNT_WINAPI*)(std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnCoCheckElevationEnabled, LoadError> ResolveCoCheckElevationEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCheckElevationEnabled>(s_cache, ModuleName, "CoCheckElevationEnabled");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoCheckElevationEnabled(std::int32_t* outInt) noexcept
{
    const auto fn = ResolveCoCheckElevationEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt);
}
/// @brief Dynamic wrapper for `CoCopyProxy` (ord=871 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoCopyProxy).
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
/// @brief Dynamic wrapper for `CoCreateFreeThreadedMarshaler` (ord=872 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoCreateFreeThreadedMarshaler).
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
/// @brief Dynamic wrapper for `CoCreateGuid` (ord=873 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoCreateGuid).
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
/// @brief Dynamic wrapper for `CoCreateInstance` (ord=874 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-com-l1-1-0.CoCreateInstance).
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
/// @brief Dynamic wrapper for `CoCreateInstanceEx` (ord=875 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-l1-1-0.CoCreateInstanceEx).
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
/// @brief Dynamic wrapper for `CoCreateInstanceFromApp` (ord=876 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-l1-1-0.CoCreateInstanceFromApp).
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
/// @brief Dynamic wrapper for `CoCreateObjectInContext` (ord=877 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-com-private-l1-1-1.CoCreateObjectInContext).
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
/// @brief Dynamic wrapper for `CoDeactivateObject` (ord=878 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoDeactivateObject).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=879 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B | fwd=api-ms-win-core-com-l1-1-0.CoDecodeProxy)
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
/// @brief Dynamic wrapper for `CoDecrementMTAUsage` (ord=880 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoDecrementMTAUsage).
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
/// @brief Dynamic wrapper for `CoDisableCallCancellation` (ord=881 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoDisableCallCancellation).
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
/// @brief Dynamic wrapper for `CoDisconnectContext` (ord=882 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoDisconnectContext).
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
/// @brief Dynamic wrapper for `CoDisconnectObject` (ord=883 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoDisconnectObject).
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
/// @brief Dynamic wrapper for `CoDosDateTimeToFileTime` (ord=884 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoDosDateTimeToFileTime = std::int32_t(CBNT_WINAPI*)(std::uint16_t nDosDate, std::uint16_t nDosTime, FILETIME* fileTime);
[[nodiscard]] inline std::expected<TFnCoDosDateTimeToFileTime, LoadError> ResolveCoDosDateTimeToFileTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDosDateTimeToFileTime>(s_cache, ModuleName, "CoDosDateTimeToFileTime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDosDateTimeToFileTime(std::uint16_t nDosDate, std::uint16_t nDosTime, FILETIME* fileTime) noexcept
{
    const auto fn = ResolveCoDosDateTimeToFileTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nDosDate, nDosTime, fileTime);
}
/// @brief Dynamic wrapper for `CoEnableCallCancellation` (ord=885 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoEnableCallCancellation).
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
/// @brief Dynamic wrapper for `CoFileTimeNow` (ord=886 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-2.CoFileTimeNow).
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
/// @brief Dynamic wrapper for `CoFileTimeToDosDateTime` (ord=887 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoFileTimeToDosDateTime = std::int32_t(CBNT_WINAPI*)(FILETIME* fileTime, std::uint16_t* dosDate, std::uint16_t* dosTime);
[[nodiscard]] inline std::expected<TFnCoFileTimeToDosDateTime, LoadError> ResolveCoFileTimeToDosDateTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFileTimeToDosDateTime>(s_cache, ModuleName, "CoFileTimeToDosDateTime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoFileTimeToDosDateTime(FILETIME* fileTime, std::uint16_t* dosDate, std::uint16_t* dosTime) noexcept
{
    const auto fn = ResolveCoFileTimeToDosDateTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileTime, dosDate, dosTime);
}
/// @brief Dynamic wrapper for `CoFreeAllLibraries` (ord=888 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoFreeAllLibraries = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoFreeAllLibraries, LoadError> ResolveCoFreeAllLibraries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFreeAllLibraries>(s_cache, ModuleName, "CoFreeAllLibraries");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoFreeAllLibraries() noexcept
{
    const auto fn = ResolveCoFreeAllLibraries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CoFreeLibrary` (ord=889 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoFreeLibrary = void(CBNT_WINAPI*)(HINSTANCE hInst);
[[nodiscard]] inline std::expected<TFnCoFreeLibrary, LoadError> ResolveCoFreeLibrary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFreeLibrary>(s_cache, ModuleName, "CoFreeLibrary");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoFreeLibrary(HINSTANCE hInst) noexcept
{
    const auto fn = ResolveCoFreeLibrary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hInst);
    return {};
}
/// @brief Dynamic wrapper for `CoFreeUnusedLibraries` (ord=890 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoFreeUnusedLibraries).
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
/// @brief Dynamic wrapper for `CoFreeUnusedLibrariesEx` (ord=891 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoFreeUnusedLibrariesEx).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=892 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetActivationState)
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
/// @brief Dynamic wrapper for `CoGetApartmentID` (ord=893 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetApartmentID).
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
/// @brief Dynamic wrapper for `CoGetApartmentType` (ord=894 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetApartmentType).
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
/// @brief Dynamic wrapper for `CoGetCallContext` (ord=895 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetCallContext).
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
/// @brief Dynamic wrapper for `CoGetCallState` (ord=896 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetCallState).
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
/// @brief Dynamic wrapper for `CoGetCallerTID` (ord=897 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoGetCallerTID).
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
/// @brief Dynamic wrapper for `CoGetCancelObject` (ord=898 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoGetCancelObject).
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
/// @brief Dynamic wrapper for `CoGetClassObject` (ord=899 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-com-l1-1-0.CoGetClassObject).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=900 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetClassVersion)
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
/// @brief Dynamic wrapper for `CoGetComCatalog` (ord=901 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.GetCatalogHelper).
using TFnCoGetComCatalog = std::int32_t(CBNT_WINAPI*)(void* objectContext, void** outPointer);
[[nodiscard]] inline std::expected<TFnCoGetComCatalog, LoadError> ResolveCoGetComCatalog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetComCatalog>(s_cache, ModuleName, "CoGetComCatalog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetComCatalog(void* objectContext, void** outPointer) noexcept
{
    const auto fn = ResolveCoGetComCatalog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outPointer);
}
/// @brief Dynamic wrapper for `CoGetContextToken` (ord=902 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoGetContextToken).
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
/// @brief Dynamic wrapper for `CoGetCurrentLogicalThreadId` (ord=903 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoGetCurrentLogicalThreadId).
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
/// @brief Dynamic wrapper for `CoGetCurrentProcess` (ord=904 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoGetCurrentProcess).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=905 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoGetDefaultContext)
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
/// @brief Dynamic wrapper for `CoGetInstanceFromFile` (ord=906 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromFile).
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
/// @brief Dynamic wrapper for `CoGetInstanceFromIStorage` (ord=907 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromIStorage).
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
/// @brief Dynamic wrapper for `CoGetInterceptor` (ord=908 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCoGetInterceptor = std::int32_t(CBNT_WINAPI*)(const GUID* iidIntercepted, void* punkOuter, const GUID* iid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetInterceptor, LoadError> ResolveCoGetInterceptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInterceptor>(s_cache, ModuleName, "CoGetInterceptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInterceptor(const GUID* iidIntercepted, void* punkOuter, const GUID* iid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetInterceptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iidIntercepted, punkOuter, iid, ppv);
}
/// @brief Dynamic wrapper for `CoGetInterceptorForOle32` (ord=909 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCoGetInterceptorForOle32 = std::int32_t(CBNT_WINAPI*)(void* iidIntercepted, void* punkOuter, void* iid, char** ppv);
[[nodiscard]] inline std::expected<TFnCoGetInterceptorForOle32, LoadError> ResolveCoGetInterceptorForOle32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInterceptorForOle32>(s_cache, ModuleName, "CoGetInterceptorForOle32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInterceptorForOle32(void* iidIntercepted, void* punkOuter, void* iid, char** ppv) noexcept
{
    const auto fn = ResolveCoGetInterceptorForOle32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iidIntercepted, punkOuter, iid, ppv);
}
/// @brief Dynamic wrapper for `CoGetInterceptorFromTypeInfo` (ord=910 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoGetInterceptorFromTypeInfo = std::int32_t(CBNT_WINAPI*)(const GUID* iidIntercepted, void* punkOuter, void* typeInfo, const GUID* iid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetInterceptorFromTypeInfo, LoadError> ResolveCoGetInterceptorFromTypeInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInterceptorFromTypeInfo>(s_cache, ModuleName, "CoGetInterceptorFromTypeInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInterceptorFromTypeInfo(const GUID* iidIntercepted, void* punkOuter, void* typeInfo, const GUID* iid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetInterceptorFromTypeInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iidIntercepted, punkOuter, typeInfo, iid, ppv);
}
/// @brief Dynamic wrapper for `CoGetInterfaceAndReleaseStream` (ord=911 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoGetInterfaceAndReleaseStream).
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
/// @brief Dynamic wrapper for `CoGetMalloc` (ord=912 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetMalloc).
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
/// @brief Dynamic wrapper for `CoGetMarshalSizeMax` (ord=913 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-l1-1-0.CoGetMarshalSizeMax).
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
/// @brief Dynamic wrapper for `CoGetModuleType` (ord=914 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetModuleType).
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
/// @brief Dynamic wrapper for `CoGetObject` (ord=915 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCoGetObject = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName, void* pBindOptions, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetObject, LoadError> ResolveCoGetObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetObject>(s_cache, ModuleName, "CoGetObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetObject(const wchar_t* pszName, void* pBindOptions, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, pBindOptions, riid, ppv);
}
/// @brief Dynamic wrapper for `CoGetObjectContext` (ord=916 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetObjectContext).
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
/// @brief Dynamic wrapper for `CoGetPSClsid` (ord=917 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetPSClsid).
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
/// @brief Dynamic wrapper for `CoGetProcessIdentifier` (ord=918 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetProcessIdentifier).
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
/// @brief Dynamic wrapper for `CoGetStandardMarshal` (ord=919 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-l1-1-0.CoGetStandardMarshal).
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
/// @brief Dynamic wrapper for `CoGetStdMarshalEx` (ord=920 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoGetStdMarshalEx).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=921 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetSystemSecurityPermissions)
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
/// @brief Dynamic wrapper for `CoGetSystemWow64DirectoryW` (ord=922 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetSystemWow64DirectoryW = std::uint32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t uSize);
[[nodiscard]] inline std::expected<TFnCoGetSystemWow64DirectoryW, LoadError> ResolveCoGetSystemWow64DirectoryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetSystemWow64DirectoryW>(s_cache, ModuleName, "CoGetSystemWow64DirectoryW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoGetSystemWow64DirectoryW(wchar_t* buffer, std::uint32_t uSize) noexcept
{
    const auto fn = ResolveCoGetSystemWow64DirectoryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, uSize);
}
/// @brief Dynamic wrapper for `CoGetTreatAsClass` (ord=923 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoGetTreatAsClass).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=924 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B | fwd=COMBASE.#111)
using TFnCoHandlePriorityEventsFromMessagePump = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoHandlePriorityEventsFromMessagePump, LoadError> ResolveCoHandlePriorityEventsFromMessagePump() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoHandlePriorityEventsFromMessagePump>(s_cache, ModuleName, "CoHandlePriorityEventsFromMessagePump");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoHandlePriorityEventsFromMessagePump() noexcept
{
    const auto fn = ResolveCoHandlePriorityEventsFromMessagePump();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CoImpersonateClient` (ord=925 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoImpersonateClient).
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
/// @brief Dynamic wrapper for `CoIncrementMTAUsage` (ord=926 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoIncrementMTAUsage).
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
/// @brief Dynamic wrapper for `CoInitialize` (ord=927 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoInitialize = std::int32_t(CBNT_WINAPI*)(void* pvReserved);
[[nodiscard]] inline std::expected<TFnCoInitialize, LoadError> ResolveCoInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInitialize>(s_cache, ModuleName, "CoInitialize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInitialize(void* pvReserved) noexcept
{
    const auto fn = ResolveCoInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvReserved);
}
/// @brief Dynamic wrapper for `CoInitializeEx` (ord=928 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoInitializeEx).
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
/// @brief Dynamic wrapper for `CoInitializeSecurity` (ord=929 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B | fwd=api-ms-win-core-com-l1-1-0.CoInitializeSecurity).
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
/// @brief Cross-DLL semantic thunk matching CoInitializeWOW (exact x86_bytes=8). (ord=930 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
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
/// @brief Dynamic wrapper for `CoInstall` (ord=931 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoInstall = std::int32_t(CBNT_WINAPI*)(void* pbc, std::uint32_t dwFlags, void* pClassSpec, void* pQuery, wchar_t* pszCodeBase);
[[nodiscard]] inline std::expected<TFnCoInstall, LoadError> ResolveCoInstall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInstall>(s_cache, ModuleName, "CoInstall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInstall(void* pbc, std::uint32_t dwFlags, void* pClassSpec, void* pQuery, wchar_t* pszCodeBase) noexcept
{
    const auto fn = ResolveCoInstall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbc, dwFlags, pClassSpec, pQuery, pszCodeBase);
}
/// @brief Dynamic wrapper for `CoInvalidateRemoteMachineBindings` (ord=932 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoInvalidateRemoteMachineBindings).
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
/// @brief Dynamic wrapper for `CoIsHandlerConnected` (ord=933 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoIsHandlerConnected).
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
/// @brief Dynamic wrapper for `CoIsOle1Class` (ord=934 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-3-1.CoIsOle1Class).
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
/// @brief Dynamic wrapper for `CoLoadLibrary` (ord=935 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoLoadLibrary = HINSTANCE(CBNT_WINAPI*)(wchar_t* libName, std::int32_t bAutoFree);
[[nodiscard]] inline std::expected<TFnCoLoadLibrary, LoadError> ResolveCoLoadLibrary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoLoadLibrary>(s_cache, ModuleName, "CoLoadLibrary");
}
[[nodiscard]] inline std::expected<HINSTANCE, LoadError> InvokeCoLoadLibrary(wchar_t* libName, std::int32_t bAutoFree) noexcept
{
    const auto fn = ResolveCoLoadLibrary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libName, bAutoFree);
}
/// @brief Dynamic wrapper for `CoLockObjectExternal` (ord=936 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoLockObjectExternal).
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
/// @brief Dynamic wrapper for `CoMarshalHresult` (ord=937 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoMarshalHresult).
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
/// @brief Dynamic wrapper for `CoMarshalInterThreadInterfaceInStream` (ord=938 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoMarshalInterThreadInterfaceInStream).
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
/// @brief Dynamic wrapper for `CoMarshalInterface` (ord=939 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-core-com-l1-1-0.CoMarshalInterface).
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
/// @brief Dynamic wrapper for `CoPopServiceDomain` (ord=940 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoPopServiceDomain).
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
/// @brief Dynamic wrapper for `CoPushServiceDomain` (ord=941 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoPushServiceDomain).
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
/// @brief Dynamic wrapper for `CoQueryAuthenticationServices` (ord=942 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoQueryAuthenticationServices).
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
/// @brief Dynamic wrapper for `CoQueryClientBlanket` (ord=943 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=api-ms-win-core-com-l1-1-0.CoQueryClientBlanket).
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
/// @brief Dynamic wrapper for `CoQueryProxyBlanket` (ord=944 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=api-ms-win-core-com-l1-1-0.CoQueryProxyBlanket).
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
/// @brief Dynamic wrapper for `CoQueryReleaseObject` (ord=945 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoQueryReleaseObject = std::uintptr_t(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnCoQueryReleaseObject, LoadError> ResolveCoQueryReleaseObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoQueryReleaseObject>(s_cache, ModuleName, "CoQueryReleaseObject");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCoQueryReleaseObject(void* targetObject) noexcept
{
    const auto fn = ResolveCoQueryReleaseObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject);
}
/// @brief Dynamic wrapper for `CoReactivateObject` (ord=946 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoReactivateObject).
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
/// @brief Dynamic wrapper for `CoRegisterActivationFilter` (ord=947 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoRegisterActivationFilter).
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
/// @brief Dynamic wrapper for `CoRegisterChannelHook` (ord=948 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.#112).
using TFnCoRegisterChannelHook = std::int32_t(CBNT_WINAPI*)(const GUID* extensionUuid, void* pChannelHook);
[[nodiscard]] inline std::expected<TFnCoRegisterChannelHook, LoadError> ResolveCoRegisterChannelHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterChannelHook>(s_cache, ModuleName, "CoRegisterChannelHook");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterChannelHook(const GUID* extensionUuid, void* pChannelHook) noexcept
{
    const auto fn = ResolveCoRegisterChannelHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(extensionUuid, pChannelHook);
}
/// @brief Dynamic wrapper for `CoRegisterClassObject` (ord=949 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-com-l1-1-0.CoRegisterClassObject).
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
/// @brief Dynamic wrapper for `CoRegisterInitializeSpy` (ord=950 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoRegisterInitializeSpy).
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
/// @brief Dynamic wrapper for `CoRegisterMallocSpy` (ord=951 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoRegisterMallocSpy).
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
/// @brief Dynamic wrapper for `CoRegisterMessageFilter` (ord=952 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CoRegisterPSClsid` (ord=953 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoRegisterPSClsid).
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
/// @brief Dynamic wrapper for `CoRegisterSurrogate` (ord=954 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoRegisterSurrogate).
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
/// @brief Dynamic wrapper for `CoRegisterSurrogateEx` (ord=955 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CoReleaseMarshalData` (ord=956 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoReleaseMarshalData).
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
/// @brief Dynamic wrapper for `CoReleaseServerProcess` (ord=957 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoReleaseServerProcess).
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
/// @brief Dynamic wrapper for `CoResumeClassObjects` (ord=958 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoResumeClassObjects).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=959 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoRetireServer)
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
/// @brief Dynamic wrapper for `CoRevertToSelf` (ord=960 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoRevertToSelf).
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
/// @brief Dynamic wrapper for `CoRevokeClassObject` (ord=961 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoRevokeClassObject).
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
/// @brief Dynamic wrapper for `CoRevokeInitializeSpy` (ord=962 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoRevokeInitializeSpy).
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
/// @brief Dynamic wrapper for `CoRevokeMallocSpy` (ord=963 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-private-l1-1-1.CoRevokeMallocSpy).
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
/// @brief Dynamic wrapper for `CoSetCancelObject` (ord=964 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoSetCancelObject).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=965 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B | fwd=COMBASE.#110)
using TFnCoSetMessageDispatcher = void(CBNT_WINAPI*)(void* iMessageDispatcher);
[[nodiscard]] inline std::expected<TFnCoSetMessageDispatcher, LoadError> ResolveCoSetMessageDispatcher() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetMessageDispatcher>(s_cache, ModuleName, "CoSetMessageDispatcher");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoSetMessageDispatcher(void* iMessageDispatcher) noexcept
{
    const auto fn = ResolveCoSetMessageDispatcher();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(iMessageDispatcher);
    return {};
}
/// @brief Dynamic wrapper for `CoSetProxyBlanket` (ord=966 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=api-ms-win-core-com-l1-1-0.CoSetProxyBlanket).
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
/// @brief Retired OLE/COM CoSetState stub returning S_FALSE (ICF-folded, 4B stdcall). (ord=967 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnCoSetState = std::int32_t(CBNT_WINAPI*)(void* stateObject);
[[nodiscard]] inline std::expected<TFnCoSetState, LoadError> ResolveCoSetState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetState>(s_cache, ModuleName, "CoSetState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSetState(void* stateObject) noexcept
{
    const auto fn = ResolveCoSetState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateObject);
}
/// @brief Dynamic wrapper for `CoSuspendClassObjects` (ord=968 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoSuspendClassObjects).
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
/// @brief Dynamic wrapper for `CoSwitchCallContext` (ord=969 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoSwitchCallContext).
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
/// @brief Dynamic wrapper for `CoTaskMemAlloc` (ord=970 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoTaskMemAlloc).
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
/// @brief Dynamic wrapper for `CoTaskMemFree` (ord=971 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.CoTaskMemFree).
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
/// @brief Dynamic wrapper for `CoTaskMemRealloc` (ord=972 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoTaskMemRealloc).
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
/// @brief Dynamic wrapper for `CoTestCancel` (ord=973 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoTestCancel).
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
/// @brief Dynamic wrapper for `CoTreatAsClass` (ord=974 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-3-1.CoTreatAsClass).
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
/// @brief Dynamic wrapper for `CoTryGetInterceptorForAppModelVirtualization` (ord=975 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCoTryGetInterceptorForAppModelVirtualization = std::int32_t(CBNT_WINAPI*)(void* iidIntercepted, void* punkOuter, const void* iid, char** ppv);
[[nodiscard]] inline std::expected<TFnCoTryGetInterceptorForAppModelVirtualization, LoadError> ResolveCoTryGetInterceptorForAppModelVirtualization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTryGetInterceptorForAppModelVirtualization>(s_cache, ModuleName, "CoTryGetInterceptorForAppModelVirtualization");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoTryGetInterceptorForAppModelVirtualization(void* iidIntercepted, void* punkOuter, const void* iid, char** ppv) noexcept
{
    const auto fn = ResolveCoTryGetInterceptorForAppModelVirtualization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iidIntercepted, punkOuter, iid, ppv);
}
/// @brief Dynamic wrapper for `CoUninitialize` (ord=976 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-l1-1-0.CoUninitialize).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=977 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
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
/// @brief Dynamic wrapper for `CoUnmarshalHresult` (ord=978 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.CoUnmarshalHresult).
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
/// @brief Dynamic wrapper for `CoUnmarshalInterface` (ord=979 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CoUnmarshalInterface).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=980 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoVrfCheckThreadState)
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
/// @brief Dynamic wrapper for `CoVrfGetThreadState` (ord=981 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoVrfGetThreadState).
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
/// @brief Dynamic wrapper for `CoVrfReleaseThreadState` (ord=982 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoVrfReleaseThreadState).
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
/// @brief Dynamic wrapper for `CoWaitForMultipleHandles` (ord=983 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-com-l1-1-0.CoWaitForMultipleHandles).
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
/// @brief Dynamic wrapper for `CoWaitForMultipleObjects` (ord=984 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-com-l1-1-0.CoWaitForMultipleObjects).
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
/// @brief Dynamic wrapper for `ComPs_NdrDllCanUnloadNow` (ord=985 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnComPs_NdrDllCanUnloadNow = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnComPs_NdrDllCanUnloadNow, LoadError> ResolveComPs_NdrDllCanUnloadNow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnComPs_NdrDllCanUnloadNow>(s_cache, ModuleName, "ComPs_NdrDllCanUnloadNow");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeComPs_NdrDllCanUnloadNow(void* context) noexcept
{
    const auto fn = ResolveComPs_NdrDllCanUnloadNow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `ComPs_NdrDllGetClassObject` (ord=986 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnComPs_NdrDllGetClassObject = std::int32_t(CBNT_WINAPI*)(const void* buf2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer, std::uint64_t* outQword, void* context);
[[nodiscard]] inline std::expected<TFnComPs_NdrDllGetClassObject, LoadError> ResolveComPs_NdrDllGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnComPs_NdrDllGetClassObject>(s_cache, ModuleName, "ComPs_NdrDllGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeComPs_NdrDllGetClassObject(const void* buf2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer, std::uint64_t* outQword, void* context) noexcept
{
    const auto fn = ResolveComPs_NdrDllGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buf2, contextValue, contextValue2, outPointer, outQword, context);
}
/// @brief Dynamic wrapper for `ComPs_NdrDllRegisterProxy` (ord=987 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnComPs_NdrDllRegisterProxy = std::uintptr_t(CBNT_WINAPI*)(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal);
[[nodiscard]] inline std::expected<TFnComPs_NdrDllRegisterProxy, LoadError> ResolveComPs_NdrDllRegisterProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnComPs_NdrDllRegisterProxy>(s_cache, ModuleName, "ComPs_NdrDllRegisterProxy");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeComPs_NdrDllRegisterProxy(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal) noexcept
{
    const auto fn = ResolveComPs_NdrDllRegisterProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDll, pProxyFileList, pclsid, rgiidNoCallFrame, rgiidNoMarshal);
}
/// @brief Dynamic wrapper for `ComPs_NdrDllUnregisterProxy` (ord=988 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnComPs_NdrDllUnregisterProxy = std::uintptr_t(CBNT_WINAPI*)(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal);
[[nodiscard]] inline std::expected<TFnComPs_NdrDllUnregisterProxy, LoadError> ResolveComPs_NdrDllUnregisterProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnComPs_NdrDllUnregisterProxy>(s_cache, ModuleName, "ComPs_NdrDllUnregisterProxy");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeComPs_NdrDllUnregisterProxy(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal) noexcept
{
    const auto fn = ResolveComPs_NdrDllUnregisterProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDll, pProxyFileList, pclsid, rgiidNoCallFrame, rgiidNoMarshal);
}
/// @brief Dynamic wrapper for `CreateAntiMoniker` (ord=989 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCreateAntiMoniker = std::int32_t(CBNT_WINAPI*)(void* ppmk);
[[nodiscard]] inline std::expected<TFnCreateAntiMoniker, LoadError> ResolveCreateAntiMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateAntiMoniker>(s_cache, ModuleName, "CreateAntiMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateAntiMoniker(void* ppmk) noexcept
{
    const auto fn = ResolveCreateAntiMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppmk);
}
/// @brief Dynamic wrapper for `CreateBindCtx` (ord=990 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCreateBindCtx = std::int32_t(CBNT_WINAPI*)(std::uint32_t reserved, void* ppbc);
[[nodiscard]] inline std::expected<TFnCreateBindCtx, LoadError> ResolveCreateBindCtx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateBindCtx>(s_cache, ModuleName, "CreateBindCtx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateBindCtx(std::uint32_t reserved, void* ppbc) noexcept
{
    const auto fn = ResolveCreateBindCtx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved, ppbc);
}
/// @brief Dynamic wrapper for `CreateClassMoniker` (ord=991 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCreateClassMoniker = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, void* ppmk);
[[nodiscard]] inline std::expected<TFnCreateClassMoniker, LoadError> ResolveCreateClassMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateClassMoniker>(s_cache, ModuleName, "CreateClassMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateClassMoniker(const GUID* rclsid, void* ppmk) noexcept
{
    const auto fn = ResolveCreateClassMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, ppmk);
}
/// @brief Dynamic wrapper for `CreateDataAdviseHolder` (ord=992 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCreateDataAdviseHolder = std::int32_t(CBNT_WINAPI*)(void* ppDAHolder);
[[nodiscard]] inline std::expected<TFnCreateDataAdviseHolder, LoadError> ResolveCreateDataAdviseHolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateDataAdviseHolder>(s_cache, ModuleName, "CreateDataAdviseHolder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateDataAdviseHolder(void* ppDAHolder) noexcept
{
    const auto fn = ResolveCreateDataAdviseHolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppDAHolder);
}
/// @brief Dynamic wrapper for `CreateDataCache` (ord=993 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCreateDataCache = std::int32_t(CBNT_WINAPI*)(void* pUnkOuter, const GUID* rclsid, const GUID* iid, void** ppv);
[[nodiscard]] inline std::expected<TFnCreateDataCache, LoadError> ResolveCreateDataCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateDataCache>(s_cache, ModuleName, "CreateDataCache");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateDataCache(void* pUnkOuter, const GUID* rclsid, const GUID* iid, void** ppv) noexcept
{
    const auto fn = ResolveCreateDataCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnkOuter, rclsid, iid, ppv);
}
/// @brief Dynamic wrapper for `CreateErrorInfo` (ord=994 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.CoCreateErrorInfo).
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
/// @brief Dynamic wrapper for `CreateFileMoniker` (ord=995 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCreateFileMoniker = std::int32_t(CBNT_WINAPI*)(const wchar_t* pathName, void* ppmk);
[[nodiscard]] inline std::expected<TFnCreateFileMoniker, LoadError> ResolveCreateFileMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateFileMoniker>(s_cache, ModuleName, "CreateFileMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateFileMoniker(const wchar_t* pathName, void* ppmk) noexcept
{
    const auto fn = ResolveCreateFileMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName, ppmk);
}
/// @brief Dynamic wrapper for `CreateGenericComposite` (ord=996 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCreateGenericComposite = std::int32_t(CBNT_WINAPI*)(void* pmkFirst, void* pmkRest, void* ppmkComposite);
[[nodiscard]] inline std::expected<TFnCreateGenericComposite, LoadError> ResolveCreateGenericComposite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateGenericComposite>(s_cache, ModuleName, "CreateGenericComposite");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateGenericComposite(void* pmkFirst, void* pmkRest, void* ppmkComposite) noexcept
{
    const auto fn = ResolveCreateGenericComposite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkFirst, pmkRest, ppmkComposite);
}
/// @brief Dynamic wrapper for `CreateILockBytesOnHGlobal` (ord=997 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCreateILockBytesOnHGlobal = std::int32_t(CBNT_WINAPI*)(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* pplkbyt);
[[nodiscard]] inline std::expected<TFnCreateILockBytesOnHGlobal, LoadError> ResolveCreateILockBytesOnHGlobal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateILockBytesOnHGlobal>(s_cache, ModuleName, "CreateILockBytesOnHGlobal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateILockBytesOnHGlobal(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* pplkbyt) noexcept
{
    const auto fn = ResolveCreateILockBytesOnHGlobal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hGlobal, fDeleteOnRelease, pplkbyt);
}
/// @brief Dynamic wrapper for `CreateItemMoniker` (ord=998 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCreateItemMoniker = std::int32_t(CBNT_WINAPI*)(const wchar_t* delim, const wchar_t* item, void* ppmk);
[[nodiscard]] inline std::expected<TFnCreateItemMoniker, LoadError> ResolveCreateItemMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateItemMoniker>(s_cache, ModuleName, "CreateItemMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateItemMoniker(const wchar_t* delim, const wchar_t* item, void* ppmk) noexcept
{
    const auto fn = ResolveCreateItemMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(delim, item, ppmk);
}
/// @brief Dynamic wrapper for `CreateObjrefMoniker` (ord=999 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCreateObjrefMoniker = std::int32_t(CBNT_WINAPI*)(void* punk, void* ppmk);
[[nodiscard]] inline std::expected<TFnCreateObjrefMoniker, LoadError> ResolveCreateObjrefMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateObjrefMoniker>(s_cache, ModuleName, "CreateObjrefMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateObjrefMoniker(void* punk, void* ppmk) noexcept
{
    const auto fn = ResolveCreateObjrefMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, ppmk);
}
/// @brief Dynamic wrapper for `CreateOleAdviseHolder` (ord=1000 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCreateOleAdviseHolder = std::int32_t(CBNT_WINAPI*)(void* ppOAHolder);
[[nodiscard]] inline std::expected<TFnCreateOleAdviseHolder, LoadError> ResolveCreateOleAdviseHolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateOleAdviseHolder>(s_cache, ModuleName, "CreateOleAdviseHolder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateOleAdviseHolder(void* ppOAHolder) noexcept
{
    const auto fn = ResolveCreateOleAdviseHolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppOAHolder);
}
/// @brief Dynamic wrapper for `CreatePointerMoniker` (ord=1001 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCreatePointerMoniker = std::int32_t(CBNT_WINAPI*)(void* punk, void* ppmk);
[[nodiscard]] inline std::expected<TFnCreatePointerMoniker, LoadError> ResolveCreatePointerMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreatePointerMoniker>(s_cache, ModuleName, "CreatePointerMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreatePointerMoniker(void* punk, void* ppmk) noexcept
{
    const auto fn = ResolveCreatePointerMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, ppmk);
}
/// @brief Dynamic wrapper for `CreateStdProgressIndicator` (ord=1002 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCreateStdProgressIndicator = std::int32_t(CBNT_WINAPI*)(HWND hwndParent, const wchar_t* pszTitle, void* pIbscCaller, void** ppIbsc);
[[nodiscard]] inline std::expected<TFnCreateStdProgressIndicator, LoadError> ResolveCreateStdProgressIndicator() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStdProgressIndicator>(s_cache, ModuleName, "CreateStdProgressIndicator");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStdProgressIndicator(HWND hwndParent, const wchar_t* pszTitle, void* pIbscCaller, void** ppIbsc) noexcept
{
    const auto fn = ResolveCreateStdProgressIndicator();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, pszTitle, pIbscCaller, ppIbsc);
}
/// @brief Dynamic wrapper for `CreateStreamOnHGlobal` (ord=1003 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.CreateStreamOnHGlobal).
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
/// @brief Dynamic wrapper for `DcomChannelSetHResult` (ord=1004 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.DcomChannelSetHResult).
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
/// @brief Dynamic wrapper for `DdeBindToObject` (ord=1005 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnDdeBindToObject = std::int32_t(CBNT_WINAPI*)(wchar_t* pszSrc, void* clsid, std::int32_t value, void* tempPath, void** ppv);
[[nodiscard]] inline std::expected<TFnDdeBindToObject, LoadError> ResolveDdeBindToObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDdeBindToObject>(s_cache, ModuleName, "DdeBindToObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDdeBindToObject(wchar_t* pszSrc, void* clsid, std::int32_t value, void* tempPath, void** ppv) noexcept
{
    const auto fn = ResolveDdeBindToObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc, clsid, value, tempPath, ppv);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1006 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnDeletePatternAndExtensionTables = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDeletePatternAndExtensionTables, LoadError> ResolveDeletePatternAndExtensionTables() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeletePatternAndExtensionTables>(s_cache, ModuleName, "DeletePatternAndExtensionTables");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDeletePatternAndExtensionTables() noexcept
{
    const auto fn = ResolveDeletePatternAndExtensionTables();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1007 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnDestroyRunningObjectTable = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDestroyRunningObjectTable, LoadError> ResolveDestroyRunningObjectTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDestroyRunningObjectTable>(s_cache, ModuleName, "DestroyRunningObjectTable");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDestroyRunningObjectTable() noexcept
{
    const auto fn = ResolveDestroyRunningObjectTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `DllDebugObjectRPCHook` (ord=1008 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.DllDebugObjectRPCHook).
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
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=1009 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `DllGetClassObjectWOW` (ord=1010 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDllGetClassObjectWOW = std::int32_t(CBNT_WINAPI*)(const void* rclsid, const void* riid, void* ppv);
[[nodiscard]] inline std::expected<TFnDllGetClassObjectWOW, LoadError> ResolveDllGetClassObjectWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllGetClassObjectWOW>(s_cache, ModuleName, "DllGetClassObjectWOW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllGetClassObjectWOW(const void* rclsid, const void* riid, void* ppv) noexcept
{
    const auto fn = ResolveDllGetClassObjectWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, ppv);
}
/// @brief Dynamic wrapper for `DllRegisterServer` (ord=1011 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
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
/// @brief Dynamic wrapper for `DoDragDrop` (ord=1012 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDoDragDrop = std::int32_t(CBNT_WINAPI*)(void* pDataObj, void* pDropSource, std::uint32_t dwOKEffects, std::uint32_t* pdwEffect);
[[nodiscard]] inline std::expected<TFnDoDragDrop, LoadError> ResolveDoDragDrop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDoDragDrop>(s_cache, ModuleName, "DoDragDrop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDoDragDrop(void* pDataObj, void* pDropSource, std::uint32_t dwOKEffects, std::uint32_t* pdwEffect) noexcept
{
    const auto fn = ResolveDoDragDrop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataObj, pDropSource, dwOKEffects, pdwEffect);
}
/// @brief Dynamic wrapper for `DragDropSetFDT` (ord=1013 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDragDropSetFDT = std::uintptr_t(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnDragDropSetFDT, LoadError> ResolveDragDropSetFDT() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragDropSetFDT>(s_cache, ModuleName, "DragDropSetFDT");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDragDropSetFDT(void* objectContext) noexcept
{
    const auto fn = ResolveDragDropSetFDT();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext);
}
/// @brief Dynamic wrapper for `EnableHookObject` (ord=1014 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.EnableHookObject).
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
/// @brief Dynamic wrapper for `FindExt` (ord=1015 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnFindExt = wchar_t*(CBNT_WINAPI*)(const wchar_t* start);
[[nodiscard]] inline std::expected<TFnFindExt, LoadError> ResolveFindExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExt>(s_cache, ModuleName, "FindExt");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeFindExt(const wchar_t* start) noexcept
{
    const auto fn = ResolveFindExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(start);
}
/// @brief Dynamic wrapper for `FmtIdToPropStgName` (ord=1016 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnFmtIdToPropStgName = std::int32_t(CBNT_WINAPI*)(const void* pfmtid, wchar_t* oszName);
[[nodiscard]] inline std::expected<TFnFmtIdToPropStgName, LoadError> ResolveFmtIdToPropStgName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFmtIdToPropStgName>(s_cache, ModuleName, "FmtIdToPropStgName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFmtIdToPropStgName(const void* pfmtid, wchar_t* oszName) noexcept
{
    const auto fn = ResolveFmtIdToPropStgName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfmtid, oszName);
}
/// @brief Dynamic wrapper for `FreePropVariantArray` (ord=1017 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.FreePropVariantArray).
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
/// @brief Dynamic wrapper for `GetActiveObjectExt` (ord=1018 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetActiveObjectExt = std::int32_t(CBNT_WINAPI*)(const void* rclsid, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnGetActiveObjectExt, LoadError> ResolveGetActiveObjectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetActiveObjectExt>(s_cache, ModuleName, "GetActiveObjectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetActiveObjectExt(const void* rclsid, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveGetActiveObjectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `GetClassFile` (ord=1019 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetClassFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* szFilename, GUID* pclsid);
[[nodiscard]] inline std::expected<TFnGetClassFile, LoadError> ResolveGetClassFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetClassFile>(s_cache, ModuleName, "GetClassFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetClassFile(const wchar_t* szFilename, GUID* pclsid) noexcept
{
    const auto fn = ResolveGetClassFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szFilename, pclsid);
}
/// @brief Dynamic wrapper for `GetConvertStg` (ord=1020 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetConvertStg = std::int32_t(CBNT_WINAPI*)(void* pStg);
[[nodiscard]] inline std::expected<TFnGetConvertStg, LoadError> ResolveGetConvertStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetConvertStg>(s_cache, ModuleName, "GetConvertStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetConvertStg(void* pStg) noexcept
{
    const auto fn = ResolveGetConvertStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg);
}
/// @brief Dynamic wrapper for `GetDocumentBitStg` (ord=1021 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnGetDocumentBitStg = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnGetDocumentBitStg, LoadError> ResolveGetDocumentBitStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetDocumentBitStg>(s_cache, ModuleName, "GetDocumentBitStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetDocumentBitStg(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveGetDocumentBitStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `GetErrorInfo` (ord=1022 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoGetErrorInfo).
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
/// @brief Dynamic wrapper for `GetHGlobalFromILockBytes` (ord=1023 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetHGlobalFromILockBytes = std::int32_t(CBNT_WINAPI*)(void* plkbyt, HGLOBAL* phglobal);
[[nodiscard]] inline std::expected<TFnGetHGlobalFromILockBytes, LoadError> ResolveGetHGlobalFromILockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetHGlobalFromILockBytes>(s_cache, ModuleName, "GetHGlobalFromILockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetHGlobalFromILockBytes(void* plkbyt, HGLOBAL* phglobal) noexcept
{
    const auto fn = ResolveGetHGlobalFromILockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plkbyt, phglobal);
}
/// @brief Dynamic wrapper for `GetHGlobalFromStream` (ord=1024 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.GetHGlobalFromStream).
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
/// @brief Dynamic wrapper for `GetHookInterface` (ord=1025 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-private-l1-1-1.GetHookInterface).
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
/// @brief Dynamic wrapper for `GetObjectFromRotByPath` (ord=1026 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetObjectFromRotByPath = std::int32_t(CBNT_WINAPI*)(void* path, void* ppunkObject);
[[nodiscard]] inline std::expected<TFnGetObjectFromRotByPath, LoadError> ResolveGetObjectFromRotByPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetObjectFromRotByPath>(s_cache, ModuleName, "GetObjectFromRotByPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetObjectFromRotByPath(void* path, void* ppunkObject) noexcept
{
    const auto fn = ResolveGetObjectFromRotByPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path, ppunkObject);
}
/// @brief Dynamic wrapper for `GetRunningObjectTable` (ord=1027 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetRunningObjectTable = std::int32_t(CBNT_WINAPI*)(std::uint32_t reserved, void* pprot);
[[nodiscard]] inline std::expected<TFnGetRunningObjectTable, LoadError> ResolveGetRunningObjectTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetRunningObjectTable>(s_cache, ModuleName, "GetRunningObjectTable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetRunningObjectTable(std::uint32_t reserved, void* pprot) noexcept
{
    const auto fn = ResolveGetRunningObjectTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved, pprot);
}
/// @brief Dynamic wrapper for `HACCEL_UserFree` (ord=1028 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HACCEL_UserFree).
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
/// @brief Dynamic wrapper for `HACCEL_UserFree64` (ord=1029 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HACCEL_UserFree64).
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
/// @brief Dynamic wrapper for `HACCEL_UserMarshal` (ord=1030 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HACCEL_UserMarshal).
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
/// @brief Dynamic wrapper for `HACCEL_UserMarshal64` (ord=1031 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HACCEL_UserMarshal64).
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
/// @brief Dynamic wrapper for `HACCEL_UserSize` (ord=1032 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HACCEL_UserSize).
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
/// @brief Dynamic wrapper for `HACCEL_UserSize64` (ord=1033 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HACCEL_UserSize64).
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
/// @brief Dynamic wrapper for `HACCEL_UserUnmarshal` (ord=1034 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HACCEL_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HACCEL_UserUnmarshal64` (ord=1035 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HACCEL_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `HBITMAP_UserFree` (ord=1036 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HBITMAP_UserFree).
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
/// @brief Dynamic wrapper for `HBITMAP_UserFree64` (ord=1037 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HBITMAP_UserFree64).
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
/// @brief Dynamic wrapper for `HBITMAP_UserMarshal` (ord=1038 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBITMAP_UserMarshal).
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
/// @brief Dynamic wrapper for `HBITMAP_UserMarshal64` (ord=1039 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HBITMAP_UserMarshal64).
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
/// @brief Dynamic wrapper for `HBITMAP_UserSize` (ord=1040 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBITMAP_UserSize).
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
/// @brief Dynamic wrapper for `HBITMAP_UserSize64` (ord=1041 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HBITMAP_UserSize64).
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
/// @brief Dynamic wrapper for `HBITMAP_UserUnmarshal` (ord=1042 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBITMAP_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HBITMAP_UserUnmarshal64` (ord=1043 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HBITMAP_UserUnmarshal64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1044 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B | fwd=COMBASE.HBRUSH_UserFree)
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1045 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.HBRUSH_UserFree64)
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
/// @brief Dynamic wrapper for `HBRUSH_UserMarshal` (ord=1046 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBRUSH_UserMarshal).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1047 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.HBRUSH_UserMarshal64)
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
/// @brief Dynamic wrapper for `HBRUSH_UserSize` (ord=1048 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBRUSH_UserSize).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1049 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.HBRUSH_UserSize64)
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
/// @brief Dynamic wrapper for `HBRUSH_UserUnmarshal` (ord=1050 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HBRUSH_UserUnmarshal).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1051 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.HBRUSH_UserUnmarshal64)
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
/// @brief Dynamic wrapper for `HDC_UserFree` (ord=1052 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HDC_UserFree).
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
/// @brief Dynamic wrapper for `HDC_UserFree64` (ord=1053 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HDC_UserFree64).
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
/// @brief Dynamic wrapper for `HDC_UserMarshal` (ord=1054 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HDC_UserMarshal).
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
/// @brief Dynamic wrapper for `HDC_UserMarshal64` (ord=1055 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HDC_UserMarshal64).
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
/// @brief Dynamic wrapper for `HDC_UserSize` (ord=1056 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HDC_UserSize).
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
/// @brief Dynamic wrapper for `HDC_UserSize64` (ord=1057 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HDC_UserSize64).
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
/// @brief Dynamic wrapper for `HDC_UserUnmarshal` (ord=1058 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HDC_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HDC_UserUnmarshal64` (ord=1059 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HDC_UserUnmarshal64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1060 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnHENHMETAFILE_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserFree, LoadError> ResolveHENHMETAFILE_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserFree>(s_cache, ModuleName, "HENHMETAFILE_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHENHMETAFILE_UserFree(std::uint32_t* rpcFlags, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hENHMETAFILE);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1061 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHENHMETAFILE_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserFree64, LoadError> ResolveHENHMETAFILE_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserFree64>(s_cache, ModuleName, "HENHMETAFILE_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHENHMETAFILE_UserFree64(std::uint32_t* rpcFlags, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hENHMETAFILE);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1062 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHENHMETAFILE_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserMarshal, LoadError> ResolveHENHMETAFILE_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserMarshal>(s_cache, ModuleName, "HENHMETAFILE_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHENHMETAFILE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hENHMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1063 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHENHMETAFILE_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserMarshal64, LoadError> ResolveHENHMETAFILE_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserMarshal64>(s_cache, ModuleName, "HENHMETAFILE_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHENHMETAFILE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hENHMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1064 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHENHMETAFILE_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserSize, LoadError> ResolveHENHMETAFILE_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserSize>(s_cache, ModuleName, "HENHMETAFILE_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHENHMETAFILE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hENHMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1065 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHENHMETAFILE_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserSize64, LoadError> ResolveHENHMETAFILE_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserSize64>(s_cache, ModuleName, "HENHMETAFILE_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHENHMETAFILE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hENHMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1066 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHENHMETAFILE_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserUnmarshal, LoadError> ResolveHENHMETAFILE_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserUnmarshal>(s_cache, ModuleName, "HENHMETAFILE_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHENHMETAFILE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hENHMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1067 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHENHMETAFILE_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE);
[[nodiscard]] inline std::expected<TFnHENHMETAFILE_UserUnmarshal64, LoadError> ResolveHENHMETAFILE_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHENHMETAFILE_UserUnmarshal64>(s_cache, ModuleName, "HENHMETAFILE_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHENHMETAFILE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE) noexcept
{
    const auto fn = ResolveHENHMETAFILE_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hENHMETAFILE);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserFree` (ord=1068 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HGLOBAL_UserFree).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserFree64` (ord=1069 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HGLOBAL_UserFree64).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserMarshal` (ord=1070 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HGLOBAL_UserMarshal).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserMarshal64` (ord=1071 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HGLOBAL_UserMarshal64).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserSize` (ord=1072 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HGLOBAL_UserSize).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserSize64` (ord=1073 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HGLOBAL_UserSize64).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserUnmarshal` (ord=1074 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HGLOBAL_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HGLOBAL_UserUnmarshal64` (ord=1075 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HGLOBAL_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `HICON_UserFree` (ord=1076 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HICON_UserFree).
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
/// @brief Dynamic wrapper for `HICON_UserFree64` (ord=1077 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HICON_UserFree64).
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
/// @brief Dynamic wrapper for `HICON_UserMarshal` (ord=1078 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HICON_UserMarshal).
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
/// @brief Dynamic wrapper for `HICON_UserMarshal64` (ord=1079 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HICON_UserMarshal64).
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
/// @brief Dynamic wrapper for `HICON_UserSize` (ord=1080 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HICON_UserSize).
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
/// @brief Dynamic wrapper for `HICON_UserSize64` (ord=1081 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HICON_UserSize64).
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
/// @brief Dynamic wrapper for `HICON_UserUnmarshal` (ord=1082 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HICON_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HICON_UserUnmarshal64` (ord=1083 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HICON_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `HMENU_UserFree` (ord=1084 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HMENU_UserFree).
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
/// @brief Dynamic wrapper for `HMENU_UserFree64` (ord=1085 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMENU_UserFree64).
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
/// @brief Dynamic wrapper for `HMENU_UserMarshal` (ord=1086 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMENU_UserMarshal).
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
/// @brief Dynamic wrapper for `HMENU_UserMarshal64` (ord=1087 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMENU_UserMarshal64).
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
/// @brief Dynamic wrapper for `HMENU_UserSize` (ord=1088 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMENU_UserSize).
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
/// @brief Dynamic wrapper for `HMENU_UserSize64` (ord=1089 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMENU_UserSize64).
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
/// @brief Dynamic wrapper for `HMENU_UserUnmarshal` (ord=1090 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMENU_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HMENU_UserUnmarshal64` (ord=1091 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMENU_UserUnmarshal64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1092 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnHMETAFILEPICT_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserFree, LoadError> ResolveHMETAFILEPICT_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserFree>(s_cache, ModuleName, "HMETAFILEPICT_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMETAFILEPICT_UserFree(std::uint32_t* rpcFlags, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1093 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILEPICT_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserFree64, LoadError> ResolveHMETAFILEPICT_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserFree64>(s_cache, ModuleName, "HMETAFILEPICT_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMETAFILEPICT_UserFree64(std::uint32_t* rpcFlags, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1094 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILEPICT_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserMarshal, LoadError> ResolveHMETAFILEPICT_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserMarshal>(s_cache, ModuleName, "HMETAFILEPICT_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILEPICT_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1095 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILEPICT_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserMarshal64, LoadError> ResolveHMETAFILEPICT_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserMarshal64>(s_cache, ModuleName, "HMETAFILEPICT_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILEPICT_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1096 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILEPICT_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserSize, LoadError> ResolveHMETAFILEPICT_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserSize>(s_cache, ModuleName, "HMETAFILEPICT_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMETAFILEPICT_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1097 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILEPICT_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserSize64, LoadError> ResolveHMETAFILEPICT_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserSize64>(s_cache, ModuleName, "HMETAFILEPICT_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMETAFILEPICT_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1098 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILEPICT_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserUnmarshal, LoadError> ResolveHMETAFILEPICT_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserUnmarshal>(s_cache, ModuleName, "HMETAFILEPICT_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILEPICT_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1099 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILEPICT_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject);
[[nodiscard]] inline std::expected<TFnHMETAFILEPICT_UserUnmarshal64, LoadError> ResolveHMETAFILEPICT_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILEPICT_UserUnmarshal64>(s_cache, ModuleName, "HMETAFILEPICT_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILEPICT_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject) noexcept
{
    const auto fn = ResolveHMETAFILEPICT_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1100 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnHMETAFILE_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserFree, LoadError> ResolveHMETAFILE_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserFree>(s_cache, ModuleName, "HMETAFILE_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMETAFILE_UserFree(std::uint32_t* rpcFlags, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hMETAFILE);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1101 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILE_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserFree64, LoadError> ResolveHMETAFILE_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserFree64>(s_cache, ModuleName, "HMETAFILE_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMETAFILE_UserFree64(std::uint32_t* rpcFlags, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hMETAFILE);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1102 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILE_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserMarshal, LoadError> ResolveHMETAFILE_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserMarshal>(s_cache, ModuleName, "HMETAFILE_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1103 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILE_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserMarshal64, LoadError> ResolveHMETAFILE_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserMarshal64>(s_cache, ModuleName, "HMETAFILE_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1104 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILE_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserSize, LoadError> ResolveHMETAFILE_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserSize>(s_cache, ModuleName, "HMETAFILE_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMETAFILE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1105 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILE_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserSize64, LoadError> ResolveHMETAFILE_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserSize64>(s_cache, ModuleName, "HMETAFILE_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMETAFILE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1106 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnHMETAFILE_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserUnmarshal, LoadError> ResolveHMETAFILE_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserUnmarshal>(s_cache, ModuleName, "HMETAFILE_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hMETAFILE);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1107 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHMETAFILE_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE);
[[nodiscard]] inline std::expected<TFnHMETAFILE_UserUnmarshal64, LoadError> ResolveHMETAFILE_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMETAFILE_UserUnmarshal64>(s_cache, ModuleName, "HMETAFILE_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMETAFILE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE) noexcept
{
    const auto fn = ResolveHMETAFILE_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hMETAFILE);
}
/// @brief Dynamic wrapper for `HMONITOR_UserFree` (ord=1108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HMONITOR_UserFree).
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
/// @brief Dynamic wrapper for `HMONITOR_UserFree64` (ord=1109 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMONITOR_UserFree64).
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
/// @brief Dynamic wrapper for `HMONITOR_UserMarshal` (ord=1110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMONITOR_UserMarshal).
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
/// @brief Dynamic wrapper for `HMONITOR_UserMarshal64` (ord=1111 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMONITOR_UserMarshal64).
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
/// @brief Dynamic wrapper for `HMONITOR_UserSize` (ord=1112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMONITOR_UserSize).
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
/// @brief Dynamic wrapper for `HMONITOR_UserSize64` (ord=1113 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMONITOR_UserSize64).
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
/// @brief Dynamic wrapper for `HMONITOR_UserUnmarshal` (ord=1114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HMONITOR_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HMONITOR_UserUnmarshal64` (ord=1115 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HMONITOR_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `HPALETTE_UserFree` (ord=1116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HPALETTE_UserFree).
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
/// @brief Dynamic wrapper for `HPALETTE_UserFree64` (ord=1117 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HPALETTE_UserFree64).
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
/// @brief Dynamic wrapper for `HPALETTE_UserFreeExt` (ord=810 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHPALETTE_UserFreeExt = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserFreeExt, LoadError> ResolveHPALETTE_UserFreeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserFreeExt>(s_cache, ModuleName, "HPALETTE_UserFreeExt");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHPALETTE_UserFreeExt(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserFreeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HPALETTE_UserMarshal` (ord=1118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HPALETTE_UserMarshal).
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
/// @brief Dynamic wrapper for `HPALETTE_UserMarshal64` (ord=1119 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HPALETTE_UserMarshal64).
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
/// @brief Dynamic wrapper for `HPALETTE_UserMarshalExt` (ord=811 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserMarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserMarshalExt, LoadError> ResolveHPALETTE_UserMarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserMarshalExt>(s_cache, ModuleName, "HPALETTE_UserMarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserMarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserSize` (ord=1120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HPALETTE_UserSize).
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
/// @brief Dynamic wrapper for `HPALETTE_UserSize64` (ord=1121 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HPALETTE_UserSize64).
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
/// @brief Dynamic wrapper for `HPALETTE_UserSizeExt` (ord=812 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserSizeExt = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserSizeExt, LoadError> ResolveHPALETTE_UserSizeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserSizeExt>(s_cache, ModuleName, "HPALETTE_UserSizeExt");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHPALETTE_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserSizeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserUnmarshal` (ord=1122 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HPALETTE_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HPALETTE_UserUnmarshal64` (ord=1123 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HPALETTE_UserUnmarshal64).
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
/// @brief Dynamic wrapper for `HPALETTE_UserUnmarshalExt` (ord=813 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserUnmarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserUnmarshalExt, LoadError> ResolveHPALETTE_UserUnmarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserUnmarshalExt>(s_cache, ModuleName, "HPALETTE_UserUnmarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserUnmarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserFree` (ord=1124 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HRGN_UserFree).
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
/// @brief Dynamic wrapper for `HRGN_UserMarshal` (ord=1125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HRGN_UserMarshal).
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
/// @brief Dynamic wrapper for `HRGN_UserSize` (ord=1126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HRGN_UserSize).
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
/// @brief Dynamic wrapper for `HRGN_UserUnmarshal` (ord=1127 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HRGN_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HWND_UserFree` (ord=1128 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=COMBASE.HWND_UserFree).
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
/// @brief Dynamic wrapper for `HWND_UserFree64` (ord=1129 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HWND_UserFree64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=814 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHWND_UserFree64Ext = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hWND);
[[nodiscard]] inline std::expected<TFnHWND_UserFree64Ext, LoadError> ResolveHWND_UserFree64Ext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserFree64Ext>(s_cache, ModuleName, "HWND_UserFree64Ext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHWND_UserFree64Ext(std::uint32_t* rpcFlags, void** hWND) noexcept
{
    const auto fn = ResolveHWND_UserFree64Ext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hWND);
    return {};
}
/// @brief Dynamic wrapper for `HWND_UserFreeExt` (ord=815 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHWND_UserFreeExt = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserFreeExt, LoadError> ResolveHWND_UserFreeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserFreeExt>(s_cache, ModuleName, "HWND_UserFreeExt");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHWND_UserFreeExt(std::uint32_t* rpcFlags, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserFreeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HWND_UserMarshal` (ord=1130 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HWND_UserMarshal).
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
/// @brief Dynamic wrapper for `HWND_UserMarshal64` (ord=1131 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HWND_UserMarshal64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=816 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHWND_UserMarshal64Ext = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND);
[[nodiscard]] inline std::expected<TFnHWND_UserMarshal64Ext, LoadError> ResolveHWND_UserMarshal64Ext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserMarshal64Ext>(s_cache, ModuleName, "HWND_UserMarshal64Ext");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserMarshal64Ext(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND) noexcept
{
    const auto fn = ResolveHWND_UserMarshal64Ext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hWND);
}
/// @brief Dynamic wrapper for `HWND_UserMarshalExt` (ord=817 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserMarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserMarshalExt, LoadError> ResolveHWND_UserMarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserMarshalExt>(s_cache, ModuleName, "HWND_UserMarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserMarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserSize` (ord=1132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HWND_UserSize).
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
/// @brief Dynamic wrapper for `HWND_UserSize64` (ord=1133 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HWND_UserSize64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=818 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHWND_UserSize64Ext = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hWND);
[[nodiscard]] inline std::expected<TFnHWND_UserSize64Ext, LoadError> ResolveHWND_UserSize64Ext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserSize64Ext>(s_cache, ModuleName, "HWND_UserSize64Ext");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHWND_UserSize64Ext(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hWND) noexcept
{
    const auto fn = ResolveHWND_UserSize64Ext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hWND);
}
/// @brief Dynamic wrapper for `HWND_UserSizeExt` (ord=819 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserSizeExt = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserSizeExt, LoadError> ResolveHWND_UserSizeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserSizeExt>(s_cache, ModuleName, "HWND_UserSizeExt");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHWND_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserSizeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserUnmarshal` (ord=1134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=COMBASE.HWND_UserUnmarshal).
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
/// @brief Dynamic wrapper for `HWND_UserUnmarshal64` (ord=1135 | minBuild=26100 | abi=sdk_header_no_wow | fwd=COMBASE.HWND_UserUnmarshal64).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=824 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHWND_UserUnmarshal64Ext = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND);
[[nodiscard]] inline std::expected<TFnHWND_UserUnmarshal64Ext, LoadError> ResolveHWND_UserUnmarshal64Ext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserUnmarshal64Ext>(s_cache, ModuleName, "HWND_UserUnmarshal64Ext");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserUnmarshal64Ext(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND) noexcept
{
    const auto fn = ResolveHWND_UserUnmarshal64Ext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hWND);
}
/// @brief Dynamic wrapper for `HWND_UserUnmarshalExt` (ord=825 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserUnmarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserUnmarshalExt, LoadError> ResolveHWND_UserUnmarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserUnmarshalExt>(s_cache, ModuleName, "HWND_UserUnmarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserUnmarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HkOleRegisterObject` (ord=1136 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-com-private-l1-1-1.HkOleRegisterObject).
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
/// @brief Dynamic wrapper for `IIDFromString` (ord=1137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.IIDFromString).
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
/// @brief Dynamic wrapper for `IsAccelerator` (ord=1138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnIsAccelerator = std::int32_t(CBNT_WINAPI*)(HACCEL hAccel, std::int32_t cAccelEntries, MSG* msg, std::uint16_t* cmd);
[[nodiscard]] inline std::expected<TFnIsAccelerator, LoadError> ResolveIsAccelerator() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsAccelerator>(s_cache, ModuleName, "IsAccelerator");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsAccelerator(HACCEL hAccel, std::int32_t cAccelEntries, MSG* msg, std::uint16_t* cmd) noexcept
{
    const auto fn = ResolveIsAccelerator();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAccel, cAccelEntries, msg, cmd);
}
/// @brief Dynamic wrapper for `IsEqualGUID` (ord=1139 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnIsEqualGUID = std::int32_t(CBNT_WINAPI*)(std::uint64_t* rguid1, std::uint64_t* rguid2);
[[nodiscard]] inline std::expected<TFnIsEqualGUID, LoadError> ResolveIsEqualGUID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsEqualGUID>(s_cache, ModuleName, "IsEqualGUID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsEqualGUID(std::uint64_t* rguid1, std::uint64_t* rguid2) noexcept
{
    const auto fn = ResolveIsEqualGUID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rguid1, rguid2);
}
/// @brief Dynamic wrapper for `IsRoInitializeASTAAllowedInDesktop` (ord=1140 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsRoInitializeASTAAllowedInDesktop = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnIsRoInitializeASTAAllowedInDesktop, LoadError> ResolveIsRoInitializeASTAAllowedInDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsRoInitializeASTAAllowedInDesktop>(s_cache, ModuleName, "IsRoInitializeASTAAllowedInDesktop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsRoInitializeASTAAllowedInDesktop(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveIsRoInitializeASTAAllowedInDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Dynamic wrapper for `IsValidIid` (ord=1141 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsValidIid = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnIsValidIid, LoadError> ResolveIsValidIid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidIid>(s_cache, ModuleName, "IsValidIid");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeIsValidIid(void* context) noexcept
{
    const auto fn = ResolveIsValidIid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `IsValidInterface` (ord=1142 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsValidInterface = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnIsValidInterface, LoadError> ResolveIsValidInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidInterface>(s_cache, ModuleName, "IsValidInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidInterface(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveIsValidInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Official Win11 SDK um/objbase.h + combase.pdb LF_FUNC_ID. (ord=1143 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnIsValidPtrIn = std::int32_t(CBNT_WINAPI*)(const void* ptr, std::size_t cb);
[[nodiscard]] inline std::expected<TFnIsValidPtrIn, LoadError> ResolveIsValidPtrIn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidPtrIn>(s_cache, ModuleName, "IsValidPtrIn");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidPtrIn(const void* ptr, std::size_t cb) noexcept
{
    const auto fn = ResolveIsValidPtrIn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptr, cb);
}
/// @brief Official Win11 SDK um/objbase.h + combase.pdb LF_FUNC_ID. (ord=1144 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnIsValidPtrOut = std::int32_t(CBNT_WINAPI*)(void* ptr, std::size_t cb);
[[nodiscard]] inline std::expected<TFnIsValidPtrOut, LoadError> ResolveIsValidPtrOut() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidPtrOut>(s_cache, ModuleName, "IsValidPtrOut");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidPtrOut(void* ptr, std::size_t cb) noexcept
{
    const auto fn = ResolveIsValidPtrOut();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptr, cb);
}
/// @brief Dynamic wrapper for `MkParseDisplayName` (ord=1145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnMkParseDisplayName = std::int32_t(CBNT_WINAPI*)(void* pbc, const wchar_t* szUserName, std::uint32_t* pchEaten, void* ppmk);
[[nodiscard]] inline std::expected<TFnMkParseDisplayName, LoadError> ResolveMkParseDisplayName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMkParseDisplayName>(s_cache, ModuleName, "MkParseDisplayName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMkParseDisplayName(void* pbc, const wchar_t* szUserName, std::uint32_t* pchEaten, void* ppmk) noexcept
{
    const auto fn = ResolveMkParseDisplayName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbc, szUserName, pchEaten, ppmk);
}
/// @brief Dynamic wrapper for `MonikerCommonPrefixWith` (ord=1146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnMonikerCommonPrefixWith = std::int32_t(CBNT_WINAPI*)(void* pmkThis, void* pmkOther, void* ppmkCommon);
[[nodiscard]] inline std::expected<TFnMonikerCommonPrefixWith, LoadError> ResolveMonikerCommonPrefixWith() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMonikerCommonPrefixWith>(s_cache, ModuleName, "MonikerCommonPrefixWith");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMonikerCommonPrefixWith(void* pmkThis, void* pmkOther, void* ppmkCommon) noexcept
{
    const auto fn = ResolveMonikerCommonPrefixWith();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkThis, pmkOther, ppmkCommon);
}
/// @brief Dynamic wrapper for `MonikerLoadTypeLib` (ord=826 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnMonikerLoadTypeLib = std::int32_t(CBNT_WINAPI*)(const wchar_t* filename, void** typelib);
[[nodiscard]] inline std::expected<TFnMonikerLoadTypeLib, LoadError> ResolveMonikerLoadTypeLib() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMonikerLoadTypeLib>(s_cache, ModuleName, "MonikerLoadTypeLib");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMonikerLoadTypeLib(const wchar_t* filename, void** typelib) noexcept
{
    const auto fn = ResolveMonikerLoadTypeLib();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filename, typelib);
}
/// @brief Dynamic wrapper for `MonikerRelativePathTo` (ord=1147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnMonikerRelativePathTo = std::int32_t(CBNT_WINAPI*)(void* pmkSrc, void* pmkDest, void* ppmkRelPath, std::int32_t dwReserved);
[[nodiscard]] inline std::expected<TFnMonikerRelativePathTo, LoadError> ResolveMonikerRelativePathTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMonikerRelativePathTo>(s_cache, ModuleName, "MonikerRelativePathTo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMonikerRelativePathTo(void* pmkSrc, void* pmkDest, void* ppmkRelPath, std::int32_t dwReserved) noexcept
{
    const auto fn = ResolveMonikerRelativePathTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkSrc, pmkDest, ppmkRelPath, dwReserved);
}
/// @brief Dynamic wrapper for `NdrOleInitializeExtension` (ord=1148 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.NdrOleInitializeExtension).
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #10 (`_NdrProxyForwardingFunction10@0`). (ord=1149 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction10)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #11 (`_NdrProxyForwardingFunction11@0`). (ord=1150 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction11)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #12 (`_NdrProxyForwardingFunction12@0`). (ord=1151 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction12)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #13 (`_NdrProxyForwardingFunction13@0`). (ord=1152 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction13)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #14 (`_NdrProxyForwardingFunction14@0`). (ord=1153 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction14)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #15 (`_NdrProxyForwardingFunction15@0`). (ord=1154 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction15)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #16 (`_NdrProxyForwardingFunction16@0`). (ord=1155 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction16)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #17 (`_NdrProxyForwardingFunction17@0`). (ord=1156 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction17)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #18 (`_NdrProxyForwardingFunction18@0`). (ord=1157 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction18)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #19 (`_NdrProxyForwardingFunction19@0`). (ord=1158 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction19)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #20 (`_NdrProxyForwardingFunction20@0`). (ord=1159 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction20)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #21 (`_NdrProxyForwardingFunction21@0`). (ord=1160 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction21)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #22 (`_NdrProxyForwardingFunction22@0`). (ord=1161 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction22)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #23 (`_NdrProxyForwardingFunction23@0`). (ord=1162 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction23)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #24 (`_NdrProxyForwardingFunction24@0`). (ord=1163 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction24)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #25 (`_NdrProxyForwardingFunction25@0`). (ord=1164 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction25)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #26 (`_NdrProxyForwardingFunction26@0`). (ord=1165 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction26)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #27 (`_NdrProxyForwardingFunction27@0`). (ord=1166 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction27)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #28 (`_NdrProxyForwardingFunction28@0`). (ord=1167 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction28)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #29 (`_NdrProxyForwardingFunction29@0`). (ord=1168 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction29)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #3 (`_NdrProxyForwardingFunction3@0`). (ord=1169 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction3)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #30 (`_NdrProxyForwardingFunction30@0`). (ord=1170 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction30)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #31 (`_NdrProxyForwardingFunction31@0`). (ord=1171 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction31)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #32 (`_NdrProxyForwardingFunction32@0`). (ord=1172 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction32)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #4 (`_NdrProxyForwardingFunction4@0`). (ord=1173 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction4)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #5 (`_NdrProxyForwardingFunction5@0`). (ord=1174 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction5)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #6 (`_NdrProxyForwardingFunction6@0`). (ord=1175 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction6)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #7 (`_NdrProxyForwardingFunction7@0`). (ord=1176 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction7)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #8 (`_NdrProxyForwardingFunction8@0`). (ord=1177 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction8)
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
/// @brief Official Win11 SDK um/rpcproxy.h vtable forwarding thunk #9 (`_NdrProxyForwardingFunction9@0`). (ord=1178 | minBuild=26100 | abi=manual_oracle_verified | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction9)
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
/// @brief Dynamic wrapper for `ObjectStublessClient10` (ord=1179 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient10).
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
/// @brief Dynamic wrapper for `ObjectStublessClient11` (ord=1180 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient11).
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
/// @brief Dynamic wrapper for `ObjectStublessClient12` (ord=1181 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient12).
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
/// @brief Dynamic wrapper for `ObjectStublessClient13` (ord=1182 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient13).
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
/// @brief Dynamic wrapper for `ObjectStublessClient14` (ord=1183 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient14).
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
/// @brief Dynamic wrapper for `ObjectStublessClient15` (ord=1184 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient15).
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
/// @brief Dynamic wrapper for `ObjectStublessClient16` (ord=1185 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient16).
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
/// @brief Dynamic wrapper for `ObjectStublessClient17` (ord=1186 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient17).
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
/// @brief Dynamic wrapper for `ObjectStublessClient18` (ord=1187 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient18).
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
/// @brief Dynamic wrapper for `ObjectStublessClient19` (ord=1188 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient19).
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
/// @brief Dynamic wrapper for `ObjectStublessClient20` (ord=1189 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient20).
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
/// @brief Dynamic wrapper for `ObjectStublessClient21` (ord=1190 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient21).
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
/// @brief Dynamic wrapper for `ObjectStublessClient22` (ord=1191 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient22).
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
/// @brief Dynamic wrapper for `ObjectStublessClient23` (ord=1192 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient23).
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
/// @brief Dynamic wrapper for `ObjectStublessClient24` (ord=1193 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient24).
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
/// @brief Dynamic wrapper for `ObjectStublessClient25` (ord=1194 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient25).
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
/// @brief Dynamic wrapper for `ObjectStublessClient26` (ord=1195 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient26).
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
/// @brief Dynamic wrapper for `ObjectStublessClient27` (ord=1196 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient27).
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
/// @brief Dynamic wrapper for `ObjectStublessClient28` (ord=1197 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient28).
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
/// @brief Dynamic wrapper for `ObjectStublessClient29` (ord=1198 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient29).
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
/// @brief Dynamic wrapper for `ObjectStublessClient3` (ord=1199 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient3).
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
/// @brief Dynamic wrapper for `ObjectStublessClient30` (ord=1200 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient30).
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
/// @brief Dynamic wrapper for `ObjectStublessClient31` (ord=1201 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient31).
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
/// @brief Dynamic wrapper for `ObjectStublessClient32` (ord=1202 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient32).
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
/// @brief Dynamic wrapper for `ObjectStublessClient4` (ord=1203 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient4).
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
/// @brief Dynamic wrapper for `ObjectStublessClient5` (ord=1204 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient5).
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
/// @brief Dynamic wrapper for `ObjectStublessClient6` (ord=1205 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient6).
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
/// @brief Dynamic wrapper for `ObjectStublessClient7` (ord=1206 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient7).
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
/// @brief Dynamic wrapper for `ObjectStublessClient8` (ord=1207 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient8).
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
/// @brief Dynamic wrapper for `ObjectStublessClient9` (ord=1208 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient9).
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
/// @brief Dynamic wrapper for `Ole32DllGetClassObject` (ord=1209 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnOle32DllGetClassObject = std::int32_t(CBNT_WINAPI*)(const void* rclsid, const void* riid, void* ppv);
[[nodiscard]] inline std::expected<TFnOle32DllGetClassObject, LoadError> ResolveOle32DllGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOle32DllGetClassObject>(s_cache, ModuleName, "Ole32DllGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOle32DllGetClassObject(const void* rclsid, const void* riid, void* ppv) noexcept
{
    const auto fn = ResolveOle32DllGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, ppv);
}
/// @brief Dynamic wrapper for `OleBuildVersion` (ord=1210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnOleBuildVersion = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOleBuildVersion, LoadError> ResolveOleBuildVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleBuildVersion>(s_cache, ModuleName, "OleBuildVersion");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOleBuildVersion() noexcept
{
    const auto fn = ResolveOleBuildVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `OleConvertIStorageToOLESTREAM` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleConvertIStorageToOLESTREAM = std::int32_t(CBNT_WINAPI*)(void* pstg, void* olestream);
[[nodiscard]] inline std::expected<TFnOleConvertIStorageToOLESTREAM, LoadError> ResolveOleConvertIStorageToOLESTREAM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertIStorageToOLESTREAM>(s_cache, ModuleName, "OleConvertIStorageToOLESTREAM");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertIStorageToOLESTREAM(void* pstg, void* olestream) noexcept
{
    const auto fn = ResolveOleConvertIStorageToOLESTREAM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, olestream);
}
/// @brief Dynamic wrapper for `OleConvertIStorageToOLESTREAMEx` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleConvertIStorageToOLESTREAMEx = std::int32_t(CBNT_WINAPI*)(void* pstg, std::uint16_t cfFormat, std::int32_t lWidth, std::int32_t lHeight, std::uint32_t dwSize, void* pmedium, void* polestm);
[[nodiscard]] inline std::expected<TFnOleConvertIStorageToOLESTREAMEx, LoadError> ResolveOleConvertIStorageToOLESTREAMEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertIStorageToOLESTREAMEx>(s_cache, ModuleName, "OleConvertIStorageToOLESTREAMEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertIStorageToOLESTREAMEx(void* pstg, std::uint16_t cfFormat, std::int32_t lWidth, std::int32_t lHeight, std::uint32_t dwSize, void* pmedium, void* polestm) noexcept
{
    const auto fn = ResolveOleConvertIStorageToOLESTREAMEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, cfFormat, lWidth, lHeight, dwSize, pmedium, polestm);
}
/// @brief Dynamic wrapper for `OleConvertOLESTREAMToIStorage` (ord=1213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleConvertOLESTREAMToIStorage = std::int32_t(CBNT_WINAPI*)(void* olestream, void* pstg, const void* ptd);
[[nodiscard]] inline std::expected<TFnOleConvertOLESTREAMToIStorage, LoadError> ResolveOleConvertOLESTREAMToIStorage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertOLESTREAMToIStorage>(s_cache, ModuleName, "OleConvertOLESTREAMToIStorage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertOLESTREAMToIStorage(void* olestream, void* pstg, const void* ptd) noexcept
{
    const auto fn = ResolveOleConvertOLESTREAMToIStorage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(olestream, pstg, ptd);
}
/// @brief Dynamic wrapper for `OleConvertOLESTREAMToIStorage2` (ord=1214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnOleConvertOLESTREAMToIStorage2 = std::int32_t(CBNT_WINAPI*)(void* olestream, void* pstg, const void* ptd, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback);
[[nodiscard]] inline std::expected<TFnOleConvertOLESTREAMToIStorage2, LoadError> ResolveOleConvertOLESTREAMToIStorage2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertOLESTREAMToIStorage2>(s_cache, ModuleName, "OleConvertOLESTREAMToIStorage2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertOLESTREAMToIStorage2(void* olestream, void* pstg, const void* ptd, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback) noexcept
{
    const auto fn = ResolveOleConvertOLESTREAMToIStorage2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(olestream, pstg, ptd, opt, pvCallbackContext, pQueryConvertOLELinkCallback);
}
/// @brief Dynamic wrapper for `OleConvertOLESTREAMToIStorageEx` (ord=1215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleConvertOLESTREAMToIStorageEx = std::int32_t(CBNT_WINAPI*)(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium);
[[nodiscard]] inline std::expected<TFnOleConvertOLESTREAMToIStorageEx, LoadError> ResolveOleConvertOLESTREAMToIStorageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertOLESTREAMToIStorageEx>(s_cache, ModuleName, "OleConvertOLESTREAMToIStorageEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertOLESTREAMToIStorageEx(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium) noexcept
{
    const auto fn = ResolveOleConvertOLESTREAMToIStorageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(polestm, pstg, pcfFormat, plwWidth, plHeight, pdwSize, pmedium);
}
/// @brief Dynamic wrapper for `OleConvertOLESTREAMToIStorageEx2` (ord=1216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnOleConvertOLESTREAMToIStorageEx2 = std::int32_t(CBNT_WINAPI*)(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback);
[[nodiscard]] inline std::expected<TFnOleConvertOLESTREAMToIStorageEx2, LoadError> ResolveOleConvertOLESTREAMToIStorageEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleConvertOLESTREAMToIStorageEx2>(s_cache, ModuleName, "OleConvertOLESTREAMToIStorageEx2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleConvertOLESTREAMToIStorageEx2(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback) noexcept
{
    const auto fn = ResolveOleConvertOLESTREAMToIStorageEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(polestm, pstg, pcfFormat, plwWidth, plHeight, pdwSize, pmedium, opt, pvCallbackContext, pQueryConvertOLELinkCallback);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1217 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=28B)
using TFnOleCreate = std::int32_t(CBNT_WINAPI*)(const void* gUID, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer);
[[nodiscard]] inline std::expected<TFnOleCreate, LoadError> ResolveOleCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreate>(s_cache, ModuleName, "OleCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreate(const void* gUID, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer) noexcept
{
    const auto fn = ResolveOleCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gUID, gUID2, flags, context, iOleClientSite, iStorage, outPointer);
}
/// @brief Dynamic wrapper for `OleCreateDefaultHandler` (ord=1218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnOleCreateDefaultHandler = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* pUnkOuter, const GUID* riid, void** obj);
[[nodiscard]] inline std::expected<TFnOleCreateDefaultHandler, LoadError> ResolveOleCreateDefaultHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateDefaultHandler>(s_cache, ModuleName, "OleCreateDefaultHandler");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateDefaultHandler(const GUID* clsid, void* pUnkOuter, const GUID* riid, void** obj) noexcept
{
    const auto fn = ResolveOleCreateDefaultHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, pUnkOuter, riid, obj);
}
/// @brief Dynamic wrapper for `OleCreateEmbeddingHelper` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnOleCreateEmbeddingHelper = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* pUnkOuter, std::uint32_t flags, const void* pCF, const GUID* riid, void** obj);
[[nodiscard]] inline std::expected<TFnOleCreateEmbeddingHelper, LoadError> ResolveOleCreateEmbeddingHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateEmbeddingHelper>(s_cache, ModuleName, "OleCreateEmbeddingHelper");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateEmbeddingHelper(const GUID* clsid, void* pUnkOuter, std::uint32_t flags, const void* pCF, const GUID* riid, void** obj) noexcept
{
    const auto fn = ResolveOleCreateEmbeddingHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, pUnkOuter, flags, pCF, riid, obj);
}
/// @brief Dynamic wrapper for `OleCreateEx` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnOleCreateEx = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateEx, LoadError> ResolveOleCreateEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateEx>(s_cache, ModuleName, "OleCreateEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateEx(const GUID* rclsid, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateFontIndirectExt` (ord=1221 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnOleCreateFontIndirectExt = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOleCreateFontIndirectExt, LoadError> ResolveOleCreateFontIndirectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateFontIndirectExt>(s_cache, ModuleName, "OleCreateFontIndirectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateFontIndirectExt(void* context, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOleCreateFontIndirectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, outQword);
}
/// @brief Dynamic wrapper for `OleCreateFromData` (ord=1222 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleCreateFromData = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateFromData, LoadError> ResolveOleCreateFromData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateFromData>(s_cache, ModuleName, "OleCreateFromData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateFromData(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateFromData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObj, riid, renderopt, pFormatEtc, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateFromDataEx` (ord=1223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnOleCreateFromDataEx = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateFromDataEx, LoadError> ResolveOleCreateFromDataEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateFromDataEx>(s_cache, ModuleName, "OleCreateFromDataEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateFromDataEx(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateFromDataEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObj, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1224 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=32B)
using TFnOleCreateFromFile = std::int32_t(CBNT_WINAPI*)(const void* gUID, const wchar_t* str, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer);
[[nodiscard]] inline std::expected<TFnOleCreateFromFile, LoadError> ResolveOleCreateFromFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateFromFile>(s_cache, ModuleName, "OleCreateFromFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateFromFile(const void* gUID, const wchar_t* str, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer) noexcept
{
    const auto fn = ResolveOleCreateFromFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gUID, str, gUID2, flags, context, iOleClientSite, iStorage, outPointer);
}
/// @brief Dynamic wrapper for `OleCreateFromFileEx` (ord=1225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=52B).
using TFnOleCreateFromFileEx = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateFromFileEx, LoadError> ResolveOleCreateFromFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateFromFileEx>(s_cache, ModuleName, "OleCreateFromFileEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateFromFileEx(const GUID* rclsid, const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateFromFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, fileName, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLink` (ord=1226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleCreateLink = std::int32_t(CBNT_WINAPI*)(void* pmkLinkSrc, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLink, LoadError> ResolveOleCreateLink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLink>(s_cache, ModuleName, "OleCreateLink");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLink(void* pmkLinkSrc, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkLinkSrc, riid, renderopt, formatEtc, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLinkEx` (ord=1227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnOleCreateLinkEx = std::int32_t(CBNT_WINAPI*)(void* pmkLinkSrc, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLinkEx, LoadError> ResolveOleCreateLinkEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLinkEx>(s_cache, ModuleName, "OleCreateLinkEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLinkEx(void* pmkLinkSrc, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLinkEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkLinkSrc, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLinkFromData` (ord=1228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleCreateLinkFromData = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLinkFromData, LoadError> ResolveOleCreateLinkFromData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLinkFromData>(s_cache, ModuleName, "OleCreateLinkFromData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLinkFromData(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLinkFromData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObj, riid, renderopt, pFormatEtc, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLinkFromDataEx` (ord=1229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnOleCreateLinkFromDataEx = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLinkFromDataEx, LoadError> ResolveOleCreateLinkFromDataEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLinkFromDataEx>(s_cache, ModuleName, "OleCreateLinkFromDataEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLinkFromDataEx(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLinkFromDataEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObj, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLinkToFile` (ord=1230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleCreateLinkToFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLinkToFile, LoadError> ResolveOleCreateLinkToFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLinkToFile>(s_cache, ModuleName, "OleCreateLinkToFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLinkToFile(const wchar_t* fileName, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLinkToFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, riid, renderopt, formatEtc, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateLinkToFileEx` (ord=1231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnOleCreateLinkToFileEx = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateLinkToFileEx, LoadError> ResolveOleCreateLinkToFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateLinkToFileEx>(s_cache, ModuleName, "OleCreateLinkToFileEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateLinkToFileEx(const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateLinkToFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, riid, dwFlags, renderopt, cFormats, rgAdvf, rgFormatEtc, adviseSink, rgdwConnection, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleCreateMenuDescriptor` (ord=1232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleCreateMenuDescriptor = void*(CBNT_WINAPI*)(HMENU hmenuCombined, void* menuWidths);
[[nodiscard]] inline std::expected<TFnOleCreateMenuDescriptor, LoadError> ResolveOleCreateMenuDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateMenuDescriptor>(s_cache, ModuleName, "OleCreateMenuDescriptor");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOleCreateMenuDescriptor(HMENU hmenuCombined, void* menuWidths) noexcept
{
    const auto fn = ResolveOleCreateMenuDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenuCombined, menuWidths);
}
/// @brief Dynamic wrapper for `OleCreatePictureIndirectExt` (ord=1233 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnOleCreatePictureIndirectExt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context, std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnOleCreatePictureIndirectExt, LoadError> ResolveOleCreatePictureIndirectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreatePictureIndirectExt>(s_cache, ModuleName, "OleCreatePictureIndirectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreatePictureIndirectExt(std::uintptr_t contextValue, void* context, std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveOleCreatePictureIndirectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context, value, outPointer);
}
/// @brief Dynamic wrapper for `OleCreatePropertyFrameIndirectExt` (ord=1234 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnOleCreatePropertyFrameIndirectExt = std::int32_t(CBNT_WINAPI*)(void* pParams);
[[nodiscard]] inline std::expected<TFnOleCreatePropertyFrameIndirectExt, LoadError> ResolveOleCreatePropertyFrameIndirectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreatePropertyFrameIndirectExt>(s_cache, ModuleName, "OleCreatePropertyFrameIndirectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreatePropertyFrameIndirectExt(void* pParams) noexcept
{
    const auto fn = ResolveOleCreatePropertyFrameIndirectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pParams);
}
/// @brief Dynamic wrapper for `OleCreateStaticFromData` (ord=1235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnOleCreateStaticFromData = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObj, const GUID* iid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleCreateStaticFromData, LoadError> ResolveOleCreateStaticFromData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleCreateStaticFromData>(s_cache, ModuleName, "OleCreateStaticFromData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleCreateStaticFromData(void* pSrcDataObj, const GUID* iid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj) noexcept
{
    const auto fn = ResolveOleCreateStaticFromData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObj, iid, renderopt, pFormatEtc, pClientSite, pStg, ppvObj);
}
/// @brief Dynamic wrapper for `OleDestroyMenuDescriptor` (ord=1236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleDestroyMenuDescriptor = std::int32_t(CBNT_WINAPI*)(void* holemenu);
[[nodiscard]] inline std::expected<TFnOleDestroyMenuDescriptor, LoadError> ResolveOleDestroyMenuDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleDestroyMenuDescriptor>(s_cache, ModuleName, "OleDestroyMenuDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleDestroyMenuDescriptor(void* holemenu) noexcept
{
    const auto fn = ResolveOleDestroyMenuDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(holemenu);
}
/// @brief Dynamic wrapper for `OleDoAutoConvert` (ord=1237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleDoAutoConvert = std::int32_t(CBNT_WINAPI*)(void* pStg, GUID* pClsidNew);
[[nodiscard]] inline std::expected<TFnOleDoAutoConvert, LoadError> ResolveOleDoAutoConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleDoAutoConvert>(s_cache, ModuleName, "OleDoAutoConvert");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleDoAutoConvert(void* pStg, GUID* pClsidNew) noexcept
{
    const auto fn = ResolveOleDoAutoConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, pClsidNew);
}
/// @brief Official Win11 SDK um/ole2.h + ole32.pdb LF_FUNC_ID. (ord=1238 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOleDraw = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t aspect, void* hdcDraw, const void* bounds);
[[nodiscard]] inline std::expected<TFnOleDraw, LoadError> ResolveOleDraw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleDraw>(s_cache, ModuleName, "OleDraw");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleDraw(void* context, std::uint32_t aspect, void* hdcDraw, const void* bounds) noexcept
{
    const auto fn = ResolveOleDraw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, aspect, hdcDraw, bounds);
}
/// @brief Dynamic wrapper for `OleDuplicateData` (ord=1239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleDuplicateData = HANDLE(CBNT_WINAPI*)(HANDLE hSrc, std::uint16_t cfFormat, std::uint32_t uiFlags);
[[nodiscard]] inline std::expected<TFnOleDuplicateData, LoadError> ResolveOleDuplicateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleDuplicateData>(s_cache, ModuleName, "OleDuplicateData");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOleDuplicateData(HANDLE hSrc, std::uint16_t cfFormat, std::uint32_t uiFlags) noexcept
{
    const auto fn = ResolveOleDuplicateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSrc, cfFormat, uiFlags);
}
/// @brief Dynamic wrapper for `OleFlushClipboard` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnOleFlushClipboard = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOleFlushClipboard, LoadError> ResolveOleFlushClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleFlushClipboard>(s_cache, ModuleName, "OleFlushClipboard");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleFlushClipboard() noexcept
{
    const auto fn = ResolveOleFlushClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `OleGetAutoConvert` (ord=1241 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleGetAutoConvert = std::int32_t(CBNT_WINAPI*)(const GUID* clsidOld, GUID* pClsidNew);
[[nodiscard]] inline std::expected<TFnOleGetAutoConvert, LoadError> ResolveOleGetAutoConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetAutoConvert>(s_cache, ModuleName, "OleGetAutoConvert");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleGetAutoConvert(const GUID* clsidOld, GUID* pClsidNew) noexcept
{
    const auto fn = ResolveOleGetAutoConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsidOld, pClsidNew);
}
/// @brief Dynamic wrapper for `OleGetClipboard` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleGetClipboard = std::int32_t(CBNT_WINAPI*)(void* ppDataObj);
[[nodiscard]] inline std::expected<TFnOleGetClipboard, LoadError> ResolveOleGetClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetClipboard>(s_cache, ModuleName, "OleGetClipboard");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleGetClipboard(void* ppDataObj) noexcept
{
    const auto fn = ResolveOleGetClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppDataObj);
}
/// @brief Dynamic wrapper for `OleGetClipboardWithEnterpriseInfo` (ord=1243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnOleGetClipboardWithEnterpriseInfo = std::int32_t(CBNT_WINAPI*)(void** dataObject, wchar_t** dataEnterpriseId, wchar_t** sourceDescription, wchar_t** targetDescription, wchar_t** dataDescription);
[[nodiscard]] inline std::expected<TFnOleGetClipboardWithEnterpriseInfo, LoadError> ResolveOleGetClipboardWithEnterpriseInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetClipboardWithEnterpriseInfo>(s_cache, ModuleName, "OleGetClipboardWithEnterpriseInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleGetClipboardWithEnterpriseInfo(void** dataObject, wchar_t** dataEnterpriseId, wchar_t** sourceDescription, wchar_t** targetDescription, wchar_t** dataDescription) noexcept
{
    const auto fn = ResolveOleGetClipboardWithEnterpriseInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataObject, dataEnterpriseId, sourceDescription, targetDescription, dataDescription);
}
/// @brief Dynamic wrapper for `OleGetIconOfClass` (ord=1244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleGetIconOfClass = HGLOBAL(CBNT_WINAPI*)(const GUID* rclsid, wchar_t* label, std::int32_t fUseTypeAsLabel);
[[nodiscard]] inline std::expected<TFnOleGetIconOfClass, LoadError> ResolveOleGetIconOfClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetIconOfClass>(s_cache, ModuleName, "OleGetIconOfClass");
}
[[nodiscard]] inline std::expected<HGLOBAL, LoadError> InvokeOleGetIconOfClass(const GUID* rclsid, wchar_t* label, std::int32_t fUseTypeAsLabel) noexcept
{
    const auto fn = ResolveOleGetIconOfClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, label, fUseTypeAsLabel);
}
/// @brief Dynamic wrapper for `OleGetIconOfFile` (ord=1245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleGetIconOfFile = HGLOBAL(CBNT_WINAPI*)(wchar_t* path, std::int32_t fUseFileAsLabel);
[[nodiscard]] inline std::expected<TFnOleGetIconOfFile, LoadError> ResolveOleGetIconOfFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetIconOfFile>(s_cache, ModuleName, "OleGetIconOfFile");
}
[[nodiscard]] inline std::expected<HGLOBAL, LoadError> InvokeOleGetIconOfFile(wchar_t* path, std::int32_t fUseFileAsLabel) noexcept
{
    const auto fn = ResolveOleGetIconOfFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path, fUseFileAsLabel);
}
/// @brief Dynamic wrapper for `OleGetPackageClipboardOwner` (ord=802 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnOleGetPackageClipboardOwner = std::int32_t(CBNT_WINAPI*)(wchar_t** ppszPackageFullName);
[[nodiscard]] inline std::expected<TFnOleGetPackageClipboardOwner, LoadError> ResolveOleGetPackageClipboardOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleGetPackageClipboardOwner>(s_cache, ModuleName, "OleGetPackageClipboardOwner");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleGetPackageClipboardOwner(wchar_t** ppszPackageFullName) noexcept
{
    const auto fn = ResolveOleGetPackageClipboardOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppszPackageFullName);
}
/// @brief Dynamic wrapper for `OleIconToCursorExt` (ord=1246 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnOleIconToCursorExt = HICON(CBNT_WINAPI*)(HINSTANCE hInst, HICON hIcon);
[[nodiscard]] inline std::expected<TFnOleIconToCursorExt, LoadError> ResolveOleIconToCursorExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleIconToCursorExt>(s_cache, ModuleName, "OleIconToCursorExt");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeOleIconToCursorExt(HINSTANCE hInst, HICON hIcon) noexcept
{
    const auto fn = ResolveOleIconToCursorExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, hIcon);
}
/// @brief Dynamic wrapper for `OleInitialize` (ord=1247 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleInitialize = std::int32_t(CBNT_WINAPI*)(void* pvReserved);
[[nodiscard]] inline std::expected<TFnOleInitialize, LoadError> ResolveOleInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleInitialize>(s_cache, ModuleName, "OleInitialize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleInitialize(void* pvReserved) noexcept
{
    const auto fn = ResolveOleInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvReserved);
}
/// @brief OLE 16-bit WOW initialization thunking to OleInitializeEx (8B stdcall). (ord=1248 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnOleInitializeWOW = std::int32_t(CBNT_WINAPI*)(void* mallocInterface, void* wowThunk);
[[nodiscard]] inline std::expected<TFnOleInitializeWOW, LoadError> ResolveOleInitializeWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleInitializeWOW>(s_cache, ModuleName, "OleInitializeWOW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleInitializeWOW(void* mallocInterface, void* wowThunk) noexcept
{
    const auto fn = ResolveOleInitializeWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mallocInterface, wowThunk);
}
/// @brief Dynamic wrapper for `OleIsCurrentClipboard` (ord=1249 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleIsCurrentClipboard = std::int32_t(CBNT_WINAPI*)(void* pDataObj);
[[nodiscard]] inline std::expected<TFnOleIsCurrentClipboard, LoadError> ResolveOleIsCurrentClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleIsCurrentClipboard>(s_cache, ModuleName, "OleIsCurrentClipboard");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleIsCurrentClipboard(void* pDataObj) noexcept
{
    const auto fn = ResolveOleIsCurrentClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataObj);
}
/// @brief Dynamic wrapper for `OleIsRunning` (ord=1250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleIsRunning = std::int32_t(CBNT_WINAPI*)(void* pObject);
[[nodiscard]] inline std::expected<TFnOleIsRunning, LoadError> ResolveOleIsRunning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleIsRunning>(s_cache, ModuleName, "OleIsRunning");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleIsRunning(void* pObject) noexcept
{
    const auto fn = ResolveOleIsRunning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObject);
}
/// @brief Dynamic wrapper for `OleLoad` (ord=1251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnOleLoad = std::int32_t(CBNT_WINAPI*)(void* pStg, const GUID* riid, void* pClientSite, void** ppvObj);
[[nodiscard]] inline std::expected<TFnOleLoad, LoadError> ResolveOleLoad() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLoad>(s_cache, ModuleName, "OleLoad");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLoad(void* pStg, const GUID* riid, void* pClientSite, void** ppvObj) noexcept
{
    const auto fn = ResolveOleLoad();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, riid, pClientSite, ppvObj);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1252 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnOleLoadFromStream = std::int32_t(CBNT_WINAPI*)(void* iStream, const void* gUID, void** outPointer);
[[nodiscard]] inline std::expected<TFnOleLoadFromStream, LoadError> ResolveOleLoadFromStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLoadFromStream>(s_cache, ModuleName, "OleLoadFromStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLoadFromStream(void* iStream, const void* gUID, void** outPointer) noexcept
{
    const auto fn = ResolveOleLoadFromStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iStream, gUID, outPointer);
}
/// @brief Dynamic wrapper for `OleLoadPictureExt` (ord=1253 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnOleLoadPictureExt = std::int32_t(CBNT_WINAPI*)(void* pstm, std::uint32_t lSize, std::int32_t fRunmode, void* context, std::uint32_t xSizeDesired, std::uint32_t ySizeDesired, char dwFlags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOleLoadPictureExt, LoadError> ResolveOleLoadPictureExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLoadPictureExt>(s_cache, ModuleName, "OleLoadPictureExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLoadPictureExt(void* pstm, std::uint32_t lSize, std::int32_t fRunmode, void* context, std::uint32_t xSizeDesired, std::uint32_t ySizeDesired, char dwFlags, void** outPointer) noexcept
{
    const auto fn = ResolveOleLoadPictureExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, lSize, fRunmode, context, xSizeDesired, ySizeDesired, dwFlags, outPointer);
}
/// @brief SysWOW64 VT_ERROR/DISP_E_PARAMNOTFOUND check at [ebp+8]/[ebp+10h] confirms by-value VARIANT (32B stdcall on x86, 24B VARIANT on x64). (ord=1254 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=32B)
using TFnOleLoadPictureFileExt = std::int32_t(CBNT_WINAPI*)(VariantValue fileName, std::uint32_t desiredWidth, std::uint32_t desiredHeight, std::uint32_t flags, void** outPicture);
[[nodiscard]] inline std::expected<TFnOleLoadPictureFileExt, LoadError> ResolveOleLoadPictureFileExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLoadPictureFileExt>(s_cache, ModuleName, "OleLoadPictureFileExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLoadPictureFileExt(VariantValue fileName, std::uint32_t desiredWidth, std::uint32_t desiredHeight, std::uint32_t flags, void** outPicture) noexcept
{
    const auto fn = ResolveOleLoadPictureFileExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, desiredWidth, desiredHeight, flags, outPicture);
}
/// @brief Dynamic wrapper for `OleLoadPicturePathExt` (ord=1255 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnOleLoadPicturePathExt = std::int32_t(CBNT_WINAPI*)(wchar_t* p_szURLorPath, void* pa_qunkCaller, std::uint32_t p_riid, std::uint32_t flags, void* pr_qqvRet, void** p_dwFlags_0);
[[nodiscard]] inline std::expected<TFnOleLoadPicturePathExt, LoadError> ResolveOleLoadPicturePathExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLoadPicturePathExt>(s_cache, ModuleName, "OleLoadPicturePathExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLoadPicturePathExt(wchar_t* p_szURLorPath, void* pa_qunkCaller, std::uint32_t p_riid, std::uint32_t flags, void* pr_qqvRet, void** p_dwFlags_0) noexcept
{
    const auto fn = ResolveOleLoadPicturePathExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(p_szURLorPath, pa_qunkCaller, p_riid, flags, pr_qqvRet, p_dwFlags_0);
}
/// @brief Dynamic wrapper for `OleLockRunning` (ord=1256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleLockRunning = std::int32_t(CBNT_WINAPI*)(void* pUnknown, std::int32_t fLock, std::int32_t fLastUnlockCloses);
[[nodiscard]] inline std::expected<TFnOleLockRunning, LoadError> ResolveOleLockRunning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleLockRunning>(s_cache, ModuleName, "OleLockRunning");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleLockRunning(void* pUnknown, std::int32_t fLock, std::int32_t fLastUnlockCloses) noexcept
{
    const auto fn = ResolveOleLockRunning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnknown, fLock, fLastUnlockCloses);
}
/// @brief Dynamic wrapper for `OleMetafilePictFromIconAndLabel` (ord=1257 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnOleMetafilePictFromIconAndLabel = HGLOBAL(CBNT_WINAPI*)(HICON hIcon, wchar_t* label, wchar_t* sourceFile, std::uint32_t iIconIndex);
[[nodiscard]] inline std::expected<TFnOleMetafilePictFromIconAndLabel, LoadError> ResolveOleMetafilePictFromIconAndLabel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleMetafilePictFromIconAndLabel>(s_cache, ModuleName, "OleMetafilePictFromIconAndLabel");
}
[[nodiscard]] inline std::expected<HGLOBAL, LoadError> InvokeOleMetafilePictFromIconAndLabel(HICON hIcon, wchar_t* label, wchar_t* sourceFile, std::uint32_t iIconIndex) noexcept
{
    const auto fn = ResolveOleMetafilePictFromIconAndLabel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hIcon, label, sourceFile, iIconIndex);
}
/// @brief Dynamic wrapper for `OleNoteObjectVisible` (ord=1258 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleNoteObjectVisible = std::int32_t(CBNT_WINAPI*)(void* pUnknown, std::int32_t fVisible);
[[nodiscard]] inline std::expected<TFnOleNoteObjectVisible, LoadError> ResolveOleNoteObjectVisible() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleNoteObjectVisible>(s_cache, ModuleName, "OleNoteObjectVisible");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleNoteObjectVisible(void* pUnknown, std::int32_t fVisible) noexcept
{
    const auto fn = ResolveOleNoteObjectVisible();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnknown, fVisible);
}
/// @brief Dynamic wrapper for `OleQueryCreateFromData` (ord=1259 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleQueryCreateFromData = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObject);
[[nodiscard]] inline std::expected<TFnOleQueryCreateFromData, LoadError> ResolveOleQueryCreateFromData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleQueryCreateFromData>(s_cache, ModuleName, "OleQueryCreateFromData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleQueryCreateFromData(void* pSrcDataObject) noexcept
{
    const auto fn = ResolveOleQueryCreateFromData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObject);
}
/// @brief Dynamic wrapper for `OleQueryLinkFromData` (ord=1260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleQueryLinkFromData = std::int32_t(CBNT_WINAPI*)(void* pSrcDataObject);
[[nodiscard]] inline std::expected<TFnOleQueryLinkFromData, LoadError> ResolveOleQueryLinkFromData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleQueryLinkFromData>(s_cache, ModuleName, "OleQueryLinkFromData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleQueryLinkFromData(void* pSrcDataObject) noexcept
{
    const auto fn = ResolveOleQueryLinkFromData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrcDataObject);
}
/// @brief Dynamic wrapper for `OleRegEnumFormatEtc` (ord=1261 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleRegEnumFormatEtc = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, std::uint32_t dwDirection, void* ppenum);
[[nodiscard]] inline std::expected<TFnOleRegEnumFormatEtc, LoadError> ResolveOleRegEnumFormatEtc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleRegEnumFormatEtc>(s_cache, ModuleName, "OleRegEnumFormatEtc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleRegEnumFormatEtc(const GUID* clsid, std::uint32_t dwDirection, void* ppenum) noexcept
{
    const auto fn = ResolveOleRegEnumFormatEtc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, dwDirection, ppenum);
}
/// @brief Dynamic wrapper for `OleRegEnumVerbs` (ord=1262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleRegEnumVerbs = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* ppenum);
[[nodiscard]] inline std::expected<TFnOleRegEnumVerbs, LoadError> ResolveOleRegEnumVerbs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleRegEnumVerbs>(s_cache, ModuleName, "OleRegEnumVerbs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleRegEnumVerbs(const GUID* clsid, void* ppenum) noexcept
{
    const auto fn = ResolveOleRegEnumVerbs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, ppenum);
}
/// @brief Dynamic wrapper for `OleRegGetMiscStatus` (ord=1263 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleRegGetMiscStatus = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, std::uint32_t dwAspect, std::uint32_t* pdwStatus);
[[nodiscard]] inline std::expected<TFnOleRegGetMiscStatus, LoadError> ResolveOleRegGetMiscStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleRegGetMiscStatus>(s_cache, ModuleName, "OleRegGetMiscStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleRegGetMiscStatus(const GUID* clsid, std::uint32_t dwAspect, std::uint32_t* pdwStatus) noexcept
{
    const auto fn = ResolveOleRegGetMiscStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, dwAspect, pdwStatus);
}
/// @brief Dynamic wrapper for `OleRegGetUserType` (ord=1264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleRegGetUserType = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, std::uint32_t dwFormOfType, wchar_t** pszUserType);
[[nodiscard]] inline std::expected<TFnOleRegGetUserType, LoadError> ResolveOleRegGetUserType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleRegGetUserType>(s_cache, ModuleName, "OleRegGetUserType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleRegGetUserType(const GUID* clsid, std::uint32_t dwFormOfType, wchar_t** pszUserType) noexcept
{
    const auto fn = ResolveOleRegGetUserType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, dwFormOfType, pszUserType);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1265 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnOleReleaseEnumVerbCache = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOleReleaseEnumVerbCache, LoadError> ResolveOleReleaseEnumVerbCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleReleaseEnumVerbCache>(s_cache, ModuleName, "OleReleaseEnumVerbCache");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleReleaseEnumVerbCache() noexcept
{
    const auto fn = ResolveOleReleaseEnumVerbCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `OleRun` (ord=1266 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleRun = std::int32_t(CBNT_WINAPI*)(void* pUnknown);
[[nodiscard]] inline std::expected<TFnOleRun, LoadError> ResolveOleRun() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleRun>(s_cache, ModuleName, "OleRun");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleRun(void* pUnknown) noexcept
{
    const auto fn = ResolveOleRun();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnknown);
}
/// @brief Dynamic wrapper for `OleSave` (ord=1267 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleSave = std::int32_t(CBNT_WINAPI*)(void* pPS, void* pStg, std::int32_t fSameAsLoad);
[[nodiscard]] inline std::expected<TFnOleSave, LoadError> ResolveOleSave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSave>(s_cache, ModuleName, "OleSave");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSave(void* pPS, void* pStg, std::int32_t fSameAsLoad) noexcept
{
    const auto fn = ResolveOleSave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pPS, pStg, fSameAsLoad);
}
/// @brief Dynamic wrapper for `OleSavePictureFileExt` (ord=1268 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnOleSavePictureFileExt = std::int32_t(CBNT_WINAPI*)(void* objectContext, wchar_t* bstrFile);
[[nodiscard]] inline std::expected<TFnOleSavePictureFileExt, LoadError> ResolveOleSavePictureFileExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSavePictureFileExt>(s_cache, ModuleName, "OleSavePictureFileExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSavePictureFileExt(void* objectContext, wchar_t* bstrFile) noexcept
{
    const auto fn = ResolveOleSavePictureFileExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, bstrFile);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=1269 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnOleSaveToStream = std::int32_t(CBNT_WINAPI*)(void* iPersistStream, void* iStream);
[[nodiscard]] inline std::expected<TFnOleSaveToStream, LoadError> ResolveOleSaveToStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSaveToStream>(s_cache, ModuleName, "OleSaveToStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSaveToStream(void* iPersistStream, void* iStream) noexcept
{
    const auto fn = ResolveOleSaveToStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iPersistStream, iStream);
}
/// @brief Dynamic wrapper for `OleSetAutoConvert` (ord=1270 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleSetAutoConvert = std::int32_t(CBNT_WINAPI*)(const GUID* clsidOld, const GUID* clsidNew);
[[nodiscard]] inline std::expected<TFnOleSetAutoConvert, LoadError> ResolveOleSetAutoConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSetAutoConvert>(s_cache, ModuleName, "OleSetAutoConvert");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSetAutoConvert(const GUID* clsidOld, const GUID* clsidNew) noexcept
{
    const auto fn = ResolveOleSetAutoConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsidOld, clsidNew);
}
/// @brief Dynamic wrapper for `OleSetClipboard` (ord=1271 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOleSetClipboard = std::int32_t(CBNT_WINAPI*)(void* pDataObj);
[[nodiscard]] inline std::expected<TFnOleSetClipboard, LoadError> ResolveOleSetClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSetClipboard>(s_cache, ModuleName, "OleSetClipboard");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSetClipboard(void* pDataObj) noexcept
{
    const auto fn = ResolveOleSetClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataObj);
}
/// @brief Dynamic wrapper for `OleSetContainedObject` (ord=1272 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOleSetContainedObject = std::int32_t(CBNT_WINAPI*)(void* pUnknown, std::int32_t fContained);
[[nodiscard]] inline std::expected<TFnOleSetContainedObject, LoadError> ResolveOleSetContainedObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSetContainedObject>(s_cache, ModuleName, "OleSetContainedObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSetContainedObject(void* pUnknown, std::int32_t fContained) noexcept
{
    const auto fn = ResolveOleSetContainedObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnknown, fContained);
}
/// @brief Dynamic wrapper for `OleSetMenuDescriptor` (ord=1273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnOleSetMenuDescriptor = std::int32_t(CBNT_WINAPI*)(void* holemenu, HWND hwndFrame, HWND hwndActiveObject, void* frame, void* activeObj);
[[nodiscard]] inline std::expected<TFnOleSetMenuDescriptor, LoadError> ResolveOleSetMenuDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleSetMenuDescriptor>(s_cache, ModuleName, "OleSetMenuDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleSetMenuDescriptor(void* holemenu, HWND hwndFrame, HWND hwndActiveObject, void* frame, void* activeObj) noexcept
{
    const auto fn = ResolveOleSetMenuDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(holemenu, hwndFrame, hwndActiveObject, frame, activeObj);
}
/// @brief Dynamic wrapper for `OleTranslateAccelerator` (ord=1274 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOleTranslateAccelerator = std::int32_t(CBNT_WINAPI*)(void* frame, void* frameInfo, MSG* msg);
[[nodiscard]] inline std::expected<TFnOleTranslateAccelerator, LoadError> ResolveOleTranslateAccelerator() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleTranslateAccelerator>(s_cache, ModuleName, "OleTranslateAccelerator");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleTranslateAccelerator(void* frame, void* frameInfo, MSG* msg) noexcept
{
    const auto fn = ResolveOleTranslateAccelerator();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frame, frameInfo, msg);
}
/// @brief Dynamic wrapper for `OleTranslateColorExt` (ord=1275 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnOleTranslateColorExt = std::int32_t(CBNT_WINAPI*)(std::uint32_t iStart, HPALETTE hpal, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOleTranslateColorExt, LoadError> ResolveOleTranslateColorExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleTranslateColorExt>(s_cache, ModuleName, "OleTranslateColorExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOleTranslateColorExt(std::uint32_t iStart, HPALETTE hpal, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOleTranslateColorExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iStart, hpal, outValue);
}
/// @brief Dynamic wrapper for `OleUninitialize` (ord=1276 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnOleUninitialize = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOleUninitialize, LoadError> ResolveOleUninitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOleUninitialize>(s_cache, ModuleName, "OleUninitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOleUninitialize() noexcept
{
    const auto fn = ResolveOleUninitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `OpenOrCreateStream` (ord=1277 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnOpenOrCreateStream = std::int32_t(CBNT_WINAPI*)(void* pstgSave, const wchar_t* szNewName, void** outPointer);
[[nodiscard]] inline std::expected<TFnOpenOrCreateStream, LoadError> ResolveOpenOrCreateStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenOrCreateStream>(s_cache, ModuleName, "OpenOrCreateStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOpenOrCreateStream(void* pstgSave, const wchar_t* szNewName, void** outPointer) noexcept
{
    const auto fn = ResolveOpenOrCreateStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstgSave, szNewName, outPointer);
}
/// @brief Dynamic wrapper for `ProgIDFromCLSID` (ord=1278 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.ProgIDFromCLSID).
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
/// @brief Dynamic wrapper for `PropStgNameToFmtId` (ord=1279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPropStgNameToFmtId = std::int32_t(CBNT_WINAPI*)(wchar_t* oszName, void* pfmtid);
[[nodiscard]] inline std::expected<TFnPropStgNameToFmtId, LoadError> ResolvePropStgNameToFmtId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropStgNameToFmtId>(s_cache, ModuleName, "PropStgNameToFmtId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePropStgNameToFmtId(wchar_t* oszName, void* pfmtid) noexcept
{
    const auto fn = ResolvePropStgNameToFmtId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oszName, pfmtid);
}
/// @brief Official COM helper matching SysAllocString (`ole32.pdb`). (ord=1280 | minBuild=26100 | abi=manual_oracle_verified)
using TFnPropSysAllocString = wchar_t*(CBNT_WINAPI*)(const wchar_t* str);
[[nodiscard]] inline std::expected<TFnPropSysAllocString, LoadError> ResolvePropSysAllocString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropSysAllocString>(s_cache, ModuleName, "PropSysAllocString");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokePropSysAllocString(const wchar_t* str) noexcept
{
    const auto fn = ResolvePropSysAllocString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Official COM helper matching SysFreeString (`ole32.pdb`). (ord=1281 | minBuild=26100 | abi=manual_oracle_verified)
using TFnPropSysFreeString = void(CBNT_WINAPI*)(wchar_t* bstr);
[[nodiscard]] inline std::expected<TFnPropSysFreeString, LoadError> ResolvePropSysFreeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropSysFreeString>(s_cache, ModuleName, "PropSysFreeString");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePropSysFreeString(wchar_t* bstr) noexcept
{
    const auto fn = ResolvePropSysFreeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bstr);
    return {};
}
/// @brief Dynamic wrapper for `PropVariantChangeType` (ord=1282 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnPropVariantChangeType = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uint16_t vt);
[[nodiscard]] inline std::expected<TFnPropVariantChangeType, LoadError> ResolvePropVariantChangeType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropVariantChangeType>(s_cache, ModuleName, "PropVariantChangeType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePropVariantChangeType(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uint16_t vt) noexcept
{
    const auto fn = ResolvePropVariantChangeType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4, vt);
}
/// @brief Dynamic wrapper for `PropVariantClear` (ord=1283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-com-l1-1-0.PropVariantClear).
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
/// @brief Dynamic wrapper for `PropVariantCopy` (ord=1284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.PropVariantCopy).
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
/// @brief Dynamic wrapper for `ReadClassStg` (ord=1285 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnReadClassStg = std::int32_t(CBNT_WINAPI*)(void* pStg, GUID* pclsid);
[[nodiscard]] inline std::expected<TFnReadClassStg, LoadError> ResolveReadClassStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadClassStg>(s_cache, ModuleName, "ReadClassStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadClassStg(void* pStg, GUID* pclsid) noexcept
{
    const auto fn = ResolveReadClassStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, pclsid);
}
/// @brief Dynamic wrapper for `ReadClassStm` (ord=1286 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnReadClassStm = std::int32_t(CBNT_WINAPI*)(void* pStm, GUID* pclsid);
[[nodiscard]] inline std::expected<TFnReadClassStm, LoadError> ResolveReadClassStm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadClassStm>(s_cache, ModuleName, "ReadClassStm");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadClassStm(void* pStm, GUID* pclsid) noexcept
{
    const auto fn = ResolveReadClassStm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm, pclsid);
}
/// @brief Dynamic wrapper for `ReadFmtUserTypeStg` (ord=1287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnReadFmtUserTypeStg = std::int32_t(CBNT_WINAPI*)(void* pstg, std::uint16_t* pcf, wchar_t** userType);
[[nodiscard]] inline std::expected<TFnReadFmtUserTypeStg, LoadError> ResolveReadFmtUserTypeStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadFmtUserTypeStg>(s_cache, ModuleName, "ReadFmtUserTypeStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadFmtUserTypeStg(void* pstg, std::uint16_t* pcf, wchar_t** userType) noexcept
{
    const auto fn = ResolveReadFmtUserTypeStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, pcf, userType);
}
/// @brief Dynamic wrapper for `ReadOleStg` (ord=1288 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnReadOleStg = std::int32_t(CBNT_WINAPI*)(void* pv, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, void** pva, void** outPointer);
[[nodiscard]] inline std::expected<TFnReadOleStg, LoadError> ResolveReadOleStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadOleStg>(s_cache, ModuleName, "ReadOleStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadOleStg(void* pv, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, void** pva, void** outPointer) noexcept
{
    const auto fn = ResolveReadOleStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pv, outValue, outValue2, outValue3, pva, outPointer);
}
/// @brief Dynamic wrapper for `ReadStorageProperties` (ord=827 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnReadStorageProperties = std::int32_t(CBNT_WINAPI*)(void* pStg, void* pclsid);
[[nodiscard]] inline std::expected<TFnReadStorageProperties, LoadError> ResolveReadStorageProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadStorageProperties>(s_cache, ModuleName, "ReadStorageProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadStorageProperties(void* pStg, void* pclsid) noexcept
{
    const auto fn = ResolveReadStorageProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, pclsid);
}
/// @brief Dynamic wrapper for `ReadStringStream` (ord=1289 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnReadStringStream = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnReadStringStream, LoadError> ResolveReadStringStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadStringStream>(s_cache, ModuleName, "ReadStringStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadStringStream(void* context, void* context2) noexcept
{
    const auto fn = ResolveReadStringStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Dynamic wrapper for `RegisterActiveObjectExt` (ord=1290 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRegisterActiveObjectExt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const void* rclsid, std::uint32_t flags, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnRegisterActiveObjectExt, LoadError> ResolveRegisterActiveObjectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterActiveObjectExt>(s_cache, ModuleName, "RegisterActiveObjectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegisterActiveObjectExt(std::uintptr_t contextValue, const void* rclsid, std::uint32_t flags, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveRegisterActiveObjectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, rclsid, flags, contextValue2);
}
/// @brief Dynamic wrapper for `RegisterDragDrop` (ord=1291 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterDragDrop = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* pDropTarget);
[[nodiscard]] inline std::expected<TFnRegisterDragDrop, LoadError> ResolveRegisterDragDrop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterDragDrop>(s_cache, ModuleName, "RegisterDragDrop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegisterDragDrop(HWND hwnd, void* pDropTarget) noexcept
{
    const auto fn = ResolveRegisterDragDrop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pDropTarget);
}
/// @brief Dynamic wrapper for `ReleaseStgMedium` (ord=1292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnReleaseStgMedium = void(CBNT_WINAPI*)(void* STGMEDIUM);
[[nodiscard]] inline std::expected<TFnReleaseStgMedium, LoadError> ResolveReleaseStgMedium() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReleaseStgMedium>(s_cache, ModuleName, "ReleaseStgMedium");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeReleaseStgMedium(void* STGMEDIUM) noexcept
{
    const auto fn = ResolveReleaseStgMedium();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(STGMEDIUM);
    return {};
}
/// @brief OLE ROT RevokeActiveObjectExt (8B stdcall). (ord=1293 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnRevokeActiveObjectExt = std::int32_t(CBNT_WINAPI*)(std::uint32_t registerCookie, void* reserved);
[[nodiscard]] inline std::expected<TFnRevokeActiveObjectExt, LoadError> ResolveRevokeActiveObjectExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRevokeActiveObjectExt>(s_cache, ModuleName, "RevokeActiveObjectExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRevokeActiveObjectExt(std::uint32_t registerCookie, void* reserved) noexcept
{
    const auto fn = ResolveRevokeActiveObjectExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registerCookie, reserved);
}
/// @brief Dynamic wrapper for `RevokeDragDrop` (ord=1294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRevokeDragDrop = std::int32_t(CBNT_WINAPI*)(HWND hwnd);
[[nodiscard]] inline std::expected<TFnRevokeDragDrop, LoadError> ResolveRevokeDragDrop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRevokeDragDrop>(s_cache, ModuleName, "RevokeDragDrop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRevokeDragDrop(HWND hwnd) noexcept
{
    const auto fn = ResolveRevokeDragDrop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1295 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B | fwd=api-ms-win-core-com-l1-1-1.RoGetAgileReference)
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
/// @brief Dynamic wrapper for `SNB_UserFree` (ord=1296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSNB_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserFree, LoadError> ResolveSNB_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserFree>(s_cache, ModuleName, "SNB_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSNB_UserFree(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `SNB_UserFree64` (ord=1297 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSNB_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserFree64, LoadError> ResolveSNB_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserFree64>(s_cache, ModuleName, "SNB_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSNB_UserFree64(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `SNB_UserMarshal` (ord=1298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSNB_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserMarshal, LoadError> ResolveSNB_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserMarshal>(s_cache, ModuleName, "SNB_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSNB_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `SNB_UserMarshal64` (ord=1299 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSNB_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserMarshal64, LoadError> ResolveSNB_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserMarshal64>(s_cache, ModuleName, "SNB_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSNB_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `SNB_UserSize` (ord=1300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSNB_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserSize, LoadError> ResolveSNB_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserSize>(s_cache, ModuleName, "SNB_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSNB_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `SNB_UserSize64` (ord=1301 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSNB_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserSize64, LoadError> ResolveSNB_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserSize64>(s_cache, ModuleName, "SNB_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSNB_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `SNB_UserUnmarshal` (ord=1302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSNB_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserUnmarshal, LoadError> ResolveSNB_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserUnmarshal>(s_cache, ModuleName, "SNB_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSNB_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `SNB_UserUnmarshal64` (ord=1303 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSNB_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSNB_UserUnmarshal64, LoadError> ResolveSNB_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSNB_UserUnmarshal64>(s_cache, ModuleName, "SNB_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSNB_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSNB_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserFree` (ord=1304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSTGMEDIUM_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserFree, LoadError> ResolveSTGMEDIUM_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserFree>(s_cache, ModuleName, "STGMEDIUM_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSTGMEDIUM_UserFree(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserFree64` (ord=1305 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSTGMEDIUM_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserFree64, LoadError> ResolveSTGMEDIUM_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserFree64>(s_cache, ModuleName, "STGMEDIUM_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSTGMEDIUM_UserFree64(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserFreeExt` (ord=828 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSTGMEDIUM_UserFreeExt = void(CBNT_WINAPI*)(std::uint32_t* flags, void* object);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserFreeExt, LoadError> ResolveSTGMEDIUM_UserFreeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserFreeExt>(s_cache, ModuleName, "STGMEDIUM_UserFreeExt");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSTGMEDIUM_UserFreeExt(std::uint32_t* flags, void* object) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserFreeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, object);
    return {};
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserMarshal` (ord=1306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserMarshal, LoadError> ResolveSTGMEDIUM_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserMarshal>(s_cache, ModuleName, "STGMEDIUM_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserMarshal64` (ord=1307 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSTGMEDIUM_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserMarshal64, LoadError> ResolveSTGMEDIUM_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserMarshal64>(s_cache, ModuleName, "STGMEDIUM_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserMarshalExt` (ord=829 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserMarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* object);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserMarshalExt, LoadError> ResolveSTGMEDIUM_UserMarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserMarshalExt>(s_cache, ModuleName, "STGMEDIUM_UserMarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserMarshalExt(std::uint32_t* flags, std::uint8_t* buffer, void* object) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserMarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, object);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserSize` (ord=1308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserSize, LoadError> ResolveSTGMEDIUM_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserSize>(s_cache, ModuleName, "STGMEDIUM_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSTGMEDIUM_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserSize64` (ord=1309 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSTGMEDIUM_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserSize64, LoadError> ResolveSTGMEDIUM_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserSize64>(s_cache, ModuleName, "STGMEDIUM_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSTGMEDIUM_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserSizeExt` (ord=830 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserSizeExt = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* object);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserSizeExt, LoadError> ResolveSTGMEDIUM_UserSizeExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserSizeExt>(s_cache, ModuleName, "STGMEDIUM_UserSizeExt");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSTGMEDIUM_UserSizeExt(std::uint32_t* flags, std::uint32_t offset, void* object) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserSizeExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, object);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserUnmarshal` (ord=1310 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserUnmarshal, LoadError> ResolveSTGMEDIUM_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserUnmarshal>(s_cache, ModuleName, "STGMEDIUM_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserUnmarshal64` (ord=1311 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnSTGMEDIUM_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserUnmarshal64, LoadError> ResolveSTGMEDIUM_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserUnmarshal64>(s_cache, ModuleName, "STGMEDIUM_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `STGMEDIUM_UserUnmarshalExt` (ord=831 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSTGMEDIUM_UserUnmarshalExt = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* object);
[[nodiscard]] inline std::expected<TFnSTGMEDIUM_UserUnmarshalExt, LoadError> ResolveSTGMEDIUM_UserUnmarshalExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSTGMEDIUM_UserUnmarshalExt>(s_cache, ModuleName, "STGMEDIUM_UserUnmarshalExt");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeSTGMEDIUM_UserUnmarshalExt(std::uint32_t* flags, std::uint8_t* buffer, void* object) noexcept
{
    const auto fn = ResolveSTGMEDIUM_UserUnmarshalExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, object);
}
/// @brief Dynamic wrapper for `SetConvertStg` (ord=1312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetConvertStg = std::int32_t(CBNT_WINAPI*)(void* pStg, std::int32_t fConvert);
[[nodiscard]] inline std::expected<TFnSetConvertStg, LoadError> ResolveSetConvertStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetConvertStg>(s_cache, ModuleName, "SetConvertStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetConvertStg(void* pStg, std::int32_t fConvert) noexcept
{
    const auto fn = ResolveSetConvertStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, fConvert);
}
/// @brief Dynamic wrapper for `SetDocumentBitStg` (ord=1313 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSetDocumentBitStg = std::int32_t(CBNT_WINAPI*)(void* pstg, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSetDocumentBitStg, LoadError> ResolveSetDocumentBitStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetDocumentBitStg>(s_cache, ModuleName, "SetDocumentBitStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetDocumentBitStg(void* pstg, std::int32_t value) noexcept
{
    const auto fn = ResolveSetDocumentBitStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, value);
}
/// @brief Dynamic wrapper for `SetErrorInfo` (ord=1314 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.CoSetErrorInfo).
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
/// @brief Dynamic wrapper for `SetOleautModule` (ord=832 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSetOleautModule = void(CBNT_WINAPI*)(HINSTANCE instance);
[[nodiscard]] inline std::expected<TFnSetOleautModule, LoadError> ResolveSetOleautModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetOleautModule>(s_cache, ModuleName, "SetOleautModule");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetOleautModule(HINSTANCE instance) noexcept
{
    const auto fn = ResolveSetOleautModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(instance);
    return {};
}
/// @brief Dynamic wrapper for `SetWOWThunkGlobalPtr` (ord=1315 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSetWOWThunkGlobalPtr = void(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnSetWOWThunkGlobalPtr, LoadError> ResolveSetWOWThunkGlobalPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetWOWThunkGlobalPtr>(s_cache, ModuleName, "SetWOWThunkGlobalPtr");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetWOWThunkGlobalPtr(void* objectContext) noexcept
{
    const auto fn = ResolveSetWOWThunkGlobalPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext);
    return {};
}
/// @brief Dynamic wrapper for `StdTypesGetClassObject` (ord=833 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStdTypesGetClassObject = std::int32_t(CBNT_WINAPI*)(const void* rclsid, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnStdTypesGetClassObject, LoadError> ResolveStdTypesGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStdTypesGetClassObject>(s_cache, ModuleName, "StdTypesGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStdTypesGetClassObject(const void* rclsid, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveStdTypesGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, ppv);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (ole32.pdb). (ord=834 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnStdTypesRegisterServer = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnStdTypesRegisterServer, LoadError> ResolveStdTypesRegisterServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStdTypesRegisterServer>(s_cache, ModuleName, "StdTypesRegisterServer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStdTypesRegisterServer() noexcept
{
    const auto fn = ResolveStdTypesRegisterServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `StgConvertPropertyToVariant` (ord=1316 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgConvertPropertyToVariant = std::uint8_t(CBNT_WINAPI*)(const void* pprop, std::uint16_t codePage, void* pvar, void* pma);
[[nodiscard]] inline std::expected<TFnStgConvertPropertyToVariant, LoadError> ResolveStgConvertPropertyToVariant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgConvertPropertyToVariant>(s_cache, ModuleName, "StgConvertPropertyToVariant");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeStgConvertPropertyToVariant(const void* pprop, std::uint16_t codePage, void* pvar, void* pma) noexcept
{
    const auto fn = ResolveStgConvertPropertyToVariant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pprop, codePage, pvar, pma);
}
/// @brief Dynamic wrapper for `StgConvertVariantToProperty` (ord=1317 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnStgConvertVariantToProperty = void*(CBNT_WINAPI*)(const void* pvar, std::uint16_t codePage, void* pprop, std::uint32_t* pcb, std::uint32_t pid, std::uint8_t fReserved, std::uint32_t* pcIndirect);
[[nodiscard]] inline std::expected<TFnStgConvertVariantToProperty, LoadError> ResolveStgConvertVariantToProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgConvertVariantToProperty>(s_cache, ModuleName, "StgConvertVariantToProperty");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeStgConvertVariantToProperty(const void* pvar, std::uint16_t codePage, void* pprop, std::uint32_t* pcb, std::uint32_t pid, std::uint8_t fReserved, std::uint32_t* pcIndirect) noexcept
{
    const auto fn = ResolveStgConvertVariantToProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvar, codePage, pprop, pcb, pid, fReserved, pcIndirect);
}
/// @brief Dynamic wrapper for `StgCreateDocfile` (ord=1318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgCreateDocfile = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen);
[[nodiscard]] inline std::expected<TFnStgCreateDocfile, LoadError> ResolveStgCreateDocfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgCreateDocfile>(s_cache, ModuleName, "StgCreateDocfile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgCreateDocfile(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen) noexcept
{
    const auto fn = ResolveStgCreateDocfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName, grfMode, reserved, ppstgOpen);
}
/// @brief Dynamic wrapper for `StgCreateDocfileOnILockBytes` (ord=1319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgCreateDocfileOnILockBytes = std::int32_t(CBNT_WINAPI*)(void* plkbyt, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen);
[[nodiscard]] inline std::expected<TFnStgCreateDocfileOnILockBytes, LoadError> ResolveStgCreateDocfileOnILockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgCreateDocfileOnILockBytes>(s_cache, ModuleName, "StgCreateDocfileOnILockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgCreateDocfileOnILockBytes(void* plkbyt, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen) noexcept
{
    const auto fn = ResolveStgCreateDocfileOnILockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plkbyt, grfMode, reserved, ppstgOpen);
}
/// @brief Dynamic wrapper for `StgCreatePropSetStg` (ord=1320 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStgCreatePropSetStg = std::int32_t(CBNT_WINAPI*)(void* pStorage, std::uint32_t dwReserved, void** ppPropSetStg);
[[nodiscard]] inline std::expected<TFnStgCreatePropSetStg, LoadError> ResolveStgCreatePropSetStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgCreatePropSetStg>(s_cache, ModuleName, "StgCreatePropSetStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgCreatePropSetStg(void* pStorage, std::uint32_t dwReserved, void** ppPropSetStg) noexcept
{
    const auto fn = ResolveStgCreatePropSetStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStorage, dwReserved, ppPropSetStg);
}
/// @brief Dynamic wrapper for `StgCreatePropStg` (ord=1321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnStgCreatePropStg = std::int32_t(CBNT_WINAPI*)(void* pUnk, const void* fmtid, const GUID* pclsid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg);
[[nodiscard]] inline std::expected<TFnStgCreatePropStg, LoadError> ResolveStgCreatePropStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgCreatePropStg>(s_cache, ModuleName, "StgCreatePropStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgCreatePropStg(void* pUnk, const void* fmtid, const GUID* pclsid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg) noexcept
{
    const auto fn = ResolveStgCreatePropStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk, fmtid, pclsid, grfFlags, dwReserved, ppPropStg);
}
/// @brief Dynamic wrapper for `StgCreateStorageEx` (ord=1322 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnStgCreateStorageEx = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen);
[[nodiscard]] inline std::expected<TFnStgCreateStorageEx, LoadError> ResolveStgCreateStorageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgCreateStorageEx>(s_cache, ModuleName, "StgCreateStorageEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgCreateStorageEx(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen) noexcept
{
    const auto fn = ResolveStgCreateStorageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName, grfMode, stgfmt, grfAttrs, pStgOptions, pSecurityDescriptor, riid, ppObjectOpen);
}
/// @brief Dynamic wrapper for `StgGetIFillLockBytesOnFile` (ord=1323 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStgGetIFillLockBytesOnFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName, void** ppflb);
[[nodiscard]] inline std::expected<TFnStgGetIFillLockBytesOnFile, LoadError> ResolveStgGetIFillLockBytesOnFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgGetIFillLockBytesOnFile>(s_cache, ModuleName, "StgGetIFillLockBytesOnFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgGetIFillLockBytesOnFile(const wchar_t* pwcsName, void** ppflb) noexcept
{
    const auto fn = ResolveStgGetIFillLockBytesOnFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName, ppflb);
}
/// @brief Dynamic wrapper for `StgGetIFillLockBytesOnILockBytes` (ord=1324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStgGetIFillLockBytesOnILockBytes = std::int32_t(CBNT_WINAPI*)(void* pilb, void** ppflb);
[[nodiscard]] inline std::expected<TFnStgGetIFillLockBytesOnILockBytes, LoadError> ResolveStgGetIFillLockBytesOnILockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgGetIFillLockBytesOnILockBytes>(s_cache, ModuleName, "StgGetIFillLockBytesOnILockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgGetIFillLockBytesOnILockBytes(void* pilb, void** ppflb) noexcept
{
    const auto fn = ResolveStgGetIFillLockBytesOnILockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pilb, ppflb);
}
/// @brief Dynamic wrapper for `StgIsStorageFile` (ord=1325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStgIsStorageFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName);
[[nodiscard]] inline std::expected<TFnStgIsStorageFile, LoadError> ResolveStgIsStorageFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgIsStorageFile>(s_cache, ModuleName, "StgIsStorageFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgIsStorageFile(const wchar_t* pwcsName) noexcept
{
    const auto fn = ResolveStgIsStorageFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName);
}
/// @brief Dynamic wrapper for `StgIsStorageILockBytes` (ord=1326 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStgIsStorageILockBytes = std::int32_t(CBNT_WINAPI*)(void* plkbyt);
[[nodiscard]] inline std::expected<TFnStgIsStorageILockBytes, LoadError> ResolveStgIsStorageILockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgIsStorageILockBytes>(s_cache, ModuleName, "StgIsStorageILockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgIsStorageILockBytes(void* plkbyt) noexcept
{
    const auto fn = ResolveStgIsStorageILockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plkbyt);
}
/// @brief Dynamic wrapper for `StgOpenAsyncDocfileOnIFillLockBytes` (ord=1327 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgOpenAsyncDocfileOnIFillLockBytes = std::int32_t(CBNT_WINAPI*)(void* pflb, std::uint32_t grfMode, std::uint32_t asyncFlags, void** ppstgOpen);
[[nodiscard]] inline std::expected<TFnStgOpenAsyncDocfileOnIFillLockBytes, LoadError> ResolveStgOpenAsyncDocfileOnIFillLockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenAsyncDocfileOnIFillLockBytes>(s_cache, ModuleName, "StgOpenAsyncDocfileOnIFillLockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenAsyncDocfileOnIFillLockBytes(void* pflb, std::uint32_t grfMode, std::uint32_t asyncFlags, void** ppstgOpen) noexcept
{
    const auto fn = ResolveStgOpenAsyncDocfileOnIFillLockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pflb, grfMode, asyncFlags, ppstgOpen);
}
/// @brief Dynamic wrapper for `StgOpenPropStg` (ord=1328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnStgOpenPropStg = std::int32_t(CBNT_WINAPI*)(void* pUnk, const void* fmtid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg);
[[nodiscard]] inline std::expected<TFnStgOpenPropStg, LoadError> ResolveStgOpenPropStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenPropStg>(s_cache, ModuleName, "StgOpenPropStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenPropStg(void* pUnk, const void* fmtid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg) noexcept
{
    const auto fn = ResolveStgOpenPropStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk, fmtid, grfFlags, dwReserved, ppPropStg);
}
/// @brief Dynamic wrapper for `StgOpenStorage` (ord=1329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnStgOpenStorage = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen);
[[nodiscard]] inline std::expected<TFnStgOpenStorage, LoadError> ResolveStgOpenStorage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenStorage>(s_cache, ModuleName, "StgOpenStorage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenStorage(const wchar_t* pwcsName, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen) noexcept
{
    const auto fn = ResolveStgOpenStorage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName, pstgPriority, grfMode, snbExclude, reserved, ppstgOpen);
}
/// @brief Dynamic wrapper for `StgOpenStorageEx` (ord=1330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnStgOpenStorageEx = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen);
[[nodiscard]] inline std::expected<TFnStgOpenStorageEx, LoadError> ResolveStgOpenStorageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenStorageEx>(s_cache, ModuleName, "StgOpenStorageEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenStorageEx(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen) noexcept
{
    const auto fn = ResolveStgOpenStorageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwcsName, grfMode, stgfmt, grfAttrs, pStgOptions, pSecurityDescriptor, riid, ppObjectOpen);
}
/// @brief Dynamic wrapper for `StgOpenStorageOnHandle` (ord=1331 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnStgOpenStorageOnHandle = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, const void* riid, void** ppObjectOpen);
[[nodiscard]] inline std::expected<TFnStgOpenStorageOnHandle, LoadError> ResolveStgOpenStorageOnHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenStorageOnHandle>(s_cache, ModuleName, "StgOpenStorageOnHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenStorageOnHandle(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, const void* riid, void** ppObjectOpen) noexcept
{
    const auto fn = ResolveStgOpenStorageOnHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4, riid, ppObjectOpen);
}
/// @brief Dynamic wrapper for `StgOpenStorageOnILockBytes` (ord=1332 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnStgOpenStorageOnILockBytes = std::int32_t(CBNT_WINAPI*)(void* plkbyt, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen);
[[nodiscard]] inline std::expected<TFnStgOpenStorageOnILockBytes, LoadError> ResolveStgOpenStorageOnILockBytes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgOpenStorageOnILockBytes>(s_cache, ModuleName, "StgOpenStorageOnILockBytes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgOpenStorageOnILockBytes(void* plkbyt, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen) noexcept
{
    const auto fn = ResolveStgOpenStorageOnILockBytes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plkbyt, pstgPriority, grfMode, snbExclude, reserved, ppstgOpen);
}
/// @brief Dynamic wrapper for `StgPropertyLengthAsVariant` (ord=1333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgPropertyLengthAsVariant = std::uint32_t(CBNT_WINAPI*)(const void* pProp, std::uint32_t cbProp, std::uint16_t codePage, std::uint8_t bReserved);
[[nodiscard]] inline std::expected<TFnStgPropertyLengthAsVariant, LoadError> ResolveStgPropertyLengthAsVariant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgPropertyLengthAsVariant>(s_cache, ModuleName, "StgPropertyLengthAsVariant");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStgPropertyLengthAsVariant(const void* pProp, std::uint32_t cbProp, std::uint16_t codePage, std::uint8_t bReserved) noexcept
{
    const auto fn = ResolveStgPropertyLengthAsVariant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProp, cbProp, codePage, bReserved);
}
/// @brief Dynamic wrapper for `StgSetTimes` (ord=1334 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStgSetTimes = std::int32_t(CBNT_WINAPI*)(const wchar_t* name, const FILETIME* pctime, const FILETIME* patime, const FILETIME* pmtime);
[[nodiscard]] inline std::expected<TFnStgSetTimes, LoadError> ResolveStgSetTimes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgSetTimes>(s_cache, ModuleName, "StgSetTimes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgSetTimes(const wchar_t* name, const FILETIME* pctime, const FILETIME* patime, const FILETIME* pmtime) noexcept
{
    const auto fn = ResolveStgSetTimes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, pctime, patime, pmtime);
}
/// @brief Dynamic wrapper for `StringFromCLSID` (ord=1335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.StringFromCLSID).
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
/// @brief Dynamic wrapper for `StringFromGUID2` (ord=1336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-com-l1-1-0.StringFromGUID2).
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
/// @brief Dynamic wrapper for `StringFromIID` (ord=1337 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-l1-1-0.StringFromIID).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1338 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B | fwd=api-ms-win-core-com-private-l1-1-1.UpdateDCOMSettings)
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1339 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B | fwd=api-ms-win-core-com-private-l1-1-1.UpdateProcessTracing)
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
/// @brief Dynamic wrapper for `UtConvertDvtd16toDvtd32` (ord=1340 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnUtConvertDvtd16toDvtd32 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::int32_t* outInt, wchar_t* dst);
[[nodiscard]] inline std::expected<TFnUtConvertDvtd16toDvtd32, LoadError> ResolveUtConvertDvtd16toDvtd32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtConvertDvtd16toDvtd32>(s_cache, ModuleName, "UtConvertDvtd16toDvtd32");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUtConvertDvtd16toDvtd32(std::uint16_t* outputWords, std::int32_t* outInt, wchar_t* dst) noexcept
{
    const auto fn = ResolveUtConvertDvtd16toDvtd32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, outInt, dst);
}
/// @brief Dynamic wrapper for `UtConvertDvtd32toDvtd16` (ord=1341 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnUtConvertDvtd32toDvtd16 = std::int32_t(CBNT_WINAPI*)(void* ptd, std::int32_t* outInt, char* dst);
[[nodiscard]] inline std::expected<TFnUtConvertDvtd32toDvtd16, LoadError> ResolveUtConvertDvtd32toDvtd16() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtConvertDvtd32toDvtd16>(s_cache, ModuleName, "UtConvertDvtd32toDvtd16");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUtConvertDvtd32toDvtd16(void* ptd, std::int32_t* outInt, char* dst) noexcept
{
    const auto fn = ResolveUtConvertDvtd32toDvtd16();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptd, outInt, dst);
}
/// @brief Dynamic wrapper for `UtGetDvtd16Info` (ord=1342 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnUtGetDvtd16Info = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnUtGetDvtd16Info, LoadError> ResolveUtGetDvtd16Info() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtGetDvtd16Info>(s_cache, ModuleName, "UtGetDvtd16Info");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUtGetDvtd16Info(std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveUtGetDvtd16Info();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue);
}
/// @brief Dynamic wrapper for `UtGetDvtd32Info` (ord=1343 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnUtGetDvtd32Info = std::int32_t(CBNT_WINAPI*)(void* ptd, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnUtGetDvtd32Info, LoadError> ResolveUtGetDvtd32Info() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtGetDvtd32Info>(s_cache, ModuleName, "UtGetDvtd32Info");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUtGetDvtd32Info(void* ptd, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveUtGetDvtd32Info();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptd, outValue);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1344 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B | fwd=COMBASE.WdtpInterfacePointer_UserFree)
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1345 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.WdtpInterfacePointer_UserFree64)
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
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserMarshal` (ord=1346 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=COMBASE.WdtpInterfacePointer_UserMarshal).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1347 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.WdtpInterfacePointer_UserMarshal64)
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
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserSize` (ord=1348 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=COMBASE.WdtpInterfacePointer_UserSize).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1349 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.WdtpInterfacePointer_UserSize64)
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
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserUnmarshal` (ord=1350 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=COMBASE.WdtpInterfacePointer_UserUnmarshal).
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
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=1351 | minBuild=26100 | abi=pdb_ipi_verified | fwd=COMBASE.WdtpInterfacePointer_UserUnmarshal64)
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
/// @brief Dynamic wrapper for `WriteClassStg` (ord=1352 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWriteClassStg = std::int32_t(CBNT_WINAPI*)(void* pStg, const GUID* rclsid);
[[nodiscard]] inline std::expected<TFnWriteClassStg, LoadError> ResolveWriteClassStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteClassStg>(s_cache, ModuleName, "WriteClassStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteClassStg(void* pStg, const GUID* rclsid) noexcept
{
    const auto fn = ResolveWriteClassStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStg, rclsid);
}
/// @brief Dynamic wrapper for `WriteClassStm` (ord=1353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWriteClassStm = std::int32_t(CBNT_WINAPI*)(void* pStm, const GUID* rclsid);
[[nodiscard]] inline std::expected<TFnWriteClassStm, LoadError> ResolveWriteClassStm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteClassStm>(s_cache, ModuleName, "WriteClassStm");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteClassStm(void* pStm, const GUID* rclsid) noexcept
{
    const auto fn = ResolveWriteClassStm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm, rclsid);
}
/// @brief Dynamic wrapper for `WriteFmtUserTypeStg` (ord=1354 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWriteFmtUserTypeStg = std::int32_t(CBNT_WINAPI*)(void* pstg, std::uint16_t cf, wchar_t* userType);
[[nodiscard]] inline std::expected<TFnWriteFmtUserTypeStg, LoadError> ResolveWriteFmtUserTypeStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteFmtUserTypeStg>(s_cache, ModuleName, "WriteFmtUserTypeStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteFmtUserTypeStg(void* pstg, std::uint16_t cf, wchar_t* userType) noexcept
{
    const auto fn = ResolveWriteFmtUserTypeStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, cf, userType);
}
/// @brief Dynamic wrapper for `WriteOleStg` (ord=1355 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWriteOleStg = std::int32_t(CBNT_WINAPI*)(void* pstg, void* pOleObj, std::uintptr_t contextValue, void** pv);
[[nodiscard]] inline std::expected<TFnWriteOleStg, LoadError> ResolveWriteOleStg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteOleStg>(s_cache, ModuleName, "WriteOleStg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteOleStg(void* pstg, void* pOleObj, std::uintptr_t contextValue, void** pv) noexcept
{
    const auto fn = ResolveWriteOleStg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstg, pOleObj, contextValue, pv);
}
/// @brief Dynamic wrapper for `WriteStorageProperties` (ord=835 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWriteStorageProperties = std::int32_t(CBNT_WINAPI*)(void* storage, const void* classId, std::uint16_t format, wchar_t* userType);
[[nodiscard]] inline std::expected<TFnWriteStorageProperties, LoadError> ResolveWriteStorageProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteStorageProperties>(s_cache, ModuleName, "WriteStorageProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteStorageProperties(void* storage, const void* classId, std::uint16_t format, wchar_t* userType) noexcept
{
    const auto fn = ResolveWriteStorageProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(storage, classId, format, userType);
}
/// @brief Dynamic wrapper for `WriteStringStream` (ord=1356 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWriteStringStream = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* src);
[[nodiscard]] inline std::expected<TFnWriteStringStream, LoadError> ResolveWriteStringStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteStringStream>(s_cache, ModuleName, "WriteStringStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteStringStream(void* context, const wchar_t* src) noexcept
{
    const auto fn = ResolveWriteStringStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, src);
}
} // namespace CbNt::Layers::Ole32
// clang-format on
