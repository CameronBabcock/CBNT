/// @file FuncBatch6_NetworkRpc.cpp
/// @brief End-to-end functional Google Tests for ws2_32.dll, dnsapi.dll, winhttp.dll, and rpcrt4.dll:
///        Ws2_32 (WSAStartup/Cleanup, loopback TCP & UDP send/recv/WSASend/WSARecv/sendto/recvfrom,
///        select/WSAPoll/WSAEventSelect, sockopts/ioctls, byte-order, inet_pton/ntop, getaddrinfo/getnameinfo,
///        protocol/namespace enumeration),
///        DnsApi (offline name validation/comparison, wire query serialization, DNS_RECORD copy/compare/free, config),
///        WinHttp (loopback GET/POST/HEAD/WriteData against ScopedLocalHttpServer, URL crack/create, HTTP time, proxy/options),
///        RpcRt4 (UUID lifecycle, string bindings A/W, binding handles/options/objects, protseq/stats/error queries).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/DnsApiExports.h>
#include <Layers/RpcRt4Exports.h>
#include <Layers/WinHttpExports.h>
#include <Layers/Ws2_32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace WS = CbNt::Layers::Ws2_32;
namespace DNS = CbNt::Layers::DnsApi;
namespace WH = CbNt::Layers::WinHttp;
namespace RPC = CbNt::Layers::RpcRt4;
namespace T = CbNt::Testing;

// Clean-room ABI structures & constants (zero SDK header collisions)
constexpr std::uintptr_t kInvalidSocket = static_cast<std::uintptr_t>(~std::uintptr_t{ 0U });
constexpr std::int32_t kAfInet = 2;
constexpr std::int32_t kAfInet6 = 23;
constexpr std::int32_t kSockStream = 1;
constexpr std::int32_t kIpProtoTcp = 6;
constexpr std::int32_t kSolSocket = 0xFFFF;
constexpr std::int32_t kSoReuseAddr = 0x0004;
constexpr std::int32_t kSoRcvBuf = 0x1002;
constexpr std::int32_t kFionRead = 0x4004667F;
constexpr std::int16_t kPollRdNorm = 0x0100;
constexpr std::int16_t kPollWrNorm = 0x0010;
constexpr std::int32_t kFdRead = 1;
constexpr std::int32_t kFdWrite = 2;
constexpr std::int32_t kNiNumericHost = 0x02;
constexpr std::int32_t kNiNumericServ = 0x08;
constexpr std::int32_t kSdSend = 1;
constexpr std::int32_t kWsaENotSock = 10038;
constexpr std::int32_t kWsaEInval = 10022;

struct LocalSockAddrIn
{
    std::uint16_t sinFamily;
    std::uint16_t sinPort;
    std::uint32_t sinAddr;
    std::uint8_t sinZero[8];
};

struct LocalWsaBuf
{
    std::uint32_t len;
    char* buf;
};

struct LocalFdSet
{
    std::uint32_t fdCount;
    std::uintptr_t fdArray[64];
};

struct LocalTimeVal
{
    std::int32_t tvSec;
    std::int32_t tvUsec;
};

struct LocalWsaPollFd
{
    std::uintptr_t fd;
    std::int16_t events;
    std::int16_t revents;
};

struct LocalWsaNetworkEvents
{
    std::int32_t lNetworkEvents;
    std::int32_t iErrorCode[10];
};

struct LocalAddrInfoA
{
    std::int32_t aiFlags;
    std::int32_t aiFamily;
    std::int32_t aiSockType;
    std::int32_t aiProtocol;
    std::size_t aiAddrLen;
    char* aiCanonName;
    void* aiAddr;
    LocalAddrInfoA* aiNext;
};

struct LocalAddrInfoW
{
    std::int32_t aiFlags;
    std::int32_t aiFamily;
    std::int32_t aiSockType;
    std::int32_t aiProtocol;
    std::size_t aiAddrLen;
    wchar_t* aiCanonName;
    void* aiAddr;
    LocalAddrInfoW* aiNext;
};

struct LocalProtoEnt
{
    char* pName;
    char** pAliases;
    std::int16_t pProto;
};

struct LocalServEnt
{
    char* sName;
    char** sAliases;
#if defined(_WIN64)
    char* sProto;
    std::int16_t sPort;
#else
    std::int16_t sPort;
    char* sProto;
#endif
};

// Minimal DNS_RECORDW layout for Type A (IPv4)
struct LocalDnsRecordA
{
    LocalDnsRecordA* pNext;
    wchar_t* pName;
    std::uint16_t wType;
    std::uint16_t wDataLength;
    std::uint32_t flags;
    std::uint32_t dwTtl;
    std::uint32_t dwReserved;
    std::uint32_t ipAddress;
};

// WinHTTP ABI structs & constants
constexpr std::uint32_t kWinHttpAccessTypeNoProxy = 1U;
constexpr std::uint32_t kWinHttpAddReqFlagAdd = 0x20000000U;
constexpr std::uint32_t kWinHttpQueryStatusCode = 19U;
constexpr std::uint32_t kWinHttpQueryFlagNumber = 0x20000000U;
constexpr std::uint32_t kWinHttpQueryCustom = 65535U;
constexpr std::uint32_t kWinHttpOptionConnectTimeout = 3U;

struct LocalUrlComponents
{
    std::uint32_t dwStructSize;
    wchar_t* scheme;
    std::uint32_t dwSchemeLength;
    std::int32_t nScheme;
    wchar_t* hostName;
    std::uint32_t dwHostNameLength;
    std::uint16_t nPort;
    wchar_t* userName;
    std::uint32_t dwUserNameLength;
    wchar_t* password;
    std::uint32_t dwPasswordLength;
    wchar_t* urlPath;
    std::uint32_t dwUrlPathLength;
    wchar_t* extraInfo;
    std::uint32_t dwExtraInfoLength;
};

struct LocalWinHttpProxyInfo
{
    std::uint32_t dwAccessType;
    wchar_t* proxy;
    wchar_t* proxyBypass;
};

struct LocalWinHttpIeProxyConfig
{
    std::int32_t fAutoDetect;
    wchar_t* autoConfigUrl;
    wchar_t* proxy;
    wchar_t* proxyBypass;
};

// RPC ABI structs & constants
constexpr std::int32_t kRpcSOk = 0;
constexpr std::uint32_t kRpcCOptCallTimeout = 12U;

using LocalUuid = GUID;

struct LocalRpcProtseqVector
{
    std::uint32_t count;
    void* protseq[1];
};

} // namespace

TEST(Func_NetworkRpc, Ws2_32LoopbackTcpUdpEventsResolutionAndOptions)
{
    T::ScopedHandleLeakGuard leakGuard{};

    std::array<std::uint8_t, 512U> wsaData{};
    ASSERT_EQ(WS::InvokeWSAStartup(0x0202U, wsaData.data()).value(), 0);

    // Error state round-trip
    T::ExpectVoidOk(WS::InvokeWSASetLastError(kWsaEInval), "WSASetLastError[inval]");
    EXPECT_EQ(WS::InvokeWSAGetLastError().value(), kWsaEInval);
    T::ExpectVoidOk(WS::InvokeWSASetLastError(0), "WSASetLastError[zero]");
    EXPECT_EQ(WS::InvokeWSAGetLastError().value(), 0);

    // Byte order conversion
    const std::uint16_t net16 = WS::Invokehtons(0x1234U).value();
    EXPECT_EQ(net16, 0x3412U);
    EXPECT_EQ(WS::Invokentohs(net16).value(), 0x1234U);
    const std::uint32_t net32 = WS::Invokehtonl(0x12345678U).value();
    EXPECT_EQ(net32, 0x78563412U);
    EXPECT_EQ(WS::Invokentohl(net32).value(), 0x12345678U);

    // Address conversions (IPv4 & IPv6, ANSI & Wide)
    const std::uint32_t loNet = WS::Invokeinet_addr("127.0.0.1").value();
    EXPECT_EQ(loNet, WS::Invokehtonl(0x7F000001U).value());
    const char* ntoaStr = WS::Invokeinet_ntoa(loNet).value();
    ASSERT_NE(ntoaStr, nullptr);
    EXPECT_STREQ(ntoaStr, "127.0.0.1");

    std::uint32_t pton4 = 0U;
    EXPECT_EQ(WS::Invokeinet_pton(kAfInet, "127.0.0.1", &pton4).value(), 1);
    EXPECT_EQ(pton4, loNet);
    EXPECT_EQ(WS::Invokeinet_pton(kAfInet, "999.999.999.999", &pton4).value(), 0);
    char ntop4[32]{};
    ASSERT_NE(WS::Invokeinet_ntop(kAfInet, &pton4, ntop4, sizeof(ntop4)).value(), nullptr);
    EXPECT_STREQ(ntop4, "127.0.0.1");

    std::array<std::uint8_t, 16U> pton6{};
    EXPECT_EQ(WS::InvokeInetPtonW(kAfInet6, L"::1", pton6.data()).value(), 1);
    EXPECT_EQ(pton6[15], 1U);
    wchar_t ntop6[64]{};
    ASSERT_NE(WS::InvokeInetNtopW(kAfInet6, pton6.data(), ntop6, 64U).value(), nullptr);
    EXPECT_STREQ(ntop6, L"::1");

    LocalSockAddrIn saAddr{};
    saAddr.sinFamily = static_cast<std::uint16_t>(kAfInet);
    saAddr.sinPort = WS::Invokehtons(8080U).value();
    saAddr.sinAddr = loNet;

    wchar_t addrStrW[64]{};
    std::uint32_t addrStrWLen = 64U;
    EXPECT_EQ(WS::InvokeWSAAddressToStringW(&saAddr, sizeof(saAddr), nullptr, addrStrW, &addrStrWLen).value(), 0);
    EXPECT_STREQ(addrStrW, L"127.0.0.1:8080");
    LocalSockAddrIn parsedW{};
    std::int32_t parsedWLen = static_cast<std::int32_t>(sizeof(parsedW));
    EXPECT_EQ(WS::InvokeWSAStringToAddressW(addrStrW, kAfInet, nullptr, &parsedW, &parsedWLen).value(), 0);
    EXPECT_EQ(parsedW.sinAddr, loNet);
    EXPECT_EQ(parsedW.sinPort, saAddr.sinPort);

    char addrStrA[64]{};
    std::uint32_t addrStrALen = 64U;
    EXPECT_EQ(WS::InvokeWSAAddressToStringA(&saAddr, sizeof(saAddr), nullptr, addrStrA, &addrStrALen).value(), 0);
    EXPECT_STREQ(addrStrA, "127.0.0.1:8080");
    LocalSockAddrIn parsedA{};
    std::int32_t parsedALen = static_cast<std::int32_t>(sizeof(parsedA));
    EXPECT_EQ(WS::InvokeWSAStringToAddressA(addrStrA, kAfInet, nullptr, &parsedA, &parsedALen).value(), 0);
    EXPECT_EQ(parsedA.sinAddr, loNet);

    // Hostname & numeric address resolution (offline, loopback only)
    char hostA[128]{};
    wchar_t hostW[128]{};
    EXPECT_EQ(WS::Invokegethostname(hostA, sizeof(hostA)).value(), 0);
    EXPECT_GT(std::strlen(hostA), 0U);
    EXPECT_EQ(WS::InvokeGetHostNameW(hostW, 128).value(), 0);
    EXPECT_GT(std::wcslen(hostW), 0U);

    LocalAddrInfoA hintsA{};
    hintsA.aiFamily = kAfInet;
    hintsA.aiSockType = kSockStream;
    void* resARaw = nullptr;
    ASSERT_EQ(WS::Invokegetaddrinfo("127.0.0.1", "80", &hintsA, &resARaw).value(), 0);
    auto* resA = static_cast<LocalAddrInfoA*>(resARaw);
    ASSERT_NE(resA, nullptr);
    EXPECT_EQ(resA->aiFamily, kAfInet);
    char niHostA[64]{};
    char niServA[16]{};
    EXPECT_EQ(WS::Invokegetnameinfo(
        resA->aiAddr, static_cast<std::int32_t>(resA->aiAddrLen),
        niHostA, sizeof(niHostA), niServA, sizeof(niServA), kNiNumericHost | kNiNumericServ).value(), 0);
    EXPECT_STREQ(niHostA, "127.0.0.1");
    EXPECT_STREQ(niServA, "80");
    static_cast<void>(WS::Invokefreeaddrinfo(resA));

    LocalAddrInfoW hintsW{};
    hintsW.aiFamily = kAfInet;
    hintsW.aiSockType = kSockStream;
    void* resWRaw = nullptr;
    ASSERT_EQ(WS::InvokeGetAddrInfoW(L"127.0.0.1", L"443", &hintsW, &resWRaw).value(), 0);
    auto* resW = static_cast<LocalAddrInfoW*>(resWRaw);
    ASSERT_NE(resW, nullptr);
    wchar_t niHostW[64]{};
    wchar_t niServW[16]{};
    EXPECT_EQ(WS::InvokeGetNameInfoW(
        resW->aiAddr, static_cast<std::int32_t>(resW->aiAddrLen),
        niHostW, 64U, niServW, 16U, kNiNumericHost | kNiNumericServ).value(), 0);
    EXPECT_STREQ(niHostW, L"127.0.0.1");
    EXPECT_STREQ(niServW, L"443");
    static_cast<void>(WS::InvokeFreeAddrInfoW(resW));

    // Protocol & service database + provider enumeration
    const auto* tcpProto = static_cast<const LocalProtoEnt*>(WS::Invokegetprotobyname("tcp").value());
    ASSERT_NE(tcpProto, nullptr);
    EXPECT_EQ(tcpProto->pProto, 6);
    const auto* udpProto = static_cast<const LocalProtoEnt*>(WS::Invokegetprotobynumber(17).value());
    ASSERT_NE(udpProto, nullptr);
    EXPECT_EQ(udpProto->pProto, 17);
    const auto* httpServ = static_cast<const LocalServEnt*>(WS::Invokegetservbyname("http", "tcp").value());
    if (httpServ != nullptr)
    {
        EXPECT_EQ(WS::Invokentohs(static_cast<std::uint16_t>(httpServ->sPort)).value(), 80U);
        EXPECT_NE(WS::Invokegetservbyport(httpServ->sPort, "tcp").value(), nullptr);
    }

    std::uint32_t protoBufLen = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumProtocolsW(nullptr, nullptr, &protoBufLen), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumProtocolsW");
    ASSERT_GT(protoBufLen, 0U);
    std::vector<std::uint8_t> protoBufW(protoBufLen);
    EXPECT_GT(WS::InvokeWSAEnumProtocolsW(nullptr, protoBufW.data(), &protoBufLen).value(), 0);

    std::uint32_t protoBufLenA = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumProtocolsA(nullptr, nullptr, &protoBufLenA), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumProtocolsA");
    ASSERT_GT(protoBufLenA, 0U);
    std::vector<std::uint8_t> protoBufA(protoBufLenA);
    EXPECT_GT(WS::InvokeWSAEnumProtocolsA(nullptr, protoBufA.data(), &protoBufLenA).value(), 0);

    std::uint32_t nspLenW = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumNameSpaceProvidersW(&nspLenW, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumNameSpaceProvidersW");
    ASSERT_GT(nspLenW, 0U);
    std::vector<std::uint8_t> nspBufW(nspLenW);
    EXPECT_GT(WS::InvokeWSAEnumNameSpaceProvidersW(&nspLenW, nspBufW.data()).value(), 0);

    std::uint32_t nspLenA = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSAEnumNameSpaceProvidersA(&nspLenA, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSAEnumNameSpaceProvidersA");
    ASSERT_GT(nspLenA, 0U);
    std::vector<std::uint8_t> nspBufA(nspLenA);
    EXPECT_GT(WS::InvokeWSAEnumNameSpaceProvidersA(&nspLenA, nspBufA.data()).value(), 0);

    // Live loopback TCP round-trip (send/recv, WSASend/WSARecv, select, WSAPoll, WSAEventSelect, sockopts, ioctl)
    {
        T::ScopedLoopbackTcpPair tcp{};
        ASSERT_TRUE(tcp.Valid());

        // Socket-specific byte order helpers
        std::uint16_t wsaN16 = 0U, wsaH16 = 0U;
        std::uint32_t wsaN32 = 0U, wsaH32 = 0U;
        EXPECT_EQ(WS::InvokeWSAHtons(tcp.ClientSocket(), 0x2345U, &wsaN16).value(), 0);
        EXPECT_EQ(WS::InvokeWSANtohs(tcp.ClientSocket(), wsaN16, &wsaH16).value(), 0);
        EXPECT_EQ(wsaH16, 0x2345U);
        EXPECT_EQ(WS::InvokeWSAHtonl(tcp.ClientSocket(), 0x23456789U, &wsaN32).value(), 0);
        EXPECT_EQ(WS::InvokeWSANtohl(tcp.ClientSocket(), wsaN32, &wsaH32).value(), 0);
        EXPECT_EQ(wsaH32, 0x23456789U);

        // getsockname / getpeername
        LocalSockAddrIn peer{}, local{};
        std::int32_t peerLen = static_cast<std::int32_t>(sizeof(peer));
        std::int32_t localLen = static_cast<std::int32_t>(sizeof(local));
        EXPECT_EQ(WS::Invokegetpeername(tcp.ClientSocket(), &peer, &peerLen).value(), 0);
        EXPECT_EQ(peer.sinAddr, loNet);
        EXPECT_EQ(WS::Invokentohs(peer.sinPort).value(), tcp.Port());
        EXPECT_EQ(WS::Invokegetsockname(tcp.ServerSocket(), &local, &localLen).value(), 0);
        EXPECT_EQ(local.sinAddr, loNet);

        // getsockopt / setsockopt
        std::int32_t rcvBuf = 0;
        std::int32_t optLen = static_cast<std::int32_t>(sizeof(rcvBuf));
        EXPECT_EQ(WS::Invokegetsockopt(tcp.ClientSocket(), kSolSocket, kSoRcvBuf, std::bit_cast<char*>(&rcvBuf), &optLen).value(), 0);
        EXPECT_GT(rcvBuf, 0);
        std::int32_t newBuf = 32768;
        EXPECT_EQ(WS::Invokesetsockopt(tcp.ClientSocket(), kSolSocket, kSoRcvBuf, std::bit_cast<const char*>(&newBuf), sizeof(newBuf)).value(), 0);

        // send / select / ioctlsocket / WSAIoctl / recv
        const char msg1[] = "CBNT_TCP_PING_01";
        ASSERT_EQ(WS::Invokesend(tcp.ClientSocket(), msg1, 16, 0).value(), 16);

        LocalFdSet readSet{};
        readSet.fdCount = 1U;
        readSet.fdArray[0] = tcp.ServerSocket();
        LocalTimeVal tv{ 2, 0 };
        ASSERT_EQ(WS::Invokeselect(0, &readSet, nullptr, nullptr, &tv).value(), 1);
        EXPECT_NE(WS::Invoke_WSAFDIsSet(tcp.ServerSocket(), &readSet).value(), 0);

        std::uint32_t pending = 0U;
        EXPECT_EQ(WS::Invokeioctlsocket(tcp.ServerSocket(), kFionRead, &pending).value(), 0);
        EXPECT_EQ(pending, 16U);

        std::uint32_t pending2 = 0U, bytesRet = 0U;
        EXPECT_EQ(WS::InvokeWSAIoctl(
            tcp.ServerSocket(), static_cast<std::uint32_t>(kFionRead),
            nullptr, 0U, &pending2, sizeof(pending2), &bytesRet, nullptr, nullptr).value(), 0);
        EXPECT_EQ(pending2, 16U);

        char rx1[32]{};
        ASSERT_EQ(WS::Invokerecv(tcp.ServerSocket(), rx1, 16, 0).value(), 16);
        EXPECT_EQ(std::memcmp(rx1, msg1, 16U), 0);

        // WSASend / WSAPoll / WSARecv
        char msg2[] = "CBNT_WSA_PING_02";
        LocalWsaBuf txBuf{ 16U, &msg2[0] };
        std::uint32_t sent = 0U;
        ASSERT_EQ(WS::InvokeWSASend(tcp.ServerSocket(), &txBuf, 1U, &sent, 0U, nullptr, nullptr).value(), 0);
        EXPECT_EQ(sent, 16U);

        LocalWsaPollFd pfd{ tcp.ClientSocket(), kPollRdNorm, 0 };
        ASSERT_EQ(WS::InvokeWSAPoll(&pfd, 1U, 2000).value(), 1);
        EXPECT_NE(pfd.revents & kPollRdNorm, 0);

        char rx2[32]{};
        LocalWsaBuf rxBuf{ 16U, &rx2[0] };
        std::uint32_t recvd = 0U, flags = 0U;
        ASSERT_EQ(WS::InvokeWSARecv(tcp.ClientSocket(), &rxBuf, 1U, &recvd, &flags, nullptr, nullptr).value(), 0);
        EXPECT_EQ(recvd, 16U);
        EXPECT_EQ(std::memcmp(rx2, msg2, 16U), 0);

        // WSAEventSelect / WSAWaitForMultipleEvents / WSAEnumNetworkEvents / WSASetEvent / WSAResetEvent
        void* hEv = WS::InvokeWSACreateEvent().value();
        ASSERT_NE(hEv, nullptr);
        EXPECT_NE(WS::InvokeWSASetEvent(hEv).value(), 0);
        EXPECT_EQ(WS::InvokeWSAWaitForMultipleEvents(1U, &hEv, TRUE, 500U, FALSE).value(), 0U);
        EXPECT_NE(WS::InvokeWSAResetEvent(hEv).value(), 0);
        ASSERT_EQ(WS::InvokeWSAEventSelect(tcp.ServerSocket(), hEv, kFdRead | kFdWrite).value(), 0);
        ASSERT_EQ(WS::Invokesend(tcp.ClientSocket(), "EV", 2, 0).value(), 2);
        EXPECT_EQ(WS::InvokeWSAWaitForMultipleEvents(1U, &hEv, FALSE, 2000U, FALSE).value(), 0U);
        LocalWsaNetworkEvents netEv{};
        EXPECT_EQ(WS::InvokeWSAEnumNetworkEvents(tcp.ServerSocket(), hEv, &netEv).value(), 0);
        EXPECT_NE(netEv.lNetworkEvents & (kFdRead | kFdWrite), 0);
        EXPECT_EQ(WS::InvokeWSAEventSelect(tcp.ServerSocket(), nullptr, 0).value(), 0);
        EXPECT_NE(WS::InvokeWSACloseEvent(hEv).value(), 0);

        // WSADuplicateSocketW (protocol info snapshot for current process)
        std::array<std::uint8_t, 640U> dupProtoInfo{};
        EXPECT_EQ(WS::InvokeWSADuplicateSocketW(tcp.ClientSocket(), ::GetCurrentProcessId(), dupProtoInfo.data()).value(), 0);

        // Explicit socket/WSASocketA/WSASocketW + bind/listen/connect/accept/shutdown/closesocket
        const std::uintptr_t sListen = WS::InvokeWSASocketW(kAfInet, kSockStream, kIpProtoTcp, nullptr, 0U, 0U).value();
        ASSERT_NE(sListen, kInvalidSocket);
        std::int32_t one = 1;
        CbNt::Testing::ExpectValEq(WS::Invokesetsockopt(sListen, kSolSocket, kSoReuseAddr, std::bit_cast<const char*>(&one), sizeof(one)), 0ULL, "Invokesetsockopt");
        LocalSockAddrIn bindAddr{};
        bindAddr.sinFamily = static_cast<std::uint16_t>(kAfInet);
        bindAddr.sinAddr = loNet;
        bindAddr.sinPort = 0U;
        ASSERT_EQ(WS::Invokebind(sListen, &bindAddr, sizeof(bindAddr)).value(), 0);
        std::int32_t boundLen = static_cast<std::int32_t>(sizeof(bindAddr));
        ASSERT_EQ(WS::Invokegetsockname(sListen, &bindAddr, &boundLen).value(), 0);
        ASSERT_EQ(WS::Invokelisten(sListen, 1).value(), 0);

        const std::uintptr_t sCli = WS::InvokeWSASocketA(kAfInet, kSockStream, kIpProtoTcp, nullptr, 0U, 0U).value();
        ASSERT_NE(sCli, kInvalidSocket);
        ASSERT_EQ(WS::Invokeconnect(sCli, &bindAddr, sizeof(bindAddr)).value(), 0);
        LocalSockAddrIn accPeer{};
        std::int32_t accLen = static_cast<std::int32_t>(sizeof(accPeer));
        const std::uintptr_t sAcc = WS::Invokeaccept(sListen, &accPeer, &accLen).value();
        ASSERT_NE(sAcc, kInvalidSocket);
        EXPECT_EQ(WS::Invokeshutdown(sCli, kSdSend).value(), 0);
        EXPECT_EQ(WS::Invokeclosesocket(sAcc).value(), 0);
        EXPECT_EQ(WS::Invokeclosesocket(sCli).value(), 0);
        EXPECT_EQ(WS::Invokeclosesocket(sListen).value(), 0);

        // Basic socket() + invalid socket error path
        const std::uintptr_t sBasic = WS::Invokesocket(kAfInet, kSockStream, kIpProtoTcp).value();
        ASSERT_NE(sBasic, kInvalidSocket);
        EXPECT_EQ(WS::Invokeclosesocket(sBasic).value(), 0);
        EXPECT_EQ(WS::Invokeclosesocket(kInvalidSocket).value(), -1);
        EXPECT_EQ(WS::InvokeWSAGetLastError().value(), kWsaENotSock);
    }

    // Live loopback UDP round-trip (sendto/recvfrom + WSASendTo/WSARecvFrom)
    {
        T::ScopedLoopbackUdpPair udp{};
        ASSERT_TRUE(udp.Valid());

        LocalSockAddrIn dstB{};
        dstB.sinFamily = static_cast<std::uint16_t>(kAfInet);
        dstB.sinAddr = loNet;
        dstB.sinPort = WS::Invokehtons(udp.PortB()).value();

        const char dgram1[] = "CBNT_UDP_DGRAM_1";
        ASSERT_EQ(WS::Invokesendto(udp.SocketA(), dgram1, 16, 0, &dstB, sizeof(dstB)).value(), 16);

        char rxBuf1[32]{};
        LocalSockAddrIn fromAddr{};
        std::int32_t fromLen = static_cast<std::int32_t>(sizeof(fromAddr));
        ASSERT_EQ(WS::Invokerecvfrom(udp.SocketB(), rxBuf1, 16, 0, &fromAddr, &fromLen).value(), 16);
        EXPECT_EQ(std::memcmp(rxBuf1, dgram1, 16U), 0);
        EXPECT_EQ(WS::Invokentohs(fromAddr.sinPort).value(), udp.PortA());

        char dgram2[] = "CBNT_WSA_DGRAM_2";
        LocalWsaBuf wsaTx{ 16U, &dgram2[0] };
        std::uint32_t sentBytes = 0U;
        ASSERT_EQ(WS::InvokeWSASendTo(udp.SocketA(), &wsaTx, 1U, &sentBytes, 0U, &dstB, sizeof(dstB), nullptr, nullptr).value(), 0);
        EXPECT_EQ(sentBytes, 16U);

        char rxBuf2[32]{};
        LocalWsaBuf wsaRx{ 16U, &rxBuf2[0] };
        std::uint32_t recvBytes = 0U, rxFlags = 0U;
        fromLen = static_cast<std::int32_t>(sizeof(fromAddr));
        ASSERT_EQ(WS::InvokeWSARecvFrom(udp.SocketB(), &wsaRx, 1U, &recvBytes, &rxFlags, &fromAddr, &fromLen, nullptr, nullptr).value(), 0);
        EXPECT_EQ(recvBytes, 16U);
        EXPECT_EQ(std::memcmp(rxBuf2, dgram2, 16U), 0);
    }

    EXPECT_EQ(WS::InvokeWSACleanup().value(), 0);
    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}

TEST(Func_NetworkRpc, DnsApiOfflineValidationRecordsWireFormatAndConfig)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // Offline name validation (W, A, UTF8) + negative error path
    EXPECT_EQ(DNS::InvokeDnsValidateName_W(L"cbnt.example.com", 0U).value(), ERROR_SUCCESS);
    EXPECT_EQ(DNS::InvokeDnsValidateName_A("cbnt.example.com", 0U).value(), ERROR_SUCCESS);
    EXPECT_EQ(DNS::InvokeDnsValidateName_UTF8("cbnt.example.com", 0U).value(), ERROR_SUCCESS);
    EXPECT_NE(DNS::InvokeDnsValidateName_W(L"bad..host", 0U).value(), ERROR_SUCCESS);
    EXPECT_NE(DNS::InvokeDnsValidateName_A("bad..host", 0U).value(), ERROR_SUCCESS);

    // Case-insensitive DNS name comparison
    EXPECT_NE(DNS::InvokeDnsNameCompare_W(L"Example.COM", L"example.com").value(), 0);
    EXPECT_EQ(DNS::InvokeDnsNameCompare_W(L"alpha.com", L"beta.com").value(), 0);
    EXPECT_NE(DNS::InvokeDnsNameCompare_A("Example.COM", "example.com").value(), 0);
    EXPECT_EQ(DNS::InvokeDnsNameCompare_A("alpha.com", "beta.com").value(), 0);

    // Type-to-string lookup
    const char* typeAStr = DNS::InvokeDnsRecordStringForType(1U).value();
    ASSERT_NE(typeAStr, nullptr);
    EXPECT_STREQ(typeAStr, "A");
    const char* typeAaaaStr = DNS::InvokeDnsRecordStringForType(28U).value();
    ASSERT_NE(typeAaaaStr, nullptr);
    EXPECT_STREQ(typeAaaaStr, "AAAA");

    // Wire-format DNS question buffer serialization (W & UTF8, zero network)
    std::array<std::uint8_t, 2048U> wireBufW{};
    std::uint32_t wireLenW = static_cast<std::uint32_t>(wireBufW.size());
    ASSERT_NE(DNS::InvokeDnsWriteQuestionToBuffer_W(wireBufW.data(), &wireLenW, L"cbnt.local", 1U, 0x1234U, TRUE).value(), 0);
    EXPECT_GE(wireLenW, 28U);

    std::array<std::uint8_t, 2048U> wireBufU{};
    std::uint32_t wireLenU = static_cast<std::uint32_t>(wireBufU.size());
    ASSERT_NE(DNS::InvokeDnsWriteQuestionToBuffer_UTF8(wireBufU.data(), &wireLenU, "cbnt.local", 1U, 0x5678U, TRUE).value(), 0);
    EXPECT_GE(wireLenU, 28U);

    // Local DNS_RECORD copy, compare, set-copy, set-compare, detach, free
    wchar_t recName[] = L"loopback.cbnt.local";
    LocalDnsRecordA srcRec{};
    srcRec.pNext = nullptr;
    srcRec.pName = &recName[0];
    srcRec.wType = 1U; // DNS_TYPE_A
    srcRec.wDataLength = 4U;
    srcRec.flags = (1U << 3U); // DnsCharSetUnicode
    srcRec.dwTtl = 60U;
    srcRec.ipAddress = 0x0100007FU; // 127.0.0.1

    auto* copy1 = static_cast<LocalDnsRecordA*>(DNS::InvokeDnsRecordCopyEx(&srcRec, 1U, 1U).value());
    ASSERT_NE(copy1, nullptr);
    EXPECT_NE(DNS::InvokeDnsRecordCompare(&srcRec, copy1).value(), 0);
    copy1->ipAddress = 0x0200007FU;
    EXPECT_EQ(DNS::InvokeDnsRecordCompare(&srcRec, copy1).value(), 0);
    copy1->ipAddress = 0x0100007FU;

    auto* setCopy = static_cast<LocalDnsRecordA*>(DNS::InvokeDnsRecordSetCopyEx(&srcRec, 1U, 1U).value());
    ASSERT_NE(setCopy, nullptr);
    void* diff1 = nullptr;
    void* diff2 = nullptr;
    EXPECT_NE(DNS::InvokeDnsRecordSetCompare(copy1, setCopy, &diff1, &diff2).value(), 0);
    EXPECT_EQ(diff1, nullptr);
    EXPECT_EQ(diff2, nullptr);

    void* detachedTail = DNS::InvokeDnsRecordSetDetach(setCopy).value();
    EXPECT_EQ(detachedTail, nullptr);

    T::ExpectVoidOk(DNS::InvokeDnsRecordListFree(copy1, 1U), "DnsRecordListFree[copy1]");
    T::ExpectVoidOk(DNS::InvokeDnsRecordListFree(setCopy, 1U), "DnsRecordListFree[setCopy]");

    // Read-only local DNS config query (DnsConfigHostName_W = 1)
    std::uint32_t hostCfgBytes = 0U;
    CbNt::Testing::ExpectValIn(DNS::InvokeDnsQueryConfig(1U, 0U, nullptr, nullptr, nullptr, &hostCfgBytes), { 0ULL, 14ULL, 87ULL, 122ULL, 234ULL }, "InvokeDnsQueryConfig");
    if (hostCfgBytes > 0U && hostCfgBytes < 4096U)
    {
        std::vector<std::uint8_t> cfgBuf(hostCfgBytes);
        EXPECT_EQ(DNS::InvokeDnsQueryConfig(1U, 0U, nullptr, nullptr, cfgBuf.data(), &hostCfgBytes).value(), ERROR_SUCCESS);
    }

    // DnsFree on nullptr is safe no-op
    static_cast<void>(DNS::InvokeDnsFree(nullptr, 0U));
    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}

TEST(Func_NetworkRpc, WinHttpLoopbackGetPostHeadUrlTimeAndOptions)
{
    T::ScopedHandleLeakGuard leakGuard{};

    EXPECT_NE(WH::InvokeWinHttpCheckPlatform().value(), 0);

    // URL crack + create round-trip
    wchar_t schemeBuf[16]{};
    wchar_t hostBuf[64]{};
    wchar_t pathBuf[64]{};
    wchar_t extraBuf[64]{};
    LocalUrlComponents comp{};
    comp.dwStructSize = sizeof(comp);
    comp.scheme = schemeBuf;
    comp.dwSchemeLength = 16U;
    comp.hostName = hostBuf;
    comp.dwHostNameLength = 64U;
    comp.urlPath = pathBuf;
    comp.dwUrlPathLength = 64U;
    comp.extraInfo = extraBuf;
    comp.dwExtraInfoLength = 64U;

    const wchar_t urlIn[] = L"http://127.0.0.1:8080/api/v1?x=1";
    ASSERT_NE(WH::InvokeWinHttpCrackUrl(urlIn, 0U, 0U, &comp).value(), 0);
    EXPECT_EQ(comp.nScheme, 1);
    EXPECT_EQ(comp.nPort, 8080U);
    EXPECT_STREQ(hostBuf, L"127.0.0.1");
    EXPECT_STREQ(pathBuf, L"/api/v1");
    EXPECT_STREQ(extraBuf, L"?x=1");

    wchar_t urlOut[128]{};
    std::uint32_t urlOutLen = 128U;
    ASSERT_NE(WH::InvokeWinHttpCreateUrl(&comp, 0U, urlOut, &urlOutLen).value(), 0);
    EXPECT_STREQ(urlOut, urlIn);

    // HTTP RFC-1123 time round-trip
    SYSTEMTIME stIn{};
    stIn.wYear = 2026U;
    stIn.wMonth = 12U;
    stIn.wDay = 7U;
    stIn.wDayOfWeek = 1U;
    stIn.wHour = 12U;
    stIn.wMinute = 34U;
    stIn.wSecond = 56U;
    wchar_t httpDate[64]{};
    ASSERT_NE(WH::InvokeWinHttpTimeFromSystemTime(&stIn, httpDate).value(), 0);
    SYSTEMTIME stOut{};
    ASSERT_NE(WH::InvokeWinHttpTimeToSystemTime(httpDate, &stOut).value(), 0);
    EXPECT_EQ(stOut.wYear, 2026U);
    EXPECT_EQ(stOut.wMonth, 12U);
    EXPECT_EQ(stOut.wDay, 7U);
    EXPECT_EQ(stOut.wHour, 12U);
    EXPECT_EQ(stOut.wMinute, 34U);
    EXPECT_EQ(stOut.wSecond, 56U);

    // Proxy config read-only queries
    LocalWinHttpProxyInfo defProxy{};
    if (WH::InvokeWinHttpGetDefaultProxyConfiguration(&defProxy).value() != 0)
    {
        if (defProxy.proxy != nullptr)
        {
            ::GlobalFree(defProxy.proxy);
        }
        if (defProxy.proxyBypass != nullptr)
        {
            ::GlobalFree(defProxy.proxyBypass);
        }
    }
    LocalWinHttpIeProxyConfig ieProxy{};
    if (WH::InvokeWinHttpGetIEProxyConfigForCurrentUser(&ieProxy).value() != 0)
    {
        if (ieProxy.autoConfigUrl != nullptr)
        {
            ::GlobalFree(ieProxy.autoConfigUrl);
        }
        if (ieProxy.proxy != nullptr)
        {
            ::GlobalFree(ieProxy.proxy);
        }
        if (ieProxy.proxyBypass != nullptr)
        {
            ::GlobalFree(ieProxy.proxyBypass);
        }
    }

    // Live loopback HTTP round-trips against ScopedLocalHttpServer (127.0.0.1)
    T::ScopedLocalHttpServer srv{};
    ASSERT_TRUE(srv.Valid());

    void* hSession = WH::InvokeWinHttpOpen(L"CbNtTest/0.6", kWinHttpAccessTypeNoProxy, nullptr, nullptr, 0U).value();
    ASSERT_NE(hSession, nullptr);
    EXPECT_NE(WH::InvokeWinHttpSetTimeouts(hSession, 2000, 2000, 2000, 2000).value(), 0);

    std::uint32_t connTimeout = 2500U;
    EXPECT_NE(WH::InvokeWinHttpSetOption(hSession, kWinHttpOptionConnectTimeout, &connTimeout, sizeof(connTimeout)).value(), 0);
    std::uint32_t queriedTimeout = 0U;
    std::uint32_t qLen = sizeof(queriedTimeout);
    EXPECT_NE(WH::InvokeWinHttpQueryOption(hSession, kWinHttpOptionConnectTimeout, &queriedTimeout, &qLen).value(), 0);
    EXPECT_EQ(queriedTimeout, 2500U);

    void* hConnect = WH::InvokeWinHttpConnect(hSession, L"127.0.0.1", srv.Port(), 0U).value();
    ASSERT_NE(hConnect, nullptr);

    // 1. GET /test verifying 200, custom header X-CbNt-Test: verified, and body "CBNT_LOOPBACK_OK"
    {
        void* hReq = WH::InvokeWinHttpOpenRequest(hConnect, L"GET", L"/test", nullptr, nullptr, nullptr, 0U).value();
        ASSERT_NE(hReq, nullptr);
        EXPECT_NE(WH::InvokeWinHttpAddRequestHeaders(hReq, L"X-Client: CbNt\r\n", static_cast<std::uint32_t>(-1), kWinHttpAddReqFlagAdd).value(), 0);
        ASSERT_NE(WH::InvokeWinHttpSendRequest(hReq, nullptr, 0U, nullptr, 0U, 0U, 0U).value(), 0);
        ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hReq, nullptr).value(), 0);

        std::uint32_t statusCode = 0U;
        std::uint32_t statusLen = sizeof(statusCode);
        ASSERT_NE(WH::InvokeWinHttpQueryHeaders(
            hReq, kWinHttpQueryStatusCode | kWinHttpQueryFlagNumber, nullptr, &statusCode, &statusLen, nullptr).value(), 0);
        EXPECT_EQ(statusCode, 200U);

        wchar_t hdrVal[64]{};
        std::uint32_t hdrBytes = sizeof(hdrVal);
        ASSERT_NE(WH::InvokeWinHttpQueryHeaders(
            hReq, kWinHttpQueryCustom, L"X-CbNt-Test", hdrVal, &hdrBytes, nullptr).value(), 0);
        EXPECT_STREQ(hdrVal, L"verified");

        std::uint32_t avail = 0U;
        ASSERT_NE(WH::InvokeWinHttpQueryDataAvailable(hReq, &avail).value(), 0);
        EXPECT_EQ(avail, 16U);
        char body[32]{};
        std::uint32_t readBytes = 0U;
        ASSERT_NE(WH::InvokeWinHttpReadData(hReq, body, avail, &readBytes).value(), 0);
        EXPECT_EQ(readBytes, 16U);
        EXPECT_EQ(std::memcmp(body, "CBNT_LOOPBACK_OK", 16U), 0);

        EXPECT_NE(WH::InvokeWinHttpCloseHandle(hReq).value(), 0);
    }

    // 2. POST /echo with inline optional body verifying exact echo
    {
        void* hReq = WH::InvokeWinHttpOpenRequest(hConnect, L"POST", L"/echo", nullptr, nullptr, nullptr, 0U).value();
        ASSERT_NE(hReq, nullptr);
        char payload[] = "CBNT_POST_ECHO_77";
        ASSERT_NE(WH::InvokeWinHttpSendRequest(hReq, nullptr, 0U, payload, 17U, 17U, 0U).value(), 0);
        ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hReq, nullptr).value(), 0);

        std::uint32_t statusCode = 0U;
        std::uint32_t statusLen = sizeof(statusCode);
        ASSERT_NE(WH::InvokeWinHttpQueryHeaders(
            hReq, kWinHttpQueryStatusCode | kWinHttpQueryFlagNumber, nullptr, &statusCode, &statusLen, nullptr).value(), 0);
        EXPECT_EQ(statusCode, 200U);

        std::string rxBody;
        for (;;)
        {
            std::uint32_t avail = 0U;
            ASSERT_NE(WH::InvokeWinHttpQueryDataAvailable(hReq, &avail).value(), 0);
            if (avail == 0U)
            {
                break;
            }
            const std::size_t off = rxBody.size();
            rxBody.resize(off + avail);
            std::uint32_t got = 0U;
            ASSERT_NE(WH::InvokeWinHttpReadData(hReq, rxBody.data() + off, avail, &got).value(), 0);
            rxBody.resize(off + got);
        }
        EXPECT_EQ(rxBody, "CBNT_POST_ECHO_77");
        EXPECT_NE(WH::InvokeWinHttpCloseHandle(hReq).value(), 0);
    }

    // 3. POST /write streaming via WinHttpWriteData
    {
        void* hReq = WH::InvokeWinHttpOpenRequest(hConnect, L"POST", L"/write", nullptr, nullptr, nullptr, 0U).value();
        ASSERT_NE(hReq, nullptr);
        const char streamData[] = "CBNT_STREAM";
        ASSERT_NE(WH::InvokeWinHttpSendRequest(hReq, nullptr, 0U, nullptr, 0U, 11U, 0U).value(), 0);
        std::uint32_t written = 0U;
        ASSERT_NE(WH::InvokeWinHttpWriteData(hReq, streamData, 11U, &written).value(), 0);
        EXPECT_EQ(written, 11U);
        ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hReq, nullptr).value(), 0);
        std::uint32_t statusCode = 0U;
        std::uint32_t statusLen = sizeof(statusCode);
        ASSERT_NE(WH::InvokeWinHttpQueryHeaders(
            hReq, kWinHttpQueryStatusCode | kWinHttpQueryFlagNumber, nullptr, &statusCode, &statusLen, nullptr).value(), 0);
        EXPECT_EQ(statusCode, 200U);
        EXPECT_NE(WH::InvokeWinHttpCloseHandle(hReq).value(), 0);
    }

    // 4. HEAD / verifying 200 and zero body bytes
    {
        void* hReq = WH::InvokeWinHttpOpenRequest(hConnect, L"HEAD", L"/", nullptr, nullptr, nullptr, 0U).value();
        ASSERT_NE(hReq, nullptr);
        ASSERT_NE(WH::InvokeWinHttpSendRequest(hReq, nullptr, 0U, nullptr, 0U, 0U, 0U).value(), 0);
        ASSERT_NE(WH::InvokeWinHttpReceiveResponse(hReq, nullptr).value(), 0);
        std::uint32_t statusCode = 0U;
        std::uint32_t statusLen = sizeof(statusCode);
        ASSERT_NE(WH::InvokeWinHttpQueryHeaders(
            hReq, kWinHttpQueryStatusCode | kWinHttpQueryFlagNumber, nullptr, &statusCode, &statusLen, nullptr).value(), 0);
        EXPECT_EQ(statusCode, 200U);
        std::uint32_t avail = 99U;
        ASSERT_NE(WH::InvokeWinHttpQueryDataAvailable(hReq, &avail).value(), 0);
        EXPECT_EQ(avail, 0U);
        EXPECT_NE(WH::InvokeWinHttpCloseHandle(hReq).value(), 0);
    }

    EXPECT_NE(WH::InvokeWinHttpCloseHandle(hConnect).value(), 0);
    EXPECT_NE(WH::InvokeWinHttpCloseHandle(hSession).value(), 0);

    // Verify zero handle leak across a warm WinHTTP open/close cycle
    T::ScopedHandleLeakGuard warmLeak{};
    void* hWarm = WH::InvokeWinHttpOpen(L"CbNtWarm/0.6", kWinHttpAccessTypeNoProxy, nullptr, nullptr, 0U).value();
    ASSERT_NE(hWarm, nullptr);
    EXPECT_NE(WH::InvokeWinHttpCloseHandle(hWarm).value(), 0);
    EXPECT_LE(warmLeak.DeltaHandles(), 8);
    EXPECT_LE(leakGuard.DeltaHandles(), 256);
}

TEST(Func_NetworkRpc, RpcRt4UuidBindingsProtseqsAndDiagnostics)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. UUID lifecycle (Create, Sequential, Nil, IsNil, Compare, Equal, Hash, ToString/FromString A/W)
    LocalUuid u1{}, u2{}, uNil{};
    ASSERT_EQ(RPC::InvokeUuidCreate(&u1).value(), kRpcSOk);
    const std::int32_t seqSt = RPC::InvokeUuidCreateSequential(&u2).value();
    EXPECT_TRUE(seqSt == kRpcSOk || seqSt == 1824); // RPC_S_UUID_LOCAL_ONLY
    ASSERT_EQ(RPC::InvokeUuidCreateNil(&uNil).value(), kRpcSOk);

    std::int32_t st = -1;
    EXPECT_NE(RPC::InvokeUuidIsNil(&uNil, &st).value(), 0);
    EXPECT_EQ(st, kRpcSOk);
    EXPECT_EQ(RPC::InvokeUuidIsNil(&u1, &st).value(), 0);
    EXPECT_EQ(st, kRpcSOk);

    EXPECT_NE(RPC::InvokeUuidEqual(&u1, &u1, &st).value(), 0);
    EXPECT_EQ(RPC::InvokeUuidEqual(&u1, &uNil, &st).value(), 0);
    EXPECT_EQ(RPC::InvokeUuidCompare(&u1, &u1, &st).value(), 0);
    EXPECT_NE(RPC::InvokeUuidCompare(&u1, &uNil, &st).value(), 0);
    CbNt::Testing::ExpectValNe(RPC::InvokeUuidHash(&u1, &st), 0ULL, "InvokeUuidHash");
    EXPECT_EQ(st, kRpcSOk);

    std::uint8_t* strA = nullptr;
    ASSERT_EQ(RPC::InvokeUuidToStringA(&u1, &strA).value(), kRpcSOk);
    ASSERT_NE(strA, nullptr);
    LocalUuid u1BackA{};
    ASSERT_EQ(RPC::InvokeUuidFromStringA(strA, &u1BackA).value(), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &u1BackA, sizeof(u1)), 0);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&strA).value(), kRpcSOk);

    std::uint16_t* strW = nullptr;
    ASSERT_EQ(RPC::InvokeUuidToStringW(&u1, &strW).value(), kRpcSOk);
    ASSERT_NE(strW, nullptr);
    LocalUuid u1BackW{};
    ASSERT_EQ(RPC::InvokeUuidFromStringW(strW, &u1BackW).value(), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &u1BackW, sizeof(u1)), 0);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&strW).value(), kRpcSOk);

    // 2. String bindings & handles (A & W)
    std::uint8_t protA[] = "ncalrpc";
    std::uint8_t epA[] = "cbnt_ep_a";
    std::uint8_t* sbA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingComposeA(nullptr, protA, nullptr, epA, nullptr, &sbA).value(), kRpcSOk);
    ASSERT_NE(sbA, nullptr);
    std::uint8_t* pProtA = nullptr;
    std::uint8_t* pEpA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingParseA(sbA, nullptr, &pProtA, nullptr, &pEpA, nullptr).value(), kRpcSOk);
    EXPECT_STREQ(std::bit_cast<const char*>(pProtA), "ncalrpc");
    EXPECT_STREQ(std::bit_cast<const char*>(pEpA), "cbnt_ep_a");
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&pProtA).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&pEpA).value(), kRpcSOk);

    void* hBindA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingFromStringBindingA(sbA, &hBindA).value(), kRpcSOk);
    ASSERT_NE(hBindA, nullptr);
    std::uint8_t* roundA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingToStringBindingA(hBindA, &roundA).value(), kRpcSOk);
    ASSERT_NE(roundA, nullptr);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&roundA).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBindA).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeA(&sbA).value(), kRpcSOk);

    std::uint16_t protW[] = { u'n', u'c', u'a', u'l', u'r', u'p', u'c', 0 };
    std::uint16_t epW[] = { u'c', u'b', u'n', u't', u'_', u'e', u'p', u'_', u'w', 0 };
    std::uint16_t* sbW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingComposeW(nullptr, protW, nullptr, epW, nullptr, &sbW).value(), kRpcSOk);
    ASSERT_NE(sbW, nullptr);
    std::uint16_t* pProtW = nullptr;
    std::uint16_t* pEpW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcStringBindingParseW(sbW, nullptr, &pProtW, nullptr, &pEpW, nullptr).value(), kRpcSOk);
    EXPECT_STREQ(std::bit_cast<const wchar_t*>(pProtW), L"ncalrpc");
    EXPECT_STREQ(std::bit_cast<const wchar_t*>(pEpW), L"cbnt_ep_w");
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&pProtW).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&pEpW).value(), kRpcSOk);

    void* hBindW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingFromStringBindingW(sbW, &hBindW).value(), kRpcSOk);
    ASSERT_NE(hBindW, nullptr);
    void* hCopy = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingCopy(hBindW, &hCopy).value(), kRpcSOk);
    ASSERT_NE(hCopy, nullptr);

    EXPECT_EQ(RPC::InvokeRpcBindingSetObject(hCopy, &u1).value(), kRpcSOk);
    LocalUuid queriedUuid{};
    EXPECT_EQ(RPC::InvokeRpcBindingInqObject(hCopy, &queriedUuid).value(), kRpcSOk);
    EXPECT_EQ(std::memcmp(&u1, &queriedUuid, sizeof(u1)), 0);

    EXPECT_EQ(RPC::InvokeRpcBindingSetOption(hCopy, kRpcCOptCallTimeout, 1000U).value(), kRpcSOk);
    std::uintptr_t optVal = 0U;
    EXPECT_EQ(RPC::InvokeRpcBindingInqOption(hCopy, kRpcCOptCallTimeout, &optVal).value(), kRpcSOk);
    EXPECT_EQ(optVal, 1000U);

    std::uint32_t comTimeout = 0U;
    EXPECT_EQ(RPC::InvokeRpcMgmtInqComTimeout(hCopy, &comTimeout).value(), kRpcSOk);

    std::uint16_t* roundW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingToStringBindingW(hCopy, &roundW).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&roundW).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingReset(hCopy).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hCopy).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcBindingFree(&hBindW).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcStringFreeW(&sbW).value(), kRpcSOk);

    // 3. Protseq validation & enumeration, stats & error utilities
    EXPECT_EQ(RPC::InvokeRpcNetworkIsProtseqValidA(protA).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeRpcNetworkIsProtseqValidW(protW).value(), kRpcSOk);
    std::uint8_t badProtA[] = "not_a_protseq";
    EXPECT_NE(RPC::InvokeRpcNetworkIsProtseqValidA(badProtA).value(), kRpcSOk);

    void* vecA = nullptr;
    ASSERT_EQ(RPC::InvokeRpcNetworkInqProtseqsA(&vecA).value(), kRpcSOk);
    ASSERT_NE(vecA, nullptr);
    EXPECT_GT(static_cast<const LocalRpcProtseqVector*>(vecA)->count, 0U);
    EXPECT_EQ(RPC::InvokeRpcProtseqVectorFreeA(&vecA).value(), kRpcSOk);

    void* vecW = nullptr;
    ASSERT_EQ(RPC::InvokeRpcNetworkInqProtseqsW(&vecW).value(), kRpcSOk);
    ASSERT_NE(vecW, nullptr);
    EXPECT_GT(static_cast<const LocalRpcProtseqVector*>(vecW)->count, 0U);
    EXPECT_EQ(RPC::InvokeRpcProtseqVectorFreeW(&vecW).value(), kRpcSOk);

    void* stats = nullptr;
    if (RPC::InvokeRpcMgmtInqStats(nullptr, &stats).value() == kRpcSOk && stats != nullptr)
    {
        EXPECT_EQ(RPC::InvokeRpcMgmtStatsVectorFree(&stats).value(), kRpcSOk);
    }

    EXPECT_EQ(RPC::InvokeI_RpcMapWin32Status(0).value(), 0);
    std::array<std::uint8_t, 256U> dceA{};
    std::array<std::uint16_t, 256U> dceW{};
    EXPECT_EQ(RPC::InvokeDceErrorInqTextA(0, dceA.data()).value(), kRpcSOk);
    EXPECT_EQ(RPC::InvokeDceErrorInqTextW(0, dceW.data()).value(), kRpcSOk);
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcExceptionFilter(0xC0000005U), 0ULL, "InvokeRpcExceptionFilter");
    static_cast<void>(RPC::InvokeRpcErrorClearInformation());
    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}
