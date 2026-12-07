#pragma once

/// @file kernel32.h
/// @brief Verified C++23 declarations and resolvers for kernel32.dll exports.
/// @note Many kernel32 exports forward to kernelbase.dll or ntdll.dll on Windows 10/11;
///       forwarding targets are tracked per-export in Modules/kernel32/.

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::Kernel32
{
    inline constexpr const wchar_t* ModuleName = L"kernel32.dll";

    // --- Family: System & Hardware ---
    using TFnGlobalMemoryStatusEx = BOOL(CBNT_WINAPI*)(MEMORYSTATUSEX* buffer);
    using TFnGetSystemTimes = BOOL(CBNT_WINAPI*)(FILETIME* idleTime, FILETIME* kernelTime, FILETIME* userTime);
    using TFnGetComputerNameExW = BOOL(CBNT_WINAPI*)(
        COMPUTER_NAME_FORMAT nameType,
        wchar_t* buffer,
        DWORD* size);
    using TFnIsProcessorFeaturePresent = BOOL(CBNT_WINAPI*)(DWORD processorFeature);
    using TFnGetLogicalProcessorInformationEx = BOOL(CBNT_WINAPI*)(
        LOGICAL_PROCESSOR_RELATIONSHIP relationshipType,
        SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX* buffer,
        DWORD* returnedLength);

    // --- Family: Process & Environment ---
    using TFnGetModuleFileNameW = DWORD(CBNT_WINAPI*)(HMODULE module, wchar_t* filename, DWORD size);
    using TFnGetEnvironmentVariableW = DWORD(CBNT_WINAPI*)(const wchar_t* name, wchar_t* buffer, DWORD size);
    using TFnSetEnvironmentVariableW = BOOL(CBNT_WINAPI*)(const wchar_t* name, const wchar_t* value);
    using TFnGetTempPathW = DWORD(CBNT_WINAPI*)(DWORD bufferLength, wchar_t* buffer);
    using TFnGetCurrentDirectoryW = DWORD(CBNT_WINAPI*)(DWORD bufferLength, wchar_t* buffer);
    using TFnGetProcessTimes = BOOL(CBNT_WINAPI*)(
        HANDLE processHandle,
        FILETIME* creationTime,
        FILETIME* exitTime,
        FILETIME* kernelTime,
        FILETIME* userTime);
    using TFnQueryFullProcessImageNameW = BOOL(CBNT_WINAPI*)(
        HANDLE processHandle,
        DWORD flags,
        wchar_t* exeName,
        DWORD* size);

    // --- Family: File I/O & Handle Management ---
    /// @brief Creates or opens a file/device (API-Set tail jump -> kernelbase!CreateFileW -> CreateFileInternal -> ntdll!NtCreateFile [0x55]).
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
    using TFnGetFileSizeEx = BOOL(CBNT_WINAPI*)(HANDLE fileHandle, LARGE_INTEGER* fileSize);
    using TFnDeleteFileW = BOOL(CBNT_WINAPI*)(const wchar_t* fileName);
    using TFnCloseHandle = BOOL(CBNT_WINAPI*)(HANDLE objectHandle);

    // --- Family: Memory Mapping ---
    using TFnCreateFileMappingW = HANDLE(CBNT_WINAPI*)(
        HANDLE fileHandle,
        SECURITY_ATTRIBUTES* fileMappingAttributes,
        DWORD protect,
        DWORD maximumSizeHigh,
        DWORD maximumSizeLow,
        const wchar_t* name);
    using TFnMapViewOfFile = void*(CBNT_WINAPI*)(
        HANDLE fileMappingObject,
        DWORD desiredAccess,
        DWORD fileOffsetHigh,
        DWORD fileOffsetLow,
        std::size_t numberOfBytesToMap);
    using TFnUnmapViewOfFile = BOOL(CBNT_WINAPI*)(const void* baseAddress);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::Kernel32
