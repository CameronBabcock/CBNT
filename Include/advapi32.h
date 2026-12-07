#pragma once

/// @file advapi32.h
/// @brief Verified C++23 declarations and resolvers for advapi32.dll exports
///        (Registry, Security/SID, Tokens, and RtlGenRandom/SystemFunction036).

#include "CBNT/Common.h"

#include <cstdint>

namespace CbNt::AdvApi32
{
    inline constexpr const wchar_t* ModuleName = L"advapi32.dll";

    // --- Family: Registry ---
    using TFnRegOpenKeyExW = LSTATUS(CBNT_WINAPI*)(
        HKEY key,
        const wchar_t* subKey,
        DWORD options,
        REGSAM samDesired,
        HKEY* result);
    using TFnRegQueryValueExW = LSTATUS(CBNT_WINAPI*)(
        HKEY key,
        const wchar_t* valueName,
        DWORD* reserved,
        DWORD* type,
        std::uint8_t* data,
        DWORD* dataSize);
    using TFnRegCloseKey = LSTATUS(CBNT_WINAPI*)(HKEY key);

    // --- Family: Security & Identity ---
    using TFnGetUserNameW = BOOL(CBNT_WINAPI*)(wchar_t* buffer, DWORD* charCount);
    using TFnCreateWellKnownSid = BOOL(CBNT_WINAPI*)(
        WELL_KNOWN_SID_TYPE wellKnownSidType,
        PSID domainSid,
        PSID sid,
        DWORD* sidSize);
    using TFnIsValidSid = BOOL(CBNT_WINAPI*)(PSID sid);
    using TFnEqualSid = BOOL(CBNT_WINAPI*)(PSID sid1, PSID sid2);
    using TFnGetLengthSid = DWORD(CBNT_WINAPI*)(PSID sid);
    using TFnConvertSidToStringSidW = BOOL(CBNT_WINAPI*)(PSID sid, wchar_t** stringSid);
    using TFnOpenProcessToken = BOOL(CBNT_WINAPI*)(
        HANDLE processHandle,
        DWORD desiredAccess,
        HANDLE* tokenHandle);
    using TFnGetTokenInformation = BOOL(CBNT_WINAPI*)(
        HANDLE tokenHandle,
        TOKEN_INFORMATION_CLASS tokenInfoClass,
        void* tokenInformation,
        DWORD tokenInfoLength,
        DWORD* returnLength);
    using TFnLookupPrivilegeValueW = BOOL(CBNT_WINAPI*)(
        const wchar_t* systemName,
        const wchar_t* name,
        LUID* luid);

    // --- Family: Entropy (Semi-documented / RtlGenRandom) ---
    /// @brief Generates cryptographically secure random bytes (documented under macro RtlGenRandom).
    using TFnSystemFunction036 = std::uint8_t(CBNT_WINAPI*)(void* randomBuffer, std::uint32_t randomBufferLength);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::AdvApi32
