#pragma once

/// @file NtSystemInfo.h
/// @brief System information, atoms, locale/NLS, and UI language system calls.
/// @note Contains 18 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAddAtom` (Build 10.0.26340.10032 ref SSN 0x47, stack args = 0).
/// @param atomName [in,optional] Native type `PCWSTR`.
/// @param length [in] Native type `ULONG`.
/// @param atom [out,optional] Native type `PUSHORT`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAddAtom` (0x7DA170).
/// @note Ref SSN 0x47 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAddAtom (0x7DA170).
using TFnNtAddAtom = NtStatus(CBNT_NTAPI*)(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom);
/// @brief Dynamically resolves `NtAddAtom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAddAtom, NativeError> ResolveNtAddAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAddAtom>(s_cache, ModuleNames::NtDll, "NtAddAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAddAtom(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom) noexcept
{
    const auto fn = ResolveNtAddAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atomName, length, atom);
}

/// @brief Native NT system call `NtAddAtomEx` (Build 10.0.26340.10032 ref SSN 0x69, stack args = 0).
/// @param source [in,optional] Native type `const void*`.
/// @param length [in] Native type `SIZE_T`.
/// @param string [out,optional] Native type `PWSTR`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAddAtomEx` (0xAFB2B0).
/// @note Ref SSN 0x69 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 0/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAddAtomEx (0xAFB2B0).
using TFnNtAddAtomEx = NtStatus(CBNT_NTAPI*)(const void* source, SizeT length, wchar_t* string, std::uint32_t flags);
/// @brief Dynamically resolves `NtAddAtomEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAddAtomEx, NativeError> ResolveNtAddAtomEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAddAtomEx>(s_cache, ModuleNames::NtDll, "NtAddAtomEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAddAtomEx(const void* source, SizeT length, wchar_t* string, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtAddAtomEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, length, string, flags);
}

/// @brief Native NT system call `NtDeleteAtom` (Build 10.0.26340.10032 ref SSN 0xD8, stack args = 0).
/// @param atom [in] Native type `USHORT`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteAtom` (0xAFB470).
/// @note Ref SSN 0xD8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteAtom (0xAFB470).
/// @note Win32 callers: `kernel32!GlobalDeleteAtom`
using TFnNtDeleteAtom = NtStatus(CBNT_NTAPI*)(std::uint16_t atom);
/// @brief Dynamically resolves `NtDeleteAtom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteAtom, NativeError> ResolveNtDeleteAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteAtom>(s_cache, ModuleNames::NtDll, "NtDeleteAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteAtom(std::uint16_t atom) noexcept
{
    const auto fn = ResolveNtDeleteAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atom);
}

/// @brief Native NT system call `NtFindAtom` (Build 10.0.26340.10032 ref SSN 0x14, stack args = 0).
/// @param atomName [in,optional] Native type `PCWSTR`.
/// @param length [in] Native type `ULONG`.
/// @param atom [out,optional] Native type `PUSHORT`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFindAtom` (0xAFB4F0).
/// @note Ref SSN 0x14 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFindAtom (0xAFB4F0).
using TFnNtFindAtom = NtStatus(CBNT_NTAPI*)(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom);
/// @brief Dynamically resolves `NtFindAtom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFindAtom, NativeError> ResolveNtFindAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFindAtom>(s_cache, ModuleNames::NtDll, "NtFindAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFindAtom(const wchar_t* atomName, std::uint32_t length, std::uint16_t* atom) noexcept
{
    const auto fn = ResolveNtFindAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atomName, length, atom);
}

/// @brief Native NT system call `NtFlushInstallUILanguage` (Build 10.0.26340.10032 ref SSN 0xF0, stack args = 0).
/// @param installUILanguage [in] Native type `USHORT`.
/// @param setComittedFlag [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtFlushInstallUILanguage` (0x7DBE20).
/// @note Ref SSN 0xF0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushInstallUILanguage (0x7DBE20).
using TFnNtFlushInstallUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t installUILanguage, std::uint32_t setComittedFlag);
/// @brief Dynamically resolves `NtFlushInstallUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushInstallUILanguage, NativeError> ResolveNtFlushInstallUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushInstallUILanguage>(s_cache, ModuleNames::NtDll, "NtFlushInstallUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushInstallUILanguage(std::uint16_t installUILanguage, std::uint32_t setComittedFlag) noexcept
{
    const auto fn = ResolveNtFlushInstallUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(installUILanguage, setComittedFlag);
}

/// @brief Maps an NLS data table section into the current process and returns its base address and 64-bit mapped view size.
/// @param sectionType [in] Native type `ULONG`.
/// @param sectionData [in] Native type `ULONG`.
/// @param contextData [out,optional] Native type `PVOID*`.
/// @param sectionPointer [out,optional] Native type `PVOID*`.
/// @param sectionSize [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_3, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtGetNlsSectionPtr` (0x861110).
/// @note Ref SSN 0x102 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: ntoskrnl!NtGetNlsSectionPtr (RVA 0x861110) checks `if (SectionSize != nullptr)`, probes `*(_QWORD*)SectionSize` against MmUserProbeAddress, and writes `*(_QWORD*)SectionSize = viewSize` (full 8-byte SIZE_T!).
/// @note Win32 callers: `kernelbase!IsDBCSLeadByteEx`, `kernelbase!MultiByteToWideChar`, `kernelbase!WideCharToMultiByte`
using TFnNtGetNlsSectionPtr = NtStatus(CBNT_NTAPI*)(
    std::uint32_t sectionType,
    std::uint32_t sectionData,
    void** contextData,
    void** sectionPointer,
    SizeT* sectionSize);
/// @brief Dynamically resolves `NtGetNlsSectionPtr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetNlsSectionPtr, NativeError> ResolveNtGetNlsSectionPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetNlsSectionPtr>(s_cache, ModuleNames::NtDll, "NtGetNlsSectionPtr");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetNlsSectionPtr(
    std::uint32_t sectionType,
    std::uint32_t sectionData,
    void** contextData,
    void** sectionPointer,
    SizeT* sectionSize) noexcept
{
    const auto fn = ResolveNtGetNlsSectionPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionType, sectionData, contextData, sectionPointer, sectionSize);
}

/// @brief Initializes and maps the global NLS locale table into the current process.
/// @param baseAddress [out] Native type `PVOID*`.
/// @param defaultLocaleId [out] Native type `PLCID`.
/// @param defaultCasingTableSize [out] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_SUPPORTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtInitializeNlsFiles` (0x8621F0).
/// @note Ref SSN 0x108 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: SysWOW64 ntdll.dll exits `ret 0Ch` (12 bytes = 3 params) on BOTH 26100.6584 and 26340.10032; wow64!whNtInitializeNlsFiles only loads [rcx], [rcx+4], [rcx+8] (never r9); ntoskrnl!NtInitializeNlsFiles zeroes r9 home slot [rax+20h] and never reads r9.
using TFnNtInitializeNlsFiles = NtStatus(CBNT_NTAPI*)(
    void** baseAddress,
    LocaleId* defaultLocaleId,
    LARGE_INTEGER* defaultCasingTableSize);
/// @brief Dynamically resolves `NtInitializeNlsFiles` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtInitializeNlsFiles, NativeError> ResolveNtInitializeNlsFiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtInitializeNlsFiles>(s_cache, ModuleNames::NtDll, "NtInitializeNlsFiles");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtInitializeNlsFiles(
    void** baseAddress,
    LocaleId* defaultLocaleId,
    LARGE_INTEGER* defaultCasingTableSize) noexcept
{
    const auto fn = ResolveNtInitializeNlsFiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, defaultLocaleId, defaultCasingTableSize);
}

/// @brief Native NT system call `NtIsUILanguageComitted` (Build 10.0.26340.10032 ref SSN 0x10C, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtIsUILanguageComitted` (0xA9AEF0).
/// @note Ref SSN 0x10C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtIsUILanguageComitted (0xA9AEF0).
using TFnNtIsUILanguageComitted = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtIsUILanguageComitted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtIsUILanguageComitted, NativeError> ResolveNtIsUILanguageComitted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtIsUILanguageComitted>(s_cache, ModuleNames::NtDll, "NtIsUILanguageComitted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtIsUILanguageComitted() noexcept
{
    const auto fn = ResolveNtIsUILanguageComitted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtMapCMFModule` (Build 10.0.26340.10032 ref SSN 0x11D, stack args = 2).
/// @param what [in] Native type `ULONG`.
/// @param index [in] Native type `ULONG`.
/// @param cacheIndexOut [out,optional] Native type `PULONG`.
/// @param cacheFlagsOut [out,optional] Native type `PULONG`.
/// @param viewSizeOut [out,optional] Native type `PULONG`.
/// @param baseAddress [out,optional] Native type `PVOID*`.
/// @return `NtStatus` (observed kernel codes: STATUS_FILE_INVALID, STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_NO_MEMORY, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtMapCMFModule` (0x7DBF30).
/// @note Ref SSN 0x11D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMapCMFModule (0x7DBF30).
using TFnNtMapCMFModule = NtStatus(CBNT_NTAPI*)(
    std::uint32_t what,
    std::uint32_t index,
    std::uint32_t* cacheIndexOut,
    std::uint32_t* cacheFlagsOut,
    std::uint32_t* viewSizeOut,
    void** baseAddress);
/// @brief Dynamically resolves `NtMapCMFModule` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapCMFModule, NativeError> ResolveNtMapCMFModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapCMFModule>(s_cache, ModuleNames::NtDll, "NtMapCMFModule");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMapCMFModule(
    std::uint32_t what,
    std::uint32_t index,
    std::uint32_t* cacheIndexOut,
    std::uint32_t* cacheFlagsOut,
    std::uint32_t* viewSizeOut,
    void** baseAddress) noexcept
{
    const auto fn = ResolveNtMapCMFModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(what, index, cacheIndexOut, cacheFlagsOut, viewSizeOut, baseAddress);
}

/// @brief Native NT system call `NtQueryDefaultLocale` (Build 10.0.26340.10032 ref SSN 0x15, stack args = 0).
/// @param userProfile [in] Native type `BOOLEAN`.
/// @param defaultLocaleId [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDefaultLocale` (0x866F40).
/// @note Ref SSN 0x15 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDefaultLocale (0x866F40).
using TFnNtQueryDefaultLocale = NtStatus(CBNT_NTAPI*)(NtBoolean userProfile, std::uint32_t* defaultLocaleId);
/// @brief Dynamically resolves `NtQueryDefaultLocale` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDefaultLocale, NativeError> ResolveNtQueryDefaultLocale() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDefaultLocale>(s_cache, ModuleNames::NtDll, "NtQueryDefaultLocale");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDefaultLocale(NtBoolean userProfile, std::uint32_t* defaultLocaleId) noexcept
{
    const auto fn = ResolveNtQueryDefaultLocale();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userProfile, defaultLocaleId);
}

/// @brief Native NT system call `NtQueryDefaultUILanguage` (Build 10.0.26340.10032 ref SSN 0x44, stack args = 0).
/// @param defaultUILanguageId [out] Native type `PUSHORT`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDefaultUILanguage` (0xA6BF30).
/// @note Ref SSN 0x44 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDefaultUILanguage (0xA6BF30).
using TFnNtQueryDefaultUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t* defaultUILanguageId);
/// @brief Dynamically resolves `NtQueryDefaultUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDefaultUILanguage, NativeError> ResolveNtQueryDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDefaultUILanguage>(s_cache, ModuleNames::NtDll, "NtQueryDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDefaultUILanguage(std::uint16_t* defaultUILanguageId) noexcept
{
    const auto fn = ResolveNtQueryDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultUILanguageId);
}

/// @brief Native NT system call `NtQueryInformationAtom` (Build 10.0.26340.10032 ref SSN 0x153, stack args = 1).
/// @param atom [in] Native type `USHORT`.
/// @param atomInformationClass [in] Native type `ATOM_INFORMATION_CLASS`.
/// @param atomInformation [out] Native type `PVOID`.
/// @param atomInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationAtom` (0xAFB6B0).
/// @note Ref SSN 0x153 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationAtom (0xAFB6B0).
using TFnNtQueryInformationAtom = NtStatus(CBNT_NTAPI*)(
    std::uint16_t atom,
    AtomInformationClass atomInformationClass,
    void* atomInformation,
    std::uint32_t atomInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationAtom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationAtom, NativeError> ResolveNtQueryInformationAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationAtom>(s_cache, ModuleNames::NtDll, "NtQueryInformationAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationAtom(
    std::uint16_t atom,
    AtomInformationClass atomInformationClass,
    void* atomInformation,
    std::uint32_t atomInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(atom, atomInformationClass, atomInformation, atomInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInstallUILanguage` (Build 10.0.26340.10032 ref SSN 0x15D, stack args = 0).
/// @param installUILanguageId [out] Native type `PUSHORT`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInstallUILanguage` (0xA6BF50).
/// @note Ref SSN 0x15D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInstallUILanguage (0xA6BF50).
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnNtQueryInstallUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t* installUILanguageId);
/// @brief Dynamically resolves `NtQueryInstallUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInstallUILanguage, NativeError> ResolveNtQueryInstallUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInstallUILanguage>(s_cache, ModuleNames::NtDll, "NtQueryInstallUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInstallUILanguage(std::uint16_t* installUILanguageId) noexcept
{
    const auto fn = ResolveNtQueryInstallUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(installUILanguageId);
}

/// @brief Native NT system call `NtQuerySystemInformation` (Build 10.0.26340.10032 ref SSN 0x36, stack args = 0).
/// @param systemInformationClass [in] Native type `SYSTEM_INFORMATION_CLASS`.
/// @param systemInformation [out,optional] Native type `PVOID`.
/// @param systemInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BUFFER_TOO_SMALL, STATUS_DATATYPE_MISALIGNMENT, STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_INFO_CLASS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySystemInformation` (0xA47190).
/// @note Ref SSN 0x36 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=16B, ntoskrnl!NtQuerySystemInformation (0xA47190).
/// @note Win32 callers: `advapi32!IdentifyCodeAuthzLevelW`, `kernel32!GetFirmwareType`, `kernel32!GetNumaAvailableMemoryNodeEx`, `kernel32!GetSystemRegistryQuota`, `kernel32!IsNativeVhdBoot`, `kernelbase!EnumDeviceDrivers`
using TFnNtQuerySystemInformation = NtStatus(CBNT_NTAPI*)(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQuerySystemInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySystemInformation, NativeError> ResolveNtQuerySystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySystemInformation>(s_cache, ModuleNames::NtDll, "NtQuerySystemInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySystemInformation(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, systemInformation, systemInformationLength, returnLength);
}

/// @brief Native NT system call `NtQuerySystemInformationEx` (Build 10.0.26340.10032 ref SSN 0x16F, stack args = 2).
/// @param systemInformationClass [in] Native type `SYSTEM_INFORMATION_CLASS`.
/// @param inputBuffer [in] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param systemInformation [out,optional] Native type `PVOID`.
/// @param systemInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySystemInformationEx` (0xA470A0).
/// @note Ref SSN 0x16F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySystemInformationEx (0xA470A0).
/// @note Win32 callers: `kernel32!GetNumaProcessorNodeEx`, `kernelbase!GetMachineTypeAttributes`, `kernelbase!GetNumaNodeProcessorMask2`, `kernelbase!GetSystemCpuSetInformation`, `ntdll!RtlGetVersion`
using TFnNtQuerySystemInformationEx = NtStatus(CBNT_NTAPI*)(
    SystemInformationClass systemInformationClass,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQuerySystemInformationEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySystemInformationEx, NativeError> ResolveNtQuerySystemInformationEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySystemInformationEx>(s_cache, ModuleNames::NtDll, "NtQuerySystemInformationEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySystemInformationEx(
    SystemInformationClass systemInformationClass,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* systemInformation,
    std::uint32_t systemInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySystemInformationEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, inputBuffer, inputBufferLength, systemInformation, systemInformationLength, returnLength);
}

/// @brief Native NT system call `NtSetDefaultLocale` (Build 10.0.26340.10032 ref SSN 0x19E, stack args = 0).
/// @param userProfile [in] Native type `BOOLEAN`.
/// @param defaultLocaleId [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtSetDefaultLocale` (0xAAC220).
/// @note Ref SSN 0x19E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetDefaultLocale (0xAAC220).
using TFnNtSetDefaultLocale = NtStatus(CBNT_NTAPI*)(NtBoolean userProfile, std::uint32_t defaultLocaleId);
/// @brief Dynamically resolves `NtSetDefaultLocale` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetDefaultLocale, NativeError> ResolveNtSetDefaultLocale() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetDefaultLocale>(s_cache, ModuleNames::NtDll, "NtSetDefaultLocale");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetDefaultLocale(NtBoolean userProfile, std::uint32_t defaultLocaleId) noexcept
{
    const auto fn = ResolveNtSetDefaultLocale();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userProfile, defaultLocaleId);
}

/// @brief Native NT system call `NtSetDefaultUILanguage` (Build 10.0.26340.10032 ref SSN 0x19F, stack args = 0).
/// @param defaultUILanguageId [in] Native type `USHORT`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetDefaultUILanguage` (0xA84B20).
/// @note Ref SSN 0x19F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetDefaultUILanguage (0xA84B20).
using TFnNtSetDefaultUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t defaultUILanguageId);
/// @brief Dynamically resolves `NtSetDefaultUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetDefaultUILanguage, NativeError> ResolveNtSetDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetDefaultUILanguage>(s_cache, ModuleNames::NtDll, "NtSetDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetDefaultUILanguage(std::uint16_t defaultUILanguageId) noexcept
{
    const auto fn = ResolveNtSetDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultUILanguageId);
}

/// @brief Native NT system call `NtSetSystemInformation` (Build 10.0.26340.10032 ref SSN 0x1BD, stack args = 0).
/// @param systemInformationClass [in] Native type `SYSTEM_INFORMATION_CLASS`.
/// @param systemInformation [in,optional] Native type `PVOID`.
/// @param systemInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetSystemInformation` (0xAF8740).
/// @note Ref SSN 0x1BD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSystemInformation (0xAF8740).
/// @note Win32 callers: `advapi32!OperationEnd`, `advapi32!OperationStart`, `kernel32!SetSystemTimeAdjustment`, `kernelbase!InstallELAMCertificateInfo`, `kernelbase!SetDynamicTimeZoneInformation`, `kernelbase!SetSystemFileCacheSize`
using TFnNtSetSystemInformation = NtStatus(CBNT_NTAPI*)(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength);
/// @brief Dynamically resolves `NtSetSystemInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSystemInformation, NativeError> ResolveNtSetSystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSystemInformation>(s_cache, ModuleNames::NtDll, "NtSetSystemInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSystemInformation(
    SystemInformationClass systemInformationClass,
    void* systemInformation,
    std::uint32_t systemInformationLength) noexcept
{
    const auto fn = ResolveNtSetSystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, systemInformation, systemInformationLength);
}

} // namespace CbNt::Native
