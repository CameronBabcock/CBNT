#pragma once

/// @file TestHelpers.h
/// @brief Shared C++23 RAII wrappers and compatibility-testing utilities for Google Test suites.

#include "CBNT.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

namespace CbNt::Testing
{
    /// @brief RAII wrapper for NT kernel handles closed via ntdll!NtClose.
    class UniqueNtHandle final
    {
    public:
        UniqueNtHandle() noexcept = default;

        explicit UniqueNtHandle(HANDLE handle) noexcept
            : m_handle{ handle }
        {
        }

        UniqueNtHandle(const UniqueNtHandle&) = delete;
        UniqueNtHandle& operator=(const UniqueNtHandle&) = delete;

        UniqueNtHandle(UniqueNtHandle&& other) noexcept
            : m_handle{ std::exchange(other.m_handle, nullptr) }
        {
        }

        UniqueNtHandle& operator=(UniqueNtHandle&& other) noexcept
        {
            if (this != &other)
            {
                Reset();
                m_handle = std::exchange(other.m_handle, nullptr);
            }
            return *this;
        }

        ~UniqueNtHandle() noexcept
        {
            Reset();
        }

        void Reset(HANDLE newHandle = nullptr) noexcept;

        [[nodiscard]] HANDLE Get() const noexcept
        {
            return m_handle;
        }

        [[nodiscard]] HANDLE* Put() noexcept
        {
            Reset();
            return &m_handle;
        }

        [[nodiscard]] explicit operator bool() const noexcept
        {
            return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
        }

    private:
        HANDLE m_handle{ nullptr };
    };

    /// @brief RAII wrapper for Win32 HANDLE closed via CloseHandle.
    class UniqueWin32Handle final
    {
    public:
        UniqueWin32Handle() noexcept = default;

        explicit UniqueWin32Handle(HANDLE handle) noexcept
            : m_handle{ handle }
        {
        }

        UniqueWin32Handle(const UniqueWin32Handle&) = delete;
        UniqueWin32Handle& operator=(const UniqueWin32Handle&) = delete;

        UniqueWin32Handle(UniqueWin32Handle&& other) noexcept
            : m_handle{ std::exchange(other.m_handle, nullptr) }
        {
        }

        UniqueWin32Handle& operator=(UniqueWin32Handle&& other) noexcept
        {
            if (this != &other)
            {
                Reset();
                m_handle = std::exchange(other.m_handle, nullptr);
            }
            return *this;
        }

        ~UniqueWin32Handle() noexcept
        {
            Reset();
        }

        void Reset(HANDLE newHandle = nullptr) noexcept;

        [[nodiscard]] HANDLE Get() const noexcept
        {
            return m_handle;
        }

        [[nodiscard]] HANDLE* Put() noexcept
        {
            Reset();
            return &m_handle;
        }

        [[nodiscard]] explicit operator bool() const noexcept
        {
            return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
        }

    private:
        HANDLE m_handle{ nullptr };
    };

    /// @brief RAII wrapper for HKEY closed via RegCloseKey.
    class UniqueRegKey final
    {
    public:
        UniqueRegKey() noexcept = default;

        explicit UniqueRegKey(HKEY key) noexcept
            : m_key{ key }
        {
        }

        UniqueRegKey(const UniqueRegKey&) = delete;
        UniqueRegKey& operator=(const UniqueRegKey&) = delete;

        UniqueRegKey(UniqueRegKey&& other) noexcept
            : m_key{ std::exchange(other.m_key, nullptr) }
        {
        }

        UniqueRegKey& operator=(UniqueRegKey&& other) noexcept
        {
            if (this != &other)
            {
                Reset();
                m_key = std::exchange(other.m_key, nullptr);
            }
            return *this;
        }

        ~UniqueRegKey() noexcept
        {
            Reset();
        }

        void Reset(HKEY newKey = nullptr) noexcept;

        [[nodiscard]] HKEY Get() const noexcept
        {
            return m_key;
        }

        [[nodiscard]] HKEY* Put() noexcept
        {
            Reset();
            return &m_key;
        }

        [[nodiscard]] explicit operator bool() const noexcept
        {
            return m_key != nullptr;
        }

    private:
        HKEY m_key{ nullptr };
    };

    /// @brief Verifies solely that an export symbol can be resolved via GetProcAddress.
    /// @note Export presence is tracked separately from behavioral test coverage.
    [[nodiscard]] bool IsExportAvailable(const wchar_t* moduleName, const char* exportName);

    /// @brief Returns the true unshimmed Windows build number from ntdll!RtlGetVersion.
    [[nodiscard]] std::uint32_t GetVerifiedWindowsBuildNumber();
} // namespace CbNt::Testing
