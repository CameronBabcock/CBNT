#pragma once

/// @file sechost.h
/// @brief Verified C++23 declarations and resolvers for sechost.dll (Windows Security Host: SCM, LSA, SIDs).
/// @note sechost.dll hosts MinWin Service Control Manager (SCM) and Local Security Authority (LSA)
///       implementations targeted by 25 API-Set contracts and advapi32.dll forwarders.

#include "CBNT/Common.h"

#include <cstdint>

namespace CbNt::SecHost
{
    inline constexpr const wchar_t* ModuleName = L"sechost.dll";

    using ScHandle = void*;
    using LsaHandle = void*;

    inline constexpr std::uint32_t ScManagerConnectAccess = 0x0001U;
    inline constexpr std::uint32_t ScManagerEnumerateServiceAccess = 0x0004U;
    inline constexpr std::uint32_t PolicyViewLocalInformation = 0x00000001U;

    /// @brief ABI-exact mirror of LSA_UNICODE_STRING.
    struct LsaUnicodeString
    {
        std::uint16_t length{ 0 };
        std::uint16_t maximumLength{ 0 };
        wchar_t* buffer{ nullptr };
    };

    /// @brief ABI-exact mirror of LSA_OBJECT_ATTRIBUTES.
    struct LsaObjectAttributes
    {
        std::uint32_t length{ sizeof(LsaObjectAttributes) };
        HANDLE rootDirectory{ nullptr };
        LsaUnicodeString* objectName{ nullptr };
        std::uint32_t attributes{ 0 };
        void* securityDescriptor{ nullptr };
        void* securityQualityOfService{ nullptr };
    };

#if CBNT_TARGET_64BIT
    static_assert(sizeof(LsaUnicodeString) == 16, "LsaUnicodeString x64 ABI size mismatch");
    static_assert(sizeof(LsaObjectAttributes) == 48, "LsaObjectAttributes x64 ABI size mismatch");
#endif

    // --- Family: Service Control Manager (SCM) ---
    using TFnOpenSCManagerW = ScHandle(CBNT_WINAPI*)(
        const wchar_t* machineName,
        const wchar_t* databaseName,
        std::uint32_t desiredAccess);
    using TFnCloseServiceHandle = BOOL(CBNT_WINAPI*)(ScHandle scObject);

    // --- Family: SID & Account Lookup ---
    using TFnConvertSidToStringSidW = BOOL(CBNT_WINAPI*)(void* sid, wchar_t** stringSid);
    using TFnConvertStringSidToSidW = BOOL(CBNT_WINAPI*)(const wchar_t* stringSid, void** sid);
    using TFnLookupAccountSidLocalW = BOOL(CBNT_WINAPI*)(
        void* sid,
        wchar_t* name,
        std::uint32_t* cchName,
        wchar_t* referencedDomainName,
        std::uint32_t* cchReferencedDomainName,
        std::uint32_t* peUse);

    // --- Family: Local Security Authority (LSA) ---
    using TFnLsaOpenPolicy = NtStatus(CBNT_NTAPI*)(
        LsaUnicodeString* systemName,
        LsaObjectAttributes* objectAttributes,
        std::uint32_t desiredAccess,
        LsaHandle* policyHandle);
    using TFnLsaClose = NtStatus(CBNT_NTAPI*)(LsaHandle objectHandle);
    using TFnLsaFreeMemory = NtStatus(CBNT_NTAPI*)(void* buffer);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::SecHost
