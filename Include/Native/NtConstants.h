#pragma once

/// @file NtConstants.h
/// @brief Macro-free, strongly-typed C++23 `constexpr` NT access masks, allocation/protection flags,
///        file dispositions, privilege LUIDs, and inline PEB/TEB/ObjectAttributes helpers.
/// @note Values parsed strictly from official Microsoft Windows 11 SDK 10.0.26100.0 headers
///       (`shared/ntdef.h`, `um/winnt.h`, `um/winternl.h`). Zero preprocessor macros leaked.

#include "NtCommon.h"
#include "NtStructs.h"
#include "NtPebTeb.h"

#include <bit>
#include <cstdint>
#include <string_view>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{

/// @brief Standard NT access rights (`um/winnt.h`).
struct StandardAccess
{
    static inline constexpr AccessMask Delete{ 0x00010000U }; // SDK: DELETE
    static inline constexpr AccessMask ReadControl{ 0x00020000U }; // SDK: READ_CONTROL
    static inline constexpr AccessMask WriteDac{ 0x00040000U }; // SDK: WRITE_DAC
    static inline constexpr AccessMask WriteOwner{ 0x00080000U }; // SDK: WRITE_OWNER
    static inline constexpr AccessMask Synchronize{ 0x00100000U }; // SDK: SYNCHRONIZE
    static inline constexpr AccessMask StandardRightsRequired{ 0x000F0000U }; // SDK: STANDARD_RIGHTS_REQUIRED
    static inline constexpr AccessMask StandardRightsRead{ 0x00020000U }; // SDK: STANDARD_RIGHTS_READ
    static inline constexpr AccessMask StandardRightsWrite{ 0x00020000U }; // SDK: STANDARD_RIGHTS_WRITE
    static inline constexpr AccessMask StandardRightsExecute{ 0x00020000U }; // SDK: STANDARD_RIGHTS_EXECUTE
    static inline constexpr AccessMask StandardRightsAll{ 0x001F0000U }; // SDK: STANDARD_RIGHTS_ALL
    static inline constexpr AccessMask SpecificRightsAll{ 0x0000FFFFU }; // SDK: SPECIFIC_RIGHTS_ALL
    static inline constexpr AccessMask AccessSystemSecurity{ 0x01000000U }; // SDK: ACCESS_SYSTEM_SECURITY
    static inline constexpr AccessMask MaximumAllowed{ 0x02000000U }; // SDK: MAXIMUM_ALLOWED
    static inline constexpr AccessMask GenericAll{ 0x10000000U }; // SDK: GENERIC_ALL
    static inline constexpr AccessMask GenericExecute{ 0x20000000U }; // SDK: GENERIC_EXECUTE
    static inline constexpr AccessMask GenericWrite{ 0x40000000U }; // SDK: GENERIC_WRITE
    static inline constexpr AccessMask GenericRead{ 0x80000000U }; // SDK: GENERIC_READ
};

/// @brief Process object access rights (`um/winnt.h`).
struct ProcessAccess
{
    static inline constexpr AccessMask Terminate{ 0x00000001U }; // SDK: PROCESS_TERMINATE
    static inline constexpr AccessMask CreateThread{ 0x00000002U }; // SDK: PROCESS_CREATE_THREAD
    static inline constexpr AccessMask SetSessionId{ 0x00000004U }; // SDK: PROCESS_SET_SESSIONID
    static inline constexpr AccessMask VmOperation{ 0x00000008U }; // SDK: PROCESS_VM_OPERATION
    static inline constexpr AccessMask VmRead{ 0x00000010U }; // SDK: PROCESS_VM_READ
    static inline constexpr AccessMask VmWrite{ 0x00000020U }; // SDK: PROCESS_VM_WRITE
    static inline constexpr AccessMask DupHandle{ 0x00000040U }; // SDK: PROCESS_DUP_HANDLE
    static inline constexpr AccessMask CreateProcess{ 0x00000080U }; // SDK: PROCESS_CREATE_PROCESS
    static inline constexpr AccessMask SetQuota{ 0x00000100U }; // SDK: PROCESS_SET_QUOTA
    static inline constexpr AccessMask SetInformation{ 0x00000200U }; // SDK: PROCESS_SET_INFORMATION
    static inline constexpr AccessMask QueryInformation{ 0x00000400U }; // SDK: PROCESS_QUERY_INFORMATION
    static inline constexpr AccessMask SuspendResume{ 0x00000800U }; // SDK: PROCESS_SUSPEND_RESUME
    static inline constexpr AccessMask QueryLimitedInformation{ 0x00001000U }; // SDK: PROCESS_QUERY_LIMITED_INFORMATION
    static inline constexpr AccessMask SetLimitedInformation{ 0x00002000U }; // SDK: PROCESS_SET_LIMITED_INFORMATION
    static inline constexpr AccessMask AllAccess{ 0x001FFFFFU };
};

/// @brief Thread object access rights (`um/winnt.h`).
struct ThreadAccess
{
    static inline constexpr AccessMask Terminate{ 0x00000001U }; // SDK: THREAD_TERMINATE
    static inline constexpr AccessMask SuspendResume{ 0x00000002U }; // SDK: THREAD_SUSPEND_RESUME
    static inline constexpr AccessMask GetContext{ 0x00000008U }; // SDK: THREAD_GET_CONTEXT
    static inline constexpr AccessMask SetContext{ 0x00000010U }; // SDK: THREAD_SET_CONTEXT
    static inline constexpr AccessMask QueryInformation{ 0x00000040U }; // SDK: THREAD_QUERY_INFORMATION
    static inline constexpr AccessMask SetInformation{ 0x00000020U }; // SDK: THREAD_SET_INFORMATION
    static inline constexpr AccessMask SetThreadToken{ 0x00000080U }; // SDK: THREAD_SET_THREAD_TOKEN
    static inline constexpr AccessMask Impersonate{ 0x00000100U }; // SDK: THREAD_IMPERSONATE
    static inline constexpr AccessMask DirectImpersonation{ 0x00000200U }; // SDK: THREAD_DIRECT_IMPERSONATION
    static inline constexpr AccessMask SetLimitedInformation{ 0x00000400U }; // SDK: THREAD_SET_LIMITED_INFORMATION
    static inline constexpr AccessMask QueryLimitedInformation{ 0x00000800U }; // SDK: THREAD_QUERY_LIMITED_INFORMATION
    static inline constexpr AccessMask Resume{ 0x00001000U }; // SDK: THREAD_RESUME
    static inline constexpr AccessMask AllAccess{ 0x001FFFFFU };
};

/// @brief File and directory object access rights (`um/winnt.h`).
struct FileAccess
{
    static inline constexpr AccessMask ReadData{ 0x00000001U }; // SDK: FILE_READ_DATA
    static inline constexpr AccessMask ListDirectory{ 0x00000001U }; // SDK: FILE_LIST_DIRECTORY
    static inline constexpr AccessMask WriteData{ 0x00000002U }; // SDK: FILE_WRITE_DATA
    static inline constexpr AccessMask AddFile{ 0x00000002U }; // SDK: FILE_ADD_FILE
    static inline constexpr AccessMask AppendData{ 0x00000004U }; // SDK: FILE_APPEND_DATA
    static inline constexpr AccessMask AddSubdirectory{ 0x00000004U }; // SDK: FILE_ADD_SUBDIRECTORY
    static inline constexpr AccessMask ReadEa{ 0x00000008U }; // SDK: FILE_READ_EA
    static inline constexpr AccessMask WriteEa{ 0x00000010U }; // SDK: FILE_WRITE_EA
    static inline constexpr AccessMask Execute{ 0x00000020U }; // SDK: FILE_EXECUTE
    static inline constexpr AccessMask Traverse{ 0x00000020U }; // SDK: FILE_TRAVERSE
    static inline constexpr AccessMask DeleteChild{ 0x00000040U }; // SDK: FILE_DELETE_CHILD
    static inline constexpr AccessMask ReadAttributes{ 0x00000080U }; // SDK: FILE_READ_ATTRIBUTES
    static inline constexpr AccessMask WriteAttributes{ 0x00000100U }; // SDK: FILE_WRITE_ATTRIBUTES
    static inline constexpr AccessMask AllAccess{ 0x001F01FFU }; // SDK: FILE_ALL_ACCESS
    static inline constexpr AccessMask GenericRead{ 0x00120089U };
    static inline constexpr AccessMask GenericWrite{ 0x00120116U };
    static inline constexpr AccessMask GenericExecute{ 0x001200A0U };
};

/// @brief NtCreateFile / NtOpenFile share access flags (`um/winnt.h`).
struct FileShare
{
    static inline constexpr std::uint32_t None{ 0x00000000U };
    static inline constexpr std::uint32_t Read{ 0x00000001U }; // SDK: FILE_SHARE_READ
    static inline constexpr std::uint32_t Write{ 0x00000002U }; // SDK: FILE_SHARE_WRITE
    static inline constexpr std::uint32_t Delete{ 0x00000004U }; // SDK: FILE_SHARE_DELETE
    static inline constexpr std::uint32_t ValidFlags{ 0x00000007U };
};

/// @brief NtCreateFile create disposition values (`um/winternl.h`).
struct FileDisposition
{
    static inline constexpr std::uint32_t Supersede{ 0x00000000U }; // SDK: FILE_SUPERSEDE
    static inline constexpr std::uint32_t Open{ 0x00000001U }; // SDK: FILE_OPEN
    static inline constexpr std::uint32_t Create{ 0x00000002U }; // SDK: FILE_CREATE
    static inline constexpr std::uint32_t OpenIf{ 0x00000003U }; // SDK: FILE_OPEN_IF
    static inline constexpr std::uint32_t Overwrite{ 0x00000004U }; // SDK: FILE_OVERWRITE
    static inline constexpr std::uint32_t OverwriteIf{ 0x00000005U }; // SDK: FILE_OVERWRITE_IF
};

/// @brief NtCreateFile / NtOpenFile option flags (`um/winternl.h`).
struct FileCreateOption
{
    static inline constexpr std::uint32_t DirectoryFile{ 0x00000001U }; // SDK: FILE_DIRECTORY_FILE
    static inline constexpr std::uint32_t WriteThrough{ 0x00000002U }; // SDK: FILE_WRITE_THROUGH
    static inline constexpr std::uint32_t SequentialOnly{ 0x00000004U }; // SDK: FILE_SEQUENTIAL_ONLY
    static inline constexpr std::uint32_t NoIntermediateBuffering{ 0x00000008U }; // SDK: FILE_NO_INTERMEDIATE_BUFFERING
    static inline constexpr std::uint32_t SynchronousIoAlert{ 0x00000010U }; // SDK: FILE_SYNCHRONOUS_IO_ALERT
    static inline constexpr std::uint32_t SynchronousIoNonAlert{ 0x00000020U }; // SDK: FILE_SYNCHRONOUS_IO_NONALERT
    static inline constexpr std::uint32_t NonDirectoryFile{ 0x00000040U }; // SDK: FILE_NON_DIRECTORY_FILE
    static inline constexpr std::uint32_t CreateTreeConnection{ 0x00000080U }; // SDK: FILE_CREATE_TREE_CONNECTION
    static inline constexpr std::uint32_t CompleteIfOplocked{ 0x00000100U }; // SDK: FILE_COMPLETE_IF_OPLOCKED
    static inline constexpr std::uint32_t NoEaKnowledge{ 0x00000200U }; // SDK: FILE_NO_EA_KNOWLEDGE
    static inline constexpr std::uint32_t OpenRemoteInstance{ 0x00000400U }; // SDK: FILE_OPEN_REMOTE_INSTANCE
    static inline constexpr std::uint32_t RandomAccess{ 0x00000800U }; // SDK: FILE_RANDOM_ACCESS
    static inline constexpr std::uint32_t DeleteOnClose{ 0x00001000U }; // SDK: FILE_DELETE_ON_CLOSE
    static inline constexpr std::uint32_t OpenByFileId{ 0x00002000U }; // SDK: FILE_OPEN_BY_FILE_ID
    static inline constexpr std::uint32_t OpenForBackupIntent{ 0x00004000U }; // SDK: FILE_OPEN_FOR_BACKUP_INTENT
    static inline constexpr std::uint32_t NoCompression{ 0x00008000U }; // SDK: FILE_NO_COMPRESSION
    static inline constexpr std::uint32_t OpenReparsePoint{ 0x00200000U }; // SDK: FILE_OPEN_REPARSE_POINT
    static inline constexpr std::uint32_t OpenNoRecall{ 0x00400000U }; // SDK: FILE_OPEN_NO_RECALL
};

/// @brief Section object access rights (`um/winnt.h`).
struct SectionAccess
{
    static inline constexpr AccessMask Query{ 0x00000001U }; // SDK: SECTION_QUERY
    static inline constexpr AccessMask MapWrite{ 0x00000002U }; // SDK: SECTION_MAP_WRITE
    static inline constexpr AccessMask MapRead{ 0x00000004U }; // SDK: SECTION_MAP_READ
    static inline constexpr AccessMask MapExecute{ 0x00000008U }; // SDK: SECTION_MAP_EXECUTE
    static inline constexpr AccessMask ExtendSize{ 0x00000010U }; // SDK: SECTION_EXTEND_SIZE
    static inline constexpr AccessMask MapExecuteExplicit{ 0x00000020U }; // SDK: SECTION_MAP_EXECUTE_EXPLICIT
    static inline constexpr AccessMask AllAccess{ 0x000F001FU };
};

/// @brief Registry key object access rights (`um/winnt.h`).
struct KeyAccess
{
    static inline constexpr AccessMask QueryValue{ 0x00000001U }; // SDK: KEY_QUERY_VALUE
    static inline constexpr AccessMask SetValue{ 0x00000002U }; // SDK: KEY_SET_VALUE
    static inline constexpr AccessMask CreateSubKey{ 0x00000004U }; // SDK: KEY_CREATE_SUB_KEY
    static inline constexpr AccessMask EnumerateSubKeys{ 0x00000008U }; // SDK: KEY_ENUMERATE_SUB_KEYS
    static inline constexpr AccessMask Notify{ 0x00000010U }; // SDK: KEY_NOTIFY
    static inline constexpr AccessMask CreateLink{ 0x00000020U }; // SDK: KEY_CREATE_LINK
    static inline constexpr AccessMask Wow64_32Key{ 0x00000200U }; // SDK: KEY_WOW64_32KEY
    static inline constexpr AccessMask Wow64_64Key{ 0x00000100U }; // SDK: KEY_WOW64_64KEY
    static inline constexpr AccessMask Read{ 0x00020019U };
    static inline constexpr AccessMask Write{ 0x00020006U };
    static inline constexpr AccessMask Execute{ 0x00020019U };
    static inline constexpr AccessMask AllAccess{ 0x000F003FU };
};

/// @brief Access token object access rights (`um/winnt.h`).
struct TokenAccess
{
    static inline constexpr AccessMask AssignPrimary{ 0x00000001U }; // SDK: TOKEN_ASSIGN_PRIMARY
    static inline constexpr AccessMask Duplicate{ 0x00000002U }; // SDK: TOKEN_DUPLICATE
    static inline constexpr AccessMask Impersonate{ 0x00000004U }; // SDK: TOKEN_IMPERSONATE
    static inline constexpr AccessMask Query{ 0x00000008U }; // SDK: TOKEN_QUERY
    static inline constexpr AccessMask QuerySource{ 0x00000010U }; // SDK: TOKEN_QUERY_SOURCE
    static inline constexpr AccessMask AdjustPrivileges{ 0x00000020U }; // SDK: TOKEN_ADJUST_PRIVILEGES
    static inline constexpr AccessMask AdjustGroups{ 0x00000040U }; // SDK: TOKEN_ADJUST_GROUPS
    static inline constexpr AccessMask AdjustDefault{ 0x00000080U }; // SDK: TOKEN_ADJUST_DEFAULT
    static inline constexpr AccessMask AdjustSessionId{ 0x00000100U }; // SDK: TOKEN_ADJUST_SESSIONID
    static inline constexpr AccessMask Read{ 0x00020008U };
    static inline constexpr AccessMask Write{ 0x000200E0U };
    static inline constexpr AccessMask Execute{ 0x00020000U }; // SDK: TOKEN_EXECUTE
    static inline constexpr AccessMask AllAccess{ 0x000F01FFU };
};

/// @brief Event object access rights (`um/winnt.h`).
struct EventAccess
{
    static inline constexpr AccessMask QueryState{ 0x00000001U };
    static inline constexpr AccessMask ModifyState{ 0x00000002U }; // SDK: EVENT_MODIFY_STATE
    static inline constexpr AccessMask AllAccess{ 0x001F0003U }; // SDK: EVENT_ALL_ACCESS
};

/// @brief Mutant (mutex) object access rights (`um/winnt.h`).
struct MutantAccess
{
    static inline constexpr AccessMask QueryState{ 0x00000001U }; // SDK: MUTANT_QUERY_STATE
    static inline constexpr AccessMask AllAccess{ 0x001F0001U };
};

/// @brief Semaphore object access rights (`um/winnt.h`).
struct SemaphoreAccess
{
    static inline constexpr AccessMask QueryState{ 0x00000001U };
    static inline constexpr AccessMask ModifyState{ 0x00000002U }; // SDK: SEMAPHORE_MODIFY_STATE
    static inline constexpr AccessMask AllAccess{ 0x001F0003U }; // SDK: SEMAPHORE_ALL_ACCESS
};

/// @brief Timer object access rights (`um/winnt.h`).
struct TimerAccess
{
    static inline constexpr AccessMask QueryState{ 0x00000001U }; // SDK: TIMER_QUERY_STATE
    static inline constexpr AccessMask ModifyState{ 0x00000002U }; // SDK: TIMER_MODIFY_STATE
    static inline constexpr AccessMask AllAccess{ 0x001F0003U };
};

/// @brief I/O completion port access rights (`um/winnt.h`).
struct IoCompletionAccess
{
    static inline constexpr AccessMask QueryState{ 0x00000001U };
    static inline constexpr AccessMask ModifyState{ 0x00000002U }; // SDK: IO_COMPLETION_MODIFY_STATE
    static inline constexpr AccessMask AllAccess{ 0x001F0003U }; // SDK: IO_COMPLETION_ALL_ACCESS
};

/// @brief Job object access rights (`um/winnt.h`).
struct JobAccess
{
    static inline constexpr AccessMask AssignProcess{ 0x00000001U }; // SDK: JOB_OBJECT_ASSIGN_PROCESS
    static inline constexpr AccessMask SetAttributes{ 0x00000002U }; // SDK: JOB_OBJECT_SET_ATTRIBUTES
    static inline constexpr AccessMask Query{ 0x00000004U }; // SDK: JOB_OBJECT_QUERY
    static inline constexpr AccessMask Terminate{ 0x00000008U }; // SDK: JOB_OBJECT_TERMINATE
    static inline constexpr AccessMask SetSecurityAttributes{ 0x00000010U }; // SDK: JOB_OBJECT_SET_SECURITY_ATTRIBUTES
    static inline constexpr AccessMask Impersonate{ 0x00000020U }; // SDK: JOB_OBJECT_IMPERSONATE
    static inline constexpr AccessMask AllAccess{ 0x001F003FU };
};

/// @brief Virtual memory page protection flags (`um/winnt.h`).
struct PageProtection
{
    static inline constexpr std::uint32_t NoAccess{ 0x00000001U }; // SDK: PAGE_NOACCESS
    static inline constexpr std::uint32_t ReadOnly{ 0x00000002U }; // SDK: PAGE_READONLY
    static inline constexpr std::uint32_t ReadWrite{ 0x00000004U }; // SDK: PAGE_READWRITE
    static inline constexpr std::uint32_t WriteCopy{ 0x00000008U }; // SDK: PAGE_WRITECOPY
    static inline constexpr std::uint32_t Execute{ 0x00000010U }; // SDK: PAGE_EXECUTE
    static inline constexpr std::uint32_t ExecuteRead{ 0x00000020U }; // SDK: PAGE_EXECUTE_READ
    static inline constexpr std::uint32_t ExecuteReadWrite{ 0x00000040U }; // SDK: PAGE_EXECUTE_READWRITE
    static inline constexpr std::uint32_t ExecuteWriteCopy{ 0x00000080U }; // SDK: PAGE_EXECUTE_WRITECOPY
    static inline constexpr std::uint32_t Guard{ 0x00000100U }; // SDK: PAGE_GUARD
    static inline constexpr std::uint32_t NoCache{ 0x00000200U }; // SDK: PAGE_NOCACHE
    static inline constexpr std::uint32_t WriteCombine{ 0x00000400U }; // SDK: PAGE_WRITECOMBINE
    static inline constexpr std::uint32_t TargetsInvalid{ 0x40000000U }; // SDK: PAGE_TARGETS_INVALID
    static inline constexpr std::uint32_t TargetsNoUpdate{ 0x40000000U }; // SDK: PAGE_TARGETS_NO_UPDATE
};

/// @brief Virtual memory allocation / section flags (`um/winnt.h`).
struct MemoryAlloc
{
    static inline constexpr std::uint32_t Commit{ 0x00001000U }; // SDK: MEM_COMMIT
    static inline constexpr std::uint32_t Reserve{ 0x00002000U }; // SDK: MEM_RESERVE
    static inline constexpr std::uint32_t Decommit{ 0x00004000U }; // SDK: MEM_DECOMMIT
    static inline constexpr std::uint32_t Release{ 0x00008000U }; // SDK: MEM_RELEASE
    static inline constexpr std::uint32_t Free{ 0x00010000U }; // SDK: MEM_FREE
    static inline constexpr std::uint32_t Private{ 0x00020000U }; // SDK: MEM_PRIVATE
    static inline constexpr std::uint32_t Mapped{ 0x00040000U }; // SDK: MEM_MAPPED
    static inline constexpr std::uint32_t Reset{ 0x00080000U }; // SDK: MEM_RESET
    static inline constexpr std::uint32_t TopDown{ 0x00100000U }; // SDK: MEM_TOP_DOWN
    static inline constexpr std::uint32_t WriteWatch{ 0x00200000U }; // SDK: MEM_WRITE_WATCH
    static inline constexpr std::uint32_t Physical{ 0x00400000U }; // SDK: MEM_PHYSICAL
    static inline constexpr std::uint32_t ResetUndo{ 0x01000000U }; // SDK: MEM_RESET_UNDO
    static inline constexpr std::uint32_t Image{ 0x01000000U }; // SDK: MEM_IMAGE
    static inline constexpr std::uint32_t LargePages{ 0x20000000U }; // SDK: MEM_LARGE_PAGES
    static inline constexpr std::uint32_t SecCommit{ 0x08000000U }; // SDK: SEC_COMMIT
    static inline constexpr std::uint32_t SecImage{ 0x01000000U }; // SDK: SEC_IMAGE
    static inline constexpr std::uint32_t SecReserve{ 0x04000000U }; // SDK: SEC_RESERVE
    static inline constexpr std::uint32_t SecNoCache{ 0x10000000U }; // SDK: SEC_NOCACHE
    static inline constexpr std::uint32_t SecWriteCombine{ 0x40000000U }; // SDK: SEC_WRITECOMBINE
    static inline constexpr std::uint32_t SecLargePages{ 0x80000000U }; // SDK: SEC_LARGE_PAGES
};

/// @brief Standard Windows privilege LUID low-part identifiers (WDK / Microsoft Docs).
struct PrivilegeLuid
{
    static inline constexpr std::uint32_t CreateToken{ 0x00000002U };
    static inline constexpr std::uint32_t AssignPrimaryToken{ 0x00000003U };
    static inline constexpr std::uint32_t LockMemory{ 0x00000004U };
    static inline constexpr std::uint32_t IncreaseQuota{ 0x00000005U };
    static inline constexpr std::uint32_t MachineAccount{ 0x00000006U };
    static inline constexpr std::uint32_t Tcb{ 0x00000007U };
    static inline constexpr std::uint32_t Security{ 0x00000008U };
    static inline constexpr std::uint32_t TakeOwnership{ 0x00000009U };
    static inline constexpr std::uint32_t LoadDriver{ 0x0000000AU };
    static inline constexpr std::uint32_t SystemProfile{ 0x0000000BU };
    static inline constexpr std::uint32_t Systemtime{ 0x0000000CU };
    static inline constexpr std::uint32_t ProfSingleProcess{ 0x0000000DU };
    static inline constexpr std::uint32_t IncreaseBasePriority{ 0x0000000EU };
    static inline constexpr std::uint32_t CreatePagefile{ 0x0000000FU };
    static inline constexpr std::uint32_t CreatePermanent{ 0x00000010U };
    static inline constexpr std::uint32_t Backup{ 0x00000011U };
    static inline constexpr std::uint32_t Restore{ 0x00000012U };
    static inline constexpr std::uint32_t Shutdown{ 0x00000013U };
    static inline constexpr std::uint32_t Debug{ 0x00000014U };
    static inline constexpr std::uint32_t Audit{ 0x00000015U };
    static inline constexpr std::uint32_t SystemEnvironment{ 0x00000016U };
    static inline constexpr std::uint32_t ChangeNotify{ 0x00000017U };
    static inline constexpr std::uint32_t RemoteShutdown{ 0x00000018U };
    static inline constexpr std::uint32_t Undock{ 0x00000019U };
    static inline constexpr std::uint32_t SyncAgent{ 0x0000001AU };
    static inline constexpr std::uint32_t EnableDelegation{ 0x0000001BU };
    static inline constexpr std::uint32_t ManageVolume{ 0x0000001CU };
    static inline constexpr std::uint32_t Impersonate{ 0x0000001DU };
    static inline constexpr std::uint32_t CreateGlobal{ 0x0000001EU };
    static inline constexpr std::uint32_t TrustedCredManAccess{ 0x0000001FU };
    static inline constexpr std::uint32_t Relabel{ 0x00000020U };
    static inline constexpr std::uint32_t IncreaseWorkingSet{ 0x00000021U };
    static inline constexpr std::uint32_t TimeZone{ 0x00000022U };
    static inline constexpr std::uint32_t CreateSymbolicLink{ 0x00000023U };
    static inline constexpr std::uint32_t DelegateSessionUserImpersonate{ 0x00000024U };
};

/// @brief Wraps a UTF-16 `std::wstring_view` into a non-owning `UnicodeString` header.
/// @note Caller must ensure the underlying buffer outlives the returned `UnicodeString` and fits in 32,766 wchar_t units.
[[nodiscard]] inline UnicodeString InitUnicodeStringView(std::wstring_view text) noexcept
{
    UnicodeString us{};
    const std::size_t maxChars = 0x7FFEU / sizeof(wchar_t);
    const std::size_t clamped = (text.size() > maxChars) ? maxChars : text.size();
    us.length = static_cast<std::uint16_t>(clamped * sizeof(wchar_t));
    us.maximumLength = us.length;
    us.buffer = std::bit_cast<wchar_t*>(std::bit_cast<std::uintptr_t>(text.data()));
    return us;
}

#if CBNT_TARGET_64BIT && defined(_MSC_VER)
/// @brief Returns the current thread's Thread Environment Block (`gs:[0x30]`).
[[nodiscard]] inline Teb* NtCurrentTeb() noexcept
{
    return std::bit_cast<Teb*>(__readgsqword(0x30U));
}

/// @brief Returns the current process's Process Environment Block (`gs:[0x60]`).
[[nodiscard]] inline Peb* NtCurrentPeb() noexcept
{
    return std::bit_cast<Peb*>(__readgsqword(0x60U));
}
#endif

} // namespace CbNt::Native

#include "NtMacroGuardPop.inc"
