#pragma once

/// @file kernelbase.h
/// @brief Verified C++23 declarations and resolvers for kernelbase.dll exports.
/// @note KernelBase hosts the primary user-mode implementation of core Win32 APIs
///       introduced in Windows 7+ (MinWin refactoring), to which kernel32.dll forwards.

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::KernelBase
{
    inline constexpr const wchar_t* ModuleName = L"kernelbase.dll";

    // --- Family: Time & Performance ---
    using TFnGetTickCount64 = std::uint64_t(CBNT_WINAPI*)();
    using TFnQueryPerformanceCounter = BOOL(CBNT_WINAPI*)(LARGE_INTEGER* performanceCount);
    using TFnQueryPerformanceFrequency = BOOL(CBNT_WINAPI*)(LARGE_INTEGER* frequency);
    using TFnGetSystemTimePreciseAsFileTime = void(CBNT_WINAPI*)(FILETIME* systemTimeAsFileTime);

    // --- Family: Memory ---
    using TFnVirtualAlloc = void*(CBNT_WINAPI*)(void* address, std::size_t size, DWORD allocationType, DWORD protect);
    using TFnVirtualFree = BOOL(CBNT_WINAPI*)(void* address, std::size_t size, DWORD freeType);
    using TFnVirtualProtect = BOOL(CBNT_WINAPI*)(void* address, std::size_t size, DWORD newProtect, DWORD* oldProtect);
    using TFnVirtualQuery = std::size_t(CBNT_WINAPI*)(const void* address, MEMORY_BASIC_INFORMATION* buffer, std::size_t length);
    using TFnGetProcessHeap = HANDLE(CBNT_WINAPI*)();

    // --- Family: Synchronization ---
    using TFnCreateEventExW = HANDLE(CBNT_WINAPI*)(
        SECURITY_ATTRIBUTES* eventAttributes,
        const wchar_t* name,
        DWORD flags,
        DWORD desiredAccess);
    using TFnSetEvent = BOOL(CBNT_WINAPI*)(HANDLE eventHandle);
    using TFnResetEvent = BOOL(CBNT_WINAPI*)(HANDLE eventHandle);
    using TFnWaitForSingleObjectEx = DWORD(CBNT_WINAPI*)(HANDLE handle, DWORD milliseconds, BOOL alertable);
    using TFnCreateMutexExW = HANDLE(CBNT_WINAPI*)(
        SECURITY_ATTRIBUTES* mutexAttributes,
        const wchar_t* name,
        DWORD flags,
        DWORD desiredAccess);
    using TFnReleaseMutex = BOOL(CBNT_WINAPI*)(HANDLE mutexHandle);
    using TFnCloseHandle = BOOL(CBNT_WINAPI*)(HANDLE objectHandle);

    // --- Family: Process, Thread & System ---
    using TFnGetCurrentProcessId = DWORD(CBNT_WINAPI*)();
    using TFnGetCurrentThreadId = DWORD(CBNT_WINAPI*)();
    using TFnGetSystemInfo = void(CBNT_WINAPI*)(SYSTEM_INFO* systemInfo);
    using TFnGetNativeSystemInfo = void(CBNT_WINAPI*)(SYSTEM_INFO* systemInfo);
    using TFnGetLastError = DWORD(CBNT_WINAPI*)();
    using TFnSetLastError = void(CBNT_WINAPI*)(DWORD errorCode);

    // --- Family: File I/O ---
    using TFnCreateFileW = HANDLE(CBNT_WINAPI*)(
        const wchar_t* fileName,
        DWORD desiredAccess,
        DWORD shareMode,
        SECURITY_ATTRIBUTES* securityAttributes,
        DWORD creationDisposition,
        DWORD flagsAndAttributes,
        HANDLE templateFile);
    using TFnCreateFileA = HANDLE(CBNT_WINAPI*)(
        const char* fileName,
        DWORD desiredAccess,
        DWORD shareMode,
        SECURITY_ATTRIBUTES* securityAttributes,
        DWORD creationDisposition,
        DWORD flagsAndAttributes,
        HANDLE templateFile);
    using TFnReadFile = BOOL(CBNT_WINAPI*)(
        HANDLE fileHandle,
        void* buffer,
        DWORD bytesToRead,
        DWORD* bytesRead,
        OVERLAPPED* overlapped);
    using TFnWriteFile = BOOL(CBNT_WINAPI*)(
        HANDLE fileHandle,
        const void* buffer,
        DWORD bytesToWrite,
        DWORD* bytesWritten,
        OVERLAPPED* overlapped);
    using TFnDeleteFileW = BOOL(CBNT_WINAPI*)(const wchar_t* fileName);

    // --- Family: String & Path ---
    using TFnCompareStringOrdinal = int(CBNT_WINAPI*)(
        const wchar_t* string1,
        int count1,
        const wchar_t* string2,
        int count2,
        BOOL ignoreCase);
    using TFnMultiByteToWideChar = int(CBNT_WINAPI*)(
        UINT codePage,
        DWORD flags,
        const char* multiByteStr,
        int multiByteLength,
        wchar_t* wideCharStr,
        int wideCharLength);
    using TFnWideCharToMultiByte = int(CBNT_WINAPI*)(
        UINT codePage,
        DWORD flags,
        const wchar_t* wideCharStr,
        int wideCharLength,
        char* multiByteStr,
        int multiByteLength,
        const char* defaultChar,
        BOOL* usedDefaultChar);
    using TFnPathCchCanonicalizeEx = HRESULT(CBNT_WINAPI*)(
        wchar_t* pathOut,
        std::size_t pathOutChars,
        const wchar_t* pathIn,
        unsigned long flags);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::KernelBase
