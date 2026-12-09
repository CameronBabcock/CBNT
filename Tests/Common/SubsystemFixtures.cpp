/// @file SubsystemFixtures.cpp
/// @brief Implementation of RAII subsystem object factories (pipes, mailslots, sync, SD, SCM,
///        loopback TCP/UDP/HTTP servers, USER/GDI resources, INI & CRT files).

#include "SubsystemFixtures.h"

#include <array>
#include <bit>
#include <cstring>
#include <format>

namespace CbNt::Testing
{
namespace
{
constexpr std::uintptr_t kInvalidSock = static_cast<std::uintptr_t>(~std::uintptr_t{ 0U });

struct SockAddrInV4
{
    std::int16_t sinFamily;
    std::uint16_t sinPort;
    std::uint32_t sinAddr;
    std::array<char, 8U> sinZero;
};

struct WsaDataRaw
{
    std::uint16_t version;
    std::uint16_t highVersion;
    std::array<std::uint8_t, 512U> padding;
};

struct Ws2Api
{
    using TFnWSAStartup = int(WINAPI*)(std::uint16_t, WsaDataRaw*);
    using TFnWSACleanup = int(WINAPI*)();
    using TFnSocket = std::uintptr_t(WINAPI*)(int, int, int);
    using TFnCloseSocket = int(WINAPI*)(std::uintptr_t);
    using TFnBind = int(WINAPI*)(std::uintptr_t, const SockAddrInV4*, int);
    using TFnListen = int(WINAPI*)(std::uintptr_t, int);
    using TFnAccept = std::uintptr_t(WINAPI*)(std::uintptr_t, SockAddrInV4*, int*);
    using TFnConnect = int(WINAPI*)(std::uintptr_t, const SockAddrInV4*, int);
    using TFnGetSockName = int(WINAPI*)(std::uintptr_t, SockAddrInV4*, int*);
    using TFnSetSockOpt = int(WINAPI*)(std::uintptr_t, int, int, const char*, int);
    using TFnRecv = int(WINAPI*)(std::uintptr_t, char*, int, int);
    using TFnSend = int(WINAPI*)(std::uintptr_t, const char*, int, int);
    using TFnShutdown = int(WINAPI*)(std::uintptr_t, int);
    using TFnHtons = std::uint16_t(WINAPI*)(std::uint16_t);
    using TFnNtohs = std::uint16_t(WINAPI*)(std::uint16_t);
    using TFnHtonl = std::uint32_t(WINAPI*)(std::uint32_t);

    TFnWSAStartup wsaStartup{ nullptr };
    TFnWSACleanup wsaCleanup{ nullptr };
    TFnSocket socketFn{ nullptr };
    TFnCloseSocket closeSocket{ nullptr };
    TFnBind bindFn{ nullptr };
    TFnListen listenFn{ nullptr };
    TFnAccept acceptFn{ nullptr };
    TFnConnect connectFn{ nullptr };
    TFnGetSockName getSockName{ nullptr };
    TFnSetSockOpt setSockOpt{ nullptr };
    TFnRecv recvFn{ nullptr };
    TFnSend sendFn{ nullptr };
    TFnShutdown shutdownFn{ nullptr };
    TFnHtons htonsFn{ nullptr };
    TFnNtohs ntohsFn{ nullptr };
    TFnHtonl htonlFn{ nullptr };

    [[nodiscard]] bool Loaded() const noexcept
    {
        return wsaStartup != nullptr && wsaCleanup != nullptr && socketFn != nullptr &&
            closeSocket != nullptr && bindFn != nullptr && listenFn != nullptr &&
            acceptFn != nullptr && connectFn != nullptr && getSockName != nullptr &&
            setSockOpt != nullptr && recvFn != nullptr && sendFn != nullptr &&
            shutdownFn != nullptr && htonsFn != nullptr && ntohsFn != nullptr && htonlFn != nullptr;
    }
};

const Ws2Api& GetWs2() noexcept
{
    static const Ws2Api s_api = []() noexcept
    {
        Ws2Api api{};
        const HMODULE mod = ::LoadLibraryW(L"ws2_32.dll");
        if (mod == nullptr)
        {
            return api;
        }
        auto load = [mod]<typename T>(const char* name, T& out) noexcept
        {
            const FARPROC p = ::GetProcAddress(mod, name);
            if (p != nullptr)
            {
                out = std::bit_cast<T>(p);
            }
        };
        load("WSAStartup", api.wsaStartup);
        load("WSACleanup", api.wsaCleanup);
        load("socket", api.socketFn);
        load("closesocket", api.closeSocket);
        load("bind", api.bindFn);
        load("listen", api.listenFn);
        load("accept", api.acceptFn);
        load("connect", api.connectFn);
        load("getsockname", api.getSockName);
        load("setsockopt", api.setSockOpt);
        load("recv", api.recvFn);
        load("send", api.sendFn);
        load("shutdown", api.shutdownFn);
        load("htons", api.htonsFn);
        load("ntohs", api.ntohsFn);
        load("htonl", api.htonlFn);
        return api;
    }();
    return s_api;
}

void SetSocketTimeoutMs(const std::uintptr_t sock, const DWORD ms) noexcept
{
    const Ws2Api& ws = GetWs2();
    if (!ws.Loaded() || sock == kInvalidSock)
    {
        return;
    }
    constexpr int kSolSocket = 0xFFFF;
    constexpr int kSoRcvTimeo = 0x1006;
    constexpr int kSoSndTimeo = 0x1005;
    std::array<char, sizeof(DWORD)> raw{};
    std::memcpy(raw.data(), &ms, sizeof(DWORD));
    ws.setSockOpt(sock, kSolSocket, kSoRcvTimeo, raw.data(), static_cast<int>(sizeof(DWORD)));
    ws.setSockOpt(sock, kSolSocket, kSoSndTimeo, raw.data(), static_cast<int>(sizeof(DWORD)));
}
} // namespace

ScopedNamedPipePair::ScopedNamedPipePair(const bool overlapped, const DWORD bufferSize)
{
    m_name = std::format(L"\\\\.\\pipe\\cbnt_np_{}_{}", ::GetCurrentProcessId(), NextFixtureSequence());
    const DWORD openMode = PIPE_ACCESS_DUPLEX | (overlapped ? FILE_FLAG_OVERLAPPED : 0U);
    const HANDLE srv = ::CreateNamedPipeW(
        m_name.c_str(),
        openMode,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        2U,
        bufferSize,
        bufferSize,
        1000U,
        nullptr);
    if (srv == INVALID_HANDLE_VALUE)
    {
        return;
    }
    m_server.Reset(srv);

    OVERLAPPED ov{};
    ScopedWinHandle ev;
    if (overlapped)
    {
        ev.Reset(::CreateEventW(nullptr, TRUE, FALSE, nullptr));
        ov.hEvent = ev.Get();
        static_cast<void>(::ConnectNamedPipe(m_server.Get(), &ov));
    }

    const DWORD clientFlags = overlapped ? FILE_FLAG_OVERLAPPED : FILE_ATTRIBUTE_NORMAL;
    const HANDLE cli = ::CreateFileW(
        m_name.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0U,
        nullptr,
        OPEN_EXISTING,
        clientFlags,
        nullptr);
    if (cli == INVALID_HANDLE_VALUE)
    {
        m_server.Reset();
        return;
    }
    m_client.Reset(cli);

    if (overlapped)
    {
        DWORD transferred = 0U;
        static_cast<void>(::GetOverlappedResult(m_server.Get(), &ov, &transferred, TRUE));
    }
    else
    {
        if (::ConnectNamedPipe(m_server.Get(), nullptr) == 0 && ::GetLastError() != ERROR_PIPE_CONNECTED)
        {
            m_client.Reset();
            m_server.Reset();
        }
    }
}

ScopedMailslotPair::ScopedMailslotPair(const DWORD maxMsgSize)
{
    m_name = std::format(L"\\\\.\\mailslot\\cbnt_ms_{}_{}", ::GetCurrentProcessId(), NextFixtureSequence());
    const HANDLE srv = ::CreateMailslotW(m_name.c_str(), maxMsgSize, 100U, nullptr);
    if (srv == INVALID_HANDLE_VALUE)
    {
        return;
    }
    m_server.Reset(srv);
    const HANDLE cli = ::CreateFileW(
        m_name.c_str(),
        GENERIC_WRITE,
        FILE_SHARE_READ,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);
    if (cli == INVALID_HANDLE_VALUE)
    {
        m_server.Reset();
        return;
    }
    m_client.Reset(cli);
}

ScopedSyncEvent::ScopedSyncEvent(const bool manualReset, const bool initialState, const wchar_t* const name) noexcept
    : m_handle{ ::CreateEventW(nullptr, manualReset ? TRUE : FALSE, initialState ? TRUE : FALSE, name) }
{
}

ScopedSyncMutex::ScopedSyncMutex(const bool initialOwner, const wchar_t* const name) noexcept
    : m_handle{ ::CreateMutexW(nullptr, initialOwner ? TRUE : FALSE, name) }
{
}

ScopedSyncSemaphore::ScopedSyncSemaphore(const LONG initialCount, const LONG maxCount, const wchar_t* const name) noexcept
    : m_handle{ ::CreateSemaphoreW(nullptr, initialCount, maxCount, name) }
{
}

ScopedWaitableTimer::ScopedWaitableTimer(const bool manualReset, const wchar_t* const name) noexcept
    : m_handle{ ::CreateWaitableTimerW(nullptr, manualReset ? TRUE : FALSE, name) }
{
}

ScopedJobObject::ScopedJobObject() noexcept
    : m_handle{ ::CreateJobObjectW(nullptr, nullptr) }
{
}

ScopedIoCompletionPort::ScopedIoCompletionPort(const DWORD concurrentThreads) noexcept
    : m_handle{ ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, concurrentThreads) }
{
}

ScopedProcessToken::ScopedProcessToken(const DWORD desiredAccess) noexcept
{
    HANDLE tok = nullptr;
    if (::OpenProcessToken(::GetCurrentProcess(), desiredAccess, &tok) != 0)
    {
        m_handle.Reset(tok);
    }
}

ScopedSecurityDescriptor::ScopedSecurityDescriptor()
{
    const ScopedProcessToken tok{ TOKEN_QUERY };
    if (!tok.Valid())
    {
        return;
    }
    DWORD needed = 0U;
    ::GetTokenInformation(tok.Get(), TokenUser, nullptr, 0U, &needed);
    if (needed == 0U)
    {
        return;
    }
    std::vector<std::uint8_t> tokBuf(needed);
    if (::GetTokenInformation(tok.Get(), TokenUser, tokBuf.data(), needed, &needed) == 0)
    {
        return;
    }
    TOKEN_USER tu{};
    std::memcpy(&tu, tokBuf.data(), sizeof(tu));
    if (tu.User.Sid == nullptr || ::IsValidSid(tu.User.Sid) == 0)
    {
        return;
    }
    const DWORD sidLen = ::GetLengthSid(tu.User.Sid);
    m_userSid.resize(sidLen);
    if (::CopySid(sidLen, m_userSid.data(), tu.User.Sid) == 0)
    {
        m_userSid.clear();
        return;
    }

    SECURITY_DESCRIPTOR absSd{};
    if (::InitializeSecurityDescriptor(&absSd, SECURITY_DESCRIPTOR_REVISION) == 0)
    {
        return;
    }
    if (::SetSecurityDescriptorOwner(&absSd, m_userSid.data(), FALSE) == 0)
    {
        return;
    }
    if (::SetSecurityDescriptorGroup(&absSd, m_userSid.data(), FALSE) == 0)
    {
        return;
    }

    const DWORD aclSize = static_cast<DWORD>(sizeof(ACL) + sizeof(ACCESS_ALLOWED_ACE) - sizeof(DWORD) + sidLen);
    std::vector<std::uint8_t> aclBuf(aclSize);
    PACL const dacl = std::bit_cast<PACL>(aclBuf.data());
    if (::InitializeAcl(dacl, aclSize, ACL_REVISION) == 0)
    {
        return;
    }
    if (::AddAccessAllowedAce(dacl, ACL_REVISION, GENERIC_ALL, m_userSid.data()) == 0)
    {
        return;
    }
    if (::SetSecurityDescriptorDacl(&absSd, TRUE, dacl, FALSE) == 0)
    {
        return;
    }

    DWORD srLen = 0U;
    ::MakeSelfRelativeSD(&absSd, nullptr, &srLen);
    if (srLen == 0U)
    {
        return;
    }
    m_selfRelSd.resize(srLen);
    if (::MakeSelfRelativeSD(&absSd, m_selfRelSd.data(), &srLen) == 0)
    {
        m_selfRelSd.clear();
    }
}

ScopedScmReadOnly::ScopedScmReadOnly() noexcept
    : m_scm{ ::OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT | SC_MANAGER_ENUMERATE_SERVICE) }
{
}

ScopedScmReadOnly::~ScopedScmReadOnly() noexcept
{
    if (m_scm != nullptr)
    {
        ::CloseServiceHandle(m_scm);
    }
}

ScopedWinsock::ScopedWinsock() noexcept
{
    const Ws2Api& ws = GetWs2();
    if (!ws.Loaded())
    {
        return;
    }
    WsaDataRaw data{};
    m_started = (ws.wsaStartup(0x0202U, &data) == 0);
}

ScopedWinsock::~ScopedWinsock() noexcept
{
    if (m_started)
    {
        GetWs2().wsaCleanup();
    }
}

ScopedLoopbackTcpPair::ScopedLoopbackTcpPair() noexcept
{
    const Ws2Api& ws = GetWs2();
    if (!m_wsa.Valid() || !ws.Loaded())
    {
        return;
    }
    constexpr int kAfInet = 2;
    constexpr int kSockStream = 1;
    constexpr int kIpProtoTcp = 6;
    const std::uintptr_t lst = ws.socketFn(kAfInet, kSockStream, kIpProtoTcp);
    if (lst == kInvalidSock)
    {
        return;
    }
    SockAddrInV4 addr{};
    addr.sinFamily = kAfInet;
    addr.sinPort = 0U;
    addr.sinAddr = ws.htonlFn(0x7F000001U);
    if (ws.bindFn(lst, &addr, static_cast<int>(sizeof(addr))) != 0 || ws.listenFn(lst, 2) != 0)
    {
        ws.closeSocket(lst);
        return;
    }
    int addrLen = static_cast<int>(sizeof(addr));
    if (ws.getSockName(lst, &addr, &addrLen) != 0)
    {
        ws.closeSocket(lst);
        return;
    }
    m_port = ws.ntohsFn(addr.sinPort);

    const std::uintptr_t cli = ws.socketFn(kAfInet, kSockStream, kIpProtoTcp);
    if (cli == kInvalidSock)
    {
        ws.closeSocket(lst);
        return;
    }
    SetSocketTimeoutMs(lst, 2000U);
    SetSocketTimeoutMs(cli, 2000U);
    if (ws.connectFn(cli, &addr, static_cast<int>(sizeof(addr))) != 0)
    {
        ws.closeSocket(cli);
        ws.closeSocket(lst);
        return;
    }
    SockAddrInV4 peer{};
    int peerLen = static_cast<int>(sizeof(peer));
    const std::uintptr_t srv = ws.acceptFn(lst, &peer, &peerLen);
    ws.closeSocket(lst);
    if (srv == kInvalidSock)
    {
        ws.closeSocket(cli);
        return;
    }
    SetSocketTimeoutMs(srv, 2000U);
    m_server = srv;
    m_client = cli;
}

ScopedLoopbackTcpPair::~ScopedLoopbackTcpPair() noexcept
{
    const Ws2Api& ws = GetWs2();
    if (ws.Loaded())
    {
        if (m_client != kInvalidSock)
        {
            ws.closeSocket(m_client);
        }
        if (m_server != kInvalidSock)
        {
            ws.closeSocket(m_server);
        }
    }
}

bool ScopedLoopbackTcpPair::Valid() const noexcept
{
    return m_server != kInvalidSock && m_client != kInvalidSock && m_port != 0U;
}

ScopedLoopbackUdpPair::ScopedLoopbackUdpPair() noexcept
{
    const Ws2Api& ws = GetWs2();
    if (!m_wsa.Valid() || !ws.Loaded())
    {
        return;
    }
    constexpr int kAfInet = 2;
    constexpr int kSockDgram = 2;
    constexpr int kIpProtoUdp = 17;
    auto makeBound = [&ws](std::uintptr_t& outSock, std::uint16_t& outPort) noexcept -> bool
    {
        const std::uintptr_t s = ws.socketFn(kAfInet, kSockDgram, kIpProtoUdp);
        if (s == kInvalidSock)
        {
            return false;
        }
        SockAddrInV4 addr{};
        addr.sinFamily = kAfInet;
        addr.sinPort = 0U;
        addr.sinAddr = ws.htonlFn(0x7F000001U);
        if (ws.bindFn(s, &addr, static_cast<int>(sizeof(addr))) != 0)
        {
            ws.closeSocket(s);
            return false;
        }
        int len = static_cast<int>(sizeof(addr));
        if (ws.getSockName(s, &addr, &len) != 0)
        {
            ws.closeSocket(s);
            return false;
        }
        SetSocketTimeoutMs(s, 2000U);
        outSock = s;
        outPort = ws.ntohsFn(addr.sinPort);
        return true;
    };
    if (!makeBound(m_sockA, m_portA) || !makeBound(m_sockB, m_portB))
    {
        if (m_sockA != kInvalidSock)
        {
            ws.closeSocket(m_sockA);
            m_sockA = kInvalidSock;
        }
        if (m_sockB != kInvalidSock)
        {
            ws.closeSocket(m_sockB);
            m_sockB = kInvalidSock;
        }
    }
}

ScopedLoopbackUdpPair::~ScopedLoopbackUdpPair() noexcept
{
    const Ws2Api& ws = GetWs2();
    if (ws.Loaded())
    {
        if (m_sockA != kInvalidSock)
        {
            ws.closeSocket(m_sockA);
        }
        if (m_sockB != kInvalidSock)
        {
            ws.closeSocket(m_sockB);
        }
    }
}

bool ScopedLoopbackUdpPair::Valid() const noexcept
{
    return m_sockA != kInvalidSock && m_sockB != kInvalidSock && m_portA != 0U && m_portB != 0U;
}

ScopedLocalHttpServer::ScopedLocalHttpServer()
{
    const Ws2Api& ws = GetWs2();
    if (!m_wsa.Valid() || !ws.Loaded())
    {
        return;
    }
    constexpr int kAfInet = 2;
    constexpr int kSockStream = 1;
    constexpr int kIpProtoTcp = 6;
    const std::uintptr_t lst = ws.socketFn(kAfInet, kSockStream, kIpProtoTcp);
    if (lst == kInvalidSock)
    {
        return;
    }
    SockAddrInV4 addr{};
    addr.sinFamily = kAfInet;
    addr.sinPort = 0U;
    addr.sinAddr = ws.htonlFn(0x7F000001U);
    if (ws.bindFn(lst, &addr, static_cast<int>(sizeof(addr))) != 0 || ws.listenFn(lst, 8) != 0)
    {
        ws.closeSocket(lst);
        return;
    }
    int len = static_cast<int>(sizeof(addr));
    if (ws.getSockName(lst, &addr, &len) != 0)
    {
        ws.closeSocket(lst);
        return;
    }
    m_listen = lst;
    m_port = ws.ntohsFn(addr.sinPort);
    m_thread = std::thread([this]() noexcept { RunLoop(); });
}

ScopedLocalHttpServer::~ScopedLocalHttpServer() noexcept
{
    m_stop.store(true, std::memory_order_release);
    const Ws2Api& ws = GetWs2();
    if (ws.Loaded() && m_listen != kInvalidSock)
    {
        ws.closeSocket(m_listen);
        m_listen = kInvalidSock;
    }
    if (m_thread.joinable())
    {
        m_thread.join();
    }
}

void ScopedLocalHttpServer::RunLoop() noexcept
{
    const Ws2Api& ws = GetWs2();
    while (!m_stop.load(std::memory_order_acquire))
    {
        SockAddrInV4 peer{};
        int peerLen = static_cast<int>(sizeof(peer));
        const std::uintptr_t client = ws.acceptFn(m_listen, &peer, &peerLen);
        if (client == kInvalidSock)
        {
            break;
        }
        SetSocketTimeoutMs(client, 1500U);
        std::string req;
        req.reserve(4096U);
        std::array<char, 2048U> chunk{};
        const int firstN = ws.recvFn(client, chunk.data(), static_cast<int>(chunk.size()), 0);
        if (firstN > 0)
        {
            req.append(chunk.data(), static_cast<std::size_t>(firstN));
            if (req.starts_with("POST "))
            {
                const std::size_t sep = req.find("\r\n\r\n");
                std::size_t expectedLen = 0U;
                const std::size_t clPos = req.find("Content-Length:");
                if (clPos != std::string::npos)
                {
                    std::size_t idx = clPos + 15U;
                    while (idx < req.size() && req[idx] == ' ')
                    {
                        ++idx;
                    }
                    while (idx < req.size() && req[idx] >= '0' && req[idx] <= '9')
                    {
                        expectedLen = expectedLen * 10U + static_cast<std::size_t>(req[idx] - '0');
                        ++idx;
                    }
                }
                while (sep != std::string::npos && (req.size() - (sep + 4U)) < expectedLen && req.size() < 8192U)
                {
                    const int moreN = ws.recvFn(client, chunk.data(), static_cast<int>(chunk.size()), 0);
                    if (moreN <= 0)
                    {
                        break;
                    }
                    req.append(chunk.data(), static_cast<std::size_t>(moreN));
                }
            }
            std::string body = "CBNT_LOOPBACK_OK";
            if (req.starts_with("POST "))
            {
                const std::size_t sep = req.find("\r\n\r\n");
                if (sep != std::string::npos && sep + 4U < req.size())
                {
                    body = req.substr(sep + 4U);
                }
            }
            const bool isHead = req.starts_with("HEAD ");
            std::string resp =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/plain\r\n"
                "X-CbNt-Test: verified\r\n"
                "Connection: close\r\n"
                "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n";
            if (!isHead)
            {
                resp += body;
            }
            static_cast<void>(ws.sendFn(client, resp.data(), static_cast<int>(resp.size()), 0));
        }
        ws.shutdownFn(client, 1);
        ws.closeSocket(client);
    }
}

ScopedMenu::ScopedMenu() noexcept
    : m_menu{ ::CreatePopupMenu() }
{
    if (m_menu != nullptr)
    {
        ::AppendMenuW(m_menu, MF_STRING, 1001U, L"CbNtItemOne");
        ::AppendMenuW(m_menu, MF_STRING | MF_CHECKED, 1002U, L"CbNtItemTwo");
    }
}

ScopedMenu::~ScopedMenu() noexcept
{
    if (m_menu != nullptr)
    {
        ::DestroyMenu(m_menu);
    }
}

ScopedAccelTable::ScopedAccelTable() noexcept
{
    ACCEL entries[2]{};
    entries[0].fVirt = FVIRTKEY | FCONTROL;
    entries[0].key = static_cast<WORD>('A');
    entries[0].cmd = 2001U;
    entries[1].fVirt = FVIRTKEY | FALT;
    entries[1].key = static_cast<WORD>('B');
    entries[1].cmd = 2002U;
    m_accel = ::CreateAcceleratorTableW(entries, 2);
}

ScopedAccelTable::~ScopedAccelTable() noexcept
{
    if (m_accel != nullptr)
    {
        ::DestroyAcceleratorTable(m_accel);
    }
}

ScopedIcon::ScopedIcon() noexcept
{
    std::array<BYTE, 32U> andMask{};
    andMask.fill(0xFFU);
    std::array<BYTE, 32U> xorMask{};
    xorMask[0] = 0xAAU;
    m_icon = ::CreateIcon(::GetModuleHandleW(nullptr), 16, 16, 1U, 1U, andMask.data(), xorMask.data());
}

ScopedIcon::~ScopedIcon() noexcept
{
    if (m_icon != nullptr)
    {
        ::DestroyIcon(m_icon);
    }
}

ScopedTempIni::ScopedTempIni(const ScopedTempDir& dir, const std::wstring_view name)
    : m_file{ dir, name, "[CbNtSection]\r\nKeyStr=HelloCbNt\r\nKeyInt=1337\r\n" }
{
}

ScopedCrtFile::ScopedCrtFile(
    const ScopedTempDir& dir,
    const std::wstring_view name,
    const std::string_view initialText,
    const wchar_t* const mode)
    : m_file{ dir, name, initialText }
{
    if (m_file.Valid())
    {
        std::FILE* fp = nullptr;
        if (::_wfopen_s(&fp, m_file.Path().c_str(), mode != nullptr ? mode : L"r+b") == 0 && fp != nullptr)
        {
            m_fp = fp;
        }
    }
}

ScopedCrtFile::~ScopedCrtFile() noexcept
{
    Close();
}

void ScopedCrtFile::Close() noexcept
{
    if (m_fp != nullptr)
    {
        static_cast<void>(std::fclose(m_fp));
        m_fp = nullptr;
    }
}

ScopedRestrictedThreadToken::ScopedRestrictedThreadToken() noexcept
{
    HANDLE hProcTok = nullptr;
    if (::OpenProcessToken(::GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY | TOKEN_ADJUST_DEFAULT | TOKEN_ASSIGN_PRIMARY, &hProcTok) == 0 ||
        hProcTok == nullptr)
    {
        return;
    }

    SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
    PSID pAdminSid = nullptr;
    SID_AND_ATTRIBUTES disableSids[1]{};
    DWORD disableCount = 0U;
    if (::AllocateAndInitializeSid(&ntAuth, 2U, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0U, 0U, 0U, 0U, 0U, 0U, &pAdminSid) != 0 &&
        pAdminSid != nullptr)
    {
        disableSids[0].Sid = pAdminSid;
        disableSids[0].Attributes = 0U;
        disableCount = 1U;
    }

    HANDLE hRestricted = nullptr;
    if (::CreateRestrictedToken(
            hProcTok,
            DISABLE_MAX_PRIVILEGE,
            disableCount,
            disableCount > 0U ? disableSids : nullptr,
            0U,
            nullptr,
            0U,
            nullptr,
            &hRestricted) != 0 &&
        hRestricted != nullptr)
    {
        HANDLE hImp = nullptr;
        if (::DuplicateTokenEx(hRestricted, MAXIMUM_ALLOWED, nullptr, SecurityImpersonation, TokenImpersonation, &hImp) != 0 &&
            hImp != nullptr)
        {
            SID_IDENTIFIER_AUTHORITY mlAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
            PSID pLowSid = nullptr;
            if (::AllocateAndInitializeSid(&mlAuth, 1U, SECURITY_MANDATORY_LOW_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &pLowSid) != 0 &&
                pLowSid != nullptr)
            {
                TOKEN_MANDATORY_LABEL tml{};
                tml.Label.Sid = pLowSid;
                tml.Label.Attributes = SE_GROUP_INTEGRITY;
                static_cast<void>(::SetTokenInformation(hImp, TokenIntegrityLevel, &tml, static_cast<DWORD>(sizeof(tml))));
                ::FreeSid(pLowSid);
            }
            if (::SetThreadToken(nullptr, hImp) != 0)
            {
                m_active = true;
            }
            ::CloseHandle(hImp);
        }
        ::CloseHandle(hRestricted);
    }

    if (pAdminSid != nullptr)
    {
        ::FreeSid(pAdminSid);
    }
    ::CloseHandle(hProcTok);
}

ScopedRestrictedThreadToken::~ScopedRestrictedThreadToken() noexcept
{
    if (m_active)
    {
        static_cast<void>(::SetThreadToken(nullptr, nullptr));
        m_active = false;
    }
}

namespace
{
bool IsSystemHelperWindowClass(const wchar_t* const cls) noexcept
{
    if (cls == nullptr || cls[0] == L'\0')
    {
        return false;
    }
    const std::wstring_view sv{ cls };
    return sv.starts_with(L"OleMainThread")
        || sv.starts_with(L"IME")
        || sv.starts_with(L"Default IME")
        || sv.starts_with(L"MSCTF")
        || sv.starts_with(L"CicMarshal")
        || sv.starts_with(L"GDI+ Hook")
        || sv.starts_with(L"CBNT_");
}

BOOL CALLBACK ClickModalButtonProc(const HWND child, const LPARAM) noexcept
{
    wchar_t cls[32]{};
    static_cast<void>(::GetClassNameW(child, cls, static_cast<int>(std::size(cls))));
    if (std::wstring_view{ cls } == L"Button" && ::IsWindowEnabled(child) != 0)
    {
        const int id = ::GetDlgCtrlID(child);
        if (id == IDCANCEL || id == IDOK || id == IDCLOSE || id == IDNO)
        {
            static_cast<void>(::PostMessageW(child, BM_CLICK, 0U, 0));
        }
    }
    return TRUE;
}

void DismissModalWindow(const HWND hwnd) noexcept
{
    if (hwnd == nullptr || ::IsWindow(hwnd) == 0)
    {
        return;
    }
    wchar_t cls[64]{};
    static_cast<void>(::GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls))));
    if (IsSystemHelperWindowClass(cls))
    {
        return;
    }
    if (std::wstring_view{ cls } == L"#32770")
    {
        // Modern Windows 11/Server 2025 TaskDialogIndirect uses windowless DirectUI buttons
        // that ignore WM_CLOSE/WM_COMMAND on MB_OK dialogs; TDM_CLICK_BUTTON (WM_USER+102)
        // is the official TaskDialog button-click message.
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 102U /*TDM_CLICK_BUTTON*/, static_cast<WPARAM>(IDOK), 0));
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 102U /*TDM_CLICK_BUTTON*/, static_cast<WPARAM>(IDCANCEL), 0));
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 102U /*TDM_CLICK_BUTTON*/, static_cast<WPARAM>(IDCLOSE), 0));
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 102U /*TDM_CLICK_BUTTON*/, static_cast<WPARAM>(IDNO), 0));
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 113U /*PSM_PRESSBUTTON*/, 4U /*PSBTN_CANCEL*/, 0));
        static_cast<void>(::PostMessageW(hwnd, WM_USER + 113U /*PSM_PRESSBUTTON*/, 3U /*PSBTN_OK*/, 0));
        static_cast<void>(::EnumChildWindows(hwnd, &ClickModalButtonProc, 0));
    }
    static_cast<void>(::PostMessageW(hwnd, WM_COMMAND, static_cast<WPARAM>(IDCANCEL), 0));
    static_cast<void>(::PostMessageW(hwnd, WM_COMMAND, static_cast<WPARAM>(IDOK), 0));
    static_cast<void>(::PostMessageW(hwnd, WM_SYSCOMMAND, static_cast<WPARAM>(SC_CLOSE), 0));
    static_cast<void>(::PostMessageW(hwnd, WM_CLOSE, 0U, 0));
    static_cast<void>(::PostMessageW(hwnd, WM_KEYDOWN, static_cast<WPARAM>(VK_ESCAPE), 0));
    static_cast<void>(::PostMessageW(hwnd, WM_KEYDOWN, static_cast<WPARAM>(VK_RETURN), 0));
    static_cast<void>(::PostMessageW(hwnd, WM_KEYUP, static_cast<WPARAM>(VK_RETURN), 0));
}

BOOL CALLBACK AutoCloseEnumProc(const HWND hwnd, const LPARAM lParam) noexcept
{
    const auto selfPid = static_cast<DWORD>(lParam);
    DWORD wndPid = 0U;
    static_cast<void>(::GetWindowThreadProcessId(hwnd, &wndPid));
    if (wndPid != selfPid)
    {
        return TRUE;
    }
    wchar_t cls[64]{};
    static_cast<void>(::GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls))));
    if (IsSystemHelperWindowClass(cls))
    {
        return TRUE;
    }
    const bool isDialog = (std::wstring_view{ cls } == L"#32770");
    if (isDialog || ::IsWindowVisible(hwnd) != 0)
    {
        DismissModalWindow(hwnd);
    }
    return TRUE;
}

LRESULT CALLBACK AutoCloseCbtProc(const int nCode, const WPARAM wParam, const LPARAM lParam) noexcept
{
    if (wParam != 0U)
    {
        if (nCode == HCBT_ACTIVATE)
        {
            DismissModalWindow(std::bit_cast<HWND>(wParam));
        }
        else if (nCode == HCBT_CREATEWND && lParam != 0)
        {
            const auto* const cw = std::bit_cast<const CBT_CREATEWNDW*>(lParam);
            if (cw->lpcs != nullptr
                && cw->lpcs->hwndParent != HWND_MESSAGE
                && (cw->lpcs->style & WS_CHILD) == 0)
            {
                DismissModalWindow(std::bit_cast<HWND>(wParam));
            }
        }
    }
    return ::CallNextHookEx(nullptr, nCode, wParam, lParam);
}
} // namespace

ScopedAutoCloseModalHook::ScopedAutoCloseModalHook() noexcept
{
    m_hook = ::SetWindowsHookExW(WH_CBT, &AutoCloseCbtProc, nullptr, ::GetCurrentThreadId());
    const DWORD selfPid = ::GetCurrentProcessId();
    try
    {
        m_watcher = std::thread([this, selfPid]() noexcept
        {
            while (!m_stop.load(std::memory_order_relaxed))
            {
                static_cast<void>(::EnumWindows(&AutoCloseEnumProc, static_cast<LPARAM>(selfPid)));
                ::Sleep(20U);
            }
        });
    }
    catch (...)
    {
    }
}

ScopedAutoCloseModalHook::~ScopedAutoCloseModalHook() noexcept
{
    m_stop.store(true, std::memory_order_relaxed);
    if (m_watcher.joinable())
    {
        m_watcher.join();
    }
    if (m_hook != nullptr)
    {
        static_cast<void>(::UnhookWindowsHookEx(m_hook));
        m_hook = nullptr;
    }
}

} // namespace CbNt::Testing
