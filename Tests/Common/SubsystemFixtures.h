#pragma once

/// @file SubsystemFixtures.h
/// @brief Comprehensive RAII subsystem object factories (named pipes, mailslots, sync primitives,
///        jobs, IOCP, tokens, security descriptors, read-only SCM, loopback TCP/UDP/HTTP servers,
///        GDI/USER objects, INI & CRT files) for zero-leak end-to-end functional Google Tests.

#include "TestFixtures.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace CbNt::Testing
{

class ScopedNamedPipePair final
{
public:
    explicit ScopedNamedPipePair(bool overlapped = false, DWORD bufferSize = 4096U);
    ScopedNamedPipePair(const ScopedNamedPipePair&) = delete;
    ScopedNamedPipePair& operator=(const ScopedNamedPipePair&) = delete;
    ~ScopedNamedPipePair() noexcept = default;

    [[nodiscard]] HANDLE Server() const noexcept { return m_server.Get(); }
    [[nodiscard]] HANDLE Client() const noexcept { return m_client.Get(); }
    [[nodiscard]] const std::wstring& PipeName() const noexcept { return m_name; }
    [[nodiscard]] bool Valid() const noexcept { return m_server.Valid() && m_client.Valid(); }

private:
    std::wstring m_name;
    ScopedWinHandle m_server;
    ScopedWinHandle m_client;
};

class ScopedMailslotPair final
{
public:
    explicit ScopedMailslotPair(DWORD maxMsgSize = 4096U);
    ScopedMailslotPair(const ScopedMailslotPair&) = delete;
    ScopedMailslotPair& operator=(const ScopedMailslotPair&) = delete;
    ~ScopedMailslotPair() noexcept = default;

    [[nodiscard]] HANDLE Server() const noexcept { return m_server.Get(); }
    [[nodiscard]] HANDLE Client() const noexcept { return m_client.Get(); }
    [[nodiscard]] const std::wstring& SlotName() const noexcept { return m_name; }
    [[nodiscard]] bool Valid() const noexcept { return m_server.Valid() && m_client.Valid(); }

private:
    std::wstring m_name;
    ScopedWinHandle m_server;
    ScopedWinHandle m_client;
};

class ScopedSyncEvent final
{
public:
    ScopedSyncEvent(bool manualReset = true, bool initialState = false, const wchar_t* name = nullptr) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedSyncMutex final
{
public:
    explicit ScopedSyncMutex(bool initialOwner = false, const wchar_t* name = nullptr) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedSyncSemaphore final
{
public:
    ScopedSyncSemaphore(LONG initialCount = 1, LONG maxCount = 4, const wchar_t* name = nullptr) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedWaitableTimer final
{
public:
    explicit ScopedWaitableTimer(bool manualReset = true, const wchar_t* name = nullptr) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedJobObject final
{
public:
    ScopedJobObject() noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedIoCompletionPort final
{
public:
    explicit ScopedIoCompletionPort(DWORD concurrentThreads = 1U) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedProcessToken final
{
public:
    explicit ScopedProcessToken(DWORD desiredAccess = TOKEN_QUERY | TOKEN_DUPLICATE) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept { return m_handle.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_handle.Valid(); }

private:
    ScopedWinHandle m_handle;
};

class ScopedSecurityDescriptor final
{
public:
    ScopedSecurityDescriptor();
    ScopedSecurityDescriptor(const ScopedSecurityDescriptor&) = delete;
    ScopedSecurityDescriptor& operator=(const ScopedSecurityDescriptor&) = delete;
    ~ScopedSecurityDescriptor() noexcept = default;

    [[nodiscard]] void* SelfRelativeSd() noexcept { return m_selfRelSd.empty() ? nullptr : m_selfRelSd.data(); }
    [[nodiscard]] const void* SelfRelativeSd() const noexcept { return m_selfRelSd.empty() ? nullptr : m_selfRelSd.data(); }
    [[nodiscard]] DWORD SelfRelativeLength() const noexcept { return static_cast<DWORD>(m_selfRelSd.size()); }
    [[nodiscard]] void* UserSid() noexcept { return m_userSid.empty() ? nullptr : m_userSid.data(); }
    [[nodiscard]] const void* UserSid() const noexcept { return m_userSid.empty() ? nullptr : m_userSid.data(); }
    [[nodiscard]] bool Valid() const noexcept { return !m_selfRelSd.empty() && !m_userSid.empty(); }

private:
    std::vector<std::uint8_t> m_userSid;
    std::vector<std::uint8_t> m_selfRelSd;
};

class ScopedScmReadOnly final
{
public:
    ScopedScmReadOnly() noexcept;
    ScopedScmReadOnly(const ScopedScmReadOnly&) = delete;
    ScopedScmReadOnly& operator=(const ScopedScmReadOnly&) = delete;
    ~ScopedScmReadOnly() noexcept;

    [[nodiscard]] SC_HANDLE Get() const noexcept { return m_scm; }
    [[nodiscard]] bool Valid() const noexcept { return m_scm != nullptr; }

private:
    SC_HANDLE m_scm{ nullptr };
};

class ScopedWinsock final
{
public:
    ScopedWinsock() noexcept;
    ScopedWinsock(const ScopedWinsock&) = delete;
    ScopedWinsock& operator=(const ScopedWinsock&) = delete;
    ~ScopedWinsock() noexcept;

    [[nodiscard]] bool Valid() const noexcept { return m_started; }

private:
    bool m_started{ false };
};

class ScopedLoopbackTcpPair final
{
public:
    ScopedLoopbackTcpPair() noexcept;
    ScopedLoopbackTcpPair(const ScopedLoopbackTcpPair&) = delete;
    ScopedLoopbackTcpPair& operator=(const ScopedLoopbackTcpPair&) = delete;
    ~ScopedLoopbackTcpPair() noexcept;

    [[nodiscard]] std::uintptr_t ServerSocket() const noexcept { return m_server; }
    [[nodiscard]] std::uintptr_t ClientSocket() const noexcept { return m_client; }
    [[nodiscard]] std::uint16_t Port() const noexcept { return m_port; }
    [[nodiscard]] bool Valid() const noexcept;

private:
    ScopedWinsock m_wsa;
    std::uintptr_t m_server{ static_cast<std::uintptr_t>(~std::uintptr_t{ 0U }) };
    std::uintptr_t m_client{ static_cast<std::uintptr_t>(~std::uintptr_t{ 0U }) };
    std::uint16_t m_port{ 0U };
};

class ScopedLoopbackUdpPair final
{
public:
    ScopedLoopbackUdpPair() noexcept;
    ScopedLoopbackUdpPair(const ScopedLoopbackUdpPair&) = delete;
    ScopedLoopbackUdpPair& operator=(const ScopedLoopbackUdpPair&) = delete;
    ~ScopedLoopbackUdpPair() noexcept;

    [[nodiscard]] std::uintptr_t SocketA() const noexcept { return m_sockA; }
    [[nodiscard]] std::uintptr_t SocketB() const noexcept { return m_sockB; }
    [[nodiscard]] std::uint16_t PortA() const noexcept { return m_portA; }
    [[nodiscard]] std::uint16_t PortB() const noexcept { return m_portB; }
    [[nodiscard]] bool Valid() const noexcept;

private:
    ScopedWinsock m_wsa;
    std::uintptr_t m_sockA{ static_cast<std::uintptr_t>(~std::uintptr_t{ 0U }) };
    std::uintptr_t m_sockB{ static_cast<std::uintptr_t>(~std::uintptr_t{ 0U }) };
    std::uint16_t m_portA{ 0U };
    std::uint16_t m_portB{ 0U };
};

class ScopedLocalHttpServer final
{
public:
    ScopedLocalHttpServer();
    ScopedLocalHttpServer(const ScopedLocalHttpServer&) = delete;
    ScopedLocalHttpServer& operator=(const ScopedLocalHttpServer&) = delete;
    ~ScopedLocalHttpServer() noexcept;

    [[nodiscard]] std::uint16_t Port() const noexcept { return m_port; }
    [[nodiscard]] bool Valid() const noexcept { return m_port != 0U; }

private:
    void RunLoop() noexcept;

    ScopedWinsock m_wsa;
    std::uintptr_t m_listen{ static_cast<std::uintptr_t>(~std::uintptr_t{ 0U }) };
    std::uint16_t m_port{ 0U };
    std::atomic<bool> m_stop{ false };
    std::thread m_thread;
};

class ScopedMenu final
{
public:
    ScopedMenu() noexcept;
    ScopedMenu(const ScopedMenu&) = delete;
    ScopedMenu& operator=(const ScopedMenu&) = delete;
    ~ScopedMenu() noexcept;

    [[nodiscard]] HMENU Get() const noexcept { return m_menu; }
    [[nodiscard]] bool Valid() const noexcept { return m_menu != nullptr; }

private:
    HMENU m_menu{ nullptr };
};

class ScopedAccelTable final
{
public:
    ScopedAccelTable() noexcept;
    ScopedAccelTable(const ScopedAccelTable&) = delete;
    ScopedAccelTable& operator=(const ScopedAccelTable&) = delete;
    ~ScopedAccelTable() noexcept;

    [[nodiscard]] HACCEL Get() const noexcept { return m_accel; }
    [[nodiscard]] bool Valid() const noexcept { return m_accel != nullptr; }

private:
    HACCEL m_accel{ nullptr };
};

class ScopedIcon final
{
public:
    ScopedIcon() noexcept;
    ScopedIcon(const ScopedIcon&) = delete;
    ScopedIcon& operator=(const ScopedIcon&) = delete;
    ~ScopedIcon() noexcept;

    [[nodiscard]] HICON Get() const noexcept { return m_icon; }
    [[nodiscard]] bool Valid() const noexcept { return m_icon != nullptr; }

private:
    HICON m_icon{ nullptr };
};

class ScopedTempIni final
{
public:
    explicit ScopedTempIni(const ScopedTempDir& dir, std::wstring_view name = L"cbnt_cfg.ini");
    [[nodiscard]] const std::wstring& Path() const noexcept { return m_file.Path(); }
    [[nodiscard]] std::string PathAnsi() const { return m_file.PathAnsi(); }
    [[nodiscard]] bool Valid() const noexcept { return m_file.Valid(); }

private:
    ScopedTempFile m_file;
};

class ScopedCrtFile final
{
public:
    ScopedCrtFile(const ScopedTempDir& dir, std::wstring_view name, std::string_view initialText, const wchar_t* mode = L"r+b");
    ScopedCrtFile(const ScopedCrtFile&) = delete;
    ScopedCrtFile& operator=(const ScopedCrtFile&) = delete;
    ~ScopedCrtFile() noexcept;

    [[nodiscard]] std::FILE* Stream() const noexcept { return m_fp; }
    [[nodiscard]] const std::wstring& Path() const noexcept { return m_file.Path(); }
    [[nodiscard]] std::string PathAnsi() const { return m_file.PathAnsi(); }
    [[nodiscard]] bool Valid() const noexcept { return m_fp != nullptr; }
    void Close() noexcept;

private:
    ScopedTempFile m_file;
    std::FILE* m_fp{ nullptr };
};

/// Drops the current thread's impersonation token to a zero-privilege,
/// non-Admin, Low-Integrity (S-1-16-4096) restricted token and reverts in ~dtor.
/// Used to verify privileged/system-mutating OS security boundaries live without
/// mutating host OS state (even when running elevated on CI runners).
class ScopedRestrictedThreadToken final
{
public:
    ScopedRestrictedThreadToken() noexcept;
    ScopedRestrictedThreadToken(const ScopedRestrictedThreadToken&) = delete;
    ScopedRestrictedThreadToken& operator=(const ScopedRestrictedThreadToken&) = delete;
    ~ScopedRestrictedThreadToken() noexcept;

    [[nodiscard]] bool Active() const noexcept { return m_active; }

private:
    bool m_active{ false };
};

/// Installs a thread-local WH_CBT hook plus a process-scoped top-level dialog
/// watchdog thread that immediately dismisses any modal dialog / MessageBox /
/// PropertySheet created on any thread of the current child process so modal
/// UI APIs execute live inside --child-exec subprocesses without blocking on
/// either headless or interactive CI desktops.
class ScopedAutoCloseModalHook final
{
public:
    ScopedAutoCloseModalHook() noexcept;
    ScopedAutoCloseModalHook(const ScopedAutoCloseModalHook&) = delete;
    ScopedAutoCloseModalHook& operator=(const ScopedAutoCloseModalHook&) = delete;
    ~ScopedAutoCloseModalHook() noexcept;

    [[nodiscard]] bool Active() const noexcept { return m_hook != nullptr; }

private:
    HHOOK m_hook{ nullptr };
    std::atomic<bool> m_stop{ false };
    std::thread m_watcher;
};

} // namespace CbNt::Testing
