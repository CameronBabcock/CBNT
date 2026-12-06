#pragma once

/// @file ole32.h
/// @brief Verified C++23 declarations and resolvers for ole32.dll (COM & OLE Core Runtime).

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::Ole32
{
    inline constexpr const wchar_t* ModuleName = L"ole32.dll";

    inline constexpr std::uint32_t CoInitMultiThreaded = 0x0U;
    inline constexpr std::uint32_t CoInitApartmentThreaded = 0x2U;

    /// @brief ABI-exact mirror of GUID / CLSID / IID.
    struct ComGuid
    {
        std::uint32_t data1{ 0 };
        std::uint16_t data2{ 0 };
        std::uint16_t data3{ 0 };
        std::uint8_t data4[8]{};
    };

    static_assert(sizeof(ComGuid) == 16, "ComGuid ABI size mismatch");

    // --- Family: COM Initialization & Process ---
    using TFnCoInitializeEx = HRESULT(CBNT_WINAPI*)(void* reserved, std::uint32_t coInit);
    using TFnCoUninitialize = void(CBNT_WINAPI*)();
    using TFnCoGetCurrentProcess = std::uint32_t(CBNT_WINAPI*)();

    // --- Family: GUID & String Conversion ---
    using TFnCoCreateGuid = HRESULT(CBNT_WINAPI*)(ComGuid* guid);
    using TFnStringFromGUID2 = std::int32_t(CBNT_WINAPI*)(const ComGuid* guid, wchar_t* outStr, std::int32_t cchMax);
    using TFnCLSIDFromString = HRESULT(CBNT_WINAPI*)(const wchar_t* str, ComGuid* clsid);

    // --- Family: COM Task Memory Allocator ---
    using TFnCoTaskMemAlloc = void*(CBNT_WINAPI*)(std::size_t cb);
    using TFnCoTaskMemFree = void(CBNT_WINAPI*)(void* ptr);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::Ole32
