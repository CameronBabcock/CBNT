/// @file FuncCap_Net_WinHttpWs2Dns.cpp
/// @brief Comprehensive multi-flow capability tests for remaining WinHTTP (including live
///        RFC 6455 loopback WebSocket echo, callbacks, proxy queries, headers/read Ex),
///        WS2_32 (WSAConnect/Accept/Send/Recv, GetAddrInfoEx, WSALookupService, WSC read-only
///        queries, Wah* handle table CRUD), and DnsApi (localhost queries, IPv6 reverse round-trip,
///        heap allocators, service instances, cache/config queries, DnsGlobals data export).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/BCryptExports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/DnsApiExports.h>
#include <Layers/WinHttpExports.h>
#include <Layers/Ws2_32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <combaseapi.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace
{

namespace WH = CbNt::Layers::WinHttp;
namespace WS = CbNt::Layers::Ws2_32;
namespace DNS = CbNt::Layers::DnsApi;
namespace BC = CbNt::Layers::BCrypt;
namespace C32 = CbNt::Layers::Crypt32;
namespace Fix = CbNt::Testing;

std::string ComputeWebSocketAccept(const std::string& clientKey)
{
    std::string concat = clientKey + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    void* hSha1 = nullptr;
    if (BC::InvokeBCryptOpenAlgorithmProvider(&hSha1, L"SHA1", nullptr, 0U).value_or(-1) < 0)
    {
        return {};
    }
    std::array<std::uint8_t, 20> sha1{};
    const auto st = BC::InvokeBCryptHash(
        hSha1, nullptr, 0U,
        std::bit_cast<std::uint8_t*>(concat.data()),
        static_cast<std::uint32_t>(concat.size()), sha1.data(), 20U).value_or(-1);
    static_cast<void>(BC::InvokeBCryptCloseAlgorithmProvider(hSha1, 0U));
    if (st < 0)
    {
        return {};
    }
    std::uint32_t cch = 0U;
    if (C32::InvokeCryptBinaryToStringA(sha1.data(), 20U, 0x40000001U /*BASE64|NOCRLF*/, nullptr, &cch).value_or(0) == 0 || cch == 0U)
    {
        return {};
    }
    std::string b64(cch, '\0');
    if (C32::InvokeCryptBinaryToStringA(sha1.data(), 20U, 0x40000001U, b64.data(), &cch).value_or(0) == 0)
    {
        return {};
    }
    while (!b64.empty() && b64.back() == '\0')
    {
        b64.pop_back();
    }
    return b64;
}

class ScopedLoopbackWebSocketServer final
{
public:
    ScopedLoopbackWebSocketServer()
    {
        m_listen = WS::Invokesocket(AF_INET, SOCK_STREAM, IPPROTO_TCP).value_or(INVALID_SOCKET);
        if (m_listen == INVALID_SOCKET)
        {
            return;
        }
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
        addr.sin_port = 0;
        if (WS::Invokebind(m_listen, &addr, sizeof(addr)).value_or(-1) != 0 ||
            WS::Invokelisten(m_listen, 4).value_or(-1) != 0)
        {
            static_cast<void>(WS::Invokeclosesocket(m_listen));
            m_listen = INVALID_SOCKET;
            return;
        }
        int namelen = sizeof(addr);
        if (WS::Invokegetsockname(m_listen, &addr, &namelen).value_or(-1) == 0)
        {
            m_port = WS::Invokentohs(addr.sin_port).value_or(std::uint16_t{ 0 });
            m_thread = std::thread([this]() { Run(); });
        }
    }

    ~ScopedLoopbackWebSocketServer() noexcept
    {
        m_stop.store(true);
        if (m_listen != INVALID_SOCKET)
        {
            static_cast<void>(WS::Invokeclosesocket(m_listen));
            m_listen = INVALID_SOCKET;
        }
        if (m_thread.joinable())
        {
            m_thread.join();
        }
    }

    [[nodiscard]] std::uint16_t Port() const noexcept { return m_port; }
    [[nodiscard]] bool Valid() const noexcept { return m_port != 0U; }

private:
    void Run() noexcept
    {
        SOCKET cli = WS::Invokeaccept(m_listen, nullptr, nullptr).value_or(INVALID_SOCKET);
        if (cli == INVALID_SOCKET)
        {
            return;
        }
        DWORD timeoutMs = 4000U;
        static_cast<void>(WS::Invokesetsockopt(cli, SOL_SOCKET, SO_RCVTIMEO, std::bit_cast<const char*>(&timeoutMs), sizeof(timeoutMs)));
        std::string req;
        std::array<char, 2048> buf{};
        while (req.find("\r\n\r\n") == std::string::npos && req.size() < 8192U)
        {
            const int n = WS::Invokerecv(cli, buf.data(), static_cast<int>(buf.size()), 0).value_or(-1);
            if (n <= 0)
            {
                break;
            }
            req.append(buf.data(), static_cast<std::size_t>(n));
        }
        const std::string hdrKey = "Sec-WebSocket-Key:";
        std::string wsKey;
        if (const auto pos = req.find(hdrKey); pos != std::string::npos)
        {
            std::size_t s = pos + hdrKey.size();
            while (s < req.size() && (req[s] == ' ' || req[s] == '\t'))
            {
                ++s;
            }
            const auto e = req.find("\r\n", s);
            if (e != std::string::npos)
            {
                wsKey = req.substr(s, e - s);
            }
        }
        const std::string acceptVal = ComputeWebSocketAccept(wsKey);
        const std::string resp =
            "HTTP/1.1 101 Switching Protocols\r\n"
            "Upgrade: websocket\r\n"
            "Connection: Upgrade\r\n"
            "Sec-WebSocket-Accept: " + acceptVal + "\r\n\r\n";
        static_cast<void>(WS::Invokesend(cli, resp.data(), static_cast<int>(resp.size()), 0));

        // Read client masked frame, echo payload unmasked, then handle close frame
        std::array<std::uint8_t, 512> fbuf{};
        for (int iter = 0; iter < 4; ++iter)
        {
            const int n = WS::Invokerecv(cli, std::bit_cast<char*>(fbuf.data()), static_cast<int>(fbuf.size()), 0).value_or(-1);
            if (n < 2)
            {
                break;
            }
            const std::uint8_t opcode = fbuf[0] & 0x0FU;
            const bool masked = (fbuf[1] & 0x80U) != 0U;
            const std::size_t plen = fbuf[1] & 0x7FU;
            if (opcode == 0x08U) // Close frame -> echo close frame back
            {
                std::array<std::uint8_t, 4> closeFrame = { 0x88U, 0x02U, 0x03U, 0xE8U }; // 1000 Normal
                static_cast<void>(WS::Invokesend(cli, std::bit_cast<const char*>(closeFrame.data()), 4, 0));
                break;
            }
            if (opcode == 0x01U && masked && plen < 126U && static_cast<std::size_t>(n) >= 6U + plen)
            {
                std::vector<std::uint8_t> reply(2U + plen);
                reply[0] = 0x81U; // FIN + Text
                reply[1] = static_cast<std::uint8_t>(plen);
                for (std::size_t i = 0U; i < plen; ++i)
                {
                    reply[2U + i] = fbuf[6U + i] ^ fbuf[2U + (i & 3U)];
                }
                static_cast<void>(WS::Invokesend(cli, std::bit_cast<const char*>(reply.data()), static_cast<int>(reply.size()), 0));
            }
        }
        static_cast<void>(WS::Invokeclosesocket(cli));
    }

    Fix::ScopedWinsock m_wsa;
    SOCKET m_listen{ INVALID_SOCKET };
    std::uint16_t m_port{ 0U };
    std::atomic<bool> m_stop{ false };
    std::thread m_thread;
};

std::atomic<std::uint32_t> g_winHttpCallbacks{ 0U };

void CALLBACK TestWinHttpCallback(void* /*hInternet*/, std::uintptr_t /*dwContext*/, std::uint32_t /*dwStatus*/, void* /*pvInfo*/, std::uint32_t /*dwInfoLen*/)
{
    g_winHttpCallbacks.fetch_add(1U, std::memory_order_relaxed);
}

void CALLBACK TestProxyChangeCallback(std::uint64_t /*ullFlags*/, void* /*pvContext*/)
{
}

struct LocalWahHandleCtx
{
    std::int32_t refCount;
    HANDLE hSocket;
    std::uint32_t magic;
};

std::int32_t WINAPI WahEnumCounter(void* pvContext, void* /*pEntry*/)
{
    auto* cnt = static_cast<std::uint32_t*>(pvContext);
    if (cnt != nullptr)
    {
        ++(*cnt);
    }
    return 1;
}

} // namespace

// ============================================================================
// 1. WinHTTP Remaining Capabilities (Live RFC 6455 WebSocket, Callbacks, Ex APIs, Proxy)
// ============================================================================
TEST(Func_CapNet_WinHttp, WebSocketEchoCallbacksHeadersExAndProxyQueries)
{
    // A. Live HTTP GET with WinHttpSetStatusCallback, WinHttpAddRequestHeadersEx, WinHttpQueryHeadersEx, WinHttpReadDataEx, WinHttpQueryAuthSchemes, WinHttpSetCredentials
    Fix::ScopedLocalHttpServer httpSrv;
    ASSERT_TRUE(httpSrv.Valid());

    void* hSess = WH::InvokeWinHttpOpen(L"CBNT-Cap/1.0", 1U /*WINHTTP_ACCESS_TYPE_NO_PROXY*/, nullptr, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hSess, nullptr);
    g_winHttpCallbacks.store(0U);
    CbNt::Testing::ExpectPtrNull(WH::InvokeWinHttpSetStatusCallback(hSess, std::bit_cast<void*>(&TestWinHttpCallback), 0xFFFFFFFFU, 0U), "InvokeWinHttpSetStatusCallback");

    void* hConn = WH::InvokeWinHttpConnect(hSess, L"127.0.0.1", httpSrv.Port(), 0U).value_or(nullptr);
    ASSERT_NE(hConn, nullptr);
    void* hReq = WH::InvokeWinHttpOpenRequest(hConn, L"GET", L"/cbnt", nullptr, nullptr, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hReq, nullptr);

    struct LocalExtHdr
    {
        const wchar_t* pwszName;
        const wchar_t* pwszValue;
    };
    LocalExtHdr extHdr{ L"X-CBNT-Test", L"CapVerified" };
    EXPECT_EQ(WH::InvokeWinHttpAddRequestHeadersEx(hReq, 0x20000000U /*ADD*/, 1U /*EXTENDED_HEADER*/, 0ULL, 1U, &extHdr).value_or(1U), 0U);
    ASSERT_NE(WH::InvokeWinHttpSendRequest(hReq, nullptr, 0U, nullptr, 0U, 0U, 0U).value_or(0), 0);
    ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hReq, nullptr).value_or(0), 0);
    EXPECT_GT(g_winHttpCallbacks.load(), 0U);

    // WinHttpQueryHeadersEx (size query + fill)
    std::uint32_t hdrIdx = 0U;
    std::uint32_t cbHdrBuf = 0U;
    void* pHdrs = nullptr;
    std::uint32_t hdrCount = 0U;
    CbNt::Testing::ExpectWin32Err(WH::InvokeWinHttpQueryHeadersEx(hReq, 22U /*RAW_HEADERS_CRLF*/, 0ULL, 0U, &hdrIdx, nullptr, nullptr, &cbHdrBuf, &pHdrs, &hdrCount), "InvokeWinHttpQueryHeadersEx");
    if (cbHdrBuf > 0U)
    {
        std::vector<std::uint8_t> hBuf(cbHdrBuf);
        hdrIdx = 0U;
        EXPECT_EQ(WH::InvokeWinHttpQueryHeadersEx(hReq, 22U, 0ULL, 0U, &hdrIdx, nullptr, hBuf.data(), &cbHdrBuf, &pHdrs, &hdrCount).value_or(1U), 0U);
    }

    // WinHttpReadDataEx (read body bytes!)
    std::array<char, 256> body{};
    std::uint32_t gotBytes = 0U;
    const auto rdEx = WH::InvokeWinHttpReadDataEx(hReq, body.data(), static_cast<std::uint32_t>(body.size() - 1U), &gotBytes, 0ULL, 0U, nullptr);
    ASSERT_TRUE(rdEx.has_value());
    EXPECT_EQ(*rdEx, 0U);
    EXPECT_GT(gotBytes, 0U);

    // WinHttpQueryAuthSchemes + WinHttpSetCredentials (expected clean responses on 200 OK)
    std::uint32_t supp = 0U;
    std::uint32_t first = 0U;
    std::uint32_t target = 0U;
    CbNt::Testing::ExpectValEq(WH::InvokeWinHttpQueryAuthSchemes(hReq, &supp, &first, &target), 0ULL, "InvokeWinHttpQueryAuthSchemes");
    EXPECT_NE(WH::InvokeWinHttpSetCredentials(hReq, 0U /*SERVER*/, 1U /*BASIC*/, L"cbnt", L"test", nullptr).value_or(0), 0);

    // WinHttpQueryConnectionGroup + WinHttpFreeQueryConnectionGroupResult
    void* pConnGrp = nullptr;
    const auto qcg = WH::InvokeWinHttpQueryConnectionGroup(hReq, nullptr, 0ULL, &pConnGrp);
    ASSERT_TRUE(qcg.has_value());
    if (*qcg == 0U && pConnGrp != nullptr)
    {
        static_cast<void>(WH::InvokeWinHttpFreeQueryConnectionGroupResult(pConnGrp));
    }

    CbNt::Testing::ExpectValNe(WH::InvokeWinHttpSetStatusCallback(hSess, nullptr, 0xFFFFFFFFU, 0U), 0ULL, "InvokeWinHttpSetStatusCallback");
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hReq), "InvokeWinHttpCloseHandle");
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hConn), "InvokeWinHttpCloseHandle");

    // B. Live RFC 6455 WebSocket Echo Round-Trip (ALL 6 WinHttpWebSocket* APIs!)
    ScopedLoopbackWebSocketServer wsSrv;
    ASSERT_TRUE(wsSrv.Valid());
    void* hWsConn = WH::InvokeWinHttpConnect(hSess, L"127.0.0.1", wsSrv.Port(), 0U).value_or(nullptr);
    ASSERT_NE(hWsConn, nullptr);
    void* hWsReq = WH::InvokeWinHttpOpenRequest(hWsConn, L"GET", L"/ws", nullptr, nullptr, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hWsReq, nullptr);
    ASSERT_NE(WH::InvokeWinHttpSetOption(hWsReq, 114U /*WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET*/, nullptr, 0U).value_or(0), 0);
    ASSERT_NE(WH::InvokeWinHttpSendRequest(hWsReq, nullptr, 0U, nullptr, 0U, 0U, 0U).value_or(0), 0);
    ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hWsReq, nullptr).value_or(0), 0);
    void* hWs = WH::InvokeWinHttpWebSocketCompleteUpgrade(hWsReq, 0U).value_or(nullptr);
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hWsReq), "InvokeWinHttpCloseHandle");
    ASSERT_NE(hWs, nullptr);

    std::string wsMsg = "CBNT-WebSocket-Echo-Verified!";
    EXPECT_EQ(WH::InvokeWinHttpWebSocketSend(hWs, 2U /*UTF8_MESSAGE*/, wsMsg.data(), static_cast<std::uint32_t>(wsMsg.size())).value_or(1U), 0U);
    std::array<char, 128> wsReply{};
    std::uint32_t wsRead = 0U;
    std::uint32_t wsType = 99U;
    EXPECT_EQ(WH::InvokeWinHttpWebSocketReceive(hWs, wsReply.data(), static_cast<std::uint32_t>(wsReply.size()), &wsRead, &wsType).value_or(1U), 0U);
    EXPECT_EQ(wsRead, wsMsg.size());
    EXPECT_EQ(std::memcmp(wsReply.data(), wsMsg.data(), wsMsg.size()), 0);

    EXPECT_EQ(WH::InvokeWinHttpWebSocketShutdown(hWs, 1000U, nullptr, 0U).value_or(1U), 0U);
    EXPECT_EQ(WH::InvokeWinHttpWebSocketClose(hWs, 1000U, nullptr, 0U).value_or(1U), 0U);
    std::uint16_t closeStatus = 0U;
    std::array<char, 32> closeReason{};
    std::uint32_t closeLen = 0U;
    EXPECT_EQ(WH::InvokeWinHttpWebSocketQueryCloseStatus(hWs, &closeStatus, closeReason.data(), 32U, &closeLen).value_or(1U), 0U);
    EXPECT_EQ(closeStatus, 1000U);
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hWs), "InvokeWinHttpCloseHandle");
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hWsConn), "InvokeWinHttpCloseHandle");

    // C. Proxy resolver (requires WINHTTP_FLAG_ASYNC session), settings queries, notifications, UI string, COM entrypoints
    void* hAsyncSess = WH::InvokeWinHttpOpen(L"CBNT-AsyncProxy/1.0", 0U, nullptr, nullptr, 0x10000000U /*WINHTTP_FLAG_ASYNC*/).value_or(nullptr);
    ASSERT_NE(hAsyncSess, nullptr);
    void* hRes = nullptr;
    EXPECT_EQ(WH::InvokeWinHttpCreateProxyResolver(hAsyncSess, &hRes).value_or(1U), 0U);
    if (hRes != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hRes), "InvokeWinHttpCloseHandle");
    }
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hAsyncSess), "InvokeWinHttpCloseHandle");
    std::uint32_t pVer = 0U;
    EXPECT_EQ(WH::InvokeWinHttpGetProxySettingsVersion(hSess, &pVer).value_or(1U), 0U);
    EXPECT_EQ(WH::InvokeWinHttpResetAutoProxy(hSess, 0x00000001U /*ALL*/).value_or(1U), 0U);

    // WinHttpReadProxySettings + WinHttpFreeProxySettings
    struct LocalProxySettings
    {
        std::uint32_t dwStructSize;
        std::uint32_t dwFlags;
        std::uint32_t dwCurrentSettingsVersion;
        wchar_t* pwszConnectionName;
        wchar_t* pwszProxy;
        wchar_t* pwszProxyBypass;
        wchar_t* pwszAutoconfigUrl;
        wchar_t* pwszAutoconfigSecondaryUrl;
        std::uint32_t dwAutoDiscoveryFlags;
        wchar_t* pwszLastKnownGoodAutoConfigUrl;
        std::uint32_t dwAutoconfigReloadDelayMins;
        FILETIME ftLastKnownDetectTime;
        std::uint32_t dwDetectedInterfaceIpCount;
        std::uint32_t* pdwDetectedInterfaceIp;
        std::uint32_t cNetworkKeys;
        void* pNetworkKeys;
    };
    LocalProxySettings lps{};
    lps.dwStructSize = sizeof(lps);
    std::uint32_t readVer = 0U;
    std::int32_t isDef = 0;
    if (WH::InvokeWinHttpReadProxySettings(hSess, nullptr, 1, 0, &readVer, &isDef, &lps).value_or(1U) == 0U)
    {
        static_cast<void>(WH::InvokeWinHttpFreeProxySettings(&lps));
    }

    // WinHttpConnectionGetNameList + FreeNameList + GetProxyList + FreeProxyList + GetProxyInfo + FreeProxyInfo
    struct LocalNameList { std::uint32_t cNames; wchar_t** ppwszNames; };
    LocalNameList nl{};
    if (WH::InvokeWinHttpConnectionGetNameList(&nl).value_or(1U) == 0U)
    {
        static_cast<void>(WH::InvokeWinHttpConnectionFreeNameList(&nl));
    }
    struct LocalProxyList { std::uint32_t cProxies; void* pProxies; };
    LocalProxyList pl{};
    if (WH::InvokeWinHttpConnectionGetProxyList(L"CBNT_NONE", &pl).value_or(1U) == 0U)
    {
        static_cast<void>(WH::InvokeWinHttpConnectionFreeProxyList(&pl));
    }
    std::array<std::uint8_t, 256> piBuf{};
    if (WH::InvokeWinHttpConnectionGetProxyInfo(L"CBNT_NONE", 1U, piBuf.data()).value_or(1U) == 0U)
    {
        static_cast<void>(WH::InvokeWinHttpConnectionFreeProxyInfo(piBuf.data()));
    }

    void* hProxyNotif = nullptr;
    if (WH::InvokeWinHttpRegisterProxyChangeNotification(0ULL, std::bit_cast<void*>(&TestProxyChangeCallback), nullptr, &hProxyNotif).value_or(1U) == 0U && hProxyNotif != nullptr)
    {
        EXPECT_EQ(WH::InvokeWinHttpUnregisterProxyChangeNotification(hProxyNotif).value_or(1U), 0U);
    }

    void* pUiProxy = nullptr;
    if (WH::InvokeWinHttpCreateUiCompatibleProxyString(L"http=127.0.0.1:8080", &pUiProxy).value_or(1U) == 0U && pUiProxy != nullptr)
    {
        ::CoTaskMemFree(pUiProxy);
    }

    // Negative flows on upgrade/protocol/COM entrypoints
    EXPECT_EQ(WH::InvokeWinHttpConnectionOnlyConvert(nullptr, 0U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    std::uint32_t dummyOut = 0U;
    EXPECT_NE(WH::InvokeWinHttpConnectionOnlySend(nullptr, body.data(), 4U, 0ULL).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpConnectionOnlyReceive(nullptr, body.data(), 4U, &dummyOut, 0ULL).value_or(0U), 0U);
    EXPECT_EQ(WH::InvokeWinHttpProtocolCompleteUpgrade(nullptr, 0U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_NE(WH::InvokeWinHttpProtocolSend(nullptr, 0ULL, body.data(), 4U).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpProtocolReceive(nullptr, 0ULL, body.data(), 4U, &dummyOut).value_or(0U), 0U);
    CbNt::Testing::ExpectBoolTrue(WH::InvokeDllCanUnloadNow(), "InvokeDllCanUnloadNow");
    GUID zeroGuid{};
    void* pObj = nullptr;
    EXPECT_LT(WH::InvokeDllGetClassObject(&zeroGuid, &zeroGuid, &pObj).value_or(0), 0);

    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hSess), "InvokeWinHttpCloseHandle");
}

// ============================================================================
// 2. WS2_32 Remaining Capabilities (WSAConnect/Accept, AddrInfoEx, Lookup, WSC, Wah*)
// ============================================================================
TEST(Func_CapNet_Ws2_32, LoopbackWsaExAddrInfoLookupWscAndWahTable)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    // A. gethostbyname / gethostbyaddr / GetAddrInfoExA/W + FreeAddrInfoEx/W
    void* he1 = WS::Invokegethostbyname("localhost").value_or(nullptr);
    EXPECT_NE(he1, nullptr);
    const std::uint32_t loAddr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
    void* he2 = WS::Invokegethostbyaddr(std::bit_cast<const char*>(&loAddr), 4, AF_INET).value_or(nullptr);
    EXPECT_NE(he2, nullptr);

    void* aiA = nullptr;
    ASSERT_EQ(WS::InvokeGetAddrInfoExA("localhost", nullptr, 12U /*NS_DNS*/, nullptr, nullptr, &aiA, nullptr, nullptr, nullptr, nullptr).value_or(-1), 0);
    ASSERT_NE(aiA, nullptr);
    EXPECT_TRUE(WS::InvokeFreeAddrInfoEx(aiA).has_value());

    void* aiW = nullptr;
    ASSERT_EQ(WS::InvokeGetAddrInfoExW(L"localhost", nullptr, 12U, nullptr, nullptr, &aiW, nullptr, nullptr, nullptr, nullptr).value_or(-1), 0);
    ASSERT_NE(aiW, nullptr);
    EXPECT_TRUE(WS::InvokeFreeAddrInfoExW(aiW).has_value());

    // B. WSAConnect + WSAAccept + WSADuplicateSocketA + WSAGetOverlappedResult + WSASendDisconnect + WSARecvDisconnect + WSAAsyncSelect
    const std::uintptr_t lsock = WS::InvokeWSASocketW(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0U, 1U /*WSA_FLAG_OVERLAPPED*/).value_or(INVALID_SOCKET);
    ASSERT_NE(lsock, static_cast<std::uintptr_t>(INVALID_SOCKET));
    sockaddr_in sin{};
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
    sin.sin_port = 0;
    ASSERT_EQ(WS::Invokebind(lsock, &sin, sizeof(sin)).value_or(-1), 0);
    int slen = sizeof(sin);
    ASSERT_EQ(WS::Invokegetsockname(lsock, &sin, &slen).value_or(-1), 0);
    ASSERT_EQ(WS::Invokelisten(lsock, 2).value_or(-1), 0);

    const std::uintptr_t csock = WS::InvokeWSASocketW(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0U, 1U).value_or(INVALID_SOCKET);
    ASSERT_NE(csock, static_cast<std::uintptr_t>(INVALID_SOCKET));
    ASSERT_EQ(WS::InvokeWSAConnect(csock, &sin, sizeof(sin), nullptr, nullptr, nullptr, nullptr).value_or(-1), 0);
    sockaddr_in peer{};
    int peerLen = sizeof(peer);
    const std::uintptr_t asock = WS::InvokeWSAAccept(lsock, &peer, &peerLen, nullptr, 0U).value_or(INVALID_SOCKET);
    ASSERT_NE(asock, static_cast<std::uintptr_t>(INVALID_SOCKET));

    // WSADuplicateSocketA
    std::array<std::uint8_t, 512> protoInfoA{};
    EXPECT_EQ(WS::InvokeWSADuplicateSocketA(csock, ::GetCurrentProcessId(), protoInfoA.data()).value_or(-1), 0);

    // Overlapped WSASend + WSAGetOverlappedResult + WSARecv
    std::string msg = "CBNT-WSAConnect-Verified!";
    WSABUF wbuf{ static_cast<ULONG>(msg.size()), msg.data() };
    OVERLAPPED ov{};
    ov.hEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ASSERT_NE(ov.hEvent, nullptr);
    std::uint32_t sent = 0U;
    const auto sr = WS::InvokeWSASend(csock, &wbuf, 1U, &sent, 0U, &ov, nullptr).value_or(-1);
    if (sr != 0)
    {
        std::uint32_t ovFlags = 0U;
        EXPECT_NE(WS::InvokeWSAGetOverlappedResult(csock, &ov, &sent, 1, &ovFlags).value_or(0), 0);
    }
    EXPECT_EQ(sent, msg.size());
    std::array<char, 64> rbuf{};
    const auto rcvd = WS::Invokerecv(asock, rbuf.data(), 64, 0).value_or(-1);
    EXPECT_EQ(rcvd, static_cast<std::int32_t>(msg.size()));
    EXPECT_EQ(std::memcmp(rbuf.data(), msg.data(), msg.size()), 0);
    ::CloseHandle(ov.hEvent);

    // WSAAsyncSelect on HWND_MESSAGE + WSASendDisconnect / WSARecvDisconnect
    Fix::ScopedMessageWindow msgWin;
    if (msgWin.Valid())
    {
        EXPECT_EQ(WS::InvokeWSAAsyncSelect(csock, msgWin.Get(), WM_USER + 1U, 0x0001 /*FD_READ*/).value_or(-1), 0);
        EXPECT_EQ(WS::InvokeWSAAsyncSelect(csock, msgWin.Get(), 0U, 0).value_or(-1), 0);
    }
    EXPECT_EQ(WS::InvokeWSASendDisconnect(csock, nullptr).value_or(-1), 0);
    EXPECT_EQ(WS::InvokeWSARecvDisconnect(asock, nullptr).value_or(-1), 0);

    // ProcessSocketNotifications with IOCP
    HANDLE hIocp = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U);
    if (hIocp != nullptr)
    {
        std::uint32_t recvdCount = 0U;
        std::array<OVERLAPPED_ENTRY, 4> entries{};
        CbNt::Testing::ExpectValNe(WS::InvokeProcessSocketNotifications(hIocp, 0U, nullptr, 0U, 4U, entries.data(), &recvdCount), 0ULL, "InvokeProcessSocketNotifications");
        ::CloseHandle(hIocp);
    }
    CbNt::Testing::ExpectValEq(WS::Invokeclosesocket(asock), 0ULL, "Invokeclosesocket");
    CbNt::Testing::ExpectValEq(WS::Invokeclosesocket(csock), 0ULL, "Invokeclosesocket");
    CbNt::Testing::ExpectValEq(WS::Invokeclosesocket(lsock), 0ULL, "Invokeclosesocket");

    // C. UDP loopback WSASendMsg
    Fix::ScopedLoopbackUdpPair udp;
    ASSERT_TRUE(udp.Valid());
    sockaddr_in dstAddr{};
    dstAddr.sin_family = AF_INET;
    dstAddr.sin_addr.s_addr = WS::Invokehtonl(INADDR_LOOPBACK).value_or(0U);
    dstAddr.sin_port = WS::Invokehtons(udp.PortB()).value_or(std::uint16_t{ 0 });
    std::string udpPayload = "CBNT-WSASendMsg!";
    WSABUF ubuf{ static_cast<ULONG>(udpPayload.size()), udpPayload.data() };
    WSAMSG wmsg{};
    wmsg.name = std::bit_cast<LPSOCKADDR>(&dstAddr);
    wmsg.namelen = sizeof(dstAddr);
    wmsg.lpBuffers = &ubuf;
    wmsg.dwBufferCount = 1U;
    std::uint32_t udpSent = 0U;
    EXPECT_EQ(WS::InvokeWSASendMsg(udp.SocketA(), &wmsg, 0U, &udpSent, nullptr, nullptr).value_or(-1), 0);
    EXPECT_EQ(udpSent, udpPayload.size());
    std::array<char, 64> urecv{};
    EXPECT_EQ(WS::Invokerecv(udp.SocketB(), urecv.data(), 64, 0).value_or(-1), static_cast<std::int32_t>(udpPayload.size()));
    EXPECT_EQ(std::memcmp(urecv.data(), udpPayload.data(), udpPayload.size()), 0);

    // D. Read-only namespace, protocol, and WSC catalog queries + WSAIsBlocking / WSACancelBlockingCall / WSAGetQOSByName
    std::uint32_t nspLenA = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumNameSpaceProvidersExA(&nspLenA, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumNameSpaceProvidersExA");
    if (nspLenA > 0U)
    {
        std::vector<std::uint8_t> bufA(nspLenA);
        EXPECT_GT(WS::InvokeWSAEnumNameSpaceProvidersExA(&nspLenA, bufA.data()).value_or(-1), 0);
    }
    std::uint32_t nspLenW = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumNameSpaceProvidersExW(&nspLenW, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumNameSpaceProvidersExW");
    if (nspLenW > 0U)
    {
        std::vector<std::uint8_t> bufW(nspLenW);
        EXPECT_GT(WS::InvokeWSAEnumNameSpaceProvidersExW(&nspLenW, bufW.data()).value_or(-1), 0);
    }
    std::uint32_t protoLen = 0U;
    std::int32_t wscErr = 0;
    CbNt::Testing::ExpectValIn(WS::InvokeWSCEnumProtocols(nullptr, nullptr, &protoLen, &wscErr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSCEnumProtocols");
    ASSERT_GT(protoLen, 0U);
    std::vector<std::uint8_t> protos(protoLen);
    const auto pCnt = WS::InvokeWSCEnumProtocols(nullptr, protos.data(), &protoLen, &wscErr).value_or(-1);
    EXPECT_GT(pCnt, 0);

    // WSCGetProviderPath + WSCGetProviderInfo using first enumerated provider's GUID
    if (pCnt > 0 && protos.size() >= sizeof(WSAPROTOCOL_INFOW))
    {
        WSAPROTOCOL_INFOW pi{};
        std::memcpy(&pi, protos.data(), sizeof(pi));
        std::array<wchar_t, MAX_PATH> dllPath{};
        std::int32_t pathLen = MAX_PATH;
        EXPECT_EQ(WS::InvokeWSCGetProviderPath(&pi.ProviderId, dllPath.data(), &pathLen, &wscErr).value_or(-1), 0);
        EXPECT_GT(pathLen, 0);
        std::uint32_t catInfo = 0U;
        std::size_t catSz = sizeof(catInfo);
        CbNt::Testing::ExpectValIn(WS::InvokeWSCGetProviderInfo(&pi.ProviderId, 0U /*ProviderInfoLspCategories*/, std::bit_cast<std::uint8_t*>(&catInfo), &catSz, 0U, &wscErr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSCGetProviderInfo");
    }
    std::uint32_t appCat = 0U;
    std::array<wchar_t, MAX_PATH> exePath{};
    const auto exeLen = ::GetModuleFileNameW(nullptr, exePath.data(), MAX_PATH);
    CbNt::Testing::ExpectValIn(WS::InvokeWSCGetApplicationCategory(exePath.data(), exeLen, nullptr, 0U, &appCat, &wscErr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSCGetApplicationCategory");
    EXPECT_EQ(WS::InvokeWSAIsBlocking().value_or(-1), 0);
    CbNt::Testing::ExpectValIn(WS::InvokeWSACancelBlockingCall(), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSACancelBlockingCall");

    // WSALookupServiceBeginW / NextW / End for localhost (SVCID_INET_HOSTADDRBYNAME)
    GUID hostGuid = { 0x0002A803U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
    wchar_t loHostW[] = L"localhost";
    WSAQUERYSETW qsw{};
    qsw.dwSize = sizeof(qsw);
    qsw.lpszServiceInstanceName = loHostW;
    qsw.lpServiceClassId = &hostGuid;
    qsw.dwNameSpace = 12U /*NS_DNS*/;
    HANDLE hLookup = nullptr;
    if (WS::InvokeWSALookupServiceBeginW(&qsw, 0x0010U /*LUP_RETURN_ADDR*/, &hLookup).value_or(-1) == 0 && hLookup != nullptr)
    {
        std::array<std::uint8_t, 2048> lbuf{};
        std::uint32_t lsz = static_cast<std::uint32_t>(lbuf.size());
        EXPECT_EQ(WS::InvokeWSALookupServiceNextW(hLookup, 0x0010U, &lsz, lbuf.data()).value_or(-1), 0);
        EXPECT_EQ(WS::InvokeWSALookupServiceEnd(hLookup).value_or(-1), 0);
    }

    // E. Winsock Helper (Wah*) in-memory handle table CRUD & helper handles
    void* pWahTbl = nullptr;
    ASSERT_EQ(WS::InvokeWahCreateHandleContextTable(&pWahTbl).value_or(1U), 0U);
    ASSERT_NE(pWahTbl, nullptr);
    LocalWahHandleCtx ctx1{ 1, std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1040U)), 0xCAFEU };
    auto* tblPtr = static_cast<std::uint32_t*>(pWahTbl);
    void* ins = WS::InvokeWahInsertHandleContext(tblPtr, &ctx1).value_or(nullptr);
    EXPECT_EQ(ins, &ctx1);
    auto* ref = WS::InvokeWahReferenceContextByHandle(tblPtr, 0x1040U).value_or(nullptr);
    EXPECT_EQ(std::bit_cast<void*>(ref), &ctx1);
    std::uint32_t enumCnt = 0U;
    EXPECT_NE(WS::InvokeWahEnumerateHandleContexts(tblPtr, std::bit_cast<void*>(&WahEnumCounter), &enumCnt).value_or(0U), 0U);
    EXPECT_EQ(enumCnt, 1U);
    EXPECT_EQ(WS::InvokeWahRemoveHandleContext(tblPtr, ref).value_or(1U), 0U);
    EXPECT_EQ(WS::InvokeWahDestroyHandleContextTable(pWahTbl).value_or(1U), 0U);

    // WahOpenApcHelper -> WahOpenCurrentThread -> WahCloseThread -> WahCloseApcHelper + Handle/Notification helpers
    std::uint64_t hApc = 0U;
    if (WS::InvokeWahOpenApcHelper(&hApc).value_or(1U) == 0U && hApc != 0U)
    {
        std::array<std::uintptr_t, 4> tidBuf{};
        if (WS::InvokeWahOpenCurrentThread(static_cast<std::uintptr_t>(hApc), std::bit_cast<HANDLE*>(tidBuf.data())).value_or(1U) == 0U)
        {
            CbNt::Testing::ExpectValEq(WS::InvokeWahCloseThread(static_cast<std::uintptr_t>(hApc), tidBuf.data()), 0ULL, "InvokeWahCloseThread");
        }
        EXPECT_EQ(WS::InvokeWahCloseApcHelper(static_cast<std::uintptr_t>(hApc)).value_or(1U), 0U);
    }
    void* hHlp = nullptr;
    if (WS::InvokeWahOpenHandleHelper(&hHlp).value_or(1U) == 0U && hHlp != nullptr)
    {
        EXPECT_EQ(WS::InvokeWahCloseHandleHelper(std::bit_cast<std::uintptr_t>(hHlp)).value_or(1U), 0U);
    }
    void* hNotifHlp = nullptr;
    if (WS::InvokeWahOpenNotificationHandleHelper(&hNotifHlp).value_or(1U) == 0U && hNotifHlp != nullptr)
    {
        CbNt::Testing::ExpectValEq(WS::InvokeWahCloseNotificationHandleHelper(std::bit_cast<const std::uint16_t*>(hNotifHlp)), 0ULL, "InvokeWahCloseNotificationHandleHelper");
    }
}

// ============================================================================
// 3. DnsApi Remaining Capabilities (Heap, Reverse IPv6, Queries, Instances, Config, Data)
// ============================================================================
TEST(Func_CapNet_DnsApi, HeapReverseIp6QueriesInstancesConfigAndData)
{
    // A. DnsGlobals data export live presence & address check
    const auto dg = DNS::ResolveDnsGlobalsAddress();
    EXPECT_TRUE(dg.has_value());
    if (dg.has_value())
    {
        EXPECT_NE(*dg, nullptr);
    }

    // B. Heap allocators (DnsApiAlloc / AllocZero / Realloc / Free)
    void* p1 = DNS::InvokeDnsApiAlloc(64U).value_or(nullptr);
    ASSERT_NE(p1, nullptr);
    void* p2 = DNS::InvokeDnsApiRealloc(p1, 128U).value_or(nullptr);
    ASSERT_NE(p2, nullptr);
    EXPECT_TRUE(DNS::InvokeDnsApiFree(p2).has_value());

    void* pz = DNS::InvokeDnsApiAllocZero(64U).value_or(nullptr);
    ASSERT_NE(pz, nullptr);
    for (std::size_t i = 0U; i < 64U; ++i)
    {
        EXPECT_EQ(static_cast<const std::uint8_t*>(pz)[i], 0U);
    }
    EXPECT_TRUE(DNS::InvokeDnsApiFree(pz).has_value());

    // C. Pure utility, time, IPv6/IPv4 reverse name round-trip, name compare Ex/UTF8, status string
    const auto rDnsTime1 = DNS::InvokeGetCurrentTimeInSeconds();
    const auto rDnsTime2 = DNS::InvokeGetCurrentTimeInSeconds();
    ASSERT_TRUE(rDnsTime1.has_value() && rDnsTime2.has_value());
    EXPECT_GE(*rDnsTime2, *rDnsTime1);
    CbNt::Testing::ExpectBoolFlag(DNS::InvokeUtil_IsIp6Running(), "InvokeUtil_IsIp6Running");
    EXPECT_EQ(DNS::InvokeUtil_IsRunningOnXboxOne().value_or(1U), 0U);
    CbNt::Testing::ExpectValEq(DNS::InvokeDnsIsZtEnabled(), 0ULL, "InvokeDnsIsZtEnabled");
    EXPECT_NE(DNS::InvokeDnsStatusString(0).value_or(0U), 0U);

    // IPv4 reverse name: 127.0.0.1 -> "1.0.0.127.in-addr.arpa."
    std::array<wchar_t, 128> rev4{};
    const auto r4 = DNS::InvokeDnsWriteReverseNameStringForIpAddressW(rev4.data(), 0x0100007FU).value_or(nullptr);
    EXPECT_NE(r4, nullptr);
    EXPECT_NE(std::wstring_view(rev4.data()).find(L"1.0.0.127.in-addr.arpa"), std::wstring_view::npos);

    // IPv6 reverse name round-trip (::1 -> 1.0.0...ip6.arpa. -> ::1)
    GUID ip6Loopback{};
    ip6Loopback.Data4[7] = 1U;
    std::array<wchar_t, 128> rev6{};
    const auto r6 = DNS::InvokeDnsIp6AddressToReverseNameW(rev6.data(), ip6Loopback).value_or(nullptr);
    EXPECT_NE(r6, nullptr);
    EXPECT_NE(std::wstring_view(rev6.data()).find(L"ip6.arpa"), std::wstring_view::npos);
    GUID ip6Parsed{};
    EXPECT_NE(DNS::InvokeDnsIp6ReverseNameToAddressW(&ip6Parsed, rev6.data()).value_or(0), 0);
    EXPECT_EQ(std::memcmp(&ip6Loopback, &ip6Parsed, sizeof(GUID)), 0);

    // DnsNameCompareEx_A / W / UTF8 + DnsNameCompare_UTF8
    EXPECT_NE(DNS::InvokeDnsNameCompareEx_A("example.com", "EXAMPLE.COM", 0U).value_or(0), 0);
    EXPECT_EQ(DNS::InvokeDnsNameCompareEx_A("a.example.com", "b.example.com", 0U).value_or(1), 0);
    EXPECT_NE(DNS::InvokeDnsNameCompareEx_W(L"example.com", L"EXAMPLE.COM", 0U).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsNameCompareEx_UTF8("example.com", "EXAMPLE.COM", 0U).value_or(0), 0);
    const char* utf8A = "example.com";
    const char* utf8B = "EXAMPLE.COM";
    EXPECT_NE(DNS::InvokeDnsNameCompare_UTF8(std::bit_cast<const wchar_t*>(utf8A), std::bit_cast<const wchar_t*>(utf8B)).value_or(0), 0);

    // D. Localhost DnsQuery_A / W / UTF8 (DNS_QUERY_NO_WIRE_QUERY = 0x10)
    void* recA = nullptr;
    if (DNS::InvokeDnsQuery_A("localhost", 1U /*A*/, 0x00000010U, nullptr, &recA, nullptr).value_or(-1) == 0 && recA != nullptr)
    {
        std::int32_t isFlat = -1;
        CbNt::Testing::ExpectValEq(DNS::InvokeDnsIsFlatRecord(recA, 0ULL, &isFlat), 0ULL, "InvokeDnsIsFlatRecord");
        static_cast<void>(DNS::InvokeDnsRecordListFree(recA, 1U /*DnsFreeRecordList*/));
    }
    void* recW = nullptr;
    if (DNS::InvokeDnsQuery_W(L"localhost", 1U, 0x00000010U, nullptr, &recW, nullptr).value_or(-1) == 0 && recW != nullptr)
    {
        static_cast<void>(DNS::InvokeDnsRecordListFree(recW, 1U));
    }
    void* recU = nullptr;
    if (DNS::InvokeDnsQuery_UTF8("localhost", 1U, 0x00000010U, nullptr, &recU, nullptr).value_or(-1) == 0 && recU != nullptr)
    {
        static_cast<void>(DNS::InvokeDnsRecordListFree(recU, 1U));
    }

    // E. Service instance Construct -> Copy -> Free
    std::uint32_t loIp4 = 0x0100007FU;
    void* svc = DNS::InvokeDnsServiceConstructInstance(L"cbnt._http._tcp.local", L"localhost", &loIp4, nullptr, 8080U, 0U, 0U, 0U, nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(svc, nullptr);
    void* svcCopy = DNS::InvokeDnsServiceCopyInstance(svc).value_or(nullptr);
    ASSERT_NE(svcCopy, nullptr);
    EXPECT_TRUE(DNS::InvokeDnsServiceFreeInstance(svcCopy).has_value());
    EXPECT_TRUE(DNS::InvokeDnsServiceFreeInstance(svc).has_value());

    // F. Read-only config, cache, adapters, well-known servers, NRPT, proxy, ZT queries
    CbNt::Testing::ExpectValEq(DNS::InvokeDnsQueryConfigDword(0U, nullptr), 0ULL, "InvokeDnsQueryConfigDword");
    if (const auto cfgAlloc = DNS::InvokeDnsQueryConfigAllocEx(1U /*DnsConfigPrimaryDomainName_W*/, nullptr, 0U).value_or(0U); cfgAlloc != 0U)
    {
        static_cast<void>(DNS::InvokeDnsFree(std::bit_cast<void*>(cfgAlloc), 0U));
    }
    if (const auto pdn = DNS::InvokeDnsGetPrimaryDomainName_A().value_or(0U); pdn != 0U)
    {
        static_cast<void>(DNS::InvokeDnsApiFree(std::bit_cast<void*>(pdn)));
    }
    struct LocalDnsCacheEntry
    {
        LocalDnsCacheEntry* pNext;
        wchar_t* pszName;
        std::uint16_t wType;
        std::uint16_t wDataLength;
        std::uint32_t dwFlags;
    };
    std::uint64_t cacheHead = 0U;
    if (DNS::InvokeDnsGetCacheDataTable(&cacheHead).value_or(0U) != 0U && cacheHead != 0U)
    {
        auto* cur = std::bit_cast<LocalDnsCacheEntry*>(static_cast<std::uintptr_t>(cacheHead));
        while (cur != nullptr)
        {
            auto* nxt = cur->pNext;
            if (cur->pszName != nullptr)
            {
                static_cast<void>(DNS::InvokeDnsFree(cur->pszName, 0U /*DnsFreeFlat*/));
            }
            static_cast<void>(DNS::InvokeDnsFree(cur, 0U /*DnsFreeFlat*/));
            cur = nxt;
        }
    }
    std::uint32_t wkCnt = 0U;
    void* wkSrvs = nullptr;
    if (DNS::InvokeDnsGetWellKnownServers(0ULL, &wkCnt, &wkSrvs).value_or(1U) == 0U && wkSrvs != nullptr)
    {
        static_cast<void>(DNS::InvokeDnsFreeWellKnownServers(wkCnt, static_cast<void**>(wkSrvs)));
    }
    std::uint64_t nrptList = 0U;
    std::uint32_t nrptCnt = 0U;
    if (DNS::InvokeDnsGetNrptRuleNamesList(&nrptList, &nrptCnt).value_or(-1) == 0 && nrptList != 0U)
    {
        static_cast<void>(DNS::InvokeDnsFreeNrptRuleNamesList(&nrptList, nrptCnt));
    }
    struct LocalNameList { std::uint32_t cNames; wchar_t** ppwszNames; };
    LocalNameList dnl{};
    if (DNS::InvokeDnsConnectionGetNameList(&dnl).value_or(1U) == 0U)
    {
        static_cast<void>(DNS::InvokeDnsConnectionFreeNameList(&dnl));
    }
    struct LocalProxyList { std::uint32_t cProxies; void* pProxies; };
    LocalProxyList dpl{};
    if (DNS::InvokeDnsConnectionGetProxyList(L"CBNT_NONE", &dpl).value_or(1U) == 0U)
    {
        static_cast<void>(DNS::InvokeDnsConnectionFreeProxyList(&dpl));
    }
    std::array<std::uint8_t, 256> dpi{};
    if (DNS::InvokeDnsConnectionGetProxyInfo(L"CBNT_NONE", 1U, dpi.data()).value_or(1U) == 0U)
    {
        static_cast<void>(DNS::InvokeDnsConnectionFreeProxyInfo(dpi.data()));
    }
    // Context handle acquire/release (null credentials = current user)
    HANDLE hDnsCtx = nullptr;
    if (DNS::InvokeDnsAcquireContextHandle_W(0U, nullptr, &hDnsCtx).value_or(-1) == 0 && hDnsCtx != nullptr)
    {
        EXPECT_TRUE(DNS::InvokeDnsReleaseContextHandle(hDnsCtx).has_value());
    }
    HANDLE hDnsCtxA = nullptr;
    if (DNS::InvokeDnsAcquireContextHandle_A(0U, nullptr, &hDnsCtxA).value_or(-1) == 0 && hDnsCtxA != nullptr)
    {
        EXPECT_TRUE(DNS::InvokeDnsReleaseContextHandle(hDnsCtxA).has_value());
    }
}

TEST(Func_CapNet_DnsApi, RetiredStubsBuild26340Verified)
{
    // All 117 dnsapi.dll exports retired into TraceLogging tombstones in Windows 11 Build 26340.
    // On Build 26100 (Server 2025 / 24H2), these exports still point to legacy internal bodies that
    // dereference pointer parameters, so live zero-arg stub invocation is gated to Build >= 26340.
    const bool isRetiredBuild = Fix::GetVerifiedWindowsBuildNumber() >= 26340U;

    auto check1 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            const auto r = invokeFn(0U);
            EXPECT_TRUE(r.has_value());
        }
    };
    auto check2 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U).has_value());
        }
    };
    auto check3 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U).has_value());
        }
    };
    auto check4 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U).has_value());
        }
    };
    auto check5 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U, 0U).has_value());
        }
    };
    auto check6 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U, 0U, 0U).has_value());
        }
    };
    auto check7 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
        }
    };
    auto check10 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
        }
    };
    auto check12 = [isRetiredBuild](auto resolveFn, auto invokeFn)
    {
        const auto resolved = resolveFn();
        EXPECT_TRUE(resolved.has_value());
        if (isRetiredBuild && resolved.has_value())
        {
            EXPECT_TRUE(invokeFn(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
        }
    };

    check3(&DNS::ResolveBreakRecordsIntoBlob, &DNS::InvokeBreakRecordsIntoBlob);
    check2(&DNS::ResolveCombineRecordsInBlob, &DNS::InvokeCombineRecordsInBlob);
    check1(&DNS::ResolveCreateSendBlob, &DNS::InvokeCreateSendBlob);
    check4(&DNS::ResolveDnsAddrArrayAddAddr, &DNS::InvokeDnsAddrArrayAddAddr);
    check3(&DNS::ResolveDnsAddrArrayAddIp4, &DNS::InvokeDnsAddrArrayAddIp4);
    check1(&DNS::ResolveDnsAddrArrayCreate, &DNS::InvokeDnsAddrArrayCreate);
    check2(&DNS::ResolveDnsAddrBuildFromDnsRecord, &DNS::InvokeDnsAddrBuildFromDnsRecord);
    check1(&DNS::ResolveDnsAllocateRecord, &DNS::InvokeDnsAllocateRecord);
    check3(&DNS::ResolveDnsApiHeapReset, &DNS::InvokeDnsApiHeapReset);
    check1(&DNS::ResolveDnsApiSetDebugGlobals, &DNS::InvokeDnsApiSetDebugGlobals);
    check10(&DNS::ResolveDnsAsyncRegisterHostAddrs, &DNS::InvokeDnsAsyncRegisterHostAddrs);
    check1(&DNS::ResolveDnsAsyncRegisterInit, &DNS::InvokeDnsAsyncRegisterInit);
    check3(&DNS::ResolveDnsBuildDotHost, &DNS::InvokeDnsBuildDotHost);
    check1(&DNS::ResolveDnsCheckNrptRuleIntegrity, &DNS::InvokeDnsCheckNrptRuleIntegrity);
    check3(&DNS::ResolveDnsCheckNrptRules, &DNS::InvokeDnsCheckNrptRules);
    check1(&DNS::ResolveDnsCleanupTcpConnections, &DNS::InvokeDnsCleanupTcpConnections);
    check5(&DNS::ResolveDnsCopyStringEx, &DNS::InvokeDnsCopyStringEx);
    check1(&DNS::ResolveDnsCreateReverseNameStringForIpAddress, &DNS::InvokeDnsCreateReverseNameStringForIpAddress);
    check3(&DNS::ResolveDnsCreateStandardDnsNameCopy, &DNS::InvokeDnsCreateStandardDnsNameCopy);
    check2(&DNS::ResolveDnsCreateStringCopy, &DNS::InvokeDnsCreateStringCopy);
    check2(&DNS::ResolveDnsDeRegisterLocal, &DNS::InvokeDnsDeRegisterLocal);
    check10(&DNS::ResolveDnsDhcpRegisterHostAddrs, &DNS::InvokeDnsDhcpRegisterHostAddrs);
    check1(&DNS::ResolveDnsDhcpSrvRegisterHostAddr, &DNS::InvokeDnsDhcpSrvRegisterHostAddr);
    check12(&DNS::ResolveDnsDhcpSrvRegisterHostName, &DNS::InvokeDnsDhcpSrvRegisterHostName);
    check2(&DNS::ResolveDnsDhcpSrvRegisterInit, &DNS::InvokeDnsDhcpSrvRegisterInit);
    check1(&DNS::ResolveDnsDhcpSrvRegisterInitialize, &DNS::InvokeDnsDhcpSrvRegisterInitialize);
    check4(&DNS::ResolveDnsDowncaseDnsNameLabel, &DNS::InvokeDnsDowncaseDnsNameLabel);
    check4(&DNS::ResolveDnsFindAuthoritativeZone, &DNS::InvokeDnsFindAuthoritativeZone);
    check2(&DNS::ResolveDnsFreeConfigStructure, &DNS::InvokeDnsFreeConfigStructure);
    check3(&DNS::ResolveDnsGetApplicationIdentifier, &DNS::InvokeDnsGetApplicationIdentifier);
    check4(&DNS::ResolveDnsGetBufferLengthForStringCopy, &DNS::InvokeDnsGetBufferLengthForStringCopy);
    check1(&DNS::ResolveDnsGetDnsServerList, &DNS::InvokeDnsGetDnsServerList);
    check1(&DNS::ResolveDnsGetDomainName, &DNS::InvokeDnsGetDomainName);
    check1(&DNS::ResolveDnsGetLastFailedUpdateInfo, &DNS::InvokeDnsGetLastFailedUpdateInfo);
    check6(&DNS::ResolveDnsGetQueryRetryTimeouts, &DNS::InvokeDnsGetQueryRetryTimeouts);
    check2(&DNS::ResolveDnsIpv6AddressToString, &DNS::InvokeDnsIpv6AddressToString);
    check3(&DNS::ResolveDnsIpv6StringToAddress, &DNS::InvokeDnsIpv6StringToAddress);
    check1(&DNS::ResolveDnsIsAMailboxType, &DNS::InvokeDnsIsAMailboxType);
    check1(&DNS::ResolveDnsIsNSECType, &DNS::InvokeDnsIsNSECType);
    check1(&DNS::ResolveDnsIsStatusRcode, &DNS::InvokeDnsIsStatusRcode);
    check2(&DNS::ResolveDnsIsStringCountValidForTextType, &DNS::InvokeDnsIsStringCountValidForTextType);
    check1(&DNS::ResolveDnsMapRcodeToStatus, &DNS::InvokeDnsMapRcodeToStatus);
    check6(&DNS::ResolveDnsNameCopy, &DNS::InvokeDnsNameCopy);
    check4(&DNS::ResolveDnsNameCopyAllocate, &DNS::InvokeDnsNameCopyAllocate);
    check5(&DNS::ResolveDnsNetworkInfo_CreateFromFAZ, &DNS::InvokeDnsNetworkInfo_CreateFromFAZ);
    check4(&DNS::ResolveDnsNetworkInformation_CreateFromFAZ, &DNS::InvokeDnsNetworkInformation_CreateFromFAZ);
    check2(&DNS::ResolveDnsNotifyResolverClusterIp, &DNS::InvokeDnsNotifyResolverClusterIp);
    check1(&DNS::ResolveDnsQueryExA, &DNS::InvokeDnsQueryExA);
    check1(&DNS::ResolveDnsQueryExUTF8, &DNS::InvokeDnsQueryExUTF8);
    check1(&DNS::ResolveDnsQueryExW, &DNS::InvokeDnsQueryExW);
    check7(&DNS::ResolveDnsRecordBuild_UTF8, &DNS::InvokeDnsRecordBuild_UTF8);
    check1(&DNS::ResolveDnsRecordStringForWritableType, &DNS::InvokeDnsRecordStringForWritableType);
    check2(&DNS::ResolveDnsRecordTypeForName, &DNS::InvokeDnsRecordTypeForName);
    check4(&DNS::ResolveDnsRegisterLocal, &DNS::InvokeDnsRegisterLocal);
    check4(&DNS::ResolveDnsResetQueryRetryTimeouts, &DNS::InvokeDnsResetQueryRetryTimeouts);
    check3(&DNS::ResolveDnsScreenLocalAddrsForRegistration, &DNS::InvokeDnsScreenLocalAddrsForRegistration);
    check3(&DNS::ResolveDnsSetNrptRule, &DNS::InvokeDnsSetNrptRule);
    check6(&DNS::ResolveDnsSetQueryRetryTimeouts, &DNS::InvokeDnsSetQueryRetryTimeouts);
    check3(&DNS::ResolveDnsSplitDotHost, &DNS::InvokeDnsSplitDotHost);
    check4(&DNS::ResolveDnsStringCopyAllocateEx, &DNS::InvokeDnsStringCopyAllocateEx);
    check4(&DNS::ResolveDnsUnicodeToUtf8, &DNS::InvokeDnsUnicodeToUtf8);
    check5(&DNS::ResolveDnsUpdate, &DNS::InvokeDnsUpdate);
    check4(&DNS::ResolveDnsUtf8ToUnicode, &DNS::InvokeDnsUtf8ToUnicode);
    check2(&DNS::ResolveDnsValidateNameOrIp_TempW, &DNS::InvokeDnsValidateNameOrIp_TempW);
    check2(&DNS::ResolveDnsValidateUtf8Byte, &DNS::InvokeDnsValidateUtf8Byte);
    check2(&DNS::ResolveDnsWriteReverseNameStringForIpAddress, &DNS::InvokeDnsWriteReverseNameStringForIpAddress);
    check3(&DNS::ResolveDns_AddRecordsToMessage, &DNS::InvokeDns_AddRecordsToMessage);
    check1(&DNS::ResolveDns_AllocateMsgBuf, &DNS::InvokeDns_AllocateMsgBuf);
    check1(&DNS::ResolveDns_CloseConnection, &DNS::InvokeDns_CloseConnection);
    check1(&DNS::ResolveDns_CloseSocket, &DNS::InvokeDns_CloseSocket);
    check5(&DNS::ResolveDns_CreateMulticastSocket, &DNS::InvokeDns_CreateMulticastSocket);
    check3(&DNS::ResolveDns_CreateSocket, &DNS::InvokeDns_CreateSocket);
    check5(&DNS::ResolveDns_CreateSocketEx, &DNS::InvokeDns_CreateSocketEx);
    check3(&DNS::ResolveDns_ExtractRecordsFromMessage, &DNS::InvokeDns_ExtractRecordsFromMessage);
    check4(&DNS::ResolveDns_FindAuthoritativeZoneLib, &DNS::InvokeDns_FindAuthoritativeZoneLib);
    check1(&DNS::ResolveDns_GetRandomXid, &DNS::InvokeDns_GetRandomXid);
    check1(&DNS::ResolveDns_InitializeMsgBuf, &DNS::InvokeDns_InitializeMsgBuf);
    check2(&DNS::ResolveDns_InitializeMsgRemoteSockaddr, &DNS::InvokeDns_InitializeMsgRemoteSockaddr);
    check3(&DNS::ResolveDns_OpenTcpConnectionAndSend, &DNS::InvokeDns_OpenTcpConnectionAndSend);
    check3(&DNS::ResolveDns_ParsePacketRecord, &DNS::InvokeDns_ParsePacketRecord);
    check1(&DNS::ResolveDns_PingAdapterServers, &DNS::InvokeDns_PingAdapterServers);
    check7(&DNS::ResolveDns_ReadPacketName, &DNS::InvokeDns_ReadPacketName);
    check7(&DNS::ResolveDns_ReadPacketNameAllocate, &DNS::InvokeDns_ReadPacketNameAllocate);
    check3(&DNS::ResolveDns_ReadRecordStructureFromPacket, &DNS::InvokeDns_ReadRecordStructureFromPacket);
    check1(&DNS::ResolveDns_ResetNetworkInfo, &DNS::InvokeDns_ResetNetworkInfo);
    check5(&DNS::ResolveDns_SendAndRecvUdp, &DNS::InvokeDns_SendAndRecvUdp);
    check3(&DNS::ResolveDns_SendEx, &DNS::InvokeDns_SendEx);
    check2(&DNS::ResolveDns_SetRecordDatalength, &DNS::InvokeDns_SetRecordDatalength);
    check3(&DNS::ResolveDns_SetRecordsScopeId, &DNS::InvokeDns_SetRecordsScopeId);
    check2(&DNS::ResolveDns_SetRecordsSection, &DNS::InvokeDns_SetRecordsSection);
    check2(&DNS::ResolveDns_SetRecordsTtl, &DNS::InvokeDns_SetRecordsTtl);
    check2(&DNS::ResolveDns_SkipPacketName, &DNS::InvokeDns_SkipPacketName);
    check3(&DNS::ResolveDns_SkipToRecord, &DNS::InvokeDns_SkipToRecord);
    check5(&DNS::ResolveDns_UpdateLib, &DNS::InvokeDns_UpdateLib);
    check7(&DNS::ResolveDns_UpdateLibEx, &DNS::InvokeDns_UpdateLibEx);
    check6(&DNS::ResolveDns_WriteDottedNameToPacket, &DNS::InvokeDns_WriteDottedNameToPacket);
    check4(&DNS::ResolveDns_WriteQuestionToMessage, &DNS::InvokeDns_WriteQuestionToMessage);
    check5(&DNS::ResolveDns_WriteRecordStructureToPacketEx, &DNS::InvokeDns_WriteRecordStructureToPacketEx);
    check2(&DNS::ResolveExtraInfo_Init, &DNS::InvokeExtraInfo_Init);
    check1(&DNS::ResolveHostsFile_Close, &DNS::InvokeHostsFile_Close);
    check1(&DNS::ResolveHostsFile_Open, &DNS::InvokeHostsFile_Open);
    check1(&DNS::ResolveHostsFile_ReadLine, &DNS::InvokeHostsFile_ReadLine);
    check1(&DNS::ResolveIpHelp_IsAddrOnLink, &DNS::InvokeIpHelp_IsAddrOnLink);
    check2(&DNS::ResolveLocal_GetRecordsForLocalName, &DNS::InvokeLocal_GetRecordsForLocalName);
    check2(&DNS::ResolveNetInfo_Build, &DNS::InvokeNetInfo_Build);
    check1(&DNS::ResolveNetInfo_IsForUpdate, &DNS::InvokeNetInfo_IsForUpdate);
    check10(&DNS::ResolveQueryDirectEx, &DNS::InvokeQueryDirectEx);
    check7(&DNS::ResolveReg_GetValueEx, &DNS::InvokeReg_GetValueEx);
    check1(&DNS::ResolveSend_AndRecvUdpWithParam, &DNS::InvokeSend_AndRecvUdpWithParam);
    check3(&DNS::ResolveSend_MessagePrivate, &DNS::InvokeSend_MessagePrivate);
    check3(&DNS::ResolveSend_OpenTcpConnectionAndSend, &DNS::InvokeSend_OpenTcpConnectionAndSend);
    check1(&DNS::ResolveSocket_CacheInit, &DNS::InvokeSocket_CacheInit);
    check1(&DNS::ResolveSocket_CloseMessageSockets, &DNS::InvokeSocket_CloseMessageSockets);
    check5(&DNS::ResolveSocket_CreateMulticast, &DNS::InvokeSocket_CreateMulticast);
    check1(&DNS::ResolveSocket_InitWinsock, &DNS::InvokeSocket_InitWinsock);
    check2(&DNS::ResolveThreadPool_QueueWork, &DNS::InvokeThreadPool_QueueWork);
    check4(&DNS::ResolveWriteDnsNrptRulesToRegistry, &DNS::InvokeWriteDnsNrptRulesToRegistry);
}
