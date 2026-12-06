#include "TestHelpers.h"

namespace CbNt::Testing
{
    void UniqueNtHandle::Reset(HANDLE newHandle) noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            auto fnClose = NtDll::Resolve<NtDll::TFnNtClose>("NtClose");
            if (fnClose)
            {
                static_cast<void>((*fnClose)(m_handle));
            }
            else
            {
                ::CloseHandle(m_handle);
            }
        }
        m_handle = newHandle;
    }

    void UniqueWin32Handle::Reset(HANDLE newHandle) noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            ::CloseHandle(m_handle);
        }
        m_handle = newHandle;
    }

    void UniqueRegKey::Reset(HKEY newKey) noexcept
    {
        if (m_key != nullptr)
        {
            ::RegCloseKey(m_key);
        }
        m_key = newKey;
    }

    bool IsExportAvailable(const wchar_t* moduleName, const char* exportName)
    {
        HMODULE mod = ::GetModuleHandleW(moduleName);
        if (mod == nullptr)
        {
            mod = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (mod == nullptr)
        {
            return false;
        }
        return ::GetProcAddress(mod, exportName) != nullptr;
    }

    std::uint32_t GetVerifiedWindowsBuildNumber()
    {
        auto fn = NtDll::Resolve<NtDll::TFnRtlGetVersion>("RtlGetVersion");
        if (!fn)
        {
            return 0;
        }
        NtDll::RtlOsVersionInfoExW info{};
        if (!IsNtSuccess((*fn)(&info)))
        {
            return 0;
        }
        return info.buildNumber;
    }
} // namespace CbNt::Testing
