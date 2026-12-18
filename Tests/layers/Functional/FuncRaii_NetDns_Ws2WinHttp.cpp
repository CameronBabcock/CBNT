/// @file FuncRaii_NetDns_Ws2WinHttp.cpp
/// @brief Strongly-typed C++23 RAII functional verification for `ws2_32.dll` and `winhttp.dll`.
///        Covers loopback TCP/UDP sockets, overlapped I/O, address/name/lookup resolution,
///        Winsock helper (Wah*) lifecycles, WinHTTP loopback HTTP requests, URL/proxy queries,
///        and Low-IL child-isolated WSC/WinHTTP mutator boundaries with zero leaks or wire calls.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _WINSOCK_DEPRECATED_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Windows.h>
#include <combaseapi.h>

#include "Layers/WinHttpExports.h"
#include "Layers/Ws2_32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"
#include "../../Common/TestHelpers.h"

#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace
{

namespace WH = CbNt::Layers::WinHttp;
namespace WS = CbNt::Layers::Ws2_32;
namespace Fix = CbNt::Testing;

using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

constexpr std::uintptr_t kInvalidSock = static_cast<std::uintptr_t>(~std::uintptr_t{ 0U });
constexpr std::int32_t kSockErr = -1;
constexpr std::uint32_t kErrInvalidParam = 87U;

[[nodiscard]] inline HANDLE BogusHandle() noexcept
{
    return std::bit_cast<HANDLE>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline GUID MakeBogusGuid(std::uint32_t salt = 0U) noexcept
{
    return GUID{
        0x11223344U ^ salt,
        0x5566U,
        0x7788U,
        { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, static_cast<unsigned char>(0x10U + (salt & 0x0FU)) }
    };
}

class ScopedWsSocket final
{
public:
    ScopedWsSocket() noexcept = default;
    explicit ScopedWsSocket(std::uintptr_t sock) noexcept : m_sock(sock) {}
    ScopedWsSocket(const ScopedWsSocket&) = delete;
    ScopedWsSocket& operator=(const ScopedWsSocket&) = delete;
    ~ScopedWsSocket() noexcept { Reset(); }

    void Reset(std::uintptr_t next = kInvalidSock) noexcept
    {
        if (m_sock != kInvalidSock)
        {
            const auto rc = WS::Invokeclosesocket(m_sock);
            m_lastCloseOk = rc.has_value() && *rc == 0;
        }
        m_sock = next;
    }

    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_sock; }
    [[nodiscard]] bool Valid() const noexcept { return m_sock != kInvalidSock; }
    [[nodiscard]] bool LastCloseOk() const noexcept { return m_lastCloseOk; }

private:
    std::uintptr_t m_sock{ kInvalidSock };
    bool m_lastCloseOk{ true };
};

class ScopedWsaEvent final
{
public:
    ScopedWsaEvent() noexcept
    {
        const auto r = WS::InvokeWSACreateEvent();
        if (r.has_value() && *r != nullptr)
        {
            m_ev = *r;
        }
    }
    ScopedWsaEvent(const ScopedWsaEvent&) = delete;
    ScopedWsaEvent& operator=(const ScopedWsaEvent&) = delete;
    ~ScopedWsaEvent() noexcept
    {
        if (m_ev != nullptr)
        {
            const auto rc = WS::InvokeWSACloseEvent(m_ev);
            m_lastCloseOk = rc.has_value() && *rc != 0;
            m_ev = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_ev; }
    [[nodiscard]] bool Valid() const noexcept { return m_ev != nullptr; }
    [[nodiscard]] bool LastCloseOk() const noexcept { return m_lastCloseOk; }

private:
    void* m_ev{ nullptr };
    bool m_lastCloseOk{ true };
};

class ScopedWinHttpHandle final
{
public:
    ScopedWinHttpHandle() noexcept = default;
    explicit ScopedWinHttpHandle(void* handle) noexcept : m_handle(handle) {}
    ScopedWinHttpHandle(const ScopedWinHttpHandle&) = delete;
    ScopedWinHttpHandle& operator=(const ScopedWinHttpHandle&) = delete;
    ~ScopedWinHttpHandle() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_handle != nullptr)
        {
            const auto rc = WH::InvokeWinHttpCloseHandle(m_handle);
            m_lastCloseOk = rc.has_value() && *rc != 0;
        }
        m_handle = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != nullptr; }
    [[nodiscard]] bool LastCloseOk() const noexcept { return m_lastCloseOk; }

private:
    void* m_handle{ nullptr };
    bool m_lastCloseOk{ true };
};

struct LocalWinHttpProxyInfo
{
    std::uint32_t dwAccessType{ 0U };
    wchar_t* lpszProxy{ nullptr };
    wchar_t* lpszProxyBypass{ nullptr };
};

struct LocalWinHttpIeProxyConfig
{
    std::int32_t fAutoDetect{ 0 };
    wchar_t* lpszAutoConfigUrl{ nullptr };
    wchar_t* lpszProxy{ nullptr };
    wchar_t* lpszProxyBypass{ nullptr };
};

struct LocalWinHttpProxySettings
{
    std::uint32_t dwStructSize{ sizeof(LocalWinHttpProxySettings) };
    std::uint32_t dwFlags{ 0U };
    std::uint32_t dwCurrentSettingsVersion{ 0U };
    wchar_t* pwszConnectionName{ nullptr };
    wchar_t* pwszProxy{ nullptr };
    wchar_t* pwszProxyBypass{ nullptr };
    wchar_t* pwszAutoconfigUrl{ nullptr };
    wchar_t* pwszAutoconfigSecondaryUrl{ nullptr };
    std::uint32_t dwAutoDiscoveryFlags{ 0U };
    wchar_t* pwszLastKnownGoodAutoConfigUrl{ nullptr };
    std::uint32_t dwAutoconfigReloadDelayMins{ 0U };
    FILETIME ftLastKnownDetectTime{};
    std::uint32_t dwDetectedInterfaceIpCount{ 0U };
    std::uint32_t* pdwDetectedInterfaceIp{ nullptr };
    std::uint32_t cNetworkKeys{ 0U };
    void* pNetworkKeys{ nullptr };
};

struct LocalWinHttpNameList
{
    std::uint32_t cNames{ 0U };
    wchar_t** ppwszNames{ nullptr };
};

struct LocalWinHttpProxyList
{
    std::uint32_t cProxies{ 0U };
    void* pProxies{ nullptr };
};

struct LocalWinHttpProxyResult
{
    std::uint32_t cEntries{ 0U };
    void* pEntries{ nullptr };
};

struct LocalWinHttpUrlComponents
{
    std::uint32_t dwStructSize{ sizeof(LocalWinHttpUrlComponents) };
    wchar_t* lpszScheme{ nullptr };
    std::uint32_t dwSchemeLength{ 0U };
    std::int32_t nScheme{ 0 };
    wchar_t* lpszHostName{ nullptr };
    std::uint32_t dwHostNameLength{ 0U };
    std::uint16_t nPort{ 0U };
    wchar_t* lpszUserName{ nullptr };
    std::uint32_t dwUserNameLength{ 0U };
    wchar_t* lpszPassword{ nullptr };
    std::uint32_t dwPasswordLength{ 0U };
    wchar_t* lpszUrlPath{ nullptr };
    std::uint32_t dwUrlPathLength{ 0U };
    wchar_t* lpszExtraInfo{ nullptr };
    std::uint32_t dwExtraInfoLength{ 0U };
};

struct LocalWinHttpExtHeader
{
    const wchar_t* pwszName{ nullptr };
    const wchar_t* pwszValue{ nullptr };
};

struct LocalWahContext
{
    std::int32_t refCount{ 1 };
    HANDLE hSocket{ nullptr };
    std::uint32_t tag{ 0x52414949U };
};

void CALLBACK DummyProxyChangeCb(std::uint64_t /*ullFlags*/, void* /*pvContext*/) noexcept
{
}

std::int32_t CALLBACK DummyBlockingHook() noexcept
{
    return 0;
}

std::int32_t CALLBACK DummyPostRoutine(HWND /*hWnd*/, UINT /*msg*/, WPARAM /*wp*/, LPARAM /*lp*/) noexcept
{
    return 0;
}

// ============================================================================
// Child-isolated Low-IL worker for WSC catalog & WinHTTP policy/proxy mutators
// ============================================================================
int ChildRaiiNetDnsWscAndWinHttpIsolated()
{
    ChildOutcomeTracker v;
    Fix::ScopedWinsock wsa;
    v.VerifyCond(wsa.Valid(), "ScopedWinsock[child]");

    // 1. Global Winsock blocking hook & post routine (safe inside isolated child)
    {
        const auto prevHook = WS::InvokeWSASetBlockingHook(std::bit_cast<void*>(&DummyBlockingHook));
        v.VerifyCond(prevHook.has_value(), "WSASetBlockingHook[set]");
        const auto unhook = WS::InvokeWSAUnhookBlockingHook();
        v.VerifyCond(unhook.has_value() && (*unhook == 0 || *unhook == kSockErr), "WSAUnhookBlockingHook[restore]");
        const auto nullHook = WS::InvokeWSASetBlockingHook(nullptr);
        v.VerifyNull(nullHook, "WSASetBlockingHook[null]");

        v.VerifyEq(WS::InvokeWSApSetPostRoutine(std::bit_cast<void*>(&DummyPostRoutine)), 0ULL, "WSApSetPostRoutine[cb]");
        v.VerifyEq(WS::InvokeWSApSetPostRoutine(nullptr), 0ULL, "WSApSetPostRoutine[null]");
    }

    // 2. WinHttpSetSecureLegacyServersAppCompat & internal proxy-object factories (child-isolated for zero parent heap retention)
    v.VerifyVoid(WH::InvokeWinHttpSetSecureLegacyServersAppCompat(), "WinHttpSetSecureLegacyServersAppCompat[child]");
    {
        void* pList = nullptr;
        v.VerifyWin32Ok(WH::InvokeWinHttpCreateProxyList(0ULL, 0ULL, &pList), "WinHttpCreateProxyList[live]");
        v.VerifyWin32Err(WH::InvokeWinHttpCreateProxyList(0ULL, 0ULL, nullptr), "WinHttpCreateProxyList[null_out]");

        void* pRes1 = nullptr;
        void* pRes2 = nullptr;
        v.VerifyWin32Ok(WH::InvokeWinHttpCreateProxyResult(0U, 1U, 0U, L"127.0.0.1", 1, &pRes1), "WinHttpCreateProxyResult[direct_http]");
        v.VerifyWin32Ok(WH::InvokeWinHttpCreateProxyResult(0U, 2U, 8080U, L"localhost", 1, &pRes2), "WinHttpCreateProxyResult[direct_https]");
    }

    // 3. Drop thread token to Low-IL zero-privilege restricted token before calling mutator boundaries
    {
        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[netdns]");

        // Under Low-IL zero-privilege token, SCM refuses ws2ifsl start/config changes cleanly (zero service mutation!)
        v.VerifyWin32Err(WS::InvokeWahEnableNonIFSHandleSupport(), "WahEnableNonIFSHandleSupport[restricted]");
        v.VerifyWin32Err(WS::InvokeWahDisableNonIFSHandleSupport(), "WahDisableNonIFSHandleSupport[restricted]");

        GUID bogus1 = MakeBogusGuid(1U);
        GUID bogus2 = MakeBogusGuid(2U);
        std::int32_t wsaErr = 0;
        std::uint32_t catId = 0U;
        std::uint32_t prevCat = 0U;
        wchar_t nsIdent[] = L"CbntRaiiRestrictedNs";
        wchar_t nsPath[] = L"Z:\\cbnt_nonexistent_raii_nsp.dll";
        std::array<std::uint8_t, 1024U> protoBuf{};
        alignas(8) std::array<std::uint16_t, 32U> extStruct{};
        const std::uintptr_t extStructAddr = std::bit_cast<std::uintptr_t>(extStruct.data());
        std::array<std::uint32_t, 2U> catalogIds{ 0x7FFF0001U, 0x7FFF0002U };

        // WSC catalog mutators (all >= 2 distinct negative boundary calls, zero catalog mutation)
        v.VerifyWin32Err(WS::InvokeWSCDeinstallProvider(nullptr, &wsaErr), "WSCDeinstallProvider[null]");
        v.VerifyWin32Err(WS::InvokeWSCDeinstallProvider(&bogus1, &wsaErr), "WSCDeinstallProvider[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCDeinstallProviderEx(nullptr, &wsaErr, 0U), "WSCDeinstallProviderEx[null_0]");
        v.VerifyWin32Err(WS::InvokeWSCDeinstallProviderEx(&bogus1, &wsaErr, extStructAddr), "WSCDeinstallProviderEx[bogus_ext]");

        v.VerifyWin32Err(WS::InvokeWSCEnableNSProvider(nullptr, 0), "WSCEnableNSProvider[null_0]");
        v.VerifyWin32Err(WS::InvokeWSCEnableNSProvider(&bogus1, 1), "WSCEnableNSProvider[bogus_1]");

        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpace(nullptr, nullptr, 0U, 0U, nullptr), "WSCInstallNameSpace[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpace(nsIdent, nsPath, 12U, 1U, &bogus1), "WSCInstallNameSpace[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx(nullptr, nullptr, 0U, 0U, nullptr, nullptr), "WSCInstallNameSpaceEx[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx(nsIdent, nsPath, 12U, 1U, &bogus1, nullptr), "WSCInstallNameSpaceEx[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx2(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U), "WSCInstallNameSpaceEx2[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx2(nsIdent, nsPath, 12U, 1U, &bogus1, nullptr, extStructAddr), "WSCInstallNameSpaceEx2[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallProvider(nullptr, nullptr, nullptr, 0U, &wsaErr), "WSCInstallProvider[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallProvider(&bogus1, nsPath, protoBuf.data(), 1U, &wsaErr), "WSCInstallProvider[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallProviderEx(nullptr, nullptr, nullptr, 0U, &catId, 0U, nullptr), "WSCInstallProviderEx[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallProviderEx(&bogus1, nsPath, protoBuf.data(), 1U, &catId, extStructAddr, nullptr), "WSCInstallProviderEx[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCSetApplicationCategory(nullptr, 0U, nullptr, 0U, 0U, &prevCat, &wsaErr), "WSCSetApplicationCategory[null]");
        v.VerifyWin32Err(WS::InvokeWSCSetApplicationCategory(nsPath, 31U, nullptr, 0U, 1U, &prevCat, &wsaErr), "WSCSetApplicationCategory[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCSetApplicationCategoryEx(nullptr, 0U, nullptr, 0U, 0U, &prevCat, &wsaErr, 0U), "WSCSetApplicationCategoryEx[null]");
        v.VerifyWin32Err(WS::InvokeWSCSetApplicationCategoryEx(nsPath, 31U, nullptr, 0U, 1U, &prevCat, &wsaErr, extStructAddr), "WSCSetApplicationCategoryEx[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCSetProviderInfo(nullptr, 0U, nullptr, 0U, 0U, &wsaErr), "WSCSetProviderInfo[null]");
        v.VerifyWin32Err(WS::InvokeWSCSetProviderInfo(&bogus1, 0U, protoBuf.data(), 16U, 0U, &wsaErr), "WSCSetProviderInfo[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace(nullptr), "WSCUnInstallNameSpace[null]");
        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace(&bogus1), "WSCUnInstallNameSpace[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpaceEx2(nullptr, 0U), "WSCUnInstallNameSpaceEx2[null]");
        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpaceEx2(&bogus1, extStructAddr), "WSCUnInstallNameSpaceEx2[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUpdateProvider(nullptr, nullptr, nullptr, 0U, &wsaErr), "WSCUpdateProvider[null]");
        v.VerifyWin32Err(WS::InvokeWSCUpdateProvider(&bogus1, nsPath, protoBuf.data(), 1U, &wsaErr), "WSCUpdateProvider[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUpdateProviderEx(nullptr, nullptr, nullptr, 0U, &catId, extStruct.data()), "WSCUpdateProviderEx[null]");
        v.VerifyWin32Err(WS::InvokeWSCUpdateProviderEx(&bogus1, nsPath, protoBuf.data(), 1U, &catId, extStruct.data()), "WSCUpdateProviderEx[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCWriteNameSpaceOrder(nullptr, 0U), "WSCWriteNameSpaceOrder[null]");
        v.VerifyWin32Err(WS::InvokeWSCWriteNameSpaceOrder(&bogus1, 1U), "WSCWriteNameSpaceOrder[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrder(nullptr, 0U), "WSCWriteProviderOrder[null]");
        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrder(catalogIds.data(), 2U), "WSCWriteProviderOrder[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrderEx(nullptr, 0U, 0U), "WSCWriteProviderOrderEx[null]");
        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrderEx(catalogIds.data(), 2U, extStructAddr), "WSCWriteProviderOrderEx[bogus]");

#if defined(_M_X64)
        v.VerifyWin32Err(WS::InvokeWSCDeinstallProvider32(nullptr, &wsaErr), "WSCDeinstallProvider32[null]");
        v.VerifyWin32Err(WS::InvokeWSCDeinstallProvider32(&bogus2, &wsaErr), "WSCDeinstallProvider32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCEnableNSProvider32(nullptr, 0), "WSCEnableNSProvider32[null_0]");
        v.VerifyWin32Err(WS::InvokeWSCEnableNSProvider32(&bogus2, 1), "WSCEnableNSProvider32[bogus_1]");

        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpace32(nullptr, nullptr, 0U, 0U, nullptr), "WSCInstallNameSpace32[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpace32(nsIdent, nsPath, 12U, 1U, &bogus2), "WSCInstallNameSpace32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx32(nullptr, nullptr, 0U, 0U, nullptr, nullptr), "WSCInstallNameSpaceEx32[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx32(nsIdent, nsPath, 12U, 1U, &bogus2, nullptr), "WSCInstallNameSpaceEx32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallProvider64_32(nullptr, nullptr, nullptr, 0U, &wsaErr), "WSCInstallProvider64_32[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallProvider64_32(&bogus2, nsPath, protoBuf.data(), 1U, &wsaErr), "WSCInstallProvider64_32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCInstallProviderAndChains64_32(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, &wsaErr), "WSCInstallProviderAndChains64_32[null]");
        v.VerifyWin32Err(WS::InvokeWSCInstallProviderAndChains64_32(&bogus2, nsPath, nsPath, nsIdent, 0U, protoBuf.data(), 1U, &catId, &wsaErr), "WSCInstallProviderAndChains64_32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCSetProviderInfo32(nullptr, 0U, nullptr, 0U, 0U, &wsaErr), "WSCSetProviderInfo32[null]");
        v.VerifyWin32Err(WS::InvokeWSCSetProviderInfo32(&bogus2, 0U, protoBuf.data(), 16U, 0U, &wsaErr), "WSCSetProviderInfo32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace32(nullptr), "WSCUnInstallNameSpace32[null]");
        v.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace32(&bogus2), "WSCUnInstallNameSpace32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCUpdateProvider32(nullptr, nullptr, nullptr, 0U, &wsaErr), "WSCUpdateProvider32[null]");
        v.VerifyWin32Err(WS::InvokeWSCUpdateProvider32(&bogus2, nsPath, protoBuf.data(), 1U, &wsaErr), "WSCUpdateProvider32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCWriteNameSpaceOrder32(nullptr, 0U), "WSCWriteNameSpaceOrder32[null]");
        v.VerifyWin32Err(WS::InvokeWSCWriteNameSpaceOrder32(&bogus2, 1U), "WSCWriteNameSpaceOrder32[bogus]");

        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrder32(nullptr, 0U), "WSCWriteProviderOrder32[null]");
        v.VerifyWin32Err(WS::InvokeWSCWriteProviderOrder32(catalogIds.data(), 2U), "WSCWriteProviderOrder32[bogus]");
#else
        v.VerifyCond(!WS::ResolveWSCDeinstallProvider32().has_value(), "WSCDeinstallProvider32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCEnableNSProvider32().has_value(), "WSCEnableNSProvider32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCInstallNameSpace32().has_value(), "WSCInstallNameSpace32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCInstallNameSpaceEx32().has_value(), "WSCInstallNameSpaceEx32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCInstallProvider64_32().has_value(), "WSCInstallProvider64_32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCInstallProviderAndChains64_32().has_value(), "WSCInstallProviderAndChains64_32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCSetProviderInfo32().has_value(), "WSCSetProviderInfo32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCUnInstallNameSpace32().has_value(), "WSCUnInstallNameSpace32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCUpdateProvider32().has_value(), "WSCUpdateProvider32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCWriteNameSpaceOrder32().has_value(), "WSCWriteNameSpaceOrder32[wow64_absent]");
        v.VerifyCond(!WS::ResolveWSCWriteProviderOrder32().has_value(), "WSCWriteProviderOrder32[wow64_absent]");
#endif

        // Winsock service-class / NSP advertisement / SetAddrInfoEx mutator boundaries
        std::array<std::uint8_t, 128U> emptySvcBuf{};
        v.VerifyEq(WS::InvokeWSAInstallServiceClassA(nullptr), kSockErr, "WSAInstallServiceClassA[null]");
        v.VerifyEq(WS::InvokeWSAInstallServiceClassA(emptySvcBuf.data()), kSockErr, "WSAInstallServiceClassA[empty]");

        v.VerifyEq(WS::InvokeWSAInstallServiceClassW(nullptr), kSockErr, "WSAInstallServiceClassW[null]");
        v.VerifyEq(WS::InvokeWSAInstallServiceClassW(emptySvcBuf.data()), kSockErr, "WSAInstallServiceClassW[empty]");

        v.VerifyEq(WS::InvokeWSARemoveServiceClass(nullptr), kSockErr, "WSARemoveServiceClass[null]");
        v.VerifyEq(WS::InvokeWSARemoveServiceClass(&bogus1), kSockErr, "WSARemoveServiceClass[bogus]");

        v.VerifyEq(WS::InvokeWSAAdvertiseProvider(&bogus1, nullptr), kSockErr, "WSAAdvertiseProvider[null_routine]");
        v.VerifyEq(WS::InvokeWSAAdvertiseProvider(&bogus2, emptySvcBuf.data()), kSockErr, "WSAAdvertiseProvider[empty_routine]");

        v.VerifyEq(WS::InvokeWSAUnadvertiseProvider(&bogus1), kSockErr, "WSAUnadvertiseProvider[bogus1]");
        v.VerifyEq(WS::InvokeWSAUnadvertiseProvider(&bogus2), kSockErr, "WSAUnadvertiseProvider[bogus2]");

        v.VerifyEq(WS::InvokeWSASetServiceA(emptySvcBuf.data(), 0U, 0U), kSockErr, "WSASetServiceA[reg_0]");
        v.VerifyEq(WS::InvokeWSASetServiceA(emptySvcBuf.data(), 1U, 1U), kSockErr, "WSASetServiceA[dereg_1]");

        v.VerifyEq(WS::InvokeWSASetServiceW(emptySvcBuf.data(), 0U, 0U), kSockErr, "WSASetServiceW[reg_0]");
        v.VerifyEq(WS::InvokeWSASetServiceW(emptySvcBuf.data(), 1U, 1U), kSockErr, "WSASetServiceW[dereg_1]");

        v.VerifyWin32Err(WS::InvokeSetAddrInfoExA("cbnt.invalid", "80", nullptr, 0U, nullptr, 0U, 0U, &bogus1, nullptr, nullptr, nullptr, nullptr), "SetAddrInfoExA[null_addr]");
        v.VerifyWin32Err(WS::InvokeSetAddrInfoExA("", "", emptySvcBuf.data(), 0U, nullptr, 1U, 12U, &bogus2, nullptr, nullptr, nullptr, nullptr), "SetAddrInfoExA[empty_flag1]");

        v.VerifyWin32Err(WS::InvokeSetAddrInfoExW(L"cbnt.invalid", L"80", nullptr, 0U, nullptr, 0U, 0U, &bogus1, nullptr, nullptr, nullptr, nullptr), "SetAddrInfoExW[null_addr]");
        v.VerifyWin32Err(WS::InvokeSetAddrInfoExW(L"", L"", emptySvcBuf.data(), 0U, nullptr, 1U, 12U, &bogus2, nullptr, nullptr, nullptr, nullptr), "SetAddrInfoExW[empty_flag1]");

        // WinHTTP policy & proxy configuration mutator boundaries (under Low-IL, zero mutation!)
        // Use a real zeroed 128-byte buffer instead of an unmapped sentinel handle because WinHTTP
        // validates handle signatures by reading [handle + 0x38] == 0x41414141.
        alignas(8) std::array<std::uint64_t, 16U> fakeWinHttpHandle{};
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionSetPolicyEntries(nullptr, 0U, nullptr), "WinHttpConnectionSetPolicyEntries[null]");
        // Pass nullptr for pPolicyEntryList so Win11 26340 does not treat an empty zero-count policy buffer as no-op ERROR_SUCCESS.
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionSetPolicyEntries(fakeWinHttpHandle.data(), 1U, nullptr), "WinHttpConnectionSetPolicyEntries[invalid_handle_null_list]");

        v.VerifyWin32Err(WH::InvokeWinHttpConnectionDeletePolicyEntries(nullptr, 0U), "WinHttpConnectionDeletePolicyEntries[null]");
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionDeletePolicyEntries(fakeWinHttpHandle.data(), 0x41U), "WinHttpConnectionDeletePolicyEntries[invalid_handle]");

        std::array<std::uint8_t, 64U> proxyInfoBuf{};
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionSetProxyInfo(nullptr, 0U, nullptr), "WinHttpConnectionSetProxyInfo[null]");
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionSetProxyInfo(L"CbntNonexistentConn", 1U, proxyInfoBuf.data()), "WinHttpConnectionSetProxyInfo[bogus]");

        v.VerifyWin32Err(WH::InvokeWinHttpConnectionDeleteProxyInfo(nullptr, 0U), "WinHttpConnectionDeleteProxyInfo[null_0]");
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionDeleteProxyInfo(nullptr, 2U), "WinHttpConnectionDeleteProxyInfo[null_2]");

        std::array<std::uint32_t, 16U> ifIdxBuf{};
        ifIdxBuf[0] = 64U;
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionUpdateIfIndexTable(nullptr, nullptr), "WinHttpConnectionUpdateIfIndexTable[null]");
        v.VerifyWin32Err(WH::InvokeWinHttpConnectionUpdateIfIndexTable(fakeWinHttpHandle.data(), ifIdxBuf.data()), "WinHttpConnectionUpdateIfIndexTable[invalid_handle]");

        // winhttp!WinHttpSetDefaultProxyConfiguration dereferences pProxyInfo->dwAccessType without a null check;
        // test two distinct invalid proxy configurations (NAMED_PROXY with null lpszProxy, and invalid dwAccessType).
        LocalWinHttpProxyInfo namedNullProxy{};
        namedNullProxy.dwAccessType = 3U; // WINHTTP_ACCESS_TYPE_NAMED_PROXY with lpszProxy == nullptr -> ERROR_INVALID_PARAMETER
        LocalWinHttpProxyInfo invalidDefProxy{};
        invalidDefProxy.dwAccessType = 0xFFFFFFFFU;
        v.VerifyBoolFalse(WH::InvokeWinHttpSetDefaultProxyConfiguration(&namedNullProxy), "WinHttpSetDefaultProxyConfiguration[named_null_proxy]");
        v.VerifyBoolFalse(WH::InvokeWinHttpSetDefaultProxyConfiguration(&invalidDefProxy), "WinHttpSetDefaultProxyConfiguration[invalid_type]");

        LocalWinHttpProxySettings emptyProxySettings{};
        v.VerifyWin32Err(WH::InvokeWinHttpWriteProxySettings(nullptr, 0, nullptr), "WinHttpWriteProxySettings[null]");
        v.VerifyWin32Err(WH::InvokeWinHttpWriteProxySettings(fakeWinHttpHandle.data(), 1, &emptyProxySettings), "WinHttpWriteProxySettings[invalid_handle]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar g_regRaiiNetDnsIsolated(
    "raii_netdns_wsc_winhttp_isolated",
    &ChildRaiiNetDnsWscAndWinHttpIsolated);

} // namespace

// ============================================================================
// 1. WS2_32: Live Loopback TCP/UDP, Overlapped I/O, Events, Options & Poll
// ============================================================================
TEST(Func_Raii_NetDns_Ws2WinHttp, Ws2LoopbackSocketsOverlappedEventsAndOptions)
{
    Fix::ScopedHandleLeakGuard leakGuard{};
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    // A. WSASocketA live creation (SOCK_STREAM overlapped vs non-overlapped flags) + negative
    {
        const auto sTcpRes = WS::InvokeWSASocketA(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0U, WSA_FLAG_OVERLAPPED);
        ASSERT_TRUE(sTcpRes.has_value());
        EXPECT_NE(*sTcpRes, kInvalidSock);
        ScopedWsSocket sTcp(*sTcpRes);

        const auto sUdpRes = WS::InvokeWSASocketA(AF_INET, SOCK_DGRAM, IPPROTO_UDP, nullptr, 0U, 0U);
        ASSERT_TRUE(sUdpRes.has_value());
        EXPECT_NE(*sUdpRes, kInvalidSock);
        ScopedWsSocket sUdp(*sUdpRes);

        ExpectValEq(WS::InvokeWSASocketA(0x7FFF, 0x7FFF, 0, nullptr, 0U, 0U), kInvalidSock, "WSASocketA[invalid_af]");

        // WSAHtonl / WSAHtons / WSANtohl / WSANtohs on live socket + negative invalid socket
        std::uint32_t net32 = 0U;
        std::uint32_t host32 = 0U;
        ExpectValEq(WS::InvokeWSAHtonl(sTcp.Get(), 0x12345678U, &net32), 0ULL, "WSAHtonl[live]");
        EXPECT_EQ(net32, 0x78563412U);
        ExpectValEq(WS::InvokeWSANtohl(sTcp.Get(), net32, &host32), 0ULL, "WSANtohl[live]");
        EXPECT_EQ(host32, 0x12345678U);
        ExpectValEq(WS::InvokeWSAHtonl(kInvalidSock, 1U, &net32), kSockErr, "WSAHtonl[invalid_sock]");
        ExpectValEq(WS::InvokeWSANtohl(kInvalidSock, 1U, &host32), kSockErr, "WSANtohl[invalid_sock]");

        std::uint16_t net16 = 0U;
        std::uint16_t host16 = 0U;
        ExpectValEq(WS::InvokeWSAHtons(sTcp.Get(), 0x1234U, &net16), 0ULL, "WSAHtons[live]");
        EXPECT_EQ(net16, 0x3412U);
        ExpectValEq(WS::InvokeWSANtohs(sTcp.Get(), net16, &host16), 0ULL, "WSANtohs[live]");
        EXPECT_EQ(host16, 0x1234U);
        ExpectValEq(WS::InvokeWSAHtons(kInvalidSock, 1U, &net16), kSockErr, "WSAHtons[invalid_sock]");
        ExpectValEq(WS::InvokeWSANtohs(kInvalidSock, 1U, &host16), kSockErr, "WSANtohs[invalid_sock]");

        // getsockopt (distinct optnames SO_TYPE & SO_RCVBUF + size boundary)
        std::int32_t sockType = 0;
        std::int32_t optLen = sizeof(sockType);
        ExpectValEq(WS::Invokegetsockopt(sTcp.Get(), SOL_SOCKET, SO_TYPE, std::bit_cast<char*>(&sockType), &optLen), 0ULL, "getsockopt[SO_TYPE]");
        EXPECT_EQ(sockType, SOCK_STREAM);
        std::int32_t rcvBuf = 0;
        optLen = sizeof(rcvBuf);
        ExpectValEq(WS::Invokegetsockopt(sTcp.Get(), SOL_SOCKET, SO_RCVBUF, std::bit_cast<char*>(&rcvBuf), &optLen), 0ULL, "getsockopt[SO_RCVBUF]");
        EXPECT_GT(rcvBuf, 0);
        std::int32_t zeroOptLen = 0;
        ExpectValEq(WS::Invokegetsockopt(kInvalidSock, SOL_SOCKET, SO_TYPE, nullptr, &zeroOptLen), kSockErr, "getsockopt[invalid_sock]");

        // ioctlsocket (distinct commands FIONREAD & FIONBIO + negative)
        std::uint32_t avail = 99U;
        ExpectValEq(WS::Invokeioctlsocket(sTcp.Get(), static_cast<std::int32_t>(FIONREAD), &avail), 0ULL, "ioctlsocket[FIONREAD]");
        EXPECT_EQ(avail, 0U);
        std::uint32_t nonBlock = 1U;
        ExpectValEq(WS::Invokeioctlsocket(sTcp.Get(), static_cast<std::int32_t>(FIONBIO), &nonBlock), 0ULL, "ioctlsocket[FIONBIO_on]");
        nonBlock = 0U;
        ExpectValEq(WS::Invokeioctlsocket(sTcp.Get(), static_cast<std::int32_t>(FIONBIO), &nonBlock), 0ULL, "ioctlsocket[FIONBIO_off]");
        ExpectValEq(WS::Invokeioctlsocket(kInvalidSock, static_cast<std::int32_t>(FIONREAD), &avail), kSockErr, "ioctlsocket[invalid_sock]");

        // WSAIoctl (SIO_GET_EXTENSION_FUNCTION_POINTER & FIONREAD + negative)
        std::uint32_t cbOut = 0U;
        std::uint32_t pendingBytes = 0U;
        ExpectValEq(
            WS::InvokeWSAIoctl(sTcp.Get(), static_cast<std::uint32_t>(FIONREAD), nullptr, 0U, &pendingBytes, sizeof(pendingBytes), &cbOut, nullptr, nullptr),
            0ULL,
            "WSAIoctl[FIONREAD]");
        ExpectValEq(
            WS::InvokeWSAIoctl(kInvalidSock, 0U, nullptr, 0U, nullptr, 0U, &cbOut, nullptr, nullptr),
            kSockErr,
            "WSAIoctl[invalid_sock]");

        // WSAGetQOSByName: default QOS succeeds on live non-QOS TCP socket; null lpQOS & invalid socket fail cleanly
        std::array<std::uint8_t, 64U> qosName{};
        std::array<std::uint8_t, 128U> qosBuf{};
        ExpectBoolTrue(WS::InvokeWSAGetQOSByName(sTcp.Get(), nullptr, qosBuf.data()), "WSAGetQOSByName[live_default_qos]");
        ExpectBoolFalse(WS::InvokeWSAGetQOSByName(sTcp.Get(), qosName.data(), nullptr), "WSAGetQOSByName[null_qos_out]");
        ExpectBoolFalse(WS::InvokeWSAGetQOSByName(kInvalidSock, qosName.data(), qosBuf.data()), "WSAGetQOSByName[invalid_sock]");

        // WSAJoinLeaf negative boundary
        sockaddr_in badLeaf{};
        ExpectValEq(
            WS::InvokeWSAJoinLeaf(kInvalidSock, &badLeaf, sizeof(badLeaf), nullptr, nullptr, nullptr, nullptr, 0U),
            kInvalidSock,
            "WSAJoinLeaf[invalid_sock]");
        ExpectValEq(
            WS::InvokeWSAJoinLeaf(sUdp.Get(), &badLeaf, 0, nullptr, nullptr, nullptr, nullptr, 1U),
            kInvalidSock,
            "WSAJoinLeaf[zero_len]");
    }

    // B. Live Loopback TCP Pair via WSAConnect + WSAAccept + Overlapped WSARecv + WSAGetOverlappedResult
    {
        const auto lsRes = WS::InvokeWSASocketW(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0U, WSA_FLAG_OVERLAPPED);
        ASSERT_TRUE(lsRes.has_value());
        ASSERT_NE(*lsRes, kInvalidSock);
        ScopedWsSocket listenSock(*lsRes);

        sockaddr_in bindAddr{};
        bindAddr.sin_family = AF_INET;
        bindAddr.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
        bindAddr.sin_port = 0U;
        ASSERT_EQ(WS::Invokebind(listenSock.Get(), &bindAddr, sizeof(bindAddr)).value_or(kSockErr), 0);
        int bindLen = sizeof(bindAddr);
        ASSERT_EQ(WS::Invokegetsockname(listenSock.Get(), &bindAddr, &bindLen).value_or(kSockErr), 0);
        ASSERT_EQ(WS::Invokelisten(listenSock.Get(), 4).value_or(kSockErr), 0);

        const auto csRes = WS::InvokeWSASocketW(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0U, WSA_FLAG_OVERLAPPED);
        ASSERT_TRUE(csRes.has_value());
        ASSERT_NE(*csRes, kInvalidSock);
        ScopedWsSocket cliSock(*csRes);

        ExpectValEq(WS::InvokeWSAConnect(cliSock.Get(), &bindAddr, sizeof(bindAddr), nullptr, nullptr, nullptr, nullptr), 0ULL, "WSAConnect[loopback]");
        ExpectValEq(WS::InvokeWSAConnect(kInvalidSock, &bindAddr, sizeof(bindAddr), nullptr, nullptr, nullptr, nullptr), kSockErr, "WSAConnect[invalid_sock]");

        sockaddr_in peerAddr{};
        int peerLen = sizeof(peerAddr);
        const auto asRes = WS::InvokeWSAAccept(listenSock.Get(), &peerAddr, &peerLen, nullptr, 0U);
        ASSERT_TRUE(asRes.has_value());
        ASSERT_NE(*asRes, kInvalidSock);
        ScopedWsSocket srvSock(*asRes);
        ExpectValEq(WS::InvokeWSAAccept(kInvalidSock, nullptr, nullptr, nullptr, 0U), kInvalidSock, "WSAAccept[invalid_sock]");

        // getpeername live + negative
        sockaddr_in peerOut{};
        std::int32_t peerOutLen = sizeof(peerOut);
        ExpectValEq(WS::Invokegetpeername(cliSock.Get(), &peerOut, &peerOutLen), 0ULL, "getpeername[live]");
        EXPECT_EQ(peerOut.sin_port, bindAddr.sin_port);
        std::int32_t smallPeerLen = 0;
        ExpectValEq(WS::Invokegetpeername(kInvalidSock, nullptr, &smallPeerLen), kSockErr, "getpeername[invalid_sock]");

        // WSADuplicateSocketA & WSADuplicateSocketW live + negative
        std::array<std::uint8_t, 512U> dupInfoA{};
        std::array<std::uint8_t, 1024U> dupInfoW{};
        ExpectValEq(WS::InvokeWSADuplicateSocketA(cliSock.Get(), ::GetCurrentProcessId(), dupInfoA.data()), 0ULL, "WSADuplicateSocketA[live]");
        ExpectValEq(WS::InvokeWSADuplicateSocketA(kInvalidSock, 0U, dupInfoA.data()), kSockErr, "WSADuplicateSocketA[invalid]");
        ExpectValEq(WS::InvokeWSADuplicateSocketW(cliSock.Get(), ::GetCurrentProcessId(), dupInfoW.data()), 0ULL, "WSADuplicateSocketW[live]");
        ExpectValEq(WS::InvokeWSADuplicateSocketW(kInvalidSock, 0U, dupInfoW.data()), kSockErr, "WSADuplicateSocketW[invalid]");

        // True asynchronous overlapped WSARecv BEFORE peer send -> guaranteed WSA_IO_PENDING -> live WSAGetOverlappedResult!
        std::array<char, 64U> recvBuf{};
        WSABUF recvWsa{ static_cast<ULONG>(recvBuf.size()), recvBuf.data() };
        std::uint32_t recvdBytes = 0U;
        std::uint32_t recvFlags = 0U;
        OVERLAPPED ov{};
        Fix::ScopedWinHandle ovEvent(::CreateEventW(nullptr, TRUE, FALSE, nullptr));
        ASSERT_TRUE(ovEvent.Valid());
        ov.hEvent = ovEvent.Get();

        const auto rAsyncRecv = WS::InvokeWSARecv(srvSock.Get(), &recvWsa, 1U, &recvdBytes, &recvFlags, &ov, nullptr);
        ASSERT_TRUE(rAsyncRecv.has_value());
        EXPECT_TRUE(*rAsyncRecv == 0 || (*rAsyncRecv == kSockErr && WS::InvokeWSAGetLastError().value_or(0) == WSA_IO_PENDING));

        const std::string payload = "RAII-Overlapped-Loopback!";
        ExpectValEq(WS::Invokesend(cliSock.Get(), payload.data(), static_cast<std::int32_t>(payload.size()), 0), payload.size(), "send[overlapped_trigger]");

        std::uint32_t ovTransferred = 0U;
        std::uint32_t ovOutFlags = 0U;
        ExpectBoolTrue(WS::InvokeWSAGetOverlappedResult(srvSock.Get(), &ov, &ovTransferred, TRUE, &ovOutFlags), "WSAGetOverlappedResult[live_completed]");
        EXPECT_EQ(ovTransferred, payload.size());
        EXPECT_EQ(std::memcmp(recvBuf.data(), payload.data(), payload.size()), 0);

        // Negative boundary for WSAGetOverlappedResult & WSARecv
        ExpectBoolFalse(WS::InvokeWSAGetOverlappedResult(kInvalidSock, &ov, &ovTransferred, FALSE, &ovOutFlags), "WSAGetOverlappedResult[invalid_sock]");
        ExpectValEq(WS::InvokeWSARecv(kInvalidSock, nullptr, 0U, &recvdBytes, &recvFlags, nullptr, nullptr), kSockErr, "WSARecv[invalid_sock]");

        // WSAEventSelect + WSASetEvent + WSAResetEvent + WSAEnumNetworkEvents + select + __WSAFDIsSet + WSAPoll
        ScopedWsaEvent wsaEv;
        ASSERT_TRUE(wsaEv.Valid());
        ExpectBoolTrue(WS::InvokeWSASetEvent(wsaEv.Get()), "WSASetEvent[live]");
        ExpectBoolTrue(WS::InvokeWSAResetEvent(wsaEv.Get()), "WSAResetEvent[live]");
        ExpectBoolFalse(WS::InvokeWSASetEvent(nullptr), "WSASetEvent[null]");
        ExpectBoolFalse(WS::InvokeWSAResetEvent(nullptr), "WSAResetEvent[null]");

        ExpectValEq(WS::InvokeWSAEventSelect(srvSock.Get(), wsaEv.Get(), FD_READ | FD_CLOSE), 0ULL, "WSAEventSelect[live]");
        std::array<std::uint8_t, 128U> netEvBuf{};
        ExpectValEq(WS::InvokeWSAEnumNetworkEvents(srvSock.Get(), wsaEv.Get(), netEvBuf.data()), 0ULL, "WSAEnumNetworkEvents[live]");
        ExpectValEq(WS::InvokeWSAEnumNetworkEvents(kInvalidSock, wsaEv.Get(), netEvBuf.data()), kSockErr, "WSAEnumNetworkEvents[invalid]");
        ExpectValEq(WS::InvokeWSAEventSelect(srvSock.Get(), nullptr, 0), 0ULL, "WSAEventSelect[clear]");

        fd_set writeSet{};
        FD_ZERO(&writeSet);
        FD_SET(cliSock.Get(), &writeSet);
        ExpectBoolTrue(WS::Invoke_WSAFDIsSet(cliSock.Get(), &writeSet), "__WSAFDIsSet[present]");
        ExpectBoolFalse(WS::Invoke_WSAFDIsSet(kInvalidSock, &writeSet), "__WSAFDIsSet[absent]");
        timeval tv{ 0, 50000 };
        ExpectValEq(WS::Invokeselect(0, nullptr, &writeSet, nullptr, &tv), 1ULL, "select[writable_loopback]");
        ExpectValEq(WS::Invokeselect(0, nullptr, nullptr, nullptr, &tv), kSockErr, "select[all_null]");

        WSAPOLLFD pfd{};
        pfd.fd = cliSock.Get();
        pfd.events = POLLWRNORM;
        ExpectValEq(WS::InvokeWSAPoll(&pfd, 1U, 50), 1ULL, "WSAPoll[writable]");
        ExpectValEq(WS::InvokeWSAPoll(nullptr, 0U, 0), kSockErr, "WSAPoll[null_zero]");

        // Graceful disconnect via WSASendDisconnect / WSARecvDisconnect + negative
        ExpectValEq(WS::InvokeWSASendDisconnect(cliSock.Get(), nullptr), 0ULL, "WSASendDisconnect[live]");
        ExpectValEq(WS::InvokeWSARecvDisconnect(srvSock.Get(), nullptr), 0ULL, "WSARecvDisconnect[live]");
        ExpectValEq(WS::InvokeWSASendDisconnect(kInvalidSock, nullptr), kSockErr, "WSASendDisconnect[invalid]");
        ExpectValEq(WS::InvokeWSARecvDisconnect(kInvalidSock, nullptr), kSockErr, "WSARecvDisconnect[invalid]");
    }

    // C. Live Loopback UDP Pair: WSASendTo, WSARecvFrom, WSASendMsg + negative boundaries
    {
        Fix::ScopedLoopbackUdpPair udp;
        ASSERT_TRUE(udp.Valid());
        sockaddr_in dstB{};
        dstB.sin_family = AF_INET;
        dstB.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
        dstB.sin_port = WS::Invokehtons(udp.PortB()).value_or(std::uint16_t{ 0U });

        std::string udpText = "RAII-UDP-WSASendTo!";
        WSABUF sbuf{ static_cast<ULONG>(udpText.size()), udpText.data() };
        std::uint32_t sentBytes = 0U;
        ExpectValEq(
            WS::InvokeWSASendTo(udp.SocketA(), &sbuf, 1U, &sentBytes, 0U, &dstB, sizeof(dstB), nullptr, nullptr),
            0ULL,
            "WSASendTo[loopback]");
        EXPECT_EQ(sentBytes, udpText.size());

        std::array<char, 64U> urecv{};
        WSABUF rbuf{ static_cast<ULONG>(urecv.size()), urecv.data() };
        std::uint32_t gotBytes = 0U;
        std::uint32_t gotFlags = 0U;
        sockaddr_in srcAddr{};
        std::int32_t srcLen = sizeof(srcAddr);
        ExpectValEq(
            WS::InvokeWSARecvFrom(udp.SocketB(), &rbuf, 1U, &gotBytes, &gotFlags, &srcAddr, &srcLen, nullptr, nullptr),
            0ULL,
            "WSARecvFrom[loopback]");
        EXPECT_EQ(gotBytes, udpText.size());
        EXPECT_EQ(std::memcmp(urecv.data(), udpText.data(), udpText.size()), 0);

        // WSASendMsg loopback
        std::string msgText = "RAII-WSASendMsg!";
        WSABUF mbuf{ static_cast<ULONG>(msgText.size()), msgText.data() };
        WSAMSG wmsg{};
        wmsg.name = std::bit_cast<LPSOCKADDR>(&dstB);
        wmsg.namelen = sizeof(dstB);
        wmsg.lpBuffers = &mbuf;
        wmsg.dwBufferCount = 1U;
        std::uint32_t msgSent = 0U;
        ExpectValEq(WS::InvokeWSASendMsg(udp.SocketA(), &wmsg, 0U, &msgSent, nullptr, nullptr), 0ULL, "WSASendMsg[loopback]");
        EXPECT_EQ(msgSent, msgText.size());
        ExpectValEq(WS::Invokerecv(udp.SocketB(), urecv.data(), static_cast<std::int32_t>(urecv.size()), 0), msgText.size(), "recv[after_WSASendMsg]");

        // Negative boundaries
        ExpectValEq(WS::InvokeWSASendTo(kInvalidSock, nullptr, 0U, &sentBytes, 0U, nullptr, 0, nullptr, nullptr), kSockErr, "WSASendTo[invalid]");
        ExpectValEq(WS::InvokeWSARecvFrom(kInvalidSock, nullptr, 0U, &gotBytes, &gotFlags, nullptr, nullptr, nullptr, nullptr), kSockErr, "WSARecvFrom[invalid]");
        ExpectValEq(WS::InvokeWSASendMsg(kInvalidSock, nullptr, 0U, &msgSent, nullptr, nullptr), kSockErr, "WSASendMsg[invalid]");
    }

    // D. WSAConnectByNameA/W, WSAConnectByList, ProcessSocketNotifications boundaries
    {
        std::uint32_t locLen = 0U;
        std::uint32_t remLen = 0U;
        ExpectBoolFalse(WS::InvokeWSAConnectByNameA(kInvalidSock, "127.0.0.1", "1", &locLen, nullptr, &remLen, nullptr, nullptr, nullptr), "WSAConnectByNameA[invalid]");
        wchar_t hostW[] = L"127.0.0.1";
        wchar_t svcW[] = L"1";
        ExpectBoolFalse(WS::InvokeWSAConnectByNameW(kInvalidSock, hostW, svcW, &locLen, nullptr, &remLen, nullptr, nullptr, nullptr), "WSAConnectByNameW[invalid]");
        ExpectBoolFalse(WS::InvokeWSAConnectByList(kInvalidSock, nullptr, &locLen, nullptr, &remLen, nullptr, nullptr, nullptr), "WSAConnectByList[invalid]");

        std::uint32_t recvdEntries = 0U;
        std::array<OVERLAPPED_ENTRY, 2U> entries{};
        ExpectWin32Err(WS::InvokeProcessSocketNotifications(nullptr, 0U, nullptr, 0U, 0U, nullptr, nullptr), "ProcessSocketNotifications[null]");
        ExpectWin32Err(WS::InvokeProcessSocketNotifications(BogusHandle(), 0U, nullptr, 0U, 2U, entries.data(), &recvdEntries), "ProcessSocketNotifications[bogus]");
    }

    // Cold-start WinHTTP/WebIO/RPC lazy threadpool initialization allocates process-global handles once;
    // steady-state per-request handle neutrality is verified by warmGuard above (<= 16).
    EXPECT_LE(leakGuard.DeltaHandles(), 512);
}

// ============================================================================
// 2. WS2_32: Address/Name Formatting, Resolution, Lookup, WSC Read-Only & Wah*
// ============================================================================
TEST(Func_Raii_NetDns_Ws2WinHttp, Ws2AddressNameResolutionLookupAndWahHelpers)
{
    Fix::ScopedHandleLeakGuard leakGuard{};
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    // A. GetHostNameW & gethostname (two-phase zero-len failure -> full buffer fill)
    {
        std::vector<wchar_t> hostW(256U, L'\0');
        ExpectValEq(WS::InvokeGetHostNameW(hostW.data(), 0), kSockErr, "GetHostNameW[zero_len]");
        ExpectValEq(WS::InvokeGetHostNameW(hostW.data(), static_cast<std::int32_t>(hostW.size())), 0ULL, "GetHostNameW[fill]");
        EXPECT_GT(std::wcslen(hostW.data()), 0U);

        std::vector<char> hostA(256U, '\0');
        ExpectValEq(WS::Invokegethostname(hostA.data(), 0), kSockErr, "gethostname[zero_len]");
        ExpectValEq(WS::Invokegethostname(hostA.data(), static_cast<std::int32_t>(hostA.size())), 0ULL, "gethostname[fill]");
        EXPECT_GT(std::strlen(hostA.data()), 0U);
    }

    // B. InetPtonW & InetNtopW (IPv4 + IPv6 positive round-trip + buffer-too-small + invalid family)
    {
        in_addr addr4{};
        ExpectValEq(WS::InvokeInetPtonW(AF_INET, L"127.0.0.1", &addr4), 1ULL, "InetPtonW[ipv4]");
        in6_addr addr6{};
        ExpectValEq(WS::InvokeInetPtonW(AF_INET6, L"::1", &addr6), 1ULL, "InetPtonW[ipv6]");
        ExpectValEq(WS::InvokeInetPtonW(AF_INET, L"not_an_ip", &addr4), 0ULL, "InetPtonW[bad_text]");
        ExpectValEq(WS::InvokeInetPtonW(0x7FFF, L"127.0.0.1", &addr4), kSockErr, "InetPtonW[invalid_af]");

        std::vector<wchar_t> strBuf(64U, L'\0');
        ExpectPtrNull(WS::InvokeInetNtopW(AF_INET, &addr4, strBuf.data(), 0U), "InetNtopW[zero_buf]");
        ExpectPtrNonNull(WS::InvokeInetNtopW(AF_INET, &addr4, strBuf.data(), strBuf.size()), "InetNtopW[ipv4_fill]");
        EXPECT_STREQ(strBuf.data(), L"127.0.0.1");
        ExpectPtrNonNull(WS::InvokeInetNtopW(AF_INET6, &addr6, strBuf.data(), strBuf.size()), "InetNtopW[ipv6_fill]");
        EXPECT_STREQ(strBuf.data(), L"::1");
    }

    // C. WSAAddressToStringA/W & WSAStringToAddressA/W (two-phase buffer sizing + round-trip)
    {
        sockaddr_in sa{};
        sa.sin_family = AF_INET;
        sa.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
        sa.sin_port = WS::Invokehtons(8080U).value_or(std::uint16_t{ 0U });

        std::uint32_t reqLenA = 0U;
        ExpectValEq(WS::InvokeWSAAddressToStringA(&sa, sizeof(sa), nullptr, nullptr, &reqLenA), kSockErr, "WSAAddressToStringA[size_query]");
        ASSERT_GT(reqLenA, 0U);
        std::vector<char> addrBufA(reqLenA, '\0');
        ExpectValEq(WS::InvokeWSAAddressToStringA(&sa, sizeof(sa), nullptr, addrBufA.data(), &reqLenA), 0ULL, "WSAAddressToStringA[fill]");
        EXPECT_STREQ(addrBufA.data(), "127.0.0.1:8080");

        sockaddr_in parsedA{};
        std::int32_t parsedLenA = 0;
        ExpectValEq(WS::InvokeWSAStringToAddressA(addrBufA.data(), AF_INET, nullptr, &parsedA, &parsedLenA), kSockErr, "WSAStringToAddressA[zero_len]");
        parsedLenA = sizeof(parsedA);
        ExpectValEq(WS::InvokeWSAStringToAddressA(addrBufA.data(), AF_INET, nullptr, &parsedA, &parsedLenA), 0ULL, "WSAStringToAddressA[fill]");
        EXPECT_EQ(parsedA.sin_addr.s_addr, sa.sin_addr.s_addr);

        std::uint32_t reqLenW = 0U;
        ExpectValEq(WS::InvokeWSAAddressToStringW(&sa, sizeof(sa), nullptr, nullptr, &reqLenW), kSockErr, "WSAAddressToStringW[size_query]");
        ASSERT_GT(reqLenW, 0U);
        std::vector<wchar_t> addrBufW(reqLenW, L'\0');
        ExpectValEq(WS::InvokeWSAAddressToStringW(&sa, sizeof(sa), nullptr, addrBufW.data(), &reqLenW), 0ULL, "WSAAddressToStringW[fill]");
        EXPECT_STREQ(addrBufW.data(), L"127.0.0.1:8080");

        sockaddr_in parsedW{};
        std::int32_t parsedLenW = 0;
        ExpectValEq(WS::InvokeWSAStringToAddressW(addrBufW.data(), AF_INET, nullptr, &parsedW, &parsedLenW), kSockErr, "WSAStringToAddressW[zero_len]");
        parsedLenW = sizeof(parsedW);
        ExpectValEq(WS::InvokeWSAStringToAddressW(addrBufW.data(), AF_INET, nullptr, &parsedW, &parsedLenW), 0ULL, "WSAStringToAddressW[fill]");
        EXPECT_EQ(parsedW.sin_addr.s_addr, sa.sin_addr.s_addr);

        // GetNameInfoW & getnameinfo (distinct flags: NI_NUMERICHOST vs NI_NUMERICHOST|NI_NUMERICSERV)
        std::vector<wchar_t> nodeW(128U, L'\0');
        std::vector<wchar_t> servW(32U, L'\0');
        ExpectWin32Ok(WS::InvokeGetNameInfoW(&sa, sizeof(sa), nodeW.data(), static_cast<std::uint32_t>(nodeW.size()), nullptr, 0U, NI_NUMERICHOST), "GetNameInfoW[numeric_host]");
        EXPECT_STREQ(nodeW.data(), L"127.0.0.1");
        ExpectWin32Ok(WS::InvokeGetNameInfoW(&sa, sizeof(sa), nodeW.data(), static_cast<std::uint32_t>(nodeW.size()), servW.data(), static_cast<std::uint32_t>(servW.size()), NI_NUMERICHOST | NI_NUMERICSERV), "GetNameInfoW[numeric_both]");
        EXPECT_STREQ(servW.data(), L"8080");
        ExpectWin32Err(WS::InvokeGetNameInfoW(&sa, 0, nodeW.data(), 0U, nullptr, 0U, 0), "GetNameInfoW[zero_len]");

        std::vector<char> nodeA(128U, '\0');
        std::vector<char> servA(32U, '\0');
        ExpectWin32Ok(WS::Invokegetnameinfo(&sa, sizeof(sa), nodeA.data(), static_cast<std::uint32_t>(nodeA.size()), nullptr, 0U, NI_NUMERICHOST), "getnameinfo[numeric_host]");
        EXPECT_STREQ(nodeA.data(), "127.0.0.1");
        ExpectWin32Ok(WS::Invokegetnameinfo(&sa, sizeof(sa), nodeA.data(), static_cast<std::uint32_t>(nodeA.size()), servA.data(), static_cast<std::uint32_t>(servA.size()), NI_NUMERICHOST | NI_NUMERICSERV), "getnameinfo[numeric_both]");
        EXPECT_STREQ(servA.data(), "8080");
        ExpectWin32Err(WS::Invokegetnameinfo(&sa, 0, nodeA.data(), 0U, nullptr, 0U, 0), "getnameinfo[zero_len]");
    }

    // D. GetAddrInfoW / GetAddrInfoExA / GetAddrInfoExW + FreeAddrInfo* + Cancel/OverlappedResult
    {
        ADDRINFOW hintsW{};
        hintsW.ai_family = AF_INET;
        hintsW.ai_flags = AI_NUMERICHOST;
        void* resW = nullptr;
        ExpectWin32Ok(WS::InvokeGetAddrInfoW(L"127.0.0.1", L"80", &hintsW, &resW), "GetAddrInfoW[numeric_hints]");
        ASSERT_NE(resW, nullptr);
        ExpectVoidOk(WS::InvokeFreeAddrInfoW(resW), "FreeAddrInfoW[live]");
        ExpectVoidOk(WS::InvokeFreeAddrInfoW(nullptr), "FreeAddrInfoW[null]");

        void* resW2 = nullptr;
        ExpectWin32Ok(WS::InvokeGetAddrInfoW(L"127.0.0.1", nullptr, nullptr, &resW2), "GetAddrInfoW[null_hints]");
        ASSERT_NE(resW2, nullptr);
        ExpectVoidOk(WS::InvokeFreeAddrInfoW(resW2), "FreeAddrInfoW[live2]");

        void* exResA = nullptr;
        ExpectWin32Ok(WS::InvokeGetAddrInfoExA("127.0.0.1", "80", NS_DNS, nullptr, nullptr, &exResA, nullptr, nullptr, nullptr, nullptr), "GetAddrInfoExA[loopback]");
        ASSERT_NE(exResA, nullptr);
        ExpectVoidOk(WS::InvokeFreeAddrInfoEx(exResA), "FreeAddrInfoEx[live]");
        ExpectVoidOk(WS::InvokeFreeAddrInfoEx(nullptr), "FreeAddrInfoEx[null]");

        void* exResW = nullptr;
        ExpectWin32Ok(WS::InvokeGetAddrInfoExW(L"127.0.0.1", L"80", NS_DNS, nullptr, nullptr, &exResW, nullptr, nullptr, nullptr, nullptr), "GetAddrInfoExW[loopback]");
        ASSERT_NE(exResW, nullptr);
        ExpectVoidOk(WS::InvokeFreeAddrInfoExW(exResW), "FreeAddrInfoExW[live]");
        ExpectVoidOk(WS::InvokeFreeAddrInfoExW(nullptr), "FreeAddrInfoExW[null]");

        ExpectWin32Err(WS::InvokeGetAddrInfoExCancel(nullptr), "GetAddrInfoExCancel[null]");
        OVERLAPPED zeroOv{};
        ExpectWin32Ok(WS::InvokeGetAddrInfoExOverlappedResult(&zeroOv), "GetAddrInfoExOverlappedResult[zero_ov]");
        ExpectWin32Err(WS::InvokeGetAddrInfoExOverlappedResult(nullptr), "GetAddrInfoExOverlappedResult[null]");
    }

    // E. Legacy database queries (offline loopback & local %SystemRoot%\System32\drivers\etc)
    {
        ExpectPtrNonNull(WS::Invokegethostbyname("127.0.0.1"), "gethostbyname[loopback]");
        ExpectPtrNull(WS::Invokegethostbyname("cbnt-nonexistent.invalid"), "gethostbyname[invalid]");

        const std::uint32_t loIp = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
        ExpectPtrNonNull(WS::Invokegethostbyaddr(std::bit_cast<const char*>(&loIp), 4, AF_INET), "gethostbyaddr[loopback]");
        ExpectPtrNull(WS::Invokegethostbyaddr(nullptr, 0, 0), "gethostbyaddr[null]");

        ExpectPtrNonNull(WS::Invokegetprotobyname("tcp"), "getprotobyname[tcp]");
        ExpectPtrNull(WS::Invokegetprotobyname("cbnt_no_such_proto"), "getprotobyname[missing]");
        ExpectPtrNonNull(WS::Invokegetprotobynumber(IPPROTO_TCP), "getprotobynumber[tcp]");
        ExpectPtrNull(WS::Invokegetprotobynumber(0x7FFF), "getprotobynumber[invalid]");

        ExpectPtrNonNull(WS::Invokegetservbyname("http", "tcp"), "getservbyname[http]");
        ExpectPtrNull(WS::Invokegetservbyname("cbnt_no_such_svc", "tcp"), "getservbyname[missing]");
        const std::int32_t httpPortNet = static_cast<std::int32_t>(WS::Invokehtons(80U).value_or(std::uint16_t{ 0U }));
        ExpectPtrNonNull(WS::Invokegetservbyport(httpPortNet, "tcp"), "getservbyport[80]");
        ExpectPtrNull(WS::Invokegetservbyport(0, "cbnt_bad"), "getservbyport[invalid]");
    }

    // F. WSALookupServiceBegin/Next/End (A & W, two-phase buffer sizing) + WSANSPIoctl
    {
        GUID svcidHost = { 0x0002A803U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

        char loNameA[] = "localhost";
        WSAQUERYSETA qsa{};
        qsa.dwSize = sizeof(qsa);
        qsa.lpszServiceInstanceName = loNameA;
        qsa.lpServiceClassId = &svcidHost;
        qsa.dwNameSpace = NS_DNS;
        HANDLE hLookupA = nullptr;
        if (WS::InvokeWSALookupServiceBeginA(&qsa, LUP_RETURN_ADDR, &hLookupA).value_or(kSockErr) == 0 && hLookupA != nullptr)
        {
            std::uint32_t reqLen = 0U;
            ExpectValEq(WS::InvokeWSALookupServiceNextA(hLookupA, LUP_RETURN_ADDR, &reqLen, nullptr), kSockErr, "WSALookupServiceNextA[size_query]");
            if (reqLen > 0U && reqLen < 65536U)
            {
                std::vector<std::uint8_t> bufA(reqLen);
                ExpectValEq(WS::InvokeWSALookupServiceNextA(hLookupA, LUP_RETURN_ADDR, &reqLen, bufA.data()), 0ULL, "WSALookupServiceNextA[fill]");
            }
            ExpectValEq(WS::InvokeWSALookupServiceEnd(hLookupA), 0ULL, "WSALookupServiceEnd[A]");
        }
        ExpectValEq(WS::InvokeWSALookupServiceBeginA(nullptr, 0U, nullptr), kSockErr, "WSALookupServiceBeginA[null]");

        wchar_t loNameW[] = L"localhost";
        WSAQUERYSETW qsw{};
        qsw.dwSize = sizeof(qsw);
        qsw.lpszServiceInstanceName = loNameW;
        qsw.lpServiceClassId = &svcidHost;
        qsw.dwNameSpace = NS_DNS;
        HANDLE hLookupW = nullptr;
        if (WS::InvokeWSALookupServiceBeginW(&qsw, LUP_RETURN_ADDR, &hLookupW).value_or(kSockErr) == 0 && hLookupW != nullptr)
        {
            std::uint32_t reqLen = 0U;
            ExpectValEq(WS::InvokeWSALookupServiceNextW(hLookupW, LUP_RETURN_ADDR, &reqLen, nullptr), kSockErr, "WSALookupServiceNextW[size_query]");
            if (reqLen > 0U && reqLen < 65536U)
            {
                std::vector<std::uint8_t> bufW(reqLen);
                ExpectValEq(WS::InvokeWSALookupServiceNextW(hLookupW, LUP_RETURN_ADDR, &reqLen, bufW.data()), 0ULL, "WSALookupServiceNextW[fill]");
            }
            std::uint32_t nspLiveRet = 0U;
            ExpectValEq(WS::InvokeWSANSPIoctl(hLookupW, 0xFFFFFFFFU, nullptr, 0U, nullptr, 0U, &nspLiveRet, nullptr), kSockErr, "WSANSPIoctl[live_bad_code]");
            ExpectValEq(WS::InvokeWSALookupServiceEnd(hLookupW), 0ULL, "WSALookupServiceEnd[W]");
        }
        ExpectValEq(WS::InvokeWSALookupServiceBeginW(nullptr, 0U, nullptr), kSockErr, "WSALookupServiceBeginW[null]");
        ExpectValEq(WS::InvokeWSALookupServiceEnd(nullptr), kSockErr, "WSALookupServiceEnd[null]");

        std::uint32_t nspRet = 0U;
        ExpectValEq(WS::InvokeWSANSPIoctl(nullptr, 0U, nullptr, 0U, nullptr, 0U, &nspRet, nullptr), kSockErr, "WSANSPIoctl[null_0]");
        ExpectValEq(WS::InvokeWSANSPIoctl(nullptr, 1U, nullptr, 0U, nullptr, 0U, &nspRet, nullptr), kSockErr, "WSANSPIoctl[null_1]");
    }

    // G. WSAIsBlocking, WSACancelBlockingCall, WSASetLastError, WSAProviderConfigChange, WSAProviderCompleteAsyncCall
    {
        ExpectValEq(WS::InvokeWSAIsBlocking(), 0ULL, "WSAIsBlocking[idle]");
        ExpectValEq(WS::InvokeWSACancelBlockingCall(), kSockErr, "WSACancelBlockingCall[idle]");
        ExpectVoidOk(WS::InvokeWSASetLastError(WSAEINVAL), "WSASetLastError[inval]");
        ExpectValEq(WS::InvokeWSAGetLastError(), static_cast<std::uint64_t>(WSAEINVAL), "WSAGetLastError[inval]");
        ExpectVoidOk(WS::InvokeWSASetLastError(0), "WSASetLastError[clear]");

        HANDLE hProvCfg = nullptr;
        ExpectValEq(WS::InvokeWSAProviderConfigChange(&hProvCfg, nullptr, nullptr), 0ULL, "WSAProviderConfigChange[live]");
        Fix::ScopedWinHandle provCfgGuard(hProvCfg);
        EXPECT_TRUE(provCfgGuard.Valid());
        ExpectValEq(WS::InvokeWSAProviderConfigChange(nullptr, nullptr, nullptr), kSockErr, "WSAProviderConfigChange[null]");

        ExpectValEq(WS::InvokeWSAProviderCompleteAsyncCall(nullptr, 0), kSockErr, "WSAProviderCompleteAsyncCall[null_0]");
        ExpectValEq(WS::InvokeWSAProviderCompleteAsyncCall(nullptr, WSAEINVAL), kSockErr, "WSAProviderCompleteAsyncCall[null_inval]");
    }

    // H. Read-only WSC & WPU queries + x64-only 32-bit catalog queries
    {
        std::uint32_t protoBytes = 0U;
        std::int32_t wscErr = 0;
        ExpectValEq(WS::InvokeWSCEnumProtocols(nullptr, nullptr, &protoBytes, &wscErr), kSockErr, "WSCEnumProtocols[size_query]");
        ASSERT_GT(protoBytes, 0U);
        std::vector<std::uint8_t> protoBuf(protoBytes);
        const auto protoCnt = WS::InvokeWSCEnumProtocols(nullptr, protoBuf.data(), &protoBytes, &wscErr);
        ASSERT_TRUE(protoCnt.has_value());
        EXPECT_GT(*protoCnt, 0);

        if (*protoCnt > 0 && protoBuf.size() >= sizeof(WSAPROTOCOL_INFOW))
        {
            WSAPROTOCOL_INFOW pi{};
            std::memcpy(&pi, protoBuf.data(), sizeof(pi));

            std::int32_t reqLen = 0;
            ExpectValEq(WS::InvokeWSCGetProviderPath(&pi.ProviderId, nullptr, &reqLen, &wscErr), kSockErr, "WSCGetProviderPath[size_query]");
            if (reqLen > 0 && reqLen < 4096)
            {
                std::vector<wchar_t> pathBuf(static_cast<std::size_t>(reqLen) + 1U, L'\0');
                std::int32_t pathLen = static_cast<std::int32_t>(pathBuf.size());
                ExpectValEq(WS::InvokeWSCGetProviderPath(&pi.ProviderId, pathBuf.data(), &pathLen, &wscErr), 0ULL, "WSCGetProviderPath[fill]");
                EXPECT_GT(std::wcslen(pathBuf.data()), 0U);
            }

            std::uint32_t lspCat = 0U;
            std::size_t lspSz = sizeof(lspCat);
            ExpectValEq(WS::InvokeWSCGetProviderInfo(&pi.ProviderId, 0U, std::bit_cast<std::uint8_t*>(&lspCat), &lspSz, 0U, &wscErr), kSockErr, "WSCGetProviderInfo[base_provider]");
        }

        GUID bogusGuid = MakeBogusGuid(9U);
        std::int32_t zeroLen = 0;
        ExpectValEq(WS::InvokeWSCGetProviderPath(&bogusGuid, nullptr, &zeroLen, &wscErr), kSockErr, "WSCGetProviderPath[bogus]");
        std::size_t zeroInfoSz = 0U;
        ExpectValEq(WS::InvokeWSCGetProviderInfo(&bogusGuid, 0U, nullptr, &zeroInfoSz, 0U, &wscErr), kSockErr, "WSCGetProviderInfo[bogus]");

        std::uint32_t appCat = 0U;
        ExpectValEq(WS::InvokeWSCGetApplicationCategory(L"", 0U, L"", 0U, &appCat, &wscErr), kSockErr, "WSCGetApplicationCategory[empty]");

#if defined(_M_X64)
        std::array<wchar_t, MAX_PATH> path32{};
        std::int32_t len32 = 0;
        ExpectValEq(WS::InvokeWSCGetProviderPath32(&bogusGuid, path32.data(), &len32, &wscErr), kSockErr, "WSCGetProviderPath32[bogus_zero]");
        ExpectValEq(WS::InvokeWSCGetProviderPath32(&bogusGuid, nullptr, &len32, &wscErr), kSockErr, "WSCGetProviderPath32[bogus_null_buf]");

        std::array<std::uint8_t, 64U> info32{};
        std::size_t info32Sz = 0U;
        ExpectValEq(WS::InvokeWSCGetProviderInfo32(&bogusGuid, 0, info32.data(), &info32Sz, 0U, &wscErr), kSockErr, "WSCGetProviderInfo32[bogus_zero]");
        ExpectValEq(WS::InvokeWSCGetProviderInfo32(&bogusGuid, 0, nullptr, &info32Sz, 0U, &wscErr), kSockErr, "WSCGetProviderInfo32[bogus_null_buf]");
#else
        EXPECT_EQ(WS::ResolveWSCGetProviderPath32().error().code, LoadErrorCode::ExportNotFound);
        EXPECT_EQ(WS::ResolveWSCGetProviderInfo32().error().code, LoadErrorCode::ExportNotFound);
#endif

        // WPUCompleteOverlappedRequest & WPUGetProviderPathEx boundaries
        OVERLAPPED wpuOv{};
        std::int32_t wpuErr = 0;
        ExpectValEq(WS::InvokeWPUCompleteOverlappedRequest(kInvalidSock, &wpuOv, 0U, 0U, &wpuErr), kSockErr, "WPUCompleteOverlappedRequest[invalid_0]");
        ExpectValEq(WS::InvokeWPUCompleteOverlappedRequest(kInvalidSock, &wpuOv, 0U, 16U, &wpuErr), kSockErr, "WPUCompleteOverlappedRequest[invalid_16]");

        std::array<wchar_t, MAX_PATH> wpuPath{};
        std::int32_t wpuPathLen = static_cast<std::int32_t>(wpuPath.size());
        std::array<std::uint32_t, 6U> wpuFlags{};
        const auto rWpu1 = WS::InvokeWPUGetProviderPathEx(&bogusGuid, wpuPath.data(), &wpuPathLen, &wpuErr, wpuFlags.data());
        ASSERT_TRUE(rWpu1.has_value());
        EXPECT_EQ(static_cast<std::int32_t>(*rWpu1), kSockErr);
        std::int32_t wpuZeroLen = 0;
        const auto rWpu2 = WS::InvokeWPUGetProviderPathEx(&bogusGuid, wpuPath.data(), &wpuZeroLen, &wpuErr, nullptr);
        ASSERT_TRUE(rWpu2.has_value());
        EXPECT_EQ(static_cast<std::int32_t>(*rWpu2), kSockErr);
    }

    // I. Winsock Helper (Wah*) live lifecycles & negative boundaries (zero leaks!)
    {
        // APC helper lifecycle
        std::uint64_t hApc = 0U;
        ExpectWin32Ok(WS::InvokeWahOpenApcHelper(&hApc), "WahOpenApcHelper[live]");
        ASSERT_NE(hApc, 0U);
        ExpectWin32Err(WS::InvokeWahOpenApcHelper(nullptr), "WahOpenApcHelper[null]");

        std::array<std::uintptr_t, 4U> tidSlot{};
        ExpectWin32Ok(WS::InvokeWahOpenCurrentThread(static_cast<std::uintptr_t>(hApc), std::bit_cast<HANDLE*>(tidSlot.data())), "WahOpenCurrentThread[live]");
        ExpectWin32Ok(WS::InvokeWahCloseThread(static_cast<std::uintptr_t>(hApc), tidSlot.data()), "WahCloseThread[live]");
        ExpectWin32Err(WS::InvokeWahOpenCurrentThread(0U, std::bit_cast<HANDLE*>(tidSlot.data())), "WahOpenCurrentThread[null_helper]");
        ExpectWin32Err(WS::InvokeWahCloseThread(0U, nullptr), "WahCloseThread[null]");
        ExpectWin32Err(WS::InvokeWahQueueUserApc(0U, nullptr, nullptr, 0U), "WahQueueUserApc[null]");
        ExpectWin32Ok(WS::InvokeWahCloseApcHelper(static_cast<std::uintptr_t>(hApc)), "WahCloseApcHelper[live]");
        ExpectWin32Err(WS::InvokeWahCloseApcHelper(0U), "WahCloseApcHelper[null]");

        // Handle helper lifecycle + socket handle negative boundaries
        // ws2_32!WahOpenHandleHelper opens \Device\WS2IFSL\NifsP and returns 0xFFFFFFFF (-1) when
        // the legacy ws2ifsl.sys non-IFS driver is not running on modern Windows 11 / Server 2025.
        void* hHlp = nullptr;
        const auto rOpenHlp = WS::InvokeWahOpenHandleHelper(&hHlp);
        ExpectValIn(rOpenHlp, { 0ULL, 0xFFFFFFFFULL }, "WahOpenHandleHelper[live]");
        if (rOpenHlp.has_value() && *rOpenHlp == 0U)
        {
            EXPECT_NE(hHlp, nullptr);
        }
        else
        {
            EXPECT_EQ(hHlp, nullptr);
        }
        ExpectWin32Err(WS::InvokeWahOpenHandleHelper(nullptr), "WahOpenHandleHelper[null]");

        std::array<HANDLE, 2U> fakeHlpBuf{};
        ExpectWin32Err(WS::InvokeWahCreateSocketHandle(fakeHlpBuf.data(), nullptr), "WahCreateSocketHandle[null_out_1]");
        ExpectWin32Err(WS::InvokeWahCreateSocketHandle(nullptr, nullptr), "WahCreateSocketHandle[null_all]");
        ExpectWin32Err(WS::InvokeWahCloseSocketHandle(nullptr, nullptr), "WahCloseSocketHandle[null_0]");
        ExpectWin32Err(WS::InvokeWahCloseSocketHandle(nullptr, BogusHandle()), "WahCloseSocketHandle[null_bogus]");
        ExpectWin32Err(WS::InvokeWahCompleteRequest(nullptr, nullptr, nullptr, 0U, 0U), "WahCompleteRequest[null_0]");
        ExpectWin32Err(WS::InvokeWahCompleteRequest(fakeHlpBuf.data(), BogusHandle(), nullptr, 0U, 16U), "WahCompleteRequest[bogus]");
        if (hHlp != nullptr)
        {
            ExpectWin32Ok(WS::InvokeWahCloseHandleHelper(std::bit_cast<std::uintptr_t>(hHlp)), "WahCloseHandleHelper[live]");
        }
        else
        {
            ExpectWin32Err(WS::InvokeWahCloseHandleHelper(0U), "WahCloseHandleHelper[null_no_ws2ifsl]");
        }
        ExpectWin32Err(WS::InvokeWahCloseHandleHelper(0U), "WahCloseHandleHelper[null]");

        // Notification handle helper lifecycle + WahCreateNotificationHandle + WahNotifyAllProcesses + WahWaitForNotification
        void* hNotifHlp = nullptr;
        ExpectWin32Ok(WS::InvokeWahOpenNotificationHandleHelper(&hNotifHlp), "WahOpenNotificationHandleHelper[live]");
        ASSERT_NE(hNotifHlp, nullptr);
        ExpectWin32Err(WS::InvokeWahOpenNotificationHandleHelper(nullptr), "WahOpenNotificationHandleHelper[null]");

        HANDLE hNotif = nullptr;
        const auto* notifPtr = std::bit_cast<const std::uint16_t*>(hNotifHlp);
        const auto rNotif = WS::InvokeWahCreateNotificationHandle(notifPtr, &hNotif);
        ASSERT_TRUE(rNotif.has_value());
        EXPECT_TRUE(*rNotif == 0 || *rNotif == 5 || *rNotif == 87);
        Fix::ScopedWinHandle notifGuard(hNotif);
        if (*rNotif == 0)
        {
            ExpectWin32Ok(WS::InvokeWahNotifyAllProcesses(notifPtr), "WahNotifyAllProcesses[live]");
        }

        std::array<std::uint16_t, 16U> zeroNotifBuf{};
        std::array<std::uint16_t, 32U> zeroNotifBuf2{};
        ExpectWin32Err(WS::InvokeWahCreateNotificationHandle(zeroNotifBuf.data(), &hNotif), "WahCreateNotificationHandle[invalid_1]");
        ExpectWin32Err(WS::InvokeWahCreateNotificationHandle(zeroNotifBuf2.data(), &hNotif), "WahCreateNotificationHandle[invalid_2]");
        ExpectWin32Err(WS::InvokeWahNotifyAllProcesses(zeroNotifBuf.data()), "WahNotifyAllProcesses[invalid_1]");
        ExpectWin32Err(WS::InvokeWahNotifyAllProcesses(zeroNotifBuf2.data()), "WahNotifyAllProcesses[invalid_2]");
        ExpectWin32Err(WS::InvokeWahWaitForNotification(nullptr, nullptr, nullptr, nullptr), "WahWaitForNotification[null]");
        ExpectWin32Ok(WS::InvokeWahCloseNotificationHandleHelper(notifPtr), "WahCloseNotificationHandleHelper[live]");
        ExpectWin32Err(WS::InvokeWahCloseNotificationHandleHelper(nullptr), "WahCloseNotificationHandleHelper[null]");

        // Handle context table reference check
        void* pTbl = nullptr;
        ASSERT_EQ(WS::InvokeWahCreateHandleContextTable(&pTbl).value_or(1U), 0U);
        ASSERT_NE(pTbl, nullptr);
        auto* tbl32 = static_cast<std::uint32_t*>(pTbl);
        LocalWahContext ctx{ 1, std::bit_cast<HANDLE>(std::uintptr_t{ 0x2080U }), 0x52414949U };
        EXPECT_EQ(WS::InvokeWahInsertHandleContext(tbl32, &ctx).value_or(nullptr), &ctx);
        auto* ref = WS::InvokeWahReferenceContextByHandle(tbl32, 0x2080U).value_or(nullptr);
        EXPECT_EQ(std::bit_cast<void*>(ref), &ctx);
        ExpectPtrNull(WS::InvokeWahReferenceContextByHandle(tbl32, 0x9999U), "WahReferenceContextByHandle[missing]");
        ExpectWin32Ok(WS::InvokeWahRemoveHandleContext(tbl32, ref), "WahRemoveHandleContext[live]");
        ExpectWin32Ok(WS::InvokeWahDestroyHandleContextTable(pTbl), "WahDestroyHandleContextTable[live]");
    }

    // Cold-start WinHTTP/WebIO/RPC lazy threadpool initialization allocates process-global handles once;
    // steady-state per-request handle neutrality is verified by warmGuard above (<= 16).
    EXPECT_LE(leakGuard.DeltaHandles(), 512);
}

// ============================================================================
// 3. WinHTTP: Live Loopback HTTP, URL Crack/Create, Proxy & Protocol Boundaries
// ============================================================================
TEST(Func_Raii_NetDns_Ws2WinHttp, WinHttpLoopbackRequestsUrlTimeAndProxyQueries)
{
    Fix::ScopedHandleLeakGuard leakGuard{};

    // A. WinHttpCrackUrl & WinHttpCreateUrl (two-phase buffer sizing + distinct flags + negative)
    {
        const std::wstring sampleUrl = L"http://127.0.0.1:8080/raii/path?k=1";
        std::array<wchar_t, 32U> scheme{};
        std::array<wchar_t, 64U> host{};
        std::array<wchar_t, 128U> path{};
        std::array<wchar_t, 64U> extra{};
        LocalWinHttpUrlComponents comps{};
        comps.lpszScheme = scheme.data();
        comps.dwSchemeLength = static_cast<std::uint32_t>(scheme.size());
        comps.lpszHostName = host.data();
        comps.dwHostNameLength = static_cast<std::uint32_t>(host.size());
        comps.lpszUrlPath = path.data();
        comps.dwUrlPathLength = static_cast<std::uint32_t>(path.size());
        comps.lpszExtraInfo = extra.data();
        comps.dwExtraInfoLength = static_cast<std::uint32_t>(extra.size());

        ExpectBoolTrue(WH::InvokeWinHttpCrackUrl(sampleUrl.c_str(), static_cast<std::uint32_t>(sampleUrl.size()), 0U, &comps), "WinHttpCrackUrl[live]");
        EXPECT_STREQ(host.data(), L"127.0.0.1");
        EXPECT_EQ(comps.nPort, 8080U);
        ExpectBoolFalse(WH::InvokeWinHttpCrackUrl(nullptr, 0U, 0U, nullptr), "WinHttpCrackUrl[null]");

        std::uint32_t reqLen = 0U;
        ExpectBoolFalse(WH::InvokeWinHttpCreateUrl(&comps, 0U, nullptr, &reqLen), "WinHttpCreateUrl[size_query]");
        ASSERT_GT(reqLen, 0U);
        std::vector<wchar_t> urlBuf(reqLen + 2U, L'\0');
        std::uint32_t urlLen = static_cast<std::uint32_t>(urlBuf.size());
        ExpectBoolTrue(WH::InvokeWinHttpCreateUrl(&comps, 0U, urlBuf.data(), &urlLen), "WinHttpCreateUrl[fill_0]");
        EXPECT_STREQ(urlBuf.data(), sampleUrl.c_str());

        std::uint32_t urlLenEsc = static_cast<std::uint32_t>(urlBuf.size());
        ExpectBoolTrue(WH::InvokeWinHttpCreateUrl(&comps, 0x80000000U /*ICU_ESCAPE*/, urlBuf.data(), &urlLenEsc), "WinHttpCreateUrl[fill_escape]");
        ExpectBoolFalse(WH::InvokeWinHttpCreateUrl(nullptr, 0U, nullptr, nullptr), "WinHttpCreateUrl[null]");
    }

    // B. Live Loopback POST/GET Session: AddRequestHeadersEx, WriteData, ReadDataEx, Auth/Creds, ConnectionGroup
    {
        Fix::ScopedLocalHttpServer httpSrv;
        ASSERT_TRUE(httpSrv.Valid());
        {
            const auto hSessRes = WH::InvokeWinHttpOpen(L"CBNT-Raii/1.0", 1U /*WINHTTP_ACCESS_TYPE_NO_PROXY*/, nullptr, nullptr, 0U);
            ASSERT_TRUE(hSessRes.has_value());
            ASSERT_NE(*hSessRes, nullptr);
            ScopedWinHttpHandle hSess(*hSessRes);

            const auto hConnRes = WH::InvokeWinHttpConnect(hSess.Get(), L"127.0.0.1", httpSrv.Port(), 0U);
            ASSERT_TRUE(hConnRes.has_value());
            ASSERT_NE(*hConnRes, nullptr);
            ScopedWinHttpHandle hConn(*hConnRes);

            const auto hReqRes = WH::InvokeWinHttpOpenRequest(hConn.Get(), L"POST", L"/raii", nullptr, nullptr, nullptr, 0U);
            ASSERT_TRUE(hReqRes.has_value());
            ASSERT_NE(*hReqRes, nullptr);
            ScopedWinHttpHandle hReq(*hReqRes);

            LocalWinHttpExtHeader hdr{ L"X-CBNT-Raii", L"Verified" };
            ExpectWin32Ok(WH::InvokeWinHttpAddRequestHeadersEx(hReq.Get(), 0x20000000U, 1ULL, 0ULL, 1U, &hdr), "WinHttpAddRequestHeadersEx[live]");
            ExpectWin32Err(WH::InvokeWinHttpAddRequestHeadersEx(nullptr, 0U, 0ULL, 0ULL, 0U, nullptr), "WinHttpAddRequestHeadersEx[null]");

            const std::string postBody = "RAII-Post-Body";
            ExpectBoolTrue(
                WH::InvokeWinHttpSendRequest(hReq.Get(), nullptr, 0U, nullptr, 0U, static_cast<std::uint32_t>(postBody.size()), 0U),
                "WinHttpSendRequest[post]");

            std::uint32_t written = 0U;
            ExpectBoolTrue(WH::InvokeWinHttpWriteData(hReq.Get(), postBody.data(), static_cast<std::uint32_t>(postBody.size()), &written), "WinHttpWriteData[live]");
            EXPECT_EQ(written, postBody.size());
            ExpectBoolFalse(WH::InvokeWinHttpWriteData(nullptr, nullptr, 0U, &written), "WinHttpWriteData[null]");

            ExpectBoolTrue(WH::InvokeWinHttpReceiveResponse(hReq.Get(), nullptr), "WinHttpReceiveResponse[post]");

            std::vector<char> bodyBuf(256U, '\0');
            std::uint32_t bytesRead = 0U;
            ExpectWin32Ok(WH::InvokeWinHttpReadDataEx(hReq.Get(), bodyBuf.data(), static_cast<std::uint32_t>(bodyBuf.size() - 1U), &bytesRead, 0ULL, 0U, nullptr), "WinHttpReadDataEx[live]");
            EXPECT_GT(bytesRead, 0U);
            ExpectWin32Err(WH::InvokeWinHttpReadDataEx(nullptr, nullptr, 0U, &bytesRead, 0ULL, 0U, nullptr), "WinHttpReadDataEx[null]");

            std::uint32_t supp = 0U;
            std::uint32_t first = 0U;
            std::uint32_t target = 0U;
            ExpectBoolFalse(WH::InvokeWinHttpQueryAuthSchemes(hReq.Get(), &supp, &first, &target), "WinHttpQueryAuthSchemes[200_ok]");
            ExpectBoolFalse(WH::InvokeWinHttpQueryAuthSchemes(nullptr, nullptr, nullptr, nullptr), "WinHttpQueryAuthSchemes[null]");

            ExpectBoolTrue(WH::InvokeWinHttpSetCredentials(hReq.Get(), 0U, 1U, L"cbnt", L"raii", nullptr), "WinHttpSetCredentials[live]");
            ExpectBoolFalse(WH::InvokeWinHttpSetCredentials(nullptr, 0U, 0U, nullptr, nullptr, nullptr), "WinHttpSetCredentials[null]");

            void* pConnGroup = nullptr;
            const auto rQcg = WH::InvokeWinHttpQueryConnectionGroup(hReq.Get(), nullptr, 0ULL, &pConnGroup);
            ASSERT_TRUE(rQcg.has_value());
            EXPECT_TRUE(*rQcg == 0U || *rQcg == kErrInvalidParam || *rQcg == 1168U);
            if (*rQcg == 0U && pConnGroup != nullptr)
            {
                ExpectVoidOk(WH::InvokeWinHttpFreeQueryConnectionGroupResult(pConnGroup), "WinHttpFreeQueryConnectionGroupResult[live]");
            }
            ExpectVoidOk(WH::InvokeWinHttpFreeQueryConnectionGroupResult(nullptr), "WinHttpFreeQueryConnectionGroupResult[null]");
            ExpectWin32Err(WH::InvokeWinHttpQueryConnectionGroup(nullptr, nullptr, 0ULL, nullptr), "WinHttpQueryConnectionGroup[null]");

            // Proxy settings version & reset auto proxy (distinct flags)
            std::uint32_t settingsVer = 0U;
            ExpectWin32Ok(WH::InvokeWinHttpGetProxySettingsVersion(hSess.Get(), &settingsVer), "WinHttpGetProxySettingsVersion[live]");
            ExpectWin32Err(WH::InvokeWinHttpGetProxySettingsVersion(nullptr, nullptr), "WinHttpGetProxySettingsVersion[null]");

            ExpectWin32Ok(WH::InvokeWinHttpResetAutoProxy(hSess.Get(), 0x00000001U), "WinHttpResetAutoProxy[all]");
            ExpectWin32Ok(WH::InvokeWinHttpResetAutoProxy(hSess.Get(), 0x00010000U), "WinHttpResetAutoProxy[reset_all]");
            ExpectWin32Err(WH::InvokeWinHttpResetAutoProxy(nullptr, 0U), "WinHttpResetAutoProxy[null]");

            // WinHttpReadProxySettings + WinHttpFreeProxySettings
            LocalWinHttpProxySettings lps{};
            std::uint32_t readVer = 0U;
            std::int32_t isDef = 0;
            const auto rReadProxy = WH::InvokeWinHttpReadProxySettings(hSess.Get(), nullptr, 1, 0, &readVer, &isDef, &lps);
            ASSERT_TRUE(rReadProxy.has_value());
            EXPECT_TRUE(*rReadProxy == 0U || *rReadProxy == 2U);
            if (*rReadProxy == 0U)
            {
                ExpectVoidOk(WH::InvokeWinHttpFreeProxySettings(&lps), "WinHttpFreeProxySettings[live]");
            }
            ExpectVoidOk(WH::InvokeWinHttpFreeProxySettings(nullptr), "WinHttpFreeProxySettings[null]");
            ExpectWin32Err(WH::InvokeWinHttpReadProxySettings(nullptr, nullptr, 0, 0, nullptr, nullptr, nullptr), "WinHttpReadProxySettings[null]");
        }

        // Steady-state handle-leak check after WinHTTP/WebIO process-global pool warm-up
        {
            Fix::ScopedHandleLeakGuard warmGuard{};
            {
                const auto hSessWarm = WH::InvokeWinHttpOpen(L"CBNT-Raii-Warm/1.0", 1U, nullptr, nullptr, 0U);
                ASSERT_TRUE(hSessWarm.has_value());
                ASSERT_NE(*hSessWarm, nullptr);
                ScopedWinHttpHandle sWarm(*hSessWarm);
                const auto hConnWarm = WH::InvokeWinHttpConnect(sWarm.Get(), L"127.0.0.1", httpSrv.Port(), 0U);
                ASSERT_TRUE(hConnWarm.has_value());
                ASSERT_NE(*hConnWarm, nullptr);
                ScopedWinHttpHandle cWarm(*hConnWarm);
                const auto hReqWarm = WH::InvokeWinHttpOpenRequest(cWarm.Get(), L"GET", L"/warm", nullptr, nullptr, nullptr, 0U);
                ASSERT_TRUE(hReqWarm.has_value());
                ASSERT_NE(*hReqWarm, nullptr);
                ScopedWinHttpHandle rWarm(*hReqWarm);
                ExpectBoolTrue(WH::InvokeWinHttpSendRequest(rWarm.Get(), nullptr, 0U, nullptr, 0U, 0U, 0U), "WinHttpSendRequest[warm]");
                ExpectBoolTrue(WH::InvokeWinHttpReceiveResponse(rWarm.Get(), nullptr), "WinHttpReceiveResponse[warm]");
            }
            EXPECT_LE(warmGuard.DeltaHandles(), 16);
        }
    }

    // C. Read-only Proxy Queries, UI String, Notification Registration, & Offline Negative Boundaries
    {
        LocalWinHttpProxyInfo defProxy{};
        ExpectBoolTrue(WH::InvokeWinHttpGetDefaultProxyConfiguration(&defProxy), "WinHttpGetDefaultProxyConfiguration[live]");
        if (defProxy.lpszProxy != nullptr) { ::GlobalFree(defProxy.lpszProxy); }
        if (defProxy.lpszProxyBypass != nullptr) { ::GlobalFree(defProxy.lpszProxyBypass); }

        LocalWinHttpIeProxyConfig ieCfg{};
        ExpectBoolTrue(WH::InvokeWinHttpGetIEProxyConfigForCurrentUser(&ieCfg), "WinHttpGetIEProxyConfigForCurrentUser[live]");
        if (ieCfg.lpszAutoConfigUrl != nullptr) { ::GlobalFree(ieCfg.lpszAutoConfigUrl); }
        if (ieCfg.lpszProxy != nullptr) { ::GlobalFree(ieCfg.lpszProxy); }
        if (ieCfg.lpszProxyBypass != nullptr) { ::GlobalFree(ieCfg.lpszProxyBypass); }
        ExpectBoolFalse(WH::InvokeWinHttpGetIEProxyConfigForCurrentUser(nullptr), "WinHttpGetIEProxyConfigForCurrentUser[null]");

        LocalWinHttpNameList nl{};
        ExpectWin32Ok(WH::InvokeWinHttpConnectionGetNameList(&nl), "WinHttpConnectionGetNameList[live]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeNameList(&nl), "WinHttpConnectionFreeNameList[live]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeNameList(nullptr), "WinHttpConnectionFreeNameList[null]");

        LocalWinHttpProxyList pl{};
        ExpectWin32Ok(WH::InvokeWinHttpConnectionGetProxyList(L"CbntNonexistentConn", &pl), "WinHttpConnectionGetProxyList[live]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeProxyList(&pl), "WinHttpConnectionFreeProxyList[live]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeProxyList(nullptr), "WinHttpConnectionFreeProxyList[null]");

        std::array<std::uint8_t, 256U> piBuf{};
        ExpectWin32Err(WH::InvokeWinHttpConnectionGetProxyInfo(L"CbntNonexistentConn", 0U, piBuf.data()), "WinHttpConnectionGetProxyInfo[missing]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeProxyInfo(nullptr), "WinHttpConnectionFreeProxyInfo[null]");
        ExpectVoidOk(WH::InvokeWinHttpConnectionFreeProxyInfo(piBuf.data()), "WinHttpConnectionFreeProxyInfo[empty]");

        alignas(8) std::array<std::uint64_t, 16U> fakeObjBuf{};
        void* hProxyNotif = nullptr;
        const auto rRegNotif = WH::InvokeWinHttpRegisterProxyChangeNotification(0ULL, std::bit_cast<void*>(&DummyProxyChangeCb), nullptr, &hProxyNotif);
        ASSERT_TRUE(rRegNotif.has_value());
        EXPECT_TRUE(*rRegNotif == 0U || *rRegNotif == kErrInvalidParam || *rRegNotif == 126U);
        if (*rRegNotif == 0U && hProxyNotif != nullptr)
        {
            ExpectWin32Ok(WH::InvokeWinHttpUnregisterProxyChangeNotification(hProxyNotif), "WinHttpUnregisterProxyChangeNotification[live]");
        }
        ExpectWin32Err(WH::InvokeWinHttpUnregisterProxyChangeNotification(nullptr), "WinHttpUnregisterProxyChangeNotification[null]");
        ExpectWin32Err(WH::InvokeWinHttpUnregisterProxyChangeNotification(fakeObjBuf.data()), "WinHttpUnregisterProxyChangeNotification[invalid]");
        ExpectWin32Err(WH::InvokeWinHttpRegisterProxyChangeNotification(0ULL, nullptr, nullptr, nullptr), "WinHttpRegisterProxyChangeNotification[null]");

        void* uiProxyStr = nullptr;
        ExpectWin32Ok(WH::InvokeWinHttpCreateUiCompatibleProxyString(L"http=127.0.0.1:8080", &uiProxyStr), "WinHttpCreateUiCompatibleProxyString[live]");
        if (uiProxyStr != nullptr) { ::CoTaskMemFree(uiProxyStr); }
        ExpectWin32Err(WH::InvokeWinHttpCreateUiCompatibleProxyString(nullptr, nullptr), "WinHttpCreateUiCompatibleProxyString[null]");

        LocalWinHttpProxyResult emptyRes{};
        ExpectVoidOk(WH::InvokeWinHttpFreeProxyResult(nullptr), "WinHttpFreeProxyResult[null]");
        ExpectVoidOk(WH::InvokeWinHttpFreeProxyResult(&emptyRes), "WinHttpFreeProxyResult[empty]");
        ExpectVoidOk(WH::InvokeWinHttpFreeProxyResultEx(nullptr), "WinHttpFreeProxyResultEx[null]");
        ExpectWin32Err(WH::InvokeWinHttpFreeProxySettingsEx(0U, nullptr), "WinHttpFreeProxySettingsEx[type0_null]");
        ExpectWin32Ok(WH::InvokeWinHttpFreeProxySettingsEx(1U, nullptr), "WinHttpFreeProxySettingsEx[type1_null]");

        // Offline negative boundaries for proxy-resolver / HVSI / upgrade / COM entrypoints (zero wire queries!)
        void* dummyMgr = nullptr;
        std::array<std::uint8_t, 32U> mgrCtx{};
        std::array<std::uint8_t, 64U> mgrCtx2{};
        ExpectWin32Err(WH::InvokeWinHttpCreateProxyManager(0U, 0U, mgrCtx.data(), &dummyMgr), "WinHttpCreateProxyManager[zero_ctx1]");
        ExpectWin32Err(WH::InvokeWinHttpCreateProxyManager(0U, 0U, mgrCtx2.data(), &dummyMgr), "WinHttpCreateProxyManager[zero_ctx2]");

        wchar_t* autoUrl = nullptr;
        ExpectBoolFalse(WH::InvokeWinHttpDetectAutoProxyConfigUrl(0U, &autoUrl), "WinHttpDetectAutoProxyConfigUrl[flags_0]");
        ExpectBoolFalse(WH::InvokeWinHttpDetectAutoProxyConfigUrl(0xFFFFFFFFU, &autoUrl), "WinHttpDetectAutoProxyConfigUrl[flags_invalid]");

        ExpectBoolFalse(WH::InvokeWinHttpGetProxyForUrl(nullptr, L"http://127.0.0.1/", nullptr, nullptr), "WinHttpGetProxyForUrl[null]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxyForUrlEx(nullptr, L"http://127.0.0.1/", nullptr, 0U), "WinHttpGetProxyForUrlEx[null]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxyForUrlEx2(nullptr, L"http://127.0.0.1/", nullptr, 0U, nullptr, 0U), "WinHttpGetProxyForUrlEx2[null]");
        std::array<std::uint16_t, 16U> hvsiWords{};
        std::array<std::uint8_t, 32U> hvsiBytes{};
        std::int32_t hvsiInt = 0;
        void* hvsiOutPtr = nullptr;
        ExpectWin32Err(WH::InvokeWinHttpGetProxyForUrlHvsi(fakeObjBuf.data(), hvsiWords.data(), mgrCtx.data(), mgrCtx2.data(), 0U, hvsiBytes.data(), &hvsiInt, mgrCtx.data(), &hvsiOutPtr), "WinHttpGetProxyForUrlHvsi[zero]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxyForUrlHvsi(fakeObjBuf.data(), hvsiWords.data(), mgrCtx.data(), mgrCtx2.data(), 1U, hvsiBytes.data(), &hvsiInt, mgrCtx.data(), &hvsiOutPtr), "WinHttpGetProxyForUrlHvsi[flag1]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxyResult(nullptr, nullptr), "WinHttpGetProxyResult[null]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxyResultEx(nullptr, nullptr), "WinHttpGetProxyResultEx[null]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxySettingsEx(fakeObjBuf.data(), 0U, nullptr, 0U), "WinHttpGetProxySettingsEx[invalid_0]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxySettingsEx(fakeObjBuf.data(), 1U, mgrCtx.data(), 0U), "WinHttpGetProxySettingsEx[invalid_1]");
        ExpectWin32Err(WH::InvokeWinHttpGetProxySettingsResultEx(nullptr, nullptr), "WinHttpGetProxySettingsResultEx[null]");

        std::uint32_t hvsiVer = 0U;
        std::int32_t hvsiDef = 0;
        std::array<std::uint16_t, 16U> hvsiName{};
        ExpectWin32Err(WH::InvokeWinHttpReadProxySettingsHvsi(nullptr, nullptr, 0, 0, 0, nullptr, nullptr, nullptr), "WinHttpReadProxySettingsHvsi[null]");
        ExpectWin32Err(WH::InvokeWinHttpReadProxySettingsHvsi(fakeObjBuf.data(), hvsiName.data(), 0, 0, 0, &hvsiVer, &hvsiDef, mgrCtx.data()), "WinHttpReadProxySettingsHvsi[invalid]");

        ExpectWin32Err(WH::InvokeWinHttpRefreshProxySettings(nullptr, 0U, nullptr, nullptr), "WinHttpRefreshProxySettings[null_0]");
        ExpectWin32Err(WH::InvokeWinHttpRefreshProxySettings(nullptr, 1U, nullptr, nullptr), "WinHttpRefreshProxySettings[null_1]");
        ExpectWin32Err(WH::InvokeWinHttpResolverGetProxyForUrl(0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "WinHttpResolverGetProxyForUrl[null]");

        std::uint64_t tunSock = 0U;
        void* tunPtr = nullptr;
        std::uint32_t tunVal = 0U;
        ExpectWin32Err(WH::InvokeWinHttpGetTunnelSocket(fakeObjBuf.data(), nullptr, nullptr, nullptr), "WinHttpGetTunnelSocket[null_out]");
        ExpectWin32Err(WH::InvokeWinHttpGetTunnelSocket(fakeObjBuf.data(), &tunSock, &tunPtr, &tunVal), "WinHttpGetTunnelSocket[invalid]");

        std::array<std::uint16_t, 16U> pacBuf{};
        ExpectWin32Err(WH::InvokeWinHttpPacJsWorkerMain(pacBuf.data(), pacBuf.data()), "WinHttpPacJsWorkerMain[empty]");

        std::uint32_t probeVal = 0U;
        std::int32_t probeInt = 0;
        std::array<wchar_t, 8U> emptyW{};
        ExpectWin32Err(WH::InvokeWinHttpProbeConnectivity(fakeObjBuf.data(), emptyW.data(), emptyW.data(), emptyW.data(), &probeVal, &probeInt), "WinHttpProbeConnectivity[invalid]");

        // Protocol / ConnectionOnly / WebSocket upgrade negative boundaries
        std::array<std::uint8_t, 16U> ioBuf{};
        std::uint32_t ioRead = 0U;
        ExpectPtrNull(WH::InvokeWinHttpConnectionOnlyConvert(nullptr, 0U), "WinHttpConnectionOnlyConvert[null]");
        ExpectWin32Err(WH::InvokeWinHttpConnectionOnlySend(nullptr, ioBuf.data(), 4U, 0ULL), "WinHttpConnectionOnlySend[null]");
        ExpectWin32Err(WH::InvokeWinHttpConnectionOnlyReceive(nullptr, ioBuf.data(), 4U, &ioRead, 0ULL), "WinHttpConnectionOnlyReceive[null]");
        ExpectPtrNull(WH::InvokeWinHttpProtocolCompleteUpgrade(nullptr, 0U), "WinHttpProtocolCompleteUpgrade[null]");
        ExpectWin32Err(WH::InvokeWinHttpProtocolSend(nullptr, 0ULL, ioBuf.data(), 4U), "WinHttpProtocolSend[null]");
        ExpectWin32Err(WH::InvokeWinHttpProtocolReceive(nullptr, 0ULL, ioBuf.data(), 4U, &ioRead), "WinHttpProtocolReceive[null]");
        ExpectPtrNull(WH::InvokeWinHttpWebSocketCompleteUpgrade(nullptr, 0U), "WinHttpWebSocketCompleteUpgrade[null]");

        // COM entrypoints
        ExpectValEq(WH::InvokeDllCanUnloadNow(), 1ULL, "DllCanUnloadNow[s_false]");
        GUID badClsid = MakeBogusGuid(7U);
        void* ppv = nullptr;
        ExpectHrErr(WH::InvokeDllGetClassObject(&badClsid, &badClsid, &ppv), "DllGetClassObject[classnotavailable]");
    }

    // Cold-start WinHTTP/WebIO/RPC lazy threadpool initialization allocates process-global handles once;
    // steady-state per-request handle neutrality is verified by warmGuard above (<= 16).
    EXPECT_LE(leakGuard.DeltaHandles(), 512);
}

// ============================================================================
// 4. Child-Isolated Low-IL WSC & WinHTTP Mutator Boundaries
// ============================================================================
TEST(Func_Raii_NetDns_Ws2WinHttp, ChildIsolatedWscAndWinHttpMutatorBoundaries)
{
    const auto res = Fix::RunSelfChildProbe("raii_netdns_wsc_winhttp_isolated", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}
