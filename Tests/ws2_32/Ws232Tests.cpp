#include "TestHelpers.h"

#include <array>
#include <string>

TEST(Ws232Networking, StartupByteOrderPtonNtopAddrInfoAndLoopbackUdpBind)
{
    auto fnStartup = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnWSAStartup>("WSAStartup");
    auto fnCleanup = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnWSACleanup>("WSACleanup");
    auto fnHtons = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnhtons>("htons");
    auto fnNtohs = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnntohs>("ntohs");
    auto fnHtonl = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnhtonl>("htonl");
    auto fnNtohl = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnntohl>("ntohl");
    auto fnPton = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFninet_pton>("inet_pton");
    auto fnNtop = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFninet_ntop>("inet_ntop");
    auto fnHost = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFngethostname>("gethostname");
    auto fnGetAddr = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFngetaddrinfo>("getaddrinfo");
    auto fnFreeAddr = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnfreeaddrinfo>("freeaddrinfo");
    auto fnSocket = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnsocket>("socket");
    auto fnBind = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnbind>("bind");
    auto fnSockName = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFngetsockname>("getsockname");
    auto fnCloseSock = CbNt::Ws2_32::Resolve<CbNt::Ws2_32::TFnclosesocket>("closesocket");

    ASSERT_TRUE(fnStartup.has_value());
    ASSERT_TRUE(fnCleanup.has_value());
    ASSERT_TRUE(fnHtons.has_value());
    ASSERT_TRUE(fnNtohs.has_value());
    ASSERT_TRUE(fnHtonl.has_value());
    ASSERT_TRUE(fnNtohl.has_value());
    ASSERT_TRUE(fnPton.has_value());
    ASSERT_TRUE(fnNtop.has_value());
    ASSERT_TRUE(fnHost.has_value());
    ASSERT_TRUE(fnGetAddr.has_value());
    ASSERT_TRUE(fnFreeAddr.has_value());
    ASSERT_TRUE(fnSocket.has_value());
    ASSERT_TRUE(fnBind.has_value());
    ASSERT_TRUE(fnSockName.has_value());
    ASSERT_TRUE(fnCloseSock.has_value());

    CbNt::Ws2_32::WsaData wsaData{};
    ASSERT_EQ((*fnStartup)(0x0202U, &wsaData), 0);
    struct ScopedWsa
    {
        CbNt::Ws2_32::TFnWSACleanup cleanupFn;
        ~ScopedWsa() noexcept
        {
            static_cast<void>(cleanupFn());
        }
    } wsaGuard{ *fnCleanup };

    EXPECT_EQ((*fnNtohs)((*fnHtons)(0x1234U)), 0x1234U);
    EXPECT_EQ((*fnNtohl)((*fnHtonl)(0x12345678U)), 0x12345678U);

    // IPv4 inet_pton / inet_ntop round-trip
    std::uint32_t ipv4{ 0 };
    ASSERT_EQ((*fnPton)(CbNt::Ws2_32::AddressFamilyInet, "127.0.0.1", &ipv4), 1);
    std::array<char, 64> addrStr{};
    ASSERT_NE((*fnNtop)(CbNt::Ws2_32::AddressFamilyInet, &ipv4, addrStr.data(), addrStr.size()), nullptr);
    EXPECT_EQ(std::string(addrStr.data()), "127.0.0.1");

    // Hostname & localhost getaddrinfo
    std::array<char, 256> hostBuf{};
    ASSERT_EQ((*fnHost)(hostBuf.data(), static_cast<std::int32_t>(hostBuf.size())), 0);
    EXPECT_GT(std::string(hostBuf.data()).size(), 0U);

    CbNt::Ws2_32::AddrInfo hints{};
    hints.family = CbNt::Ws2_32::AddressFamilyInet;
    hints.sockType = CbNt::Ws2_32::SocketTypeDgram;
    CbNt::Ws2_32::AddrInfo* res{ nullptr };
    ASSERT_EQ((*fnGetAddr)("127.0.0.1", nullptr, &hints, &res), 0);
    ASSERT_NE(res, nullptr);
    (*fnFreeAddr)(res);

    // Ephemeral loopback UDP bind + getsockname
    const CbNt::Ws2_32::SocketHandle sock = (*fnSocket)(
        CbNt::Ws2_32::AddressFamilyInet,
        CbNt::Ws2_32::SocketTypeDgram,
        CbNt::Ws2_32::IpProtoUdp);
    ASSERT_NE(sock, CbNt::Ws2_32::InvalidSocketValue);
    struct ScopedSocket
    {
        CbNt::Ws2_32::TFnclosesocket closeFn;
        CbNt::Ws2_32::SocketHandle s;
        ~ScopedSocket() noexcept
        {
            static_cast<void>(closeFn(s));
        }
    } sockGuard{ *fnCloseSock, sock };

    CbNt::Ws2_32::SockAddrIn bindAddr{};
    bindAddr.family = static_cast<std::uint16_t>(CbNt::Ws2_32::AddressFamilyInet);
    bindAddr.port = 0U;
    bindAddr.addr = ipv4;
    ASSERT_EQ((*fnBind)(sock, &bindAddr, static_cast<std::int32_t>(sizeof(bindAddr))), 0);

    CbNt::Ws2_32::SockAddrIn bound{};
    std::int32_t boundLen = static_cast<std::int32_t>(sizeof(bound));
    ASSERT_EQ((*fnSockName)(sock, &bound, &boundLen), 0);
    EXPECT_NE((*fnNtohs)(bound.port), 0U);
}

TEST(Ws232ExportAvailability, CoreWinsockExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ws2_32::ModuleName, "WSAStartup"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ws2_32::ModuleName, "inet_pton"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ws2_32::ModuleName, "getaddrinfo"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ws2_32::ModuleName, "socket"));
}
