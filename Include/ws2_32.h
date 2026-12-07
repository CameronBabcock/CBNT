#pragma once

/// @file ws2_32.h
/// @brief Verified C++23 declarations and resolvers for ws2_32.dll (Windows Sockets 2).
/// @note Self-contained ABI-exact definitions that compile cleanly alongside <Windows.h> without
///       requiring <winsock2.h> macro ordering workarounds.

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::Ws2_32
{
    inline constexpr const wchar_t* ModuleName = L"ws2_32.dll";

    using SocketHandle = std::uintptr_t;
    inline constexpr SocketHandle InvalidSocketValue = ~static_cast<SocketHandle>(0U);

    inline constexpr std::int32_t AddressFamilyInet = 2;
    inline constexpr std::int32_t AddressFamilyInet6 = 23;
    inline constexpr std::int32_t SocketTypeDgram = 2;
    inline constexpr std::int32_t IpProtoUdp = 17;

    /// @brief ABI-exact mirror of WSADATA (x64 & x86).
    struct WsaData
    {
        std::uint16_t version{ 0 };
        std::uint16_t highVersion{ 0 };
#if CBNT_TARGET_64BIT
        std::uint16_t maxSockets{ 0 };
        std::uint16_t maxUdpDg{ 0 };
        char* vendorInfo{ nullptr };
        char description[257]{};
        char systemStatus[129]{};
#else
        char description[257]{};
        char systemStatus[129]{};
        std::uint16_t maxSockets{ 0 };
        std::uint16_t maxUdpDg{ 0 };
        char* vendorInfo{ nullptr };
#endif
    };

    /// @brief ABI-exact mirror of sockaddr_in (IPv4 socket address).
    struct SockAddrIn
    {
        std::uint16_t family{ 0 };
        std::uint16_t port{ 0 };
        std::uint32_t addr{ 0 };
        std::uint8_t zero[8]{};
    };

    /// @brief ABI-exact mirror of addrinfo.
    struct AddrInfo
    {
        std::int32_t flags{ 0 };
        std::int32_t family{ 0 };
        std::int32_t sockType{ 0 };
        std::int32_t protocol{ 0 };
        std::size_t addrLen{ 0 };
        char* canonName{ nullptr };
        void* addr{ nullptr };
        AddrInfo* next{ nullptr };
    };

#if CBNT_TARGET_64BIT
    static_assert(sizeof(WsaData) == 408, "WsaData x64 ABI size mismatch");
    static_assert(sizeof(SockAddrIn) == 16, "SockAddrIn ABI size mismatch");
    static_assert(sizeof(AddrInfo) == 48, "AddrInfo x64 ABI size mismatch");
#endif

    // --- Family: Winsock Lifecycle & Byte Order ---
    using TFnWSAStartup = std::int32_t(CBNT_WINAPI*)(std::uint16_t versionRequested, WsaData* wsaData);
    using TFnWSACleanup = std::int32_t(CBNT_WINAPI*)();
    using TFnWSAGetLastError = std::int32_t(CBNT_WINAPI*)();
    using TFnhtons = std::uint16_t(CBNT_WINAPI*)(std::uint16_t hostShort);
    using TFnhtonl = std::uint32_t(CBNT_WINAPI*)(std::uint32_t hostLong);
    using TFnntohs = std::uint16_t(CBNT_WINAPI*)(std::uint16_t netShort);
    using TFnntohl = std::uint32_t(CBNT_WINAPI*)(std::uint32_t netLong);

    // --- Family: Address Presentation & Resolution ---
    using TFninet_pton = std::int32_t(CBNT_WINAPI*)(std::int32_t family, const char* addrString, void* addrBuf);
    using TFninet_ntop = const char*(CBNT_WINAPI*)(
        std::int32_t family,
        const void* addrBuf,
        char* stringBuf,
        std::size_t stringBufSize);
    using TFngethostname = std::int32_t(CBNT_WINAPI*)(char* name, std::int32_t nameLen);
    using TFngetaddrinfo = std::int32_t(CBNT_WINAPI*)(
        const char* nodeName,
        const char* serviceName,
        const AddrInfo* hints,
        AddrInfo** result);
    using TFnfreeaddrinfo = void(CBNT_WINAPI*)(AddrInfo* addrInfo);

    // --- Family: Core Socket Operations ---
    using TFnsocket = SocketHandle(CBNT_WINAPI*)(std::int32_t af, std::int32_t type, std::int32_t protocol);
    using TFnbind = std::int32_t(CBNT_WINAPI*)(SocketHandle s, const void* name, std::int32_t nameLen);
    using TFngetsockname = std::int32_t(CBNT_WINAPI*)(SocketHandle s, void* name, std::int32_t* nameLen);
    using TFnclosesocket = std::int32_t(CBNT_WINAPI*)(SocketHandle s);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::Ws2_32
