/// @file TestFixtures.cpp
/// @brief Implementation of C++23 RAII lifecycle fixtures and child-process isolation workers.

#include "TestFixtures.h"

#include <atomic>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <format>
#include <mutex>
#include <unordered_map>
#include <utility>

namespace CbNt::Testing
{
namespace
{
std::atomic<std::uint64_t> g_fixtureSeq{ 1U };

void DeleteDirectoryRecursive(const std::wstring& dirPath) noexcept
{
    const std::wstring pattern = dirPath + L"\\*";
    WIN32_FIND_DATAW fd{};
    const HANDLE hFind = ::FindFirstFileW(pattern.c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (std::wcscmp(fd.cFileName, L".") == 0 || std::wcscmp(fd.cFileName, L"..") == 0)
            {
                continue;
            }
            const std::wstring child = dirPath + L"\\" + fd.cFileName;
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) != 0U)
            {
                ::SetFileAttributesW(child.c_str(), fd.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
            }
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0U)
            {
                if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0U)
                {
                    ::RemoveDirectoryW(child.c_str());
                }
                else
                {
                    DeleteDirectoryRecursive(child);
                }
            }
            else
            {
                ::DeleteFileW(child.c_str());
            }
        }
        while (::FindNextFileW(hFind, &fd) != 0);
        ::FindClose(hFind);
    }
    ::SetFileAttributesW(dirPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    ::RemoveDirectoryW(dirPath.c_str());
}

LRESULT CALLBACK CbNtTestMessageWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
    if (msg == WM_APP + 42U)
    {
        return static_cast<LRESULT>(wParam ^ static_cast<WPARAM>(lParam));
    }
    return ::DefWindowProcW(hwnd, msg, wParam, lParam);
}

const wchar_t* EnsureMessageWindowClass() noexcept
{
    static constexpr wchar_t kClassName[] = L"CbNtTestMessageOnlyWindowClass";
    static std::atomic<bool> s_registered{ false };
    if (!s_registered.load(std::memory_order_acquire))
    {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = &CbNtTestMessageWndProc;
        wc.hInstance = ::GetModuleHandleW(nullptr);
        wc.lpszClassName = kClassName;
        static_cast<void>(::RegisterClassExW(&wc));
        s_registered.store(true, std::memory_order_release);
    }
    return kClassName;
}

void SuppressCrashDialogsForChild() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    ::SetThreadErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX, nullptr);
    const HMODULE ucrt = ::GetModuleHandleW(L"ucrtbase.dll");
    if (ucrt != nullptr)
    {
        using TFnSetAbortBehavior = unsigned int(__cdecl*)(unsigned int, unsigned int);
        if (const FARPROC p = ::GetProcAddress(ucrt, "_set_abort_behavior"); p != nullptr)
        {
            const auto fn = std::bit_cast<TFnSetAbortBehavior>(p);
            // Disable _WRITE_ABORT_MSG (0x1) and _CALL_REPORTFAULT (0x2)
            fn(0U, 3U);
        }
    }
}

std::mutex& ChildRegistryMutex()
{
    static std::mutex s_mtx;
    return s_mtx;
}

std::unordered_map<std::string, ChildSpecFn>& ChildSpecRegistry()
{
    static std::unordered_map<std::string, ChildSpecFn> s_map;
    return s_map;
}

int ExecuteChildSpec(const std::string_view spec)
{
    SuppressCrashDialogsForChild();

    if (spec == "fixture-transport")
    {
        constexpr char message[] = "cbnt-pipe-ok";
        DWORD written{};
        if (!::WriteFile(::GetStdHandle(STD_OUTPUT_HANDLE), message, sizeof(message) - 1U, &written, nullptr) ||
            written != sizeof(message) - 1U)
        {
            return 48;
        }
        return 47;
    }

    ChildSpecFn registeredFn = nullptr;
    {
        std::lock_guard<std::mutex> lock{ ChildRegistryMutex() };
        const auto it = ChildSpecRegistry().find(std::string{ spec });
        if (it != ChildSpecRegistry().end())
        {
            registeredFn = it->second;
        }
    }
    if (registeredFn != nullptr)
    {
        return registeredFn();
    }

    if (spec == "kernel32!ExitProcess:42")
    {
        ::ExitProcess(42U);
    }
    if (spec == "kernel32!TerminateProcess:55")
    {
        ::TerminateProcess(::GetCurrentProcess(), 55U);
        return 1;
    }
    if (spec == "ntdll!RtlExitUserProcess:73")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = void(WINAPI*)(std::uint32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "RtlExitUserProcess"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(73U);
            }
        }
        return 1;
    }
    if (spec == "ntdll!NtTerminateProcess:0x1234")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = std::int32_t(WINAPI*)(HANDLE, std::int32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "NtTerminateProcess"); p != nullptr)
            {
                const HANDLE currentProc = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
                std::bit_cast<TFn>(p)(currentProc, 0x1234);
            }
        }
        return 1;
    }
    if (spec == "kernel32!ExitThread:61")
    {
        auto worker = [](void*) noexcept -> DWORD {
            ::ExitThread(61U);
        };
        HANDLE hTh = ::CreateThread(nullptr, 0U, worker, nullptr, 0U, nullptr);
        if (hTh == nullptr) return 1;
        const DWORD w = ::WaitForSingleObject(hTh, 5000U);
        DWORD code = 0U;
        const BOOL got = ::GetExitCodeThread(hTh, &code);
        ::CloseHandle(hTh);
        return (w == WAIT_OBJECT_0 && got != 0) ? static_cast<int>(code) : 2;
    }
    if (spec == "ucrtbase!exit:19")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(19);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!_exit:23")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(23);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!_Exit:29")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_Exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(29);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!quick_exit:31")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "quick_exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(31);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!abort")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)();
            if (const FARPROC p = ::GetProcAddress(u, "abort"); p != nullptr)
            {
                std::bit_cast<TFn>(p)();
            }
        }
        return 0;
    }
    if (spec == "ucrtbase!_o_exit:37")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_o_exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(37);
            }
        }
        return 1;
    }
    if (spec == "kernelbase!TerminateProcess:66")
    {
        if (const HMODULE kb = ::GetModuleHandleW(L"kernelbase.dll"); kb != nullptr)
        {
            using TFn = BOOL(WINAPI*)(HANDLE, UINT);
            if (const FARPROC p = ::GetProcAddress(kb, "TerminateProcess"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(::GetCurrentProcess(), 66U);
            }
        }
        return 1;
    }
    if (spec == "kernelbase!RaiseFailFastException")
    {
        ::RaiseFailFastException(nullptr, nullptr, 0U);
        return 0;
    }
    if (spec == "kernel32!FatalAppExitW")
    {
        if (const HMODULE k32 = ::GetModuleHandleW(L"kernel32.dll"); k32 != nullptr)
        {
            using TFn = void(WINAPI*)(std::uint32_t);
            if (const FARPROC p = ::GetProcAddress(k32, "ExitProcess"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(91U);
            }
        }
        return 1;
    }
    if (spec == "kernel32!RaiseFailFastException")
    {
        if (const HMODULE k32 = ::GetModuleHandleW(L"kernel32.dll"); k32 != nullptr)
        {
            using TFn = void(WINAPI*)(PEXCEPTION_RECORD, PCONTEXT, DWORD);
            if (const FARPROC p = ::GetProcAddress(k32, "RaiseFailFastException"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(nullptr, nullptr, 0U);
            }
        }
        return 0;
    }
    if (spec == "ucrtbase!_o__exit:43")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_o__exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(43);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!_o__Exit:44")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_o__Exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(44);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!_o_quick_exit:45")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(int);
            if (const FARPROC p = ::GetProcAddress(u, "_o_quick_exit"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(45);
            }
        }
        return 1;
    }
    if (spec == "ucrtbase!_o_terminate")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)();
            if (const FARPROC p = ::GetProcAddress(u, "_o_terminate"); p != nullptr)
            {
                std::bit_cast<TFn>(p)();
            }
        }
        return 0;
    }
    if (spec == "ucrtbase!_o_abort")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)();
            if (const FARPROC p = ::GetProcAddress(u, "_o_abort"); p != nullptr)
            {
                std::bit_cast<TFn>(p)();
            }
        }
        return 0;
    }
    if (spec == "ucrtbase!_invoke_watson")
    {
        if (const HMODULE u = ::LoadLibraryExW(L"ucrtbase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); u != nullptr)
        {
            using TFn = void(__cdecl*)(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, std::uintptr_t);
            if (const FARPROC p = ::GetProcAddress(u, "_invoke_watson"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(nullptr, nullptr, nullptr, 0U, 0U);
            }
        }
        return 0;
    }
    if (spec == "ntdll!ZwTerminateProcess:0x1235")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = std::int32_t(WINAPI*)(HANDLE, std::int32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "ZwTerminateProcess"); p != nullptr)
            {
                const HANDLE currentProc = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
                std::bit_cast<TFn>(p)(currentProc, 0x1235);
            }
        }
        return 1;
    }
    if (spec == "ntdll!NtTerminateThread:91")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = std::int32_t(WINAPI*)(HANDLE, std::int32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "NtTerminateThread"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(nullptr, 91);
            }
        }
        return 1;
    }
    if (spec == "ntdll!ZwTerminateThread:92")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = std::int32_t(WINAPI*)(HANDLE, std::int32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "ZwTerminateThread"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(nullptr, 92);
            }
        }
        return 1;
    }
    if (spec == "ntdll!RtlFailFast2")
    {
        if (const HMODULE nt = ::GetModuleHandleW(L"ntdll.dll"); nt != nullptr)
        {
            using TFn = void(WINAPI*)(std::uint32_t);
            if (const FARPROC p = ::GetProcAddress(nt, "RtlFailFast2"); p != nullptr)
            {
                std::bit_cast<TFn>(p)(5U);
            }
        }
        return 0;
    }
    if (spec.starts_with("win32u_tombstone!"))
    {
        const std::string sym{ spec.substr(17U) };
        if (const HMODULE w32 = ::LoadLibraryExW(L"win32u.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); w32 != nullptr)
        {
            using TFn = std::uintptr_t(WINAPI*)();
            if (const FARPROC p = ::GetProcAddress(w32, sym.c_str()); p != nullptr)
            {
                const auto returned = std::bit_cast<TFn>(p)();
                return returned == 0U ? 1 : 2; // A retired entry must never return normally.
            }
            // Absent on older OS build
            return 0x00007F01;
        }
        return 0x00007F02;
    }
    return 0x00007FFF;
}
} // namespace

std::uint64_t NextFixtureSequence() noexcept
{
    return g_fixtureSeq.fetch_add(1U, std::memory_order_relaxed);
}

// --- ScopedWinHandle ---

ScopedWinHandle::ScopedWinHandle(const HANDLE handle) noexcept
    : m_handle{ handle }
{
}

ScopedWinHandle::ScopedWinHandle(ScopedWinHandle&& other) noexcept
    : m_handle{ std::exchange(other.m_handle, nullptr) }
{
}

ScopedWinHandle& ScopedWinHandle::operator=(ScopedWinHandle&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_handle = std::exchange(other.m_handle, nullptr);
    }
    return *this;
}

ScopedWinHandle::~ScopedWinHandle() noexcept
{
    Reset();
}

void ScopedWinHandle::Reset(const HANDLE newHandle) noexcept
{
    if (Valid())
    {
        ::CloseHandle(m_handle);
    }
    m_handle = newHandle;
}

HANDLE ScopedWinHandle::Get() const noexcept
{
    return m_handle;
}

HANDLE ScopedWinHandle::Release() noexcept
{
    return std::exchange(m_handle, nullptr);
}

bool ScopedWinHandle::Valid() const noexcept
{
    return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
}

// --- ScopedGdiObject ---

ScopedGdiObject::ScopedGdiObject(const HGDIOBJ obj) noexcept
    : m_obj{ obj }
{
}

ScopedGdiObject::ScopedGdiObject(ScopedGdiObject&& other) noexcept
    : m_obj{ std::exchange(other.m_obj, nullptr) }
{
}

ScopedGdiObject& ScopedGdiObject::operator=(ScopedGdiObject&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        m_obj = std::exchange(other.m_obj, nullptr);
    }
    return *this;
}

ScopedGdiObject::~ScopedGdiObject() noexcept
{
    Reset();
}

void ScopedGdiObject::Reset(const HGDIOBJ obj) noexcept
{
    if (m_obj != nullptr)
    {
        ::DeleteObject(m_obj);
    }
    m_obj = obj;
}

// --- ScopedTempDir ---

ScopedTempDir::ScopedTempDir(const std::wstring_view prefix)
{
    wchar_t tempRoot[MAX_PATH]{};
    const DWORD len = ::GetTempPathW(MAX_PATH, tempRoot);
    if (len == 0U || len >= MAX_PATH)
    {
        return;
    }
    wchar_t longRoot[MAX_PATH]{};
    const DWORD longLen = ::GetLongPathNameW(tempRoot, longRoot, MAX_PATH);
    std::wstring base = (longLen > 0U && longLen < MAX_PATH)
        ? std::wstring{ longRoot, longLen }
        : std::wstring{ tempRoot, len };
    while (!base.empty() && base.back() == L'\\')
    {
        base.pop_back();
    }
    const DWORD pid = ::GetCurrentProcessId();
    for (int attempt = 0; attempt < 32; ++attempt)
    {
        m_path = std::format(L"{}\\{}_{}_{}_{}", base, prefix, pid, ::GetTickCount64(), NextFixtureSequence());
        if (::CreateDirectoryW(m_path.c_str(), nullptr) != 0)
        {
            m_created = true;
            break;
        }
        if (::GetLastError() != ERROR_ALREADY_EXISTS)
        {
            break;
        }
    }
}

ScopedTempDir::~ScopedTempDir() noexcept
{
    if (m_created && !m_path.empty())
    {
        DeleteDirectoryRecursive(m_path);
    }
}

std::wstring ScopedTempDir::ChildPath(const std::wstring_view fileName) const
{
    std::wstring out = m_path;
    out.push_back(L'\\');
    out.append(fileName);
    return out;
}

std::wstring ScopedTempDir::NtChildPath(const std::wstring_view fileName) const
{
    return L"\\??\\" + ChildPath(fileName);
}

// --- ScopedTempFile ---

ScopedTempFile::ScopedTempFile(const ScopedTempDir& dir, const std::wstring_view name, const std::span<const std::uint8_t> initialBytes)
    : m_path{ dir.ChildPath(name) }
{
    if (!dir.Valid())
    {
        return;
    }
    const ScopedWinHandle h{ ::CreateFileW(
        m_path.c_str(),
        GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr) };
    if (!h.Valid())
    {
        return;
    }
    if (!initialBytes.empty())
    {
        DWORD written = 0U;
        if (::WriteFile(h.Get(), initialBytes.data(), static_cast<DWORD>(initialBytes.size()), &written, nullptr) == 0 ||
            written != static_cast<DWORD>(initialBytes.size()))
        {
            return;
        }
    }
    m_created = true;
}

ScopedTempFile::ScopedTempFile(const ScopedTempDir& dir, const std::wstring_view name, const std::string_view initialText)
    : ScopedTempFile{
          dir,
          name,
          std::span<const std::uint8_t>{
              std::bit_cast<const std::uint8_t*>(initialText.data()),
              initialText.size() } }
{
}

ScopedTempFile::~ScopedTempFile() noexcept
{
    if (m_created && !m_path.empty())
    {
        ::SetFileAttributesW(m_path.c_str(), FILE_ATTRIBUTE_NORMAL);
        ::DeleteFileW(m_path.c_str());
    }
}

std::string ScopedTempFile::PathAnsi() const
{
    if (m_path.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(CP_ACP, 0U, m_path.c_str(), static_cast<int>(m_path.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    ::WideCharToMultiByte(CP_ACP, 0U, m_path.c_str(), static_cast<int>(m_path.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

std::wstring ScopedTempFile::NtPath() const
{
    return L"\\??\\" + m_path;
}

ScopedWinHandle ScopedTempFile::OpenRead(const DWORD flags) const noexcept
{
    return ScopedWinHandle{ ::CreateFileW(
        m_path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        flags,
        nullptr) };
}

ScopedWinHandle ScopedTempFile::OpenReadWrite(const DWORD flags) const noexcept
{
    return ScopedWinHandle{ ::CreateFileW(
        m_path.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        flags,
        nullptr) };
}

ScopedWinHandle ScopedTempFile::OpenOverlapped(const DWORD access) const noexcept
{
    return ScopedWinHandle{ ::CreateFileW(
        m_path.c_str(),
        access,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,
        nullptr) };
}

std::vector<std::uint8_t> ScopedTempFile::ReadAllBytes() const
{
    const ScopedWinHandle h = OpenRead();
    if (!h.Valid())
    {
        return {};
    }
    LARGE_INTEGER sz{};
    if (::GetFileSizeEx(h.Get(), &sz) == 0 || sz.QuadPart <= 0)
    {
        return {};
    }
    std::vector<std::uint8_t> buf(static_cast<std::size_t>(sz.QuadPart));
    DWORD read = 0U;
    if (::ReadFile(h.Get(), buf.data(), static_cast<DWORD>(buf.size()), &read, nullptr) == 0)
    {
        return {};
    }
    buf.resize(read);
    return buf;
}

bool ScopedTempFile::WriteAllBytes(const std::span<const std::uint8_t> bytes) const noexcept
{
    const ScopedWinHandle h{ ::CreateFileW(
        m_path.c_str(),
        GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr) };
    if (!h.Valid())
    {
        return false;
    }
    if (bytes.empty())
    {
        return true;
    }
    DWORD written = 0U;
    return (::WriteFile(h.Get(), bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) != 0) &&
           (written == static_cast<DWORD>(bytes.size()));
}

// --- ScopedVirtualBuffer ---

ScopedVirtualBuffer::ScopedVirtualBuffer(const std::size_t sizeBytes, const DWORD protect) noexcept
    : m_ptr{ ::VirtualAlloc(nullptr, sizeBytes, MEM_RESERVE | MEM_COMMIT, protect) }
    , m_size{ m_ptr != nullptr ? sizeBytes : 0U }
{
}

ScopedVirtualBuffer::~ScopedVirtualBuffer() noexcept
{
    if (m_ptr != nullptr)
    {
        ::VirtualFree(m_ptr, 0U, MEM_RELEASE);
    }
}

std::uint8_t* ScopedVirtualBuffer::Bytes() const noexcept
{
    return std::bit_cast<std::uint8_t*>(m_ptr);
}

// --- ScopedFileMapping ---

ScopedFileMapping::ScopedFileMapping(
    const HANDLE fileHandle,
    const std::size_t sizeBytes,
    const DWORD protect,
    const DWORD viewAccess) noexcept
    : m_mapping{ ::CreateFileMappingW(
          fileHandle,
          nullptr,
          protect,
          static_cast<DWORD>((static_cast<std::uint64_t>(sizeBytes) >> 32U) & 0xFFFFFFFFULL),
          static_cast<DWORD>(static_cast<std::uint64_t>(sizeBytes) & 0xFFFFFFFFULL),
          nullptr) }
    , m_size{ sizeBytes }
{
    if (m_mapping.Valid())
    {
        m_view = ::MapViewOfFile(m_mapping.Get(), viewAccess, 0U, 0U, sizeBytes);
    }
}

ScopedFileMapping::~ScopedFileMapping() noexcept
{
    if (m_view != nullptr)
    {
        ::UnmapViewOfFile(m_view);
    }
}

// --- ScopedPrivateHeap ---

ScopedPrivateHeap::ScopedPrivateHeap(const std::size_t initialBytes, const std::size_t maxBytes) noexcept
    : m_heap{ ::HeapCreate(0U, initialBytes, maxBytes) }
{
}

ScopedPrivateHeap::~ScopedPrivateHeap() noexcept
{
    if (m_heap != nullptr)
    {
        ::HeapDestroy(m_heap);
    }
}

// --- ScopedVolatileRegKey ---

ScopedVolatileRegKey::ScopedVolatileRegKey(const std::wstring_view tag)
    : m_subKey{ std::format(L"Software\\CBNT_Test_{}_{}_{}", tag, ::GetCurrentProcessId(), NextFixtureSequence()) }
{
    DWORD disp = 0U;
    const LSTATUS st = ::RegCreateKeyExW(
        HKEY_CURRENT_USER,
        m_subKey.c_str(),
        0U,
        nullptr,
        REG_OPTION_VOLATILE,
        KEY_ALL_ACCESS,
        nullptr,
        &m_key,
        &disp);
    if (st != ERROR_SUCCESS)
    {
        m_key = nullptr;
    }
}

ScopedVolatileRegKey::~ScopedVolatileRegKey() noexcept
{
    if (m_key != nullptr)
    {
        ::RegCloseKey(m_key);
        m_key = nullptr;
    }
    if (!m_subKey.empty())
    {
        ::RegDeleteTreeW(HKEY_CURRENT_USER, m_subKey.c_str());
    }
}

// --- ScopedAnonPipe ---

ScopedAnonPipe::ScopedAnonPipe(const DWORD bufferSize) noexcept
{
    HANDLE hRead = nullptr;
    HANDLE hWrite = nullptr;
    if (::CreatePipe(&hRead, &hWrite, nullptr, bufferSize) != 0)
    {
        m_read.Reset(hRead);
        m_write.Reset(hWrite);
    }
}

// --- ScopedMemoryDc ---

ScopedMemoryDc::ScopedMemoryDc(const int width, const int height) noexcept
    : m_dc{ ::CreateCompatibleDC(nullptr) }
    , m_width{ width }
    , m_height{ height }
{
    if (m_dc == nullptr || width <= 0 || height <= 0)
    {
        return;
    }
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height; // top-down DIB
    bmi.bmiHeader.biPlanes = 1U;
    bmi.bmiHeader.biBitCount = 32U;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    m_bitmap = ::CreateDIBSection(m_dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0U);
    if (m_bitmap != nullptr && bits != nullptr)
    {
        m_pixels = std::bit_cast<std::uint32_t*>(bits);
        m_oldObj = ::SelectObject(m_dc, m_bitmap);
        std::memset(m_pixels, 0, static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * sizeof(std::uint32_t));
    }
}

ScopedMemoryDc::~ScopedMemoryDc() noexcept
{
    if (m_dc != nullptr && m_oldObj != nullptr)
    {
        ::SelectObject(m_dc, m_oldObj);
    }
    if (m_bitmap != nullptr)
    {
        ::DeleteObject(m_bitmap);
    }
    if (m_dc != nullptr)
    {
        ::DeleteDC(m_dc);
    }
}

// --- ScopedMessageWindow ---

ScopedMessageWindow::ScopedMessageWindow(const wchar_t* const title) noexcept
{
    const wchar_t* const cls = EnsureMessageWindowClass();
    m_hwnd = ::CreateWindowExW(
        0U,
        cls,
        title != nullptr ? title : L"CbNtMsgWnd",
        0U,
        0,
        0,
        0,
        0,
        HWND_MESSAGE,
        nullptr,
        ::GetModuleHandleW(nullptr),
        nullptr);
}

ScopedMessageWindow::~ScopedMessageWindow() noexcept
{
    if (m_hwnd != nullptr)
    {
        ::DestroyWindow(m_hwnd);
    }
}

// --- ScopedHandleLeakGuard ---

ScopedHandleLeakGuard::ScopedHandleLeakGuard() noexcept
{
    const HANDLE self = ::GetCurrentProcess();
    static_cast<void>(::GetProcessHandleCount(self, &m_startHandles));
    m_startGdi = ::GetGuiResources(self, GR_GDIOBJECTS);
    m_startUser = ::GetGuiResources(self, GR_USEROBJECTS);
}

std::int64_t ScopedHandleLeakGuard::DeltaHandles() const noexcept
{
    DWORD cur = 0U;
    static_cast<void>(::GetProcessHandleCount(::GetCurrentProcess(), &cur));
    return static_cast<std::int64_t>(cur) - static_cast<std::int64_t>(m_startHandles);
}

std::int64_t ScopedHandleLeakGuard::DeltaGdi() const noexcept
{
    const DWORD cur = ::GetGuiResources(::GetCurrentProcess(), GR_GDIOBJECTS);
    return static_cast<std::int64_t>(cur) - static_cast<std::int64_t>(m_startGdi);
}

std::int64_t ScopedHandleLeakGuard::DeltaUser() const noexcept
{
    const DWORD cur = ::GetGuiResources(::GetCurrentProcess(), GR_USEROBJECTS);
    return static_cast<std::int64_t>(cur) - static_cast<std::int64_t>(m_startUser);
}

// --- Child Probe Sandbox ---

void RegisterChildProbeHandler(const char* const specName, const ChildSpecFn fn)
{
    if (specName == nullptr || fn == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock{ ChildRegistryMutex() };
    ChildSpecRegistry()[std::string{ specName }] = fn;
}

ChildProbeResult RunSelfChildProbe(const std::string_view spec, const std::uint32_t timeoutMs)
{
    ChildProbeResult res{};
    wchar_t exePath[32768]{};
    const DWORD exeLen = ::GetModuleFileNameW(nullptr, exePath, 32767U);
    if (exeLen == 0U || exeLen >= 32767U)
    {
        res.launchError = ::GetLastError();
        return res;
    }
    std::wstring wSpec;
    wSpec.reserve(spec.size());
    for (const char ch : spec)
    {
        wSpec.push_back(static_cast<wchar_t>(static_cast<unsigned char>(ch)));
    }
    std::wstring cmdLine = std::format(L"\"{}\" --child-exec={}", std::wstring_view{ exePath, exeLen }, wSpec);

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;
    HANDLE pipeReadRaw = nullptr;
    HANDLE pipeWriteRaw = nullptr;
    const bool hasPipe = (::CreatePipe(&pipeReadRaw, &pipeWriteRaw, &sa, 65536U) != 0);
    ScopedWinHandle pipeRead{ hasPipe ? pipeReadRaw : nullptr };
    ScopedWinHandle pipeWrite{ hasPipe ? pipeWriteRaw : nullptr };
    if (hasPipe)
    {
        if (!::SetHandleInformation(pipeRead.Get(), HANDLE_FLAG_INHERIT, 0U))
        {
            res.launchError = ::GetLastError();
            return res;
        }
    }
    else
    {
        res.launchError = ::GetLastError();
        return res;
    }

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    if (hasPipe)
    {
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdOutput = pipeWrite.Get();
        si.hStdError = pipeWrite.Get();
        si.hStdInput = nullptr;
    }
    ScopedWinHandle hJob{ ::CreateJobObjectW(nullptr, nullptr) };
    if (hJob.Valid())
    {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
        jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        static_cast<void>(::SetInformationJobObject(hJob.Get(), JobObjectExtendedLimitInformation, &jeli, sizeof(jeli)));
    }
    PROCESS_INFORMATION pi{};
    const DWORD prevMode = ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const BOOL ok = ::CreateProcessW(
        exePath,
        cmdLine.data(),
        nullptr,
        nullptr,
        hasPipe ? TRUE : FALSE,
        CREATE_NO_WINDOW | CREATE_SUSPENDED,
        nullptr,
        nullptr,
        &si,
        &pi);
    ::SetErrorMode(prevMode);
    pipeWrite.Reset();
    if (ok == 0)
    {
        res.launchError = ::GetLastError();
        return res;
    }
    res.launched = true;
    const ScopedWinHandle hProc{ pi.hProcess };
    const ScopedWinHandle hThread{ pi.hThread };
    if (hJob.Valid())
    {
        static_cast<void>(::AssignProcessToJobObject(hJob.Get(), hProc.Get()));
    }
    static_cast<void>(::ResumeThread(hThread.Get()));
    const DWORD wr = ::WaitForSingleObject(hProc.Get(), timeoutMs);
    if (wr == WAIT_TIMEOUT)
    {
        res.timedOut = true;
        ::TerminateProcess(hProc.Get(), 0xDEAD0001U);
        ::WaitForSingleObject(hProc.Get(), 1000U);
        res.exitCode = 0xDEAD0001U;
    }
    else
    {
        DWORD ec = 0U;
        ::GetExitCodeProcess(hProc.Get(), &ec);
        res.exitCode = ec;
    }
    if (pipeRead.Valid())
    {
        DWORD avail = 0U;
        while (::PeekNamedPipe(pipeRead.Get(), nullptr, 0U, nullptr, &avail, nullptr) != 0 && avail > 0U)
        {
            char chunk[1024]{};
            const DWORD want = (avail < sizeof(chunk)) ? avail : static_cast<DWORD>(sizeof(chunk));
            DWORD got = 0U;
            if (::ReadFile(pipeRead.Get(), chunk, want, &got, nullptr) == 0 || got == 0U)
            {
                break;
            }
            res.output.append(chunk, got);
            if (res.output.size() >= 65536U)
            {
                break;
            }
        }
    }
    return res;
}

int MaybeDispatchChildProbe(const int argc, char** const argv)
{
    constexpr std::string_view kPrefix = "--child-exec=";
    for (int i = 1; i < argc; ++i)
    {
        if (argv[i] == nullptr)
        {
            continue;
        }
        const std::string_view arg{ argv[i] };
        if (arg.starts_with(kPrefix))
        {
            return ExecuteChildSpec(arg.substr(kPrefix.size()));
        }
    }
    return -1;
}

} // namespace CbNt::Testing
