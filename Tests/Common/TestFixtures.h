#pragma once

/// @file TestFixtures.h
/// @brief Reusable C++23 RAII lifecycle fixtures and child-process isolation helpers
///        for deterministic, byte-verified Windows API Google Tests (zero leaked OS state).

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace CbNt::Testing
{

/// @brief RAII wrapper for Win32 HANDLE values (treats both nullptr and INVALID_HANDLE_VALUE as empty).
class ScopedWinHandle final
{
public:
    ScopedWinHandle() noexcept = default;
    explicit ScopedWinHandle(HANDLE handle) noexcept;
    ScopedWinHandle(const ScopedWinHandle&) = delete;
    ScopedWinHandle& operator=(const ScopedWinHandle&) = delete;
    ScopedWinHandle(ScopedWinHandle&& other) noexcept;
    ScopedWinHandle& operator=(ScopedWinHandle&& other) noexcept;
    ~ScopedWinHandle() noexcept;

    void Reset(HANDLE newHandle = nullptr) noexcept;
    [[nodiscard]] HANDLE Get() const noexcept;
    [[nodiscard]] HANDLE Release() noexcept;
    [[nodiscard]] bool Valid() const noexcept;
    [[nodiscard]] explicit operator bool() const noexcept { return Valid(); }

private:
    HANDLE m_handle{ nullptr };
};

/// @brief RAII wrapper for GDI HGDIOBJ handles (HBITMAP, HPEN, HBRUSH, HFONT, HRGN).
class ScopedGdiObject final
{
public:
    ScopedGdiObject() noexcept = default;
    explicit ScopedGdiObject(HGDIOBJ obj) noexcept;
    ScopedGdiObject(const ScopedGdiObject&) = delete;
    ScopedGdiObject& operator=(const ScopedGdiObject&) = delete;
    ScopedGdiObject(ScopedGdiObject&& other) noexcept;
    ScopedGdiObject& operator=(ScopedGdiObject&& other) noexcept;
    ~ScopedGdiObject() noexcept;

    void Reset(HGDIOBJ obj = nullptr) noexcept;
    [[nodiscard]] HGDIOBJ Get() const noexcept { return m_obj; }
    [[nodiscard]] explicit operator bool() const noexcept { return m_obj != nullptr; }

private:
    HGDIOBJ m_obj{ nullptr };
};

/// @brief RAII unique temporary directory under `%TEMP%\cbnt_t_<pid>_<seq>` recursively deleted on teardown.
class ScopedTempDir final
{
public:
    explicit ScopedTempDir(std::wstring_view prefix = L"cbnt_t");
    ScopedTempDir(const ScopedTempDir&) = delete;
    ScopedTempDir& operator=(const ScopedTempDir&) = delete;
    ~ScopedTempDir() noexcept;

    [[nodiscard]] bool Valid() const noexcept { return m_created; }
    [[nodiscard]] const std::wstring& Path() const noexcept { return m_path; }
    [[nodiscard]] std::wstring ChildPath(std::wstring_view fileName) const;
    [[nodiscard]] std::wstring NtChildPath(std::wstring_view fileName) const;

private:
    std::wstring m_path;
    bool m_created{ false };
};

/// @brief RAII temporary file populated with deterministic bytes and removed on teardown.
class ScopedTempFile final
{
public:
    ScopedTempFile(const ScopedTempDir& dir, std::wstring_view name, std::span<const std::uint8_t> initialBytes);
    ScopedTempFile(const ScopedTempDir& dir, std::wstring_view name, std::string_view initialText);
    ScopedTempFile(const ScopedTempFile&) = delete;
    ScopedTempFile& operator=(const ScopedTempFile&) = delete;
    ~ScopedTempFile() noexcept;

    [[nodiscard]] bool Valid() const noexcept { return m_created; }
    [[nodiscard]] const std::wstring& Path() const noexcept { return m_path; }
    [[nodiscard]] std::string PathAnsi() const;
    [[nodiscard]] std::wstring NtPath() const;

    [[nodiscard]] ScopedWinHandle OpenRead(DWORD flags = FILE_ATTRIBUTE_NORMAL) const noexcept;
    [[nodiscard]] ScopedWinHandle OpenReadWrite(DWORD flags = FILE_ATTRIBUTE_NORMAL) const noexcept;
    [[nodiscard]] ScopedWinHandle OpenOverlapped(DWORD access = GENERIC_READ | GENERIC_WRITE) const noexcept;
    [[nodiscard]] std::vector<std::uint8_t> ReadAllBytes() const;
    [[nodiscard]] bool WriteAllBytes(std::span<const std::uint8_t> bytes) const noexcept;

private:
    std::wstring m_path;
    bool m_created{ false };
};

/// @brief RAII VirtualAlloc buffer automatically released via VirtualFree(MEM_RELEASE).
class ScopedVirtualBuffer final
{
public:
    explicit ScopedVirtualBuffer(std::size_t sizeBytes, DWORD protect = PAGE_READWRITE) noexcept;
    ScopedVirtualBuffer(const ScopedVirtualBuffer&) = delete;
    ScopedVirtualBuffer& operator=(const ScopedVirtualBuffer&) = delete;
    ~ScopedVirtualBuffer() noexcept;

    [[nodiscard]] void* Data() const noexcept { return m_ptr; }
    [[nodiscard]] std::uint8_t* Bytes() const noexcept;
    [[nodiscard]] std::size_t Size() const noexcept { return m_size; }
    [[nodiscard]] bool Valid() const noexcept { return m_ptr != nullptr; }

private:
    void* m_ptr{ nullptr };
    std::size_t m_size{ 0U };
};

/// @brief RAII mapped view of a file-mapping section (pagefile-backed or file-backed).
class ScopedFileMapping final
{
public:
    ScopedFileMapping(HANDLE fileHandle, std::size_t sizeBytes, DWORD protect = PAGE_READWRITE, DWORD viewAccess = FILE_MAP_ALL_ACCESS) noexcept;
    ScopedFileMapping(const ScopedFileMapping&) = delete;
    ScopedFileMapping& operator=(const ScopedFileMapping&) = delete;
    ~ScopedFileMapping() noexcept;

    [[nodiscard]] HANDLE SectionHandle() const noexcept { return m_mapping.Get(); }
    [[nodiscard]] void* View() const noexcept { return m_view; }
    [[nodiscard]] std::size_t Size() const noexcept { return m_size; }
    [[nodiscard]] bool Valid() const noexcept { return m_mapping.Valid() && m_view != nullptr; }

private:
    ScopedWinHandle m_mapping;
    void* m_view{ nullptr };
    std::size_t m_size{ 0U };
};

/// @brief RAII private Win32 heap destroyed cleanly on teardown.
class ScopedPrivateHeap final
{
public:
    explicit ScopedPrivateHeap(std::size_t initialBytes = 65536U, std::size_t maxBytes = 0U) noexcept;
    ScopedPrivateHeap(const ScopedPrivateHeap&) = delete;
    ScopedPrivateHeap& operator=(const ScopedPrivateHeap&) = delete;
    ~ScopedPrivateHeap() noexcept;

    [[nodiscard]] HANDLE Get() const noexcept { return m_heap; }
    [[nodiscard]] bool Valid() const noexcept { return m_heap != nullptr; }

private:
    HANDLE m_heap{ nullptr };
};

/// @brief RAII volatile registry key under `HKCU\Software\CBNT_Test_<pid>_<seq>`, deleted via RegDeleteTreeW on teardown.
class ScopedVolatileRegKey final
{
public:
    explicit ScopedVolatileRegKey(std::wstring_view tag = L"t");
    ScopedVolatileRegKey(const ScopedVolatileRegKey&) = delete;
    ScopedVolatileRegKey& operator=(const ScopedVolatileRegKey&) = delete;
    ~ScopedVolatileRegKey() noexcept;

    [[nodiscard]] HKEY Get() const noexcept { return m_key; }
    [[nodiscard]] const std::wstring& SubKeyPath() const noexcept { return m_subKey; }
    [[nodiscard]] bool Valid() const noexcept { return m_key != nullptr; }

private:
    std::wstring m_subKey;
    HKEY m_key{ nullptr };
};

/// @brief RAII anonymous pipe pair (read end + write end).
class ScopedAnonPipe final
{
public:
    explicit ScopedAnonPipe(DWORD bufferSize = 4096U) noexcept;
    ScopedAnonPipe(const ScopedAnonPipe&) = delete;
    ScopedAnonPipe& operator=(const ScopedAnonPipe&) = delete;
    ~ScopedAnonPipe() noexcept = default;

    [[nodiscard]] HANDLE ReadEnd() const noexcept { return m_read.Get(); }
    [[nodiscard]] HANDLE WriteEnd() const noexcept { return m_write.Get(); }
    void CloseWriteEnd() noexcept { m_write.Reset(); }
    [[nodiscard]] bool Valid() const noexcept { return m_read.Valid() && m_write.Valid(); }

private:
    ScopedWinHandle m_read;
    ScopedWinHandle m_write;
};

/// @brief RAII off-screen memory DC backed by a 32-bpp top-down DIBSection for pixel-exact GDI verification.
class ScopedMemoryDc final
{
public:
    ScopedMemoryDc(int width = 32, int height = 32) noexcept;
    ScopedMemoryDc(const ScopedMemoryDc&) = delete;
    ScopedMemoryDc& operator=(const ScopedMemoryDc&) = delete;
    ~ScopedMemoryDc() noexcept;

    [[nodiscard]] HDC Dc() const noexcept { return m_dc; }
    [[nodiscard]] HBITMAP Bitmap() const noexcept { return m_bitmap; }
    [[nodiscard]] std::uint32_t* Pixels() const noexcept { return m_pixels; }
    [[nodiscard]] int Width() const noexcept { return m_width; }
    [[nodiscard]] int Height() const noexcept { return m_height; }
    [[nodiscard]] bool Valid() const noexcept { return m_dc != nullptr && m_bitmap != nullptr && m_pixels != nullptr; }

private:
    HDC m_dc{ nullptr };
    HBITMAP m_bitmap{ nullptr };
    HGDIOBJ m_oldObj{ nullptr };
    std::uint32_t* m_pixels{ nullptr };
    int m_width{ 0 };
    int m_height{ 0 };
};

/// @brief RAII zero-UI message-only window (`HWND_MESSAGE`) safe for headless CI runners.
class ScopedMessageWindow final
{
public:
    explicit ScopedMessageWindow(const wchar_t* title = L"CbNtMsgWnd") noexcept;
    ScopedMessageWindow(const ScopedMessageWindow&) = delete;
    ScopedMessageWindow& operator=(const ScopedMessageWindow&) = delete;
    ~ScopedMessageWindow() noexcept;

    [[nodiscard]] HWND Get() const noexcept { return m_hwnd; }
    [[nodiscard]] bool Valid() const noexcept { return m_hwnd != nullptr; }

private:
    HWND m_hwnd{ nullptr };
};

/// @brief Outcome of running an isolated self-relaunch child worker (`--child-exec=<spec>`).
/// @brief Snapshot guard checking kernel, GDI, and USER handle deltas across a test scope.
class ScopedHandleLeakGuard final
{
public:
    ScopedHandleLeakGuard() noexcept;
    [[nodiscard]] std::int64_t DeltaHandles() const noexcept;
    [[nodiscard]] std::int64_t DeltaGdi() const noexcept;
    [[nodiscard]] std::int64_t DeltaUser() const noexcept;

private:
    DWORD m_startHandles{ 0U };
    DWORD m_startGdi{ 0U };
    DWORD m_startUser{ 0U };
};

/// @brief Outcome of running an isolated self-relaunch child worker (`--child-exec=<spec>`).
struct ChildProbeResult
{
    bool launched{ false };
    bool timedOut{ false };
    std::uint32_t exitCode{ 0U };
    std::uint32_t launchError{ 0U };
    std::string output{};
};

/// @brief Function signature for a registered `--child-exec=<spec>` isolated test worker.
using ChildSpecFn = int (*)();

/// @brief Registers a named `--child-exec=<spec>` handler (typically at static initialization time).
void RegisterChildProbeHandler(const char* specName, ChildSpecFn fn);

/// @brief RAII static registrar for `--child-exec=<spec>` child test handlers in any test TU.
struct ChildSpecRegistrar final
{
    ChildSpecRegistrar(const char* specName, ChildSpecFn fn)
    {
        RegisterChildProbeHandler(specName, fn);
    }
};

/// @brief Spawns the current executable with `--child-exec=<spec>` and WER dialog suppression.
[[nodiscard]] ChildProbeResult RunSelfChildProbe(std::string_view spec, std::uint32_t timeoutMs = 5000U);

/// @brief Checks argv for `--child-exec=<spec>` and executes isolated termination/abort/failfast APIs.
/// @return `-1` if `--child-exec=` was not supplied (normal GTest run); otherwise process exit code.
[[nodiscard]] int MaybeDispatchChildProbe(int argc, char** argv);

/// @brief Generates a unique monotonic counter token safe for concurrent fixture naming.
[[nodiscard]] std::uint64_t NextFixtureSequence() noexcept;

} // namespace CbNt::Testing
