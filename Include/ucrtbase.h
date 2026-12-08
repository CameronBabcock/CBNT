#pragma once

/// @file ucrtbase.h
/// @brief Verified C++23 declarations and resolvers for ucrtbase.dll (Universal C Runtime).
/// @note ucrtbase.dll exports 2,482 C runtime symbols and serves as host for 15 API-Set v6 contracts.

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::UcrtBase
{
    inline constexpr const wchar_t* ModuleName = L"ucrtbase.dll";

    // --- Family: String & Memory Primitives ---
    using TFnstrlen = std::size_t(__cdecl*)(const char* str);
    using TFnwcslen = std::size_t(__cdecl*)(const wchar_t* str);
    using TFnmemcpy = void*(__cdecl*)(void* dst, const void* src, std::size_t count);
    using TFnmemcmp = int(__cdecl*)(const void* lhs, const void* rhs, std::size_t count);
    using TFn_wcsicmp = int(__cdecl*)(const wchar_t* lhs, const wchar_t* rhs);
    using TFnstrtol = long(__cdecl*)(const char* str, char** endPtr, int radix);

    // --- Family: Allocation & Algorithms ---
    using TFnmalloc = void*(__cdecl*)(std::size_t size);
    using TFnfree = void(__cdecl*)(void* block);
    using TFnqsort = void(__cdecl*)(
        void* base,
        std::size_t num,
        std::size_t width,
        int(__cdecl* compare)(const void*, const void*));

    // --- Family: Math ---
    using TFnsqrt = double(__cdecl*)(double value);
    using TFncos = double(__cdecl*)(double value);
    using TFnsin = double(__cdecl*)(double value);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::UcrtBase
