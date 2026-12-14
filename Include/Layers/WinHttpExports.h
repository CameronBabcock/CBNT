#pragma once
// clang-format off

/// @file WinHttpExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for winhttp.dll.
/// @note Windows HTTP Services (WinHTTP) client API.
///       Total exports: 92 | Typed wrappers: 92/92 (100.0%: 92 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 91 | Data: 0 | Untyped: 0 | Forwarded: 0 | Undocumented: 92 | Added in 26340: 1.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

struct _WINHTTP_PROXY_INFO;

namespace CbNt::Layers::WinHttp
{
inline constexpr const wchar_t* ModuleName = L"winhttp.dll";
inline constexpr std::string_view ModuleId = "winhttp";
inline constexpr std::size_t kExportCount = 92U;
inline constexpr std::size_t kTypedWrapperCount = 92U;
inline constexpr std::size_t kSemanticTypedCount = 92U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 91U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 0U;
inline constexpr std::size_t kUndocumentedCount = 92U;
inline constexpr std::size_t kAddedIn26340Count = 1U;

inline constexpr std::array<ExportDescriptor, 92U> kExports{{
    ExportDescriptor{ "DllCanUnloadNow", 1U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "DllGetClassObject", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "Private1", 3U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "SvchostPushServiceGlobals", 4U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpAddRequestHeaders", 5U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpAddRequestHeadersEx", 6U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "WinHttpAutoProxySvcMain", 7U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpCheckPlatform", 8U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "WinHttpCloseHandle", 9U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpConnect", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpConnectionDeletePolicyEntries", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpConnectionDeletePolicyEntriesByAppSid", 12U, ExportKind::Function, DocStatus::Undocumented, 26340U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "WinHttpConnectionDeleteProxyInfo", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpConnectionFreeNameList", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpConnectionFreeProxyInfo", 15U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpConnectionFreeProxyList", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpConnectionGetNameList", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpConnectionGetProxyInfo", 18U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WinHttpConnectionGetProxyList", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpConnectionOnlyConvert", 20U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpConnectionOnlyReceive", 21U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpConnectionOnlySend", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpConnectionSetPolicyEntries", 23U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WinHttpConnectionSetProxyInfo", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "WinHttpConnectionUpdateIfIndexTable", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpCrackUrl", 26U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpCreateProxyList", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpCreateProxyManager", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpCreateProxyResolver", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpCreateProxyResult", 30U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpCreateUiCompatibleProxyString", 31U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpCreateUrl", 32U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpDetectAutoProxyConfigUrl", 33U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpFreeProxyResult", 34U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpFreeProxyResultEx", 35U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpFreeProxySettings", 36U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpFreeProxySettingsEx", 37U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpFreeQueryConnectionGroupResult", 38U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpGetDefaultProxyConfiguration", 39U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpGetIEProxyConfigForCurrentUser", 40U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpGetProxyForUrl", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpGetProxyForUrlEx", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpGetProxyForUrlEx2", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpGetProxyForUrlHvsi", 44U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "WinHttpGetProxyResult", 45U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpGetProxyResultEx", 46U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpGetProxySettingsEx", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpGetProxySettingsResultEx", 48U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpGetProxySettingsVersion", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpGetTunnelSocket", 50U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpOpen", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpOpenRequest", 52U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WinHttpPacJsWorkerMain", 53U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpProbeConnectivity", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpProtocolCompleteUpgrade", 55U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpProtocolReceive", 56U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpProtocolSend", 57U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpQueryAuthSchemes", 58U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpQueryConnectionGroup", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpQueryDataAvailable", 60U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpQueryHeaders", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpQueryHeadersEx", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "WinHttpQueryOption", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpReadData", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpReadDataEx", 65U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "WinHttpReadProxySettings", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WinHttpReadProxySettingsHvsi", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "WinHttpReceiveResponse", 68U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpRefreshProxySettings", 69U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpRegisterProxyChangeNotification", 70U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpResetAutoProxy", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpResolverGetProxyForUrl", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WinHttpSaveProxyCredentials", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpSendRequest", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "WinHttpSetCredentials", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WinHttpSetDefaultProxyConfiguration", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpSetOption", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpSetProxySettingsPerUser", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpSetSecureLegacyServersAppCompat", 79U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "WinHttpSetStatusCallback", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpSetTimeouts", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpTimeFromSystemTime", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpTimeToSystemTime", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpUnregisterProxyChangeNotification", 84U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WinHttpWebSocketClose", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpWebSocketCompleteUpgrade", 86U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "WinHttpWebSocketQueryCloseStatus", 87U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpWebSocketReceive", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "WinHttpWebSocketSend", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpWebSocketShutdown", 90U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpWriteData", 91U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinHttpWriteProxySettings", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
}};

/// @brief Dynamic wrapper for `DllCanUnloadNow` (ord=1 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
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
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=2 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Checks a host against a WinHTTP proxy bypass list. The last argument receives a BOOL. (ord=3 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnPrivate1 = DWORD(CBNT_WINAPI*)(const ::_WINHTTP_PROXY_INFO* proxyInfo, const wchar_t* hostName, int scheme, std::uint16_t port, BOOL* inBypassList);
[[nodiscard]] inline std::expected<TFnPrivate1, LoadError> ResolvePrivate1() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrivate1>(s_cache, ModuleName, "Private1");
}
[[nodiscard]] inline std::expected<DWORD, LoadError> InvokePrivate1(const ::_WINHTTP_PROXY_INFO* proxyInfo, const wchar_t* hostName, int scheme, std::uint16_t port, BOOL* inBypassList) noexcept
{
    const auto fn = ResolvePrivate1();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(proxyInfo, hostName, scheme, port, inBypassList);
}
/// @brief Dynamic wrapper for `SvchostPushServiceGlobals` (ord=4 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSvchostPushServiceGlobals = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSvchostPushServiceGlobals, LoadError> ResolveSvchostPushServiceGlobals() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSvchostPushServiceGlobals>(s_cache, ModuleName, "SvchostPushServiceGlobals");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSvchostPushServiceGlobals(void* context) noexcept
{
    const auto fn = ResolveSvchostPushServiceGlobals();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpAddRequestHeaders` (ord=5 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpAddRequestHeaders = std::int32_t(CBNT_WINAPI*)(void* hRequest, const wchar_t* pwszHeaders, std::uint32_t dwHeadersLength, std::uint32_t dwModifiers);
[[nodiscard]] inline std::expected<TFnWinHttpAddRequestHeaders, LoadError> ResolveWinHttpAddRequestHeaders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpAddRequestHeaders>(s_cache, ModuleName, "WinHttpAddRequestHeaders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpAddRequestHeaders(void* hRequest, const wchar_t* pwszHeaders, std::uint32_t dwHeadersLength, std::uint32_t dwModifiers) noexcept
{
    const auto fn = ResolveWinHttpAddRequestHeaders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, pwszHeaders, dwHeadersLength, dwModifiers);
}
/// @brief Dynamic wrapper for `WinHttpAddRequestHeadersEx` (ord=6 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnWinHttpAddRequestHeadersEx = std::uint32_t(CBNT_WINAPI*)(void* hRequest, std::uint32_t dwModifiers, std::uint64_t ullFlags, std::uint64_t ullExtra, std::uint32_t cHeaders, void* pHeaders);
[[nodiscard]] inline std::expected<TFnWinHttpAddRequestHeadersEx, LoadError> ResolveWinHttpAddRequestHeadersEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpAddRequestHeadersEx>(s_cache, ModuleName, "WinHttpAddRequestHeadersEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpAddRequestHeadersEx(void* hRequest, std::uint32_t dwModifiers, std::uint64_t ullFlags, std::uint64_t ullExtra, std::uint32_t cHeaders, void* pHeaders) noexcept
{
    const auto fn = ResolveWinHttpAddRequestHeadersEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, dwModifiers, ullFlags, ullExtra, cHeaders, pHeaders);
}
/// @brief Standard Win32 LPSERVICE_MAIN_FUNCTIONW entry + SysWOW64 ret 8 (8B stdcall). (ord=7 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnWinHttpAutoProxySvcMain = void(CBNT_WINAPI*)(std::uint32_t argCount, wchar_t** argValues);
[[nodiscard]] inline std::expected<TFnWinHttpAutoProxySvcMain, LoadError> ResolveWinHttpAutoProxySvcMain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpAutoProxySvcMain>(s_cache, ModuleName, "WinHttpAutoProxySvcMain");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpAutoProxySvcMain(std::uint32_t argCount, wchar_t** argValues) noexcept
{
    const auto fn = ResolveWinHttpAutoProxySvcMain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(argCount, argValues);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpCheckPlatform` (ord=8 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWinHttpCheckPlatform = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWinHttpCheckPlatform, LoadError> ResolveWinHttpCheckPlatform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCheckPlatform>(s_cache, ModuleName, "WinHttpCheckPlatform");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpCheckPlatform() noexcept
{
    const auto fn = ResolveWinHttpCheckPlatform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `WinHttpCloseHandle` (ord=9 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpCloseHandle = std::int32_t(CBNT_WINAPI*)(void* hInternet);
[[nodiscard]] inline std::expected<TFnWinHttpCloseHandle, LoadError> ResolveWinHttpCloseHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCloseHandle>(s_cache, ModuleName, "WinHttpCloseHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpCloseHandle(void* hInternet) noexcept
{
    const auto fn = ResolveWinHttpCloseHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet);
}
/// @brief Dynamic wrapper for `WinHttpConnect` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpConnect = void*(CBNT_WINAPI*)(void* hSession, const wchar_t* pswzServerName, std::uint16_t nServerPort, std::uint32_t dwReserved);
[[nodiscard]] inline std::expected<TFnWinHttpConnect, LoadError> ResolveWinHttpConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnect>(s_cache, ModuleName, "WinHttpConnect");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpConnect(void* hSession, const wchar_t* pswzServerName, std::uint16_t nServerPort, std::uint32_t dwReserved) noexcept
{
    const auto fn = ResolveWinHttpConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, pswzServerName, nServerPort, dwReserved);
}
/// @brief Dynamic wrapper for `WinHttpConnectionDeletePolicyEntries` (ord=11 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpConnectionDeletePolicyEntries = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::uint32_t policyEntryTag);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionDeletePolicyEntries, LoadError> ResolveWinHttpConnectionDeletePolicyEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionDeletePolicyEntries>(s_cache, ModuleName, "WinHttpConnectionDeletePolicyEntries");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionDeletePolicyEntries(void* hSession, std::uint32_t policyEntryTag) noexcept
{
    const auto fn = ResolveWinHttpConnectionDeletePolicyEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, policyEntryTag);
}
/// @brief Dynamic wrapper for `WinHttpConnectionDeletePolicyEntriesByAppSid` (ord=12 | minBuild=26340 | abi=sdk_header_no_wow).
using TFnWinHttpConnectionDeletePolicyEntriesByAppSid = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::uint32_t cbAppSid, std::uint8_t* pbAppSid);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionDeletePolicyEntriesByAppSid, LoadError> ResolveWinHttpConnectionDeletePolicyEntriesByAppSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionDeletePolicyEntriesByAppSid>(s_cache, ModuleName, "WinHttpConnectionDeletePolicyEntriesByAppSid");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionDeletePolicyEntriesByAppSid(void* hSession, std::uint32_t cbAppSid, std::uint8_t* pbAppSid) noexcept
{
    const auto fn = ResolveWinHttpConnectionDeletePolicyEntriesByAppSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, cbAppSid, pbAppSid);
}
/// @brief Dynamic wrapper for `WinHttpConnectionDeleteProxyInfo` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpConnectionDeleteProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionDeleteProxyInfo, LoadError> ResolveWinHttpConnectionDeleteProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionDeleteProxyInfo>(s_cache, ModuleName, "WinHttpConnectionDeleteProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionDeleteProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type) noexcept
{
    const auto fn = ResolveWinHttpConnectionDeleteProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type);
}
/// @brief Dynamic wrapper for `WinHttpConnectionFreeNameList` (ord=14 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWinHttpConnectionFreeNameList = void(CBNT_WINAPI*)(void* pNameList);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionFreeNameList, LoadError> ResolveWinHttpConnectionFreeNameList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionFreeNameList>(s_cache, ModuleName, "WinHttpConnectionFreeNameList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpConnectionFreeNameList(void* pNameList) noexcept
{
    const auto fn = ResolveWinHttpConnectionFreeNameList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pNameList);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpConnectionFreeProxyInfo` (ord=15 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWinHttpConnectionFreeProxyInfo = void(CBNT_WINAPI*)(void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionFreeProxyInfo, LoadError> ResolveWinHttpConnectionFreeProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionFreeProxyInfo>(s_cache, ModuleName, "WinHttpConnectionFreeProxyInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpConnectionFreeProxyInfo(void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpConnectionFreeProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyInfo);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpConnectionFreeProxyList` (ord=16 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWinHttpConnectionFreeProxyList = void(CBNT_WINAPI*)(void* pProxyList);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionFreeProxyList, LoadError> ResolveWinHttpConnectionFreeProxyList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionFreeProxyList>(s_cache, ModuleName, "WinHttpConnectionFreeProxyList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpConnectionFreeProxyList(void* pProxyList) noexcept
{
    const auto fn = ResolveWinHttpConnectionFreeProxyList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyList);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpConnectionGetNameList` (ord=17 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWinHttpConnectionGetNameList = std::uint32_t(CBNT_WINAPI*)(void* pNameList);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionGetNameList, LoadError> ResolveWinHttpConnectionGetNameList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionGetNameList>(s_cache, ModuleName, "WinHttpConnectionGetNameList");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionGetNameList(void* pNameList) noexcept
{
    const auto fn = ResolveWinHttpConnectionGetNameList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNameList);
}
/// @brief Dynamic wrapper for `WinHttpConnectionGetProxyInfo` (ord=18 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWinHttpConnectionGetProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionGetProxyInfo, LoadError> ResolveWinHttpConnectionGetProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionGetProxyInfo>(s_cache, ModuleName, "WinHttpConnectionGetProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionGetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpConnectionGetProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type, pProxyInfo);
}
/// @brief Dynamic wrapper for `WinHttpConnectionGetProxyList` (ord=19 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWinHttpConnectionGetProxyList = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, void* pProxyList);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionGetProxyList, LoadError> ResolveWinHttpConnectionGetProxyList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionGetProxyList>(s_cache, ModuleName, "WinHttpConnectionGetProxyList");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionGetProxyList(const wchar_t* pwszConnectionName, void* pProxyList) noexcept
{
    const auto fn = ResolveWinHttpConnectionGetProxyList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, pProxyList);
}
/// @brief Dynamic wrapper for `WinHttpConnectionOnlyConvert` (ord=20 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWinHttpConnectionOnlyConvert = void*(CBNT_WINAPI*)(void* objectContext, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionOnlyConvert, LoadError> ResolveWinHttpConnectionOnlyConvert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionOnlyConvert>(s_cache, ModuleName, "WinHttpConnectionOnlyConvert");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpConnectionOnlyConvert(void* objectContext, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveWinHttpConnectionOnlyConvert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, contextValue);
}
/// @brief Verified via SysWOW64 [ebp+18h..+1Ch] & WPP_SF_qdi (24B stdcall with 8B flags). (ord=21 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnWinHttpConnectionOnlyReceive = std::uint32_t(CBNT_WINAPI*)(void* connection, void* buffer, std::uint32_t bufferBytes, std::uint32_t* bytesRead, std::uint64_t flags);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionOnlyReceive, LoadError> ResolveWinHttpConnectionOnlyReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionOnlyReceive>(s_cache, ModuleName, "WinHttpConnectionOnlyReceive");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionOnlyReceive(void* connection, void* buffer, std::uint32_t bufferBytes, std::uint32_t* bytesRead, std::uint64_t flags) noexcept
{
    const auto fn = ResolveWinHttpConnectionOnlyReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connection, buffer, bufferBytes, bytesRead, flags);
}
/// @brief Verified via SysWOW64 [ebp+14h..+18h] & WPP_SF_qdi (20B stdcall with 8B flags). (ord=22 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnWinHttpConnectionOnlySend = std::uint32_t(CBNT_WINAPI*)(void* connection, const void* buffer, std::uint32_t bufferBytes, std::uint64_t flags);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionOnlySend, LoadError> ResolveWinHttpConnectionOnlySend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionOnlySend>(s_cache, ModuleName, "WinHttpConnectionOnlySend");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionOnlySend(void* connection, const void* buffer, std::uint32_t bufferBytes, std::uint64_t flags) noexcept
{
    const auto fn = ResolveWinHttpConnectionOnlySend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connection, buffer, bufferBytes, flags);
}
/// @brief Dynamic wrapper for `WinHttpConnectionSetPolicyEntries` (ord=23 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWinHttpConnectionSetPolicyEntries = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::uint32_t policyEntryTag, void* pPolicyEntryList);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionSetPolicyEntries, LoadError> ResolveWinHttpConnectionSetPolicyEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionSetPolicyEntries>(s_cache, ModuleName, "WinHttpConnectionSetPolicyEntries");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionSetPolicyEntries(void* hSession, std::uint32_t policyEntryTag, void* pPolicyEntryList) noexcept
{
    const auto fn = ResolveWinHttpConnectionSetPolicyEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, policyEntryTag, pPolicyEntryList);
}
/// @brief Dynamic wrapper for `WinHttpConnectionSetProxyInfo` (ord=24 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWinHttpConnectionSetProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionSetProxyInfo, LoadError> ResolveWinHttpConnectionSetProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionSetProxyInfo>(s_cache, ModuleName, "WinHttpConnectionSetProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionSetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpConnectionSetProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type, pProxyInfo);
}
/// @brief Dynamic wrapper for `WinHttpConnectionUpdateIfIndexTable` (ord=25 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpConnectionUpdateIfIndexTable = std::uint32_t(CBNT_WINAPI*)(void* hSession, void* pConnectionIfIndexEntries);
[[nodiscard]] inline std::expected<TFnWinHttpConnectionUpdateIfIndexTable, LoadError> ResolveWinHttpConnectionUpdateIfIndexTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpConnectionUpdateIfIndexTable>(s_cache, ModuleName, "WinHttpConnectionUpdateIfIndexTable");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpConnectionUpdateIfIndexTable(void* hSession, void* pConnectionIfIndexEntries) noexcept
{
    const auto fn = ResolveWinHttpConnectionUpdateIfIndexTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, pConnectionIfIndexEntries);
}
/// @brief Dynamic wrapper for `WinHttpCrackUrl` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpCrackUrl = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszUrl, std::uint32_t dwUrlLength, std::uint32_t dwFlags, void* urlComponents);
[[nodiscard]] inline std::expected<TFnWinHttpCrackUrl, LoadError> ResolveWinHttpCrackUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCrackUrl>(s_cache, ModuleName, "WinHttpCrackUrl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpCrackUrl(const wchar_t* pwszUrl, std::uint32_t dwUrlLength, std::uint32_t dwFlags, void* urlComponents) noexcept
{
    const auto fn = ResolveWinHttpCrackUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszUrl, dwUrlLength, dwFlags, urlComponents);
}
/// @brief Verified via SysWOW64 `_WinHttpCreateProxyList@20` + `winhttp!WPP_SF_IIq` (8+8+4 = 20B). (ord=27 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnWinHttpCreateProxyList = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags, std::uint64_t context, void** proxyList);
[[nodiscard]] inline std::expected<TFnWinHttpCreateProxyList, LoadError> ResolveWinHttpCreateProxyList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateProxyList>(s_cache, ModuleName, "WinHttpCreateProxyList");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpCreateProxyList(std::uint64_t flags, std::uint64_t context, void** proxyList) noexcept
{
    const auto fn = ResolveWinHttpCreateProxyList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, proxyList);
}
/// @brief Dynamic wrapper for `WinHttpCreateProxyManager` (ord=28 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpCreateProxyManager = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnWinHttpCreateProxyManager, LoadError> ResolveWinHttpCreateProxyManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateProxyManager>(s_cache, ModuleName, "WinHttpCreateProxyManager");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpCreateProxyManager(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveWinHttpCreateProxyManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, context, outPointer);
}
/// @brief Dynamic wrapper for `WinHttpCreateProxyResolver` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpCreateProxyResolver = std::uint32_t(CBNT_WINAPI*)(void* hSession, void* phResolver);
[[nodiscard]] inline std::expected<TFnWinHttpCreateProxyResolver, LoadError> ResolveWinHttpCreateProxyResolver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateProxyResolver>(s_cache, ModuleName, "WinHttpCreateProxyResolver");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpCreateProxyResolver(void* hSession, void* phResolver) noexcept
{
    const auto fn = ResolveWinHttpCreateProxyResolver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, phResolver);
}
/// @brief Verified via Build 26340 winhttp decomp & x86 oracle (24B stdcall). (ord=30 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnWinHttpCreateProxyResult = std::uint32_t(CBNT_WINAPI*)(std::uint32_t useProxy, std::uint32_t scheme, std::uint32_t proxyPort, const wchar_t* proxyHost, std::int32_t isDirect, void** outProxyResult);
[[nodiscard]] inline std::expected<TFnWinHttpCreateProxyResult, LoadError> ResolveWinHttpCreateProxyResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateProxyResult>(s_cache, ModuleName, "WinHttpCreateProxyResult");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpCreateProxyResult(std::uint32_t useProxy, std::uint32_t scheme, std::uint32_t proxyPort, const wchar_t* proxyHost, std::int32_t isDirect, void** outProxyResult) noexcept
{
    const auto fn = ResolveWinHttpCreateProxyResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(useProxy, scheme, proxyPort, proxyHost, isDirect, outProxyResult);
}
/// @brief Dynamic wrapper for `WinHttpCreateUiCompatibleProxyString` (ord=31 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWinHttpCreateUiCompatibleProxyString = std::uint32_t(CBNT_WINAPI*)(const wchar_t* wideText, void** outPointer);
[[nodiscard]] inline std::expected<TFnWinHttpCreateUiCompatibleProxyString, LoadError> ResolveWinHttpCreateUiCompatibleProxyString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateUiCompatibleProxyString>(s_cache, ModuleName, "WinHttpCreateUiCompatibleProxyString");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpCreateUiCompatibleProxyString(const wchar_t* wideText, void** outPointer) noexcept
{
    const auto fn = ResolveWinHttpCreateUiCompatibleProxyString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, outPointer);
}
/// @brief Dynamic wrapper for `WinHttpCreateUrl` (ord=32 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpCreateUrl = std::int32_t(CBNT_WINAPI*)(void* urlComponents, std::uint32_t dwFlags, wchar_t* pwszUrl, std::uint32_t* pdwUrlLength);
[[nodiscard]] inline std::expected<TFnWinHttpCreateUrl, LoadError> ResolveWinHttpCreateUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpCreateUrl>(s_cache, ModuleName, "WinHttpCreateUrl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpCreateUrl(void* urlComponents, std::uint32_t dwFlags, wchar_t* pwszUrl, std::uint32_t* pdwUrlLength) noexcept
{
    const auto fn = ResolveWinHttpCreateUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(urlComponents, dwFlags, pwszUrl, pdwUrlLength);
}
/// @brief Dynamic wrapper for `WinHttpDetectAutoProxyConfigUrl` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpDetectAutoProxyConfigUrl = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwAutoDetectFlags, void* ppwstrAutoConfigUrl);
[[nodiscard]] inline std::expected<TFnWinHttpDetectAutoProxyConfigUrl, LoadError> ResolveWinHttpDetectAutoProxyConfigUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpDetectAutoProxyConfigUrl>(s_cache, ModuleName, "WinHttpDetectAutoProxyConfigUrl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpDetectAutoProxyConfigUrl(std::uint32_t dwAutoDetectFlags, void* ppwstrAutoConfigUrl) noexcept
{
    const auto fn = ResolveWinHttpDetectAutoProxyConfigUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwAutoDetectFlags, ppwstrAutoConfigUrl);
}
/// @brief Dynamic wrapper for `WinHttpFreeProxyResult` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpFreeProxyResult = void(CBNT_WINAPI*)(void* pProxyResult);
[[nodiscard]] inline std::expected<TFnWinHttpFreeProxyResult, LoadError> ResolveWinHttpFreeProxyResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpFreeProxyResult>(s_cache, ModuleName, "WinHttpFreeProxyResult");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpFreeProxyResult(void* pProxyResult) noexcept
{
    const auto fn = ResolveWinHttpFreeProxyResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyResult);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpFreeProxyResultEx` (ord=35 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpFreeProxyResultEx = void(CBNT_WINAPI*)(void* pProxyResultEx);
[[nodiscard]] inline std::expected<TFnWinHttpFreeProxyResultEx, LoadError> ResolveWinHttpFreeProxyResultEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpFreeProxyResultEx>(s_cache, ModuleName, "WinHttpFreeProxyResultEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpFreeProxyResultEx(void* pProxyResultEx) noexcept
{
    const auto fn = ResolveWinHttpFreeProxyResultEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyResultEx);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpFreeProxySettings` (ord=36 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpFreeProxySettings = void(CBNT_WINAPI*)(void* pWinHttpProxySettings);
[[nodiscard]] inline std::expected<TFnWinHttpFreeProxySettings, LoadError> ResolveWinHttpFreeProxySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpFreeProxySettings>(s_cache, ModuleName, "WinHttpFreeProxySettings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpFreeProxySettings(void* pWinHttpProxySettings) noexcept
{
    const auto fn = ResolveWinHttpFreeProxySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pWinHttpProxySettings);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpFreeProxySettingsEx` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpFreeProxySettingsEx = std::uint32_t(CBNT_WINAPI*)(std::uint32_t proxySettingsType, void* pProxySettingsEx);
[[nodiscard]] inline std::expected<TFnWinHttpFreeProxySettingsEx, LoadError> ResolveWinHttpFreeProxySettingsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpFreeProxySettingsEx>(s_cache, ModuleName, "WinHttpFreeProxySettingsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpFreeProxySettingsEx(std::uint32_t proxySettingsType, void* pProxySettingsEx) noexcept
{
    const auto fn = ResolveWinHttpFreeProxySettingsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(proxySettingsType, pProxySettingsEx);
}
/// @brief Dynamic wrapper for `WinHttpFreeQueryConnectionGroupResult` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpFreeQueryConnectionGroupResult = void(CBNT_WINAPI*)(void* pResult);
[[nodiscard]] inline std::expected<TFnWinHttpFreeQueryConnectionGroupResult, LoadError> ResolveWinHttpFreeQueryConnectionGroupResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpFreeQueryConnectionGroupResult>(s_cache, ModuleName, "WinHttpFreeQueryConnectionGroupResult");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpFreeQueryConnectionGroupResult(void* pResult) noexcept
{
    const auto fn = ResolveWinHttpFreeQueryConnectionGroupResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pResult);
    return {};
}
/// @brief Dynamic wrapper for `WinHttpGetDefaultProxyConfiguration` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpGetDefaultProxyConfiguration = std::int32_t(CBNT_WINAPI*)(void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpGetDefaultProxyConfiguration, LoadError> ResolveWinHttpGetDefaultProxyConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetDefaultProxyConfiguration>(s_cache, ModuleName, "WinHttpGetDefaultProxyConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpGetDefaultProxyConfiguration(void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpGetDefaultProxyConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyInfo);
}
/// @brief Dynamic wrapper for `WinHttpGetIEProxyConfigForCurrentUser` (ord=40 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpGetIEProxyConfigForCurrentUser = std::int32_t(CBNT_WINAPI*)(void* pProxyConfig);
[[nodiscard]] inline std::expected<TFnWinHttpGetIEProxyConfigForCurrentUser, LoadError> ResolveWinHttpGetIEProxyConfigForCurrentUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetIEProxyConfigForCurrentUser>(s_cache, ModuleName, "WinHttpGetIEProxyConfigForCurrentUser");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpGetIEProxyConfigForCurrentUser(void* pProxyConfig) noexcept
{
    const auto fn = ResolveWinHttpGetIEProxyConfigForCurrentUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyConfig);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyForUrl` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpGetProxyForUrl = std::int32_t(CBNT_WINAPI*)(void* hSession, const wchar_t* url, void* pAutoProxyOptions, void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyForUrl, LoadError> ResolveWinHttpGetProxyForUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyForUrl>(s_cache, ModuleName, "WinHttpGetProxyForUrl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpGetProxyForUrl(void* hSession, const wchar_t* url, void* pAutoProxyOptions, void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpGetProxyForUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, url, pAutoProxyOptions, pProxyInfo);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyForUrlEx` (ord=42 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpGetProxyForUrlEx = std::uint32_t(CBNT_WINAPI*)(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uintptr_t pContext);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyForUrlEx, LoadError> ResolveWinHttpGetProxyForUrlEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyForUrlEx>(s_cache, ModuleName, "WinHttpGetProxyForUrlEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxyForUrlEx(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uintptr_t pContext) noexcept
{
    const auto fn = ResolveWinHttpGetProxyForUrlEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, pcwszUrl, pAutoProxyOptions, pContext);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyForUrlEx2` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWinHttpGetProxyForUrlEx2 = std::uint32_t(CBNT_WINAPI*)(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uint32_t cbInterfaceSelectionContext, std::uint8_t* pInterfaceSelectionContext, std::uintptr_t pContext);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyForUrlEx2, LoadError> ResolveWinHttpGetProxyForUrlEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyForUrlEx2>(s_cache, ModuleName, "WinHttpGetProxyForUrlEx2");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxyForUrlEx2(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uint32_t cbInterfaceSelectionContext, std::uint8_t* pInterfaceSelectionContext, std::uintptr_t pContext) noexcept
{
    const auto fn = ResolveWinHttpGetProxyForUrlEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, pcwszUrl, pAutoProxyOptions, cbInterfaceSelectionContext, pInterfaceSelectionContext, pContext);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyForUrlHvsi` (ord=44 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnWinHttpGetProxyForUrlHvsi = std::uint32_t(CBNT_WINAPI*)(void* objectContext, std::uint16_t* outputWords, void* context, void* context2, std::uint32_t flags, std::uint8_t* outputBytes, std::int32_t* outInt, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyForUrlHvsi, LoadError> ResolveWinHttpGetProxyForUrlHvsi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyForUrlHvsi>(s_cache, ModuleName, "WinHttpGetProxyForUrlHvsi");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxyForUrlHvsi(void* objectContext, std::uint16_t* outputWords, void* context, void* context2, std::uint32_t flags, std::uint8_t* outputBytes, std::int32_t* outInt, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveWinHttpGetProxyForUrlHvsi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outputWords, context, context2, flags, outputBytes, outInt, context3, outPointer);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyResult` (ord=45 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpGetProxyResult = std::uint32_t(CBNT_WINAPI*)(void* hResolver, void* pProxyResult);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyResult, LoadError> ResolveWinHttpGetProxyResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyResult>(s_cache, ModuleName, "WinHttpGetProxyResult");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxyResult(void* hResolver, void* pProxyResult) noexcept
{
    const auto fn = ResolveWinHttpGetProxyResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, pProxyResult);
}
/// @brief Dynamic wrapper for `WinHttpGetProxyResultEx` (ord=46 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpGetProxyResultEx = std::uint32_t(CBNT_WINAPI*)(void* hResolver, void* pProxyResultEx);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxyResultEx, LoadError> ResolveWinHttpGetProxyResultEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxyResultEx>(s_cache, ModuleName, "WinHttpGetProxyResultEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxyResultEx(void* hResolver, void* pProxyResultEx) noexcept
{
    const auto fn = ResolveWinHttpGetProxyResultEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, pProxyResultEx);
}
/// @brief Dynamic wrapper for `WinHttpGetProxySettingsEx` (ord=47 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpGetProxySettingsEx = std::uint32_t(CBNT_WINAPI*)(void* hResolver, std::uint32_t proxySettingsType, void* pProxySettingsParam, std::uintptr_t pContext);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxySettingsEx, LoadError> ResolveWinHttpGetProxySettingsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxySettingsEx>(s_cache, ModuleName, "WinHttpGetProxySettingsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxySettingsEx(void* hResolver, std::uint32_t proxySettingsType, void* pProxySettingsParam, std::uintptr_t pContext) noexcept
{
    const auto fn = ResolveWinHttpGetProxySettingsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, proxySettingsType, pProxySettingsParam, pContext);
}
/// @brief Dynamic wrapper for `WinHttpGetProxySettingsResultEx` (ord=48 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpGetProxySettingsResultEx = std::uint32_t(CBNT_WINAPI*)(void* hResolver, void* pProxySettingsEx);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxySettingsResultEx, LoadError> ResolveWinHttpGetProxySettingsResultEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxySettingsResultEx>(s_cache, ModuleName, "WinHttpGetProxySettingsResultEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxySettingsResultEx(void* hResolver, void* pProxySettingsEx) noexcept
{
    const auto fn = ResolveWinHttpGetProxySettingsResultEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hResolver, pProxySettingsEx);
}
/// @brief Dynamic wrapper for `WinHttpGetProxySettingsVersion` (ord=49 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpGetProxySettingsVersion = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::uint32_t* pdwProxySettingsVersion);
[[nodiscard]] inline std::expected<TFnWinHttpGetProxySettingsVersion, LoadError> ResolveWinHttpGetProxySettingsVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetProxySettingsVersion>(s_cache, ModuleName, "WinHttpGetProxySettingsVersion");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpGetProxySettingsVersion(void* hSession, std::uint32_t* pdwProxySettingsVersion) noexcept
{
    const auto fn = ResolveWinHttpGetProxySettingsVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, pdwProxySettingsVersion);
}
/// @brief Dynamic wrapper for `WinHttpGetTunnelSocket` (ord=50 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpGetTunnelSocket = std::uintptr_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t* outQword, void** outPointer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnWinHttpGetTunnelSocket, LoadError> ResolveWinHttpGetTunnelSocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpGetTunnelSocket>(s_cache, ModuleName, "WinHttpGetTunnelSocket");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWinHttpGetTunnelSocket(void* objectContext, std::uint64_t* outQword, void** outPointer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveWinHttpGetTunnelSocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outQword, outPointer, outValue);
}
/// @brief Dynamic wrapper for `WinHttpOpen` (ord=51 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpOpen = void*(CBNT_WINAPI*)(const wchar_t* pszAgentW, std::uint32_t dwAccessType, const wchar_t* pszProxyW, const wchar_t* pszProxyBypassW, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWinHttpOpen, LoadError> ResolveWinHttpOpen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpOpen>(s_cache, ModuleName, "WinHttpOpen");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpOpen(const wchar_t* pszAgentW, std::uint32_t dwAccessType, const wchar_t* pszProxyW, const wchar_t* pszProxyBypassW, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWinHttpOpen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszAgentW, dwAccessType, pszProxyW, pszProxyBypassW, dwFlags);
}
/// @brief Dynamic wrapper for `WinHttpOpenRequest` (ord=52 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWinHttpOpenRequest = void*(CBNT_WINAPI*)(void* hConnect, const wchar_t* pwszVerb, const wchar_t* pwszObjectName, const wchar_t* pwszVersion, const wchar_t* pwszReferrer, void* ppwszAcceptTypes, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWinHttpOpenRequest, LoadError> ResolveWinHttpOpenRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpOpenRequest>(s_cache, ModuleName, "WinHttpOpenRequest");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpOpenRequest(void* hConnect, const wchar_t* pwszVerb, const wchar_t* pwszObjectName, const wchar_t* pwszVersion, const wchar_t* pwszReferrer, void* ppwszAcceptTypes, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWinHttpOpenRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hConnect, pwszVerb, pwszObjectName, pwszVersion, pwszReferrer, ppwszAcceptTypes, dwFlags);
}
/// @brief Dynamic wrapper for `WinHttpPacJsWorkerMain` (ord=53 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWinHttpPacJsWorkerMain = std::uint32_t(CBNT_WINAPI*)(std::uint16_t* stringUuid, std::uint16_t* destination);
[[nodiscard]] inline std::expected<TFnWinHttpPacJsWorkerMain, LoadError> ResolveWinHttpPacJsWorkerMain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpPacJsWorkerMain>(s_cache, ModuleName, "WinHttpPacJsWorkerMain");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpPacJsWorkerMain(std::uint16_t* stringUuid, std::uint16_t* destination) noexcept
{
    const auto fn = ResolveWinHttpPacJsWorkerMain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringUuid, destination);
}
/// @brief Dynamic wrapper for `WinHttpProbeConnectivity` (ord=54 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWinHttpProbeConnectivity = std::uint32_t(CBNT_WINAPI*)(void* hSession, wchar_t* pwszUserName, wchar_t* pwszPassword, wchar_t* pszDest, std::uint32_t* outValue, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnWinHttpProbeConnectivity, LoadError> ResolveWinHttpProbeConnectivity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpProbeConnectivity>(s_cache, ModuleName, "WinHttpProbeConnectivity");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpProbeConnectivity(void* hSession, wchar_t* pwszUserName, wchar_t* pwszPassword, wchar_t* pszDest, std::uint32_t* outValue, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveWinHttpProbeConnectivity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, pwszUserName, pwszPassword, pszDest, outValue, outInt);
}
/// @brief Dynamic wrapper for `WinHttpProtocolCompleteUpgrade` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpProtocolCompleteUpgrade = void*(CBNT_WINAPI*)(void* hRequest, std::uintptr_t dwContext);
[[nodiscard]] inline std::expected<TFnWinHttpProtocolCompleteUpgrade, LoadError> ResolveWinHttpProtocolCompleteUpgrade() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpProtocolCompleteUpgrade>(s_cache, ModuleName, "WinHttpProtocolCompleteUpgrade");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpProtocolCompleteUpgrade(void* hRequest, std::uintptr_t dwContext) noexcept
{
    const auto fn = ResolveWinHttpProtocolCompleteUpgrade();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, dwContext);
}
/// @brief Dynamic wrapper for `WinHttpProtocolReceive` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnWinHttpProtocolReceive = std::uint32_t(CBNT_WINAPI*)(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead);
[[nodiscard]] inline std::expected<TFnWinHttpProtocolReceive, LoadError> ResolveWinHttpProtocolReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpProtocolReceive>(s_cache, ModuleName, "WinHttpProtocolReceive");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpProtocolReceive(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead) noexcept
{
    const auto fn = ResolveWinHttpProtocolReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protocolHandle, flags, pvBuffer, dwBufferLength, pdwBytesRead);
}
/// @brief Dynamic wrapper for `WinHttpProtocolSend` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpProtocolSend = std::uint32_t(CBNT_WINAPI*)(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength);
[[nodiscard]] inline std::expected<TFnWinHttpProtocolSend, LoadError> ResolveWinHttpProtocolSend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpProtocolSend>(s_cache, ModuleName, "WinHttpProtocolSend");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpProtocolSend(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength) noexcept
{
    const auto fn = ResolveWinHttpProtocolSend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protocolHandle, flags, pvBuffer, dwBufferLength);
}
/// @brief Dynamic wrapper for `WinHttpQueryAuthSchemes` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpQueryAuthSchemes = std::int32_t(CBNT_WINAPI*)(void* hRequest, std::uint32_t* supportedSchemes, std::uint32_t* firstScheme, std::uint32_t* pdwAuthTarget);
[[nodiscard]] inline std::expected<TFnWinHttpQueryAuthSchemes, LoadError> ResolveWinHttpQueryAuthSchemes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryAuthSchemes>(s_cache, ModuleName, "WinHttpQueryAuthSchemes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpQueryAuthSchemes(void* hRequest, std::uint32_t* supportedSchemes, std::uint32_t* firstScheme, std::uint32_t* pdwAuthTarget) noexcept
{
    const auto fn = ResolveWinHttpQueryAuthSchemes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, supportedSchemes, firstScheme, pdwAuthTarget);
}
/// @brief Dynamic wrapper for `WinHttpQueryConnectionGroup` (ord=59 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpQueryConnectionGroup = std::uint32_t(CBNT_WINAPI*)(void* hInternet, const GUID* pGuidConnection, std::uint64_t ullFlags, void* ppResult);
[[nodiscard]] inline std::expected<TFnWinHttpQueryConnectionGroup, LoadError> ResolveWinHttpQueryConnectionGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryConnectionGroup>(s_cache, ModuleName, "WinHttpQueryConnectionGroup");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpQueryConnectionGroup(void* hInternet, const GUID* pGuidConnection, std::uint64_t ullFlags, void* ppResult) noexcept
{
    const auto fn = ResolveWinHttpQueryConnectionGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet, pGuidConnection, ullFlags, ppResult);
}
/// @brief Dynamic wrapper for `WinHttpQueryDataAvailable` (ord=60 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpQueryDataAvailable = std::int32_t(CBNT_WINAPI*)(void* hRequest, std::uint32_t* numberOfBytesAvailable);
[[nodiscard]] inline std::expected<TFnWinHttpQueryDataAvailable, LoadError> ResolveWinHttpQueryDataAvailable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryDataAvailable>(s_cache, ModuleName, "WinHttpQueryDataAvailable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpQueryDataAvailable(void* hRequest, std::uint32_t* numberOfBytesAvailable) noexcept
{
    const auto fn = ResolveWinHttpQueryDataAvailable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, numberOfBytesAvailable);
}
/// @brief Dynamic wrapper for `WinHttpQueryHeaders` (ord=61 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWinHttpQueryHeaders = std::int32_t(CBNT_WINAPI*)(void* hRequest, std::uint32_t dwInfoLevel, const wchar_t* pwszName, void* buffer, std::uint32_t* bufferLength, std::uint32_t* index);
[[nodiscard]] inline std::expected<TFnWinHttpQueryHeaders, LoadError> ResolveWinHttpQueryHeaders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryHeaders>(s_cache, ModuleName, "WinHttpQueryHeaders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpQueryHeaders(void* hRequest, std::uint32_t dwInfoLevel, const wchar_t* pwszName, void* buffer, std::uint32_t* bufferLength, std::uint32_t* index) noexcept
{
    const auto fn = ResolveWinHttpQueryHeaders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, dwInfoLevel, pwszName, buffer, bufferLength, index);
}
/// @brief Official Win11 SDK um/winhttp.h WinHttpQueryHeadersEx (44B stdcall with 8B ULONGLONG flags). (ord=62 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnWinHttpQueryHeadersEx = std::uint32_t(CBNT_WINAPI*)(void* request, std::uint32_t infoLevel, std::uint64_t flags, std::uint32_t codePage, std::uint32_t* index, void* headerName, void* buffer, std::uint32_t* bufferLength, void** headers, std::uint32_t* headersCount);
[[nodiscard]] inline std::expected<TFnWinHttpQueryHeadersEx, LoadError> ResolveWinHttpQueryHeadersEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryHeadersEx>(s_cache, ModuleName, "WinHttpQueryHeadersEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpQueryHeadersEx(void* request, std::uint32_t infoLevel, std::uint64_t flags, std::uint32_t codePage, std::uint32_t* index, void* headerName, void* buffer, std::uint32_t* bufferLength, void** headers, std::uint32_t* headersCount) noexcept
{
    const auto fn = ResolveWinHttpQueryHeadersEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(request, infoLevel, flags, codePage, index, headerName, buffer, bufferLength, headers, headersCount);
}
/// @brief Dynamic wrapper for `WinHttpQueryOption` (ord=63 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpQueryOption = std::int32_t(CBNT_WINAPI*)(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnWinHttpQueryOption, LoadError> ResolveWinHttpQueryOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpQueryOption>(s_cache, ModuleName, "WinHttpQueryOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpQueryOption(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveWinHttpQueryOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet, dwOption, buffer, bufferLength);
}
/// @brief Dynamic wrapper for `WinHttpReadData` (ord=64 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpReadData = std::int32_t(CBNT_WINAPI*)(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead);
[[nodiscard]] inline std::expected<TFnWinHttpReadData, LoadError> ResolveWinHttpReadData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpReadData>(s_cache, ModuleName, "WinHttpReadData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpReadData(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead) noexcept
{
    const auto fn = ResolveWinHttpReadData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, buffer, dwNumberOfBytesToRead, numberOfBytesRead);
}
/// @brief Dynamic wrapper for `WinHttpReadDataEx` (ord=65 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnWinHttpReadDataEx = std::uint32_t(CBNT_WINAPI*)(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead, std::uint64_t ullFlags, std::uint32_t cbProperty, void* pvProperty);
[[nodiscard]] inline std::expected<TFnWinHttpReadDataEx, LoadError> ResolveWinHttpReadDataEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpReadDataEx>(s_cache, ModuleName, "WinHttpReadDataEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpReadDataEx(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead, std::uint64_t ullFlags, std::uint32_t cbProperty, void* pvProperty) noexcept
{
    const auto fn = ResolveWinHttpReadDataEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, buffer, dwNumberOfBytesToRead, numberOfBytesRead, ullFlags, cbProperty, pvProperty);
}
/// @brief Dynamic wrapper for `WinHttpReadProxySettings` (ord=66 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWinHttpReadProxySettings = std::uint32_t(CBNT_WINAPI*)(void* hSession, const wchar_t* pcwszConnectionName, std::int32_t fFallBackToDefaultSettings, std::int32_t fSetAutoDiscoverForDefaultSettings, std::uint32_t* pdwSettingsVersion, std::int32_t* pfDefaultSettingsAreReturned, void* pWinHttpProxySettings);
[[nodiscard]] inline std::expected<TFnWinHttpReadProxySettings, LoadError> ResolveWinHttpReadProxySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpReadProxySettings>(s_cache, ModuleName, "WinHttpReadProxySettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpReadProxySettings(void* hSession, const wchar_t* pcwszConnectionName, std::int32_t fFallBackToDefaultSettings, std::int32_t fSetAutoDiscoverForDefaultSettings, std::uint32_t* pdwSettingsVersion, std::int32_t* pfDefaultSettingsAreReturned, void* pWinHttpProxySettings) noexcept
{
    const auto fn = ResolveWinHttpReadProxySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, pcwszConnectionName, fFallBackToDefaultSettings, fSetAutoDiscoverForDefaultSettings, pdwSettingsVersion, pfDefaultSettingsAreReturned, pWinHttpProxySettings);
}
/// @brief Dynamic wrapper for `WinHttpReadProxySettingsHvsi` (ord=67 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnWinHttpReadProxySettingsHvsi = std::uintptr_t(CBNT_WINAPI*)(void* objectContext, const std::uint16_t* inputWords, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uint32_t* outValue, std::int32_t* outInt, void* context);
[[nodiscard]] inline std::expected<TFnWinHttpReadProxySettingsHvsi, LoadError> ResolveWinHttpReadProxySettingsHvsi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpReadProxySettingsHvsi>(s_cache, ModuleName, "WinHttpReadProxySettingsHvsi");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWinHttpReadProxySettingsHvsi(void* objectContext, const std::uint16_t* inputWords, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uint32_t* outValue, std::int32_t* outInt, void* context) noexcept
{
    const auto fn = ResolveWinHttpReadProxySettingsHvsi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, inputWords, value, value2, value3, outValue, outInt, context);
}
/// @brief Dynamic wrapper for `WinHttpReceiveResponse` (ord=68 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpReceiveResponse = std::int32_t(CBNT_WINAPI*)(void* hRequest, void* reserved);
[[nodiscard]] inline std::expected<TFnWinHttpReceiveResponse, LoadError> ResolveWinHttpReceiveResponse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpReceiveResponse>(s_cache, ModuleName, "WinHttpReceiveResponse");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpReceiveResponse(void* hRequest, void* reserved) noexcept
{
    const auto fn = ResolveWinHttpReceiveResponse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, reserved);
}
/// @brief Dynamic wrapper for `WinHttpRefreshProxySettings` (ord=69 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpRefreshProxySettings = std::uint32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnWinHttpRefreshProxySettings, LoadError> ResolveWinHttpRefreshProxySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpRefreshProxySettings>(s_cache, ModuleName, "WinHttpRefreshProxySettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpRefreshProxySettings(void* objectContext, std::uint32_t flags, void* context, void* context2) noexcept
{
    const auto fn = ResolveWinHttpRefreshProxySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, context, context2);
}
/// @brief Dynamic wrapper for `WinHttpRegisterProxyChangeNotification` (ord=70 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpRegisterProxyChangeNotification = std::uint32_t(CBNT_WINAPI*)(std::uint64_t ullFlags, void* pfnCallback, void* pvContext, void* hRegistration);
[[nodiscard]] inline std::expected<TFnWinHttpRegisterProxyChangeNotification, LoadError> ResolveWinHttpRegisterProxyChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpRegisterProxyChangeNotification>(s_cache, ModuleName, "WinHttpRegisterProxyChangeNotification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpRegisterProxyChangeNotification(std::uint64_t ullFlags, void* pfnCallback, void* pvContext, void* hRegistration) noexcept
{
    const auto fn = ResolveWinHttpRegisterProxyChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ullFlags, pfnCallback, pvContext, hRegistration);
}
/// @brief Dynamic wrapper for `WinHttpResetAutoProxy` (ord=71 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpResetAutoProxy = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnWinHttpResetAutoProxy, LoadError> ResolveWinHttpResetAutoProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpResetAutoProxy>(s_cache, ModuleName, "WinHttpResetAutoProxy");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpResetAutoProxy(void* hSession, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveWinHttpResetAutoProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, dwFlags);
}
/// @brief Dynamic wrapper for `WinHttpResolverGetProxyForUrl` (ord=72 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWinHttpResolverGetProxyForUrl = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context, void* context2, void* context3, void* context4, void* context5, void** outPointer);
[[nodiscard]] inline std::expected<TFnWinHttpResolverGetProxyForUrl, LoadError> ResolveWinHttpResolverGetProxyForUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpResolverGetProxyForUrl>(s_cache, ModuleName, "WinHttpResolverGetProxyForUrl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpResolverGetProxyForUrl(std::uintptr_t contextValue, void* context, void* context2, void* context3, void* context4, void* context5, void** outPointer) noexcept
{
    const auto fn = ResolveWinHttpResolverGetProxyForUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context, context2, context3, context4, context5, outPointer);
}
/// @brief Dynamic wrapper for `WinHttpSaveProxyCredentials` (ord=73 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpSaveProxyCredentials = std::uint32_t(CBNT_WINAPI*)(std::uint32_t authScheme, wchar_t* pszDest, wchar_t* pwszUserName, std::uint8_t* pwszPassword);
[[nodiscard]] inline std::expected<TFnWinHttpSaveProxyCredentials, LoadError> ResolveWinHttpSaveProxyCredentials() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSaveProxyCredentials>(s_cache, ModuleName, "WinHttpSaveProxyCredentials");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpSaveProxyCredentials(std::uint32_t authScheme, wchar_t* pszDest, wchar_t* pwszUserName, std::uint8_t* pwszPassword) noexcept
{
    const auto fn = ResolveWinHttpSaveProxyCredentials();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(authScheme, pszDest, pwszUserName, pwszPassword);
}
/// @brief Dynamic wrapper for `WinHttpSendRequest` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnWinHttpSendRequest = std::int32_t(CBNT_WINAPI*)(void* hRequest, const wchar_t* headers, std::uint32_t dwHeadersLength, void* optional, std::uint32_t dwOptionalLength, std::uint32_t dwTotalLength, std::uintptr_t dwContext);
[[nodiscard]] inline std::expected<TFnWinHttpSendRequest, LoadError> ResolveWinHttpSendRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSendRequest>(s_cache, ModuleName, "WinHttpSendRequest");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpSendRequest(void* hRequest, const wchar_t* headers, std::uint32_t dwHeadersLength, void* optional, std::uint32_t dwOptionalLength, std::uint32_t dwTotalLength, std::uintptr_t dwContext) noexcept
{
    const auto fn = ResolveWinHttpSendRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, headers, dwHeadersLength, optional, dwOptionalLength, dwTotalLength, dwContext);
}
/// @brief Dynamic wrapper for `WinHttpSetCredentials` (ord=75 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWinHttpSetCredentials = std::int32_t(CBNT_WINAPI*)(void* hRequest, std::uint32_t authTargets, std::uint32_t authScheme, const wchar_t* pwszUserName, const wchar_t* pwszPassword, void* pAuthParams);
[[nodiscard]] inline std::expected<TFnWinHttpSetCredentials, LoadError> ResolveWinHttpSetCredentials() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetCredentials>(s_cache, ModuleName, "WinHttpSetCredentials");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpSetCredentials(void* hRequest, std::uint32_t authTargets, std::uint32_t authScheme, const wchar_t* pwszUserName, const wchar_t* pwszPassword, void* pAuthParams) noexcept
{
    const auto fn = ResolveWinHttpSetCredentials();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, authTargets, authScheme, pwszUserName, pwszPassword, pAuthParams);
}
/// @brief Dynamic wrapper for `WinHttpSetDefaultProxyConfiguration` (ord=76 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpSetDefaultProxyConfiguration = std::int32_t(CBNT_WINAPI*)(void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnWinHttpSetDefaultProxyConfiguration, LoadError> ResolveWinHttpSetDefaultProxyConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetDefaultProxyConfiguration>(s_cache, ModuleName, "WinHttpSetDefaultProxyConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpSetDefaultProxyConfiguration(void* pProxyInfo) noexcept
{
    const auto fn = ResolveWinHttpSetDefaultProxyConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxyInfo);
}
/// @brief Dynamic wrapper for `WinHttpSetOption` (ord=77 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWinHttpSetOption = std::int32_t(CBNT_WINAPI*)(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t dwBufferLength);
[[nodiscard]] inline std::expected<TFnWinHttpSetOption, LoadError> ResolveWinHttpSetOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetOption>(s_cache, ModuleName, "WinHttpSetOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpSetOption(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t dwBufferLength) noexcept
{
    const auto fn = ResolveWinHttpSetOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet, dwOption, buffer, dwBufferLength);
}
/// @brief Dynamic wrapper for `WinHttpSetProxySettingsPerUser` (ord=78 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWinHttpSetProxySettingsPerUser = std::uint32_t(CBNT_WINAPI*)(std::int32_t fProxySettingsPerUser);
[[nodiscard]] inline std::expected<TFnWinHttpSetProxySettingsPerUser, LoadError> ResolveWinHttpSetProxySettingsPerUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetProxySettingsPerUser>(s_cache, ModuleName, "WinHttpSetProxySettingsPerUser");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpSetProxySettingsPerUser(std::int32_t fProxySettingsPerUser) noexcept
{
    const auto fn = ResolveWinHttpSetProxySettingsPerUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fProxySettingsPerUser);
}
/// @brief Dynamic wrapper for `WinHttpSetSecureLegacyServersAppCompat` (ord=79 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnWinHttpSetSecureLegacyServersAppCompat = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWinHttpSetSecureLegacyServersAppCompat, LoadError> ResolveWinHttpSetSecureLegacyServersAppCompat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetSecureLegacyServersAppCompat>(s_cache, ModuleName, "WinHttpSetSecureLegacyServersAppCompat");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinHttpSetSecureLegacyServersAppCompat() noexcept
{
    const auto fn = ResolveWinHttpSetSecureLegacyServersAppCompat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `WinHttpSetStatusCallback` (ord=80 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpSetStatusCallback = void*(CBNT_WINAPI*)(void* hInternet, void* internetCallback, std::uint32_t dwNotificationFlags, std::uintptr_t dwReserved);
[[nodiscard]] inline std::expected<TFnWinHttpSetStatusCallback, LoadError> ResolveWinHttpSetStatusCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetStatusCallback>(s_cache, ModuleName, "WinHttpSetStatusCallback");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpSetStatusCallback(void* hInternet, void* internetCallback, std::uint32_t dwNotificationFlags, std::uintptr_t dwReserved) noexcept
{
    const auto fn = ResolveWinHttpSetStatusCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet, internetCallback, dwNotificationFlags, dwReserved);
}
/// @brief Dynamic wrapper for `WinHttpSetTimeouts` (ord=81 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpSetTimeouts = std::int32_t(CBNT_WINAPI*)(void* hInternet, std::int32_t nResolveTimeout, std::int32_t nConnectTimeout, std::int32_t nSendTimeout, std::int32_t nReceiveTimeout);
[[nodiscard]] inline std::expected<TFnWinHttpSetTimeouts, LoadError> ResolveWinHttpSetTimeouts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpSetTimeouts>(s_cache, ModuleName, "WinHttpSetTimeouts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpSetTimeouts(void* hInternet, std::int32_t nResolveTimeout, std::int32_t nConnectTimeout, std::int32_t nSendTimeout, std::int32_t nReceiveTimeout) noexcept
{
    const auto fn = ResolveWinHttpSetTimeouts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInternet, nResolveTimeout, nConnectTimeout, nSendTimeout, nReceiveTimeout);
}
/// @brief Dynamic wrapper for `WinHttpTimeFromSystemTime` (ord=82 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpTimeFromSystemTime = std::int32_t(CBNT_WINAPI*)(const SYSTEMTIME* pst, wchar_t* pwszTime);
[[nodiscard]] inline std::expected<TFnWinHttpTimeFromSystemTime, LoadError> ResolveWinHttpTimeFromSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpTimeFromSystemTime>(s_cache, ModuleName, "WinHttpTimeFromSystemTime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpTimeFromSystemTime(const SYSTEMTIME* pst, wchar_t* pwszTime) noexcept
{
    const auto fn = ResolveWinHttpTimeFromSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pst, pwszTime);
}
/// @brief Dynamic wrapper for `WinHttpTimeToSystemTime` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpTimeToSystemTime = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszTime, SYSTEMTIME* pst);
[[nodiscard]] inline std::expected<TFnWinHttpTimeToSystemTime, LoadError> ResolveWinHttpTimeToSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpTimeToSystemTime>(s_cache, ModuleName, "WinHttpTimeToSystemTime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpTimeToSystemTime(const wchar_t* pwszTime, SYSTEMTIME* pst) noexcept
{
    const auto fn = ResolveWinHttpTimeToSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszTime, pst);
}
/// @brief Dynamic wrapper for `WinHttpUnregisterProxyChangeNotification` (ord=84 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWinHttpUnregisterProxyChangeNotification = std::uint32_t(CBNT_WINAPI*)(void* hRegistration);
[[nodiscard]] inline std::expected<TFnWinHttpUnregisterProxyChangeNotification, LoadError> ResolveWinHttpUnregisterProxyChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpUnregisterProxyChangeNotification>(s_cache, ModuleName, "WinHttpUnregisterProxyChangeNotification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpUnregisterProxyChangeNotification(void* hRegistration) noexcept
{
    const auto fn = ResolveWinHttpUnregisterProxyChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRegistration);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketClose` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpWebSocketClose = std::uint32_t(CBNT_WINAPI*)(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketClose, LoadError> ResolveWinHttpWebSocketClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketClose>(s_cache, ModuleName, "WinHttpWebSocketClose");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWebSocketClose(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength) noexcept
{
    const auto fn = ResolveWinHttpWebSocketClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWebSocket, usStatus, pvReason, dwReasonLength);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketCompleteUpgrade` (ord=86 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnWinHttpWebSocketCompleteUpgrade = void*(CBNT_WINAPI*)(void* hRequest, std::uintptr_t pContext);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketCompleteUpgrade, LoadError> ResolveWinHttpWebSocketCompleteUpgrade() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketCompleteUpgrade>(s_cache, ModuleName, "WinHttpWebSocketCompleteUpgrade");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeWinHttpWebSocketCompleteUpgrade(void* hRequest, std::uintptr_t pContext) noexcept
{
    const auto fn = ResolveWinHttpWebSocketCompleteUpgrade();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, pContext);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketQueryCloseStatus` (ord=87 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpWebSocketQueryCloseStatus = std::uint32_t(CBNT_WINAPI*)(void* hWebSocket, std::uint16_t* pusStatus, void* pvReason, std::uint32_t dwReasonLength, std::uint32_t* pdwReasonLengthConsumed);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketQueryCloseStatus, LoadError> ResolveWinHttpWebSocketQueryCloseStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketQueryCloseStatus>(s_cache, ModuleName, "WinHttpWebSocketQueryCloseStatus");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWebSocketQueryCloseStatus(void* hWebSocket, std::uint16_t* pusStatus, void* pvReason, std::uint32_t dwReasonLength, std::uint32_t* pdwReasonLengthConsumed) noexcept
{
    const auto fn = ResolveWinHttpWebSocketQueryCloseStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWebSocket, pusStatus, pvReason, dwReasonLength, pdwReasonLengthConsumed);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketReceive` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnWinHttpWebSocketReceive = std::uint32_t(CBNT_WINAPI*)(void* hWebSocket, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead, void* peBufferType);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketReceive, LoadError> ResolveWinHttpWebSocketReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketReceive>(s_cache, ModuleName, "WinHttpWebSocketReceive");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWebSocketReceive(void* hWebSocket, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead, void* peBufferType) noexcept
{
    const auto fn = ResolveWinHttpWebSocketReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWebSocket, pvBuffer, dwBufferLength, pdwBytesRead, peBufferType);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketSend` (ord=89 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpWebSocketSend = std::uint32_t(CBNT_WINAPI*)(void* hWebSocket, std::uint32_t eBufferType, void* pvBuffer, std::uint32_t dwBufferLength);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketSend, LoadError> ResolveWinHttpWebSocketSend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketSend>(s_cache, ModuleName, "WinHttpWebSocketSend");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWebSocketSend(void* hWebSocket, std::uint32_t eBufferType, void* pvBuffer, std::uint32_t dwBufferLength) noexcept
{
    const auto fn = ResolveWinHttpWebSocketSend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWebSocket, eBufferType, pvBuffer, dwBufferLength);
}
/// @brief Dynamic wrapper for `WinHttpWebSocketShutdown` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpWebSocketShutdown = std::uint32_t(CBNT_WINAPI*)(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength);
[[nodiscard]] inline std::expected<TFnWinHttpWebSocketShutdown, LoadError> ResolveWinHttpWebSocketShutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWebSocketShutdown>(s_cache, ModuleName, "WinHttpWebSocketShutdown");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWebSocketShutdown(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength) noexcept
{
    const auto fn = ResolveWinHttpWebSocketShutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWebSocket, usStatus, pvReason, dwReasonLength);
}
/// @brief Dynamic wrapper for `WinHttpWriteData` (ord=91 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWinHttpWriteData = std::int32_t(CBNT_WINAPI*)(void* hRequest, const void* buffer, std::uint32_t dwNumberOfBytesToWrite, std::uint32_t* numberOfBytesWritten);
[[nodiscard]] inline std::expected<TFnWinHttpWriteData, LoadError> ResolveWinHttpWriteData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWriteData>(s_cache, ModuleName, "WinHttpWriteData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWinHttpWriteData(void* hRequest, const void* buffer, std::uint32_t dwNumberOfBytesToWrite, std::uint32_t* numberOfBytesWritten) noexcept
{
    const auto fn = ResolveWinHttpWriteData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hRequest, buffer, dwNumberOfBytesToWrite, numberOfBytesWritten);
}
/// @brief Dynamic wrapper for `WinHttpWriteProxySettings` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWinHttpWriteProxySettings = std::uint32_t(CBNT_WINAPI*)(void* hSession, std::int32_t fForceUpdate, void* pWinHttpProxySettings);
[[nodiscard]] inline std::expected<TFnWinHttpWriteProxySettings, LoadError> ResolveWinHttpWriteProxySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinHttpWriteProxySettings>(s_cache, ModuleName, "WinHttpWriteProxySettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWinHttpWriteProxySettings(void* hSession, std::int32_t fForceUpdate, void* pWinHttpProxySettings) noexcept
{
    const auto fn = ResolveWinHttpWriteProxySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSession, fForceUpdate, pWinHttpProxySettings);
}
} // namespace CbNt::Layers::WinHttp
// clang-format on
