# CBNT Tier 3 `cfgmgr32.dll` Reference (`CfgMgr32Exports.h` — `283` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `cfgmgr32.dll` (`CbNt::Layers::CfgMgr32`).

**Total Documented Entries:** `283` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `cfgmgr32!CMP_GetBlockedDriverInfo`

**Kind:** `Function` | **Ordinal:** `1` | **RVA:** `0x268C0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Get Blocked Driver Info`; delegates to `cfgmgr32!CfgMgrExceptionHandler`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrExceptionHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_GetBlockedDriverInfo(std::uint8_t* buffer, std::uint32_t* length, std::uint32_t flags, void* machine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 1 | `length` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing length storage. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `machine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`
```cpp
std::uint32_t lengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_GetBlockedDriverInfo(nullptr, &lengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_GetServerSideDeviceInstallFlags`

**Kind:** `Function` | **Ordinal:** `2` | **RVA:** `0x26910` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Get Server Side Device Install Flags`; delegates to `cfgmgr32!Local_CMP_GetServerSideDeviceInstallFlags`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `sppnp!IndicateNeedReboot`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CMP_GetServerSideDeviceInstallFlags`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `sppnp!IndicateNeedReboot`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_GetServerSideDeviceInstallFlags(std::uint32_t* arg1, std::int32_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_GetServerSideDeviceInstallFlags(&arg1Val, 0, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_Get_Device_ID_List`

**Kind:** `Function` | **Ordinal:** `3` | **RVA:** `0x1FA70` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Get Device ID List`; delegates to `cfgmgr32!CM_Get_Device_ID_List_Internal`; invoked by `devicesetupmanager!sub_180040888`, `deviceupdateagent!DevUtilsGetDeviceIdList`, `drvsetup!DevUtilsGetDeviceIdList`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Internal`
- **Callers (4 across corpus):** `devicesetupmanager!sub_180040888`, `deviceupdateagent!DevUtilsGetDeviceIdList`, `drvsetup!DevUtilsGetDeviceIdList`, `newdev!DevUtilsGetDeviceIdList`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_Get_Device_ID_List(wchar_t* sourceString, wchar_t* buffer, std::uint32_t bufferLen, std::int32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for source string. |
| 1 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 3 | `ulFlags` | `std::int32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::int32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t sourceStringBuf[64]{};
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_Get_Device_ID_List(sourceStringBuf, bufferBuf, 0U, 0);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_Get_Device_ID_List_Size`

**Kind:** `Function` | **Ordinal:** `4` | **RVA:** `0x23C70` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Get Device ID List Size`; delegates to `cfgmgr32!CM_Get_Device_ID_List_Size_Internal`; invoked by `devicesetupmanager!sub_180040888`, `deviceupdateagent!DevUtilsGetDeviceIdList`, `drvsetup!DevUtilsGetDeviceIdList`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Size_Internal`
- **Callers (4 across corpus):** `devicesetupmanager!sub_180040888`, `deviceupdateagent!DevUtilsGetDeviceIdList`, `drvsetup!DevUtilsGetDeviceIdList`, `newdev!DevUtilsGetDeviceIdList`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_Get_Device_ID_List_Size(std::uint32_t* pulLen, wchar_t* sourceString, std::int32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul len storage. |
| 1 | `sourceString` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for source string. |
| 2 | `ulFlags` | `std::int32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::int32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pulLenVal{};
wchar_t sourceStringBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_Get_Device_ID_List_Size(&pulLenVal, sourceStringBuf, 0);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_Init_Detection`

**Kind:** `Function` | **Ordinal:** `5` | **RVA:** `0x26970` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Init Detection`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Signature:** `std::uintptr_t CBNT_WINAPI CMP_Init_Detection(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_Init_Detection(0);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_RegisterServiceNotification`

**Kind:** `Function` | **Ordinal:** `6` | **RVA:** `0x279D0` | **CC:** `stdcall` | **x86 stack:** `16B`

Minimal stub routine in `cfgmgr32.dll` that immediately returns constant `0` without invoking lower-layer APIs.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `0`.
- **Signature:** `std::int32_t CBNT_WINAPI CMP_RegisterServiceNotification(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused4. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_RegisterServiceNotification(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!CMP_Register_Notification`

**Kind:** `Function` | **Ordinal:** `7` | **RVA:** `0x1EE70` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Register Notification`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ntdll!RtlAcquireSRWLockExclusive`, `cfgmgr32!InitializeEventSystem`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Register_Notification`, `srvsvc!ServiceMain`, `srvsvc!SsRegisterVolumeChange`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `AcquireSRWLockExclusive`.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ntdll!memset`, `ntdll!RtlAcquireSRWLockExclusive`, `cfgmgr32!InitializeEventSystem`, `ntdll!RtlReleaseSRWLockExclusive`, `cfgmgr32!CopyCmNotifyFilterToUEventFilter`, `cfgmgr32!StringCchCopyW`, `kernelbase!GetModuleFileNameW`, `ntdll!RtlRunOnceInitialize`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `cfgmgr32!CM_Register_Notification`, `srvsvc!ServiceMain`, `srvsvc!SsRegisterVolumeChange`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_Register_Notification(void* pFilter, std::uintptr_t pContext, void* pCallback, const wchar_t* pszSrc, void** pNotifyContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFilter` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing filter storage. |
| 1 | `pContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context. |
| 2 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 3 | `pszSrc` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying src. |
| 4 | `pNotifyContext` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned notify context. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_ALERTED`, `WAIT_TIMEOUT`, `ERROR_KERNEL_APC`, `ERROR_USER_APC`, `ERROR_BAD_TOKEN_TYPE`, `ERROR_MOD_NOT_FOUND`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SUCCESS`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`, `ERROR_CALL_NOT_IMPLEMENTED`
```cpp
void* pNotifyContextOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_Register_Notification(nullptr, 0ULL, nullptr, L"", &pNotifyContextOut);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_Report_LogOn`

**Kind:** `Function` | **Ordinal:** `8` | **RVA:** `0x26990` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Report Log On`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_Report_LogOn(std::uint32_t magic, std::uint32_t processId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `magic` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying magic. |
| 1 | `processId` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying process id. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_Report_LogOn(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_WaitNoPendingInstallEvents`

**Kind:** `Function` | **Ordinal:** `9` | **RVA:** `0x20460` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Wait No Pending Install Events`; delegates to `kernelbase!OpenEventW`, `kernelbase!GetLastError`, `cfgmgr32!IsDeviceInstallDisabled`, `cfgmgr32!StringCchPrintfW`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`; invoked by `apmon!DeviceObject::WaitForDriverInstallation`, `apmon!Ncd::TXcv::XcvDataW`, `localspl!UpdatePrintQueueDevnode`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `kernelbase!OpenEventW`, `kernelbase!GetLastError`, `cfgmgr32!IsDeviceInstallDisabled`, `cfgmgr32!StringCchPrintfW`, `kernelbase!CreateEventW`, `kernelbase!WaitForMultipleObjectsEx`, `ntdll!RtlNtStatusToDosErrorNoTeb`, `kernelbase!CloseHandle`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtCreateEvent`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`
- **Callers (18 across corpus):** `apmon!DeviceObject::WaitForDriverInstallation`, `apmon!Ncd::TXcv::XcvDataW`, `localspl!UpdatePrintQueueDevnode`, `mdminst!StartAddress`, `pnpui!CPnpRebootHandler::Worker`, `pnpxassoc!CPnpNotification::TimerCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_WaitNoPendingInstallEvents(std::uint32_t dwTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTimeout` | `std::uint32_t` | `in, opt` | `4/4B` | Optional pointer/value specifying the timeout interval (NT relative timeouts use negative 100-nanosecond units; null waits indefinitely). |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `ERROR_PATH_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_ALREADY_EXISTS`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_WaitNoPendingInstallEvents(0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CMP_WaitServicesAvailable`

**Kind:** `Function` | **Ordinal:** `10` | **RVA:** `0x269B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CMP Wait Services Available`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `std::uint32_t CBNT_WINAPI CMP_WaitServicesAvailable(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCMP_WaitServicesAvailable(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Driver_PackageW`

**Kind:** `Function` | **Ordinal:** `11` | **RVA:** `0x22700` | **CC:** `stdcall` | **x86 stack:** `40B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Add Driver Package W`; delegates to `cfgmgr32!Local_CM_Add_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Add_Driver_Package_ExW`, `drvsetup!ImportDriverPackageWorker`, `setupapi!pSetupImportDriverPackage`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~26 decompiled lines.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!Local_CM_Add_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Add_Driver_Package_ExW`, `drvsetup!ImportDriverPackageWorker`, `setupapi!pSetupImportDriverPackage`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Driver_PackageW(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `driverPackageInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying driver package inf path. |
| 1 | `destinationInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying destination inf path. |
| 2 | `processorArchitecture` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying processor architecture. |
| 3 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 4 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 5 | `targetDriverInfPath` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for target driver inf path. |
| 6 | `targetDriverInfPathLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing target driver inf path length storage. |
| 7 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 8 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t targetDriverInfPathBuf[64]{};
std::uint32_t targetDriverInfPathLengthVal{};
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Driver_PackageW(L"", L"", 0U, nullptr, 0ULL, targetDriverInfPathBuf, &targetDriverInfPathLengthVal, &needRebootVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Driver_Package_ExW`

**Kind:** `Function` | **Ordinal:** `12` | **RVA:** `0x279F0` | **CC:** `stdcall` | **x86 stack:** `44B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Add_Driver_PackageW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Add Driver Package W`; delegates to `cfgmgr32!Local_CM_Add_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Add_Driver_Package_ExW`, `drvsetup!ImportDriverPackageWorker`, `setupapi!pSetupImportDriverPackage`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!CM_Add_Driver_PackageW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Driver_Package_ExW(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags, void* machine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `driverPackageInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying driver package inf path. |
| 1 | `destinationInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying destination inf path. |
| 2 | `processorArchitecture` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying processor architecture. |
| 3 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 4 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 5 | `targetDriverInfPath` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for target driver inf path. |
| 6 | `targetDriverInfPathLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing target driver inf path length storage. |
| 7 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 8 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 9 | `machine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t targetDriverInfPathBuf[64]{};
std::uint32_t targetDriverInfPathLengthVal{};
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Driver_Package_ExW(L"", L"", 0U, nullptr, 0ULL, targetDriverInfPathBuf, &targetDriverInfPathLengthVal, &needRebootVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Empty_Log_Conf`

**Kind:** `Function` | **Ordinal:** `13` | **RVA:** `0x27E00` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_empty_log_conf)

The CM_Add_Empty_Log_Conf function creates an empty logical configuration , for a specified configuration type and a specified device instance, on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF0`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Add_Empty_Log_Conf`, `cfgmgr32!CreateLogConfHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Add_Empty_Log_Conf_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Empty_Log_Conf(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out` | `8/4B` | Address of a location to receive the handle to an empty logical configuration. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `priority` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied configuration priority value. This must be one of the constant values listed in the following table. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flags that specify the type of the logical configuration. One of the following flags must be specified. One of the following bit flags can be ORed with the configuration type flag. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_PRIORITY`, `CR_INVALID_FLAG`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Empty_Log_Conf(&plcLogConfVal, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Empty_Log_Conf_Ex`

**Kind:** `Function` | **Ordinal:** `14` | **RVA:** `0x27F40` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_empty_log_conf_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Add_Empty_Log_Conf instead.] The CM_Add_Empty_Log_Conf_Ex function creates an empty logical configuration , for a specified configuration type and a specified device instance, on either the local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Add_Empty_Log_Conf`
- **Callers (2 across corpus):** `setupapi!pSaveCustomResSettings`, `setupapi!pSetupProcessLogConfigSection`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Empty_Log_Conf_Ex(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out` | `8/4B` | Pointer to a location to receive the handle to an empty logical configuration. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 2 | `priority` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied configuration priority value. For a list of values, see the Priority description for CM_Add_Empty_Log_Conf . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flags that specify the type of the logical configuration. For a list of flags, see the description ulFlags description for CM_Add_Empty_Log_Conf . |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_PRIORITY`, `CR_INVALID_FLAG`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Empty_Log_Conf_Ex(&plcLogConfVal, 0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_IDA`

**Kind:** `Function` | **Ordinal:** `15` | **RVA:** `0x28460` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Add_ID_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Add ID Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Add_ID_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Add_IDA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Add_ID_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_IDA(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for id. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pszIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_IDA(0U, pszIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_IDW`

**Kind:** `Function` | **Ordinal:** `16` | **RVA:** `0x28470` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_idw)

The CM_Add_ID function appends a specified device ID (if not already present) to a device instance's hardware ID list or compatible ID list.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Add_ID`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Add_ID_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_IDW(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 1 | `pszID` | `wchar_t*` | `in` | `8/4B` | Caller-supplied pointer to a NULL-terminated device ID string. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flag constant that specifies the list onto which the supplied device ID should be appended. The following flag constants are valid. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
wchar_t pszIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_IDW(0U, pszIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_ID_ExA`

**Kind:** `Function` | **Ordinal:** `17` | **RVA:** `0x28560` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Add ID Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Add_ID_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Add_IDA`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Add_ID_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Add_IDA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_ID_ExA(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for id. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pszIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_ID_ExA(0U, pszIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_ID_ExW`

**Kind:** `Function` | **Ordinal:** `18` | **RVA:** `0x285F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_id_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Add_ID instead.] The CM_Add_ID_Ex function appends a device ID (if not already present) to a device instance's hardware ID list or compatible ID list, on either the local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Add_IDW`
- **Callers (1 across corpus):** `cfgmgr32!CM_Add_ID_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_ID_ExW(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 1 | `pszID` | `wchar_t*` | `in` | `8/4B` | Caller-supplied pointer to a NULL-terminated device ID string. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flag constant that specifies the list onto which the supplied device ID should be appended. The following flag constants are valid. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
wchar_t pszIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_ID_ExW(0U, pszIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Range`

**Kind:** `Function` | **Ordinal:** `19` | **RVA:** `0x28DC0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Add Range`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!AddRange`, `cfgmgr32!CfgMgrEndSynchronizedAccess`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!AddRange`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Range(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ullStartValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying start value. |
| 1 | `ullEndValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying end value. |
| 2 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_RANGE_LIST`, `CR_INVALID_FLAG`, `CR_INVALID_RANGE`, `CR_FAILURE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Range(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Res_Des`

**Kind:** `Function` | **Ordinal:** `20` | **RVA:** `0x2A4D0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_res_des)

The CM_Add_Res_Des function adds a resource descriptor to a logical configuration .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateLogConfHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!CM_Is_Version_Available`, `cfgmgr32!Get32bitResDesFrom64bitResDes`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Add_Res_Des`, `cfgmgr32!CreateResDesHandle`, `cfgmgr32!CfgMgrExceptionHandler`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Add_Res_Des_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out, opt` | `8/4B` | Pointer to a location to receive a handle to the new resource descriptor. |
| 1 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the logical configuration to which the resource descriptor should be added. |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier, which identifies the type of structure supplied by ResourceData . This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `resourceData` | `const void*` | `in` | `8/4B` | Caller-supplied pointer to one of the resource structures listed in the following table. |
| 4 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the structure pointed to by ResourceData . |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Res_Des(&prdResDesVal, 0ULL, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Add_Res_Des_Ex`

**Kind:** `Function` | **Ordinal:** `21` | **RVA:** `0x2A760` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_add_res_des_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Add_Res_Des instead.] The CM_Add_Res_Des_Ex function adds a resource descriptor to a logical configuration . The logical configuration can be on either the local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Add_Res_Des`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (9 across corpus):** `setupapi!pSetupProcessDmaConfig`, `setupapi!pSetupProcessIoConfig`, `setupapi!pSetupProcessIrqConfig`, `setupapi!pSetupProcessMemConfig`, `setupapi!pSetupProcessMemLargeConfig`, `setupapi!pSetupProcessMfCardConfig`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Add_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out, opt` | `8/4B` | Pointer to a location to receive a handle to the new resource descriptor. |
| 1 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the logical configuration to which the resource descriptor should be added. |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier, which identifies the type of structure supplied by ResourceData . This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `resourceData` | `const void*` | `in` | `8/4B` | Caller-supplied pointer to one of the resource structures listed in the following table. |
| 4 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the structure pointed to by ResourceData . |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine , or NULL . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Add_Res_Des_Ex(&prdResDesVal, 0ULL, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Apply_PowerScheme`

**Kind:** `Function` | **Ordinal:** `22` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Apply Power Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Apply_PowerScheme()`

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Apply_PowerScheme();
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Connect_MachineA`

**Kind:** `Function` | **Ordinal:** `23` | **RVA:** `0x22FC0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Connect Machine A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Connect_MachineW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Connect_MachineW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Connect_MachineA(const char* UNCServerName, void** phMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `UNCServerName` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying unc server name. |
| 1 | `phMachine` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ph machine. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DATA`, `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* phMachineOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Connect_MachineA("", &phMachineOut);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Connect_MachineW`

**Kind:** `Function` | **Ordinal:** `24` | **RVA:** `0x23040` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_connect_machinew)

[Beginning in Windows 8 and Windows Server 2012 functionality to access remote machines has been removed. You cannot access remote machines when running on these versions of Windows.] The CM_Connect_Machine function creates a connection to a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsLocalMachine`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (15 across corpus):** `cfgmgr32!CM_Connect_MachineA`, `devmgr!VerifyMachineName`, `devobj!DevObjBuildClassInfoList`, `devobj!DevObjClassGuidsFromName`, `devobj!DevObjCreateDeviceInfoList`, `devobj!DevObjOpenClassRegKey`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Connect_MachineW(const wchar_t* UNCServerName, void** phMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `UNCServerName` | `const wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a text string representing the UNC name, including the \\ prefix, of the system for which a connection will be made. If the pointer is NULL , the local system is used. |
| 1 | `phMachine` | `void**` | `out` | `8/4B` | Address of a location to receive a machine handle. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
void* phMachineOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Connect_MachineW(L"", &phMachineOut);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Create_DevNodeA`

**Kind:** `Function` | **Ordinal:** `25` | **RVA:** `0x28620` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Create_DevNode_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Create Dev Node Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Create_DevNode_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Create_DevNodeA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Create_DevNode_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Create_DevNodeA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pdn dev inst storage. |
| 1 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 2 | `dnParent` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn parent. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_NO_SUCH_DEVNODE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Create_DevNodeA(&pdnDevInstVal, pDeviceIDBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Create_DevNodeW`

**Kind:** `Function` | **Ordinal:** `26` | **RVA:** `0x222F0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Create Dev Node W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CopyFixedUpDeviceId`; invoked by `cfgmgr32!CM_Create_DevNode_ExW`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF0`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CopyFixedUpDeviceId`, `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!Local_CM_Create_DevNode`, `cfgmgr32!DevInstTableAddDevice`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Create_DevNode_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Create_DevNodeW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pdn dev inst on output. |
| 1 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 2 | `dnParent` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn parent. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_FLAG`, `CR_NO_SUCH_DEVNODE`
```cpp
std::uint32_t pdnDevInstVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Create_DevNodeW(&pdnDevInstVal, pDeviceIDBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Create_DevNode_ExA`

**Kind:** `Function` | **Ordinal:** `27` | **RVA:** `0x28640` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Create Dev Node Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Create_DevNode_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Create_DevNodeA`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Create_DevNode_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Create_DevNodeA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Create_DevNode_ExA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pdn dev inst storage. |
| 1 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 2 | `dnParent` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn parent. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_NO_SUCH_DEVNODE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Create_DevNode_ExA(&pdnDevInstVal, pDeviceIDBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Create_DevNode_ExW`

**Kind:** `Function` | **Ordinal:** `28` | **RVA:** `0x222B0` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Create_DevNodeW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Create Dev Node W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CopyFixedUpDeviceId`; invoked by `cfgmgr32!CM_Create_DevNode_ExW`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Create_DevNodeW`
- **Callers (3 across corpus):** `cfgmgr32!CM_Create_DevNode_ExA`, `devobj!DevObjCreateDeviceInfo`, `devobj!DevObjRegisterDeviceInfo`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Create_DevNode_ExW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pdn dev inst storage. |
| 1 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 2 | `dnParent` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn parent. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_DEVNODE`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_FLAG`, `CR_NO_SUCH_DEVNODE`
```cpp
std::uint32_t pdnDevInstVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Create_DevNode_ExW(&pdnDevInstVal, pDeviceIDBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Create_Range_List`

**Kind:** `Function` | **Ordinal:** `29` | **RVA:** `0x28E90` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Create Range List`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CfgMgrInitializeSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CfgMgrInitializeSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrDestroySynchronizedAccess`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Create_Range_List(std::uintptr_t* prlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prlh` | `std::uintptr_t*` | `out, opt` | `8/4B` | Pointer (`std::uintptr_t*`) to caller-supplied storage receiving prlh on output. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uintptr_t prlhVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Create_Range_List(&prlhVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Class_Key`

**Kind:** `Function` | **Ordinal:** `30` | **RVA:** `0x2B030` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_delete_class_key)

The CM_Delete_Class_Key function removes the specified installed device class from the system.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Delete_Class_Key`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Delete_Class_Key_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Class_Key(void* classGuid, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer to the GUID of the device class to remove. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Delete class key flags: CM_DELETE_CLASS_ONLY Delete the class only if it does not contain any subkeys. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Class_Key(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Class_Key_Ex`

**Kind:** `Function` | **Ordinal:** `31` | **RVA:** `0x2B080` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Delete_Class_Key` (the CM_Delete_Class_Key function removes the specified installed device class from the system).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Delete_Class_Key`
- **Callers (1 across corpus):** `setupapi!SetupDiInstallClassExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Class_Key_Ex(void* classGuid, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Class_Key_Ex(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_DevNode_Key`

**Kind:** `Function` | **Ordinal:** `32` | **RVA:** `0x25D70` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_delete_devnode_key)

The CM_Delete_DevNode_Key function deletes the specified user-accessible registry keys that are associated with a device.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFCFE`, `ulFlags & 0x300`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Delete_DevNode_Key`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Delete_DevNode_Key_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_DevNode_Key(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevNode` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | The hardware profile to delete if ulFlags includes CM_REGISTRY_CONFIG. If this value is zero, the key for the current hardware profile is deleted. If this value is 0xFFFFFFFF, the registry keys for all hardware profiles are deleted. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Delete device node key flags. Indicates the scope and type of registry storage key to delete. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_DevNode_Key(0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_DevNode_Key_Ex`

**Kind:** `Function` | **Ordinal:** `33` | **RVA:** `0x23E10` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Delete_DevNode_Key` (the CM_Delete_DevNode_Key function deletes the specified user-accessible registry keys that are associated with a device).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Delete_DevNode_Key`
- **Callers (1 across corpus):** `devobj!pSetupDeleteDevRegKeys`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_DevNode_Key_Ex(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevNode` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev node. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hardware profile. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_DevNode_Key_Ex(0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Device_Interface_KeyA`

**Kind:** `Function` | **Ordinal:** `34` | **RVA:** `0x2B0B0` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Delete_Device_Interface_Key_ExA` ([Beginning with Windows 8 and Windows Server 2012, this function has been deprecated).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Delete_Device_Interface_Key_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Device_Interface_KeyA(const char* pszDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying device interface. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Device_Interface_KeyA("", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Device_Interface_KeyW`

**Kind:** `Function` | **Ordinal:** `35` | **RVA:** `0x2B0C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_delete_device_interface_keyw)

The CM_Delete_Device_Interface_Key function deletes the registry subkey that is used by applications and drivers to store interface-specific information.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Delete_Device_Interface_Key`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Delete_Device_Interface_Key_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Device_Interface_KeyW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance of the registry subkey to delete. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Device_Interface_KeyW(L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Device_Interface_Key_ExA`

**Kind:** `Function` | **Ordinal:** `36` | **RVA:** `0x2B110` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_delete_device_interface_key_exa)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Delete_Device_Interface_Key instead.] The CM_Delete_Device_Interface_Key_ExA function deletes the registry subkey that is used by applications and drivers to store interface-specific information.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Delete_Device_Interface_Key_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Delete_Device_Interface_KeyA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Device_Interface_Key_ExA(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance of the registry subkey to delete. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Device_Interface_Key_ExA("", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Device_Interface_Key_ExW`

**Kind:** `Function` | **Ordinal:** `37` | **RVA:** `0x2B190` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_delete_device_interface_key_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Delete_Device_Interface_Key instead.] The CM_Delete_Device_Interface_Key_ExW function deletes the registry subkey that is used by applications and drivers to store interface-specific information.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Delete_Device_Interface_KeyW`
- **Callers (3 across corpus):** `cfgmgr32!CM_Delete_Device_Interface_Key_ExA`, `devobj!DevObjCreateDeviceInterfaceRegKey`, `devobj!DevObjDeleteDeviceInterfaceRegKey`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Device_Interface_Key_ExW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance of the registry subkey to delete. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Device_Interface_Key_ExW(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Driver_PackageW`

**Kind:** `Function` | **Ordinal:** `38` | **RVA:** `0x27B10` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Delete Driver Package W`; delegates to `cfgmgr32!Local_CM_Delete_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Delete_Driver_Package_ExW`, `drvsetup!RemoveDriverPackage`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!Local_CM_Delete_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Delete_Driver_Package_ExW`, `drvsetup!RemoveDriverPackage`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Driver_PackageW(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `driverPackageInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying driver package inf path. |
| 1 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 3 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Driver_PackageW(L"", nullptr, 0ULL, &needRebootVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Driver_Package_ExW`

**Kind:** `Function` | **Ordinal:** `39` | **RVA:** `0x27C00` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Delete_Driver_PackageW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Delete Driver Package W`; delegates to `cfgmgr32!Local_CM_Delete_Driver_Package`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Delete_Driver_Package_ExW`, `drvsetup!RemoveDriverPackage`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!CM_Delete_Driver_PackageW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Driver_Package_ExW(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `driverPackageInfPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying driver package inf path. |
| 1 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 3 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `machine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Driver_Package_ExW(L"", nullptr, 0ULL, &needRebootVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_PowerScheme`

**Kind:** `Function` | **Ordinal:** `40` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Delete Power Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_PowerScheme(std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_PowerScheme(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Delete_Range`

**Kind:** `Function` | **Ordinal:** `41` | **RVA:** `0x28FB0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Delete Range`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!DeleteRange`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!DeleteRange`, `cfgmgr32!AddRange`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Delete_Range(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ullStartValue` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying start value. |
| 1 | `ullEndValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying end value. |
| 2 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Delete_Range(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Detect_Resource_Conflict`

**Kind:** `Function` | **Ordinal:** `42` | **RVA:** `0x2A7B0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Detect_Resource_Conflict_Ex` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Detect Resource Conflict Ex`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CM_Query_Resource_Conflict_List`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Detect_Resource_Conflict`).

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Detect_Resource_Conflict_Ex`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Detect_Resource_Conflict(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 2 | `resourceData` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying resource data input data. |
| 3 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource len. |
| 4 | `pbConflictDetected` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing pb conflict detected storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::int32_t pbConflictDetectedVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Detect_Resource_Conflict(0U, 0U, nullptr, 0U, &pbConflictDetectedVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Detect_Resource_Conflict_Ex`

**Kind:** `Function` | **Ordinal:** `43` | **RVA:** `0x2A7E0` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Detect Resource Conflict Ex`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CM_Query_Resource_Conflict_List`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Detect_Resource_Conflict`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CM_Query_Resource_Conflict_List`, `cfgmgr32!CM_Get_Resource_Conflict_Count`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CM_Free_Resource_Conflict_Handle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Detect_Resource_Conflict`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Detect_Resource_Conflict_Ex(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `resourceID` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 2 | `resourceData` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying resource data input data. |
| 3 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource len. |
| 4 | `pbConflictDetected` | `std::int32_t*` | `out, opt` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving pb conflict detected on output. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::int32_t pbConflictDetectedVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Detect_Resource_Conflict_Ex(0U, 0U, nullptr, 0U, &pbConflictDetectedVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Disable_DevNode`

**Kind:** `Function` | **Ordinal:** `44` | **RVA:** `0x22DE0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_disable_devnode)

The CM_Disable_DevNode function disables a device.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF0`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Disable_DevNode`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Disable_DevNode_Ex`, `frameserver!FSUpdateDeviceStateByName2`, `frameservermonitor!sub_180041724`, `sti_ci!DisableWiaDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Disable_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Disable flags: CM_DISABLE_UI_NOT_OK Do not display any interface to the user if the attempt to disable the device fails. CM_DISABLE_PERSIST (Windows 10 and later versions of Windows) Disables the device across reboots. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Disable_DevNode(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Disable_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `45` | **RVA:** `0x286E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Disable_DevNode` (the CM_Disable_DevNode function disables a device).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Disable_DevNode`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Disable_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Disable_DevNode_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Disconnect_Machine`

**Kind:** `Function` | **Ordinal:** `46` | **RVA:** `0x269D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_disconnect_machine)

[Beginning in Windows 8 and Windows Server 2012 functionality to access remote machines has been removed. You cannot access remote machines when running on these versions of Windows.] The CM_Disconnect_Machine function removes a connection to a remote machine.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (14 across corpus):** `devmgr!VerifyMachineName`, `devobj!DestroyDeviceInfoSet`, `devobj!DevObjBuildClassInfoList`, `devobj!DevObjClassGuidsFromName`, `devobj!DevObjOpenClassRegKey`, `devobj!_DevObjGetClassProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Disconnect_Machine(void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Disconnect_Machine(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Dup_Range_List`

**Kind:** `Function` | **Ordinal:** `47` | **RVA:** `0x29170` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Dup Range List`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!CopyRanges`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Dup_Range_List(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlhOld` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old. |
| 1 | `rlhNew` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh new. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Dup_Range_List(0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Duplicate_PowerScheme`

**Kind:** `Function` | **Ordinal:** `48` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Duplicate Power Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Duplicate_PowerScheme(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Duplicate_PowerScheme(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enable_DevNode`

**Kind:** `Function` | **Ordinal:** `49` | **RVA:** `0x17F0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_enable_devnode)

The CM_Enable_DevNode function enables a device.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Enable_DevNode`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Enable_DevNode_Ex`, `frameserver!FSUpdateDeviceStateByName2`, `frameservermonitor!sub_180041724`, `sti_ci!EnableWiaDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enable_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enable_DevNode(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enable_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `50` | **RVA:** `0x17C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Enable_DevNode` (the CM_Enable_DevNode function enables a device).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Enable_DevNode`
- **Callers (1 across corpus):** `devobj!DevObjChangeState`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enable_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enable_DevNode_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_Classes`

**Kind:** `Function` | **Ordinal:** `51` | **RVA:** `0x5210` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_enumerate_classes)

The CM_Enumerate_Classes function, when called repeatedly, enumerates the local machine's installed device classes by supplying each class's GUID.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Enumerate_Classes`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Enumerate_Classes_Ex`, `difxapi!CClassList::BuildClassList`, `pnpdiag!ExportDeviceState`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_Classes(std::uint32_t ulClassIndex, void* classGuid, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulClassIndex` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied index into the machine's list of device classes. For more information, see the Remarks section. |
| 1 | `classGuid` | `void*` | `out` | `8/4B` | Caller-supplied address of a GUID structure (described in the Microsoft Windows SDK) to receive a device class's GUID. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Beginning with Windows 8, callers can specify the following flags: CM_ENUMERATE_CLASSES_INSTALLER Enumerate device setup classes. CM_ENUMERATE_CLASSES_INTERFACE Enumerate device interface classes. Otherwise, should be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_DATA`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_Classes(0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_Classes_Ex`

**Kind:** `Function` | **Ordinal:** `52` | **RVA:** `0x51E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_enumerate_classes_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Enumerate_Classes instead.] The CM_Enumerate_Classes_Ex function, when called repeatedly, enumerates a local or a remote machine's installed device classes , by supplying each class's GUID.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Enumerate_Classes`
- **Callers (3 across corpus):** `devobj!DevObjBuildClassInfoList`, `devobj!DevObjClassGuidsFromName`, `setupapi!SetupDiBuildClassInfoListExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_Classes_Ex(std::uint32_t ulClassIndex, void* classGuid, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulClassIndex` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied index into the machine's list of device classes. For more information, see the following Remarks section. |
| 1 | `classGuid` | `void*` | `out` | `8/4B` | Caller-supplied address of a GUID structure (described in the Microsoft Windows SDK) to receive a device class's GUID. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Beginning with Windows 8, callers can specify the following flags: CM_ENUMERATE_CLASSES_INSTALLER Enumerate device setup classes. CM_ENUMERATE_CLASSES_INTERFACE Enumerate device interface classes. Otherwise, should be set to zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_DATA`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_Classes_Ex(0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_EnumeratorsA`

**Kind:** `Function` | **Ordinal:** `53` | **RVA:** `0x26DB0` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Enumerate_Enumerators_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Enumerate Enumerators Ex A`; delegates to `cfgmgr32!CM_Enumerate_Enumerators_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Enumerate_EnumeratorsA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Enumerate_Enumerators_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_EnumeratorsA(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulEnumIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying enum index. |
| 1 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_FLAG`
```cpp
char bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_EnumeratorsA(0U, bufferBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_EnumeratorsW`

**Kind:** `Function` | **Ordinal:** `54` | **RVA:** `0x26DD0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_enumerate_enumeratorsw)

The CM_Enumerate_Enumerators function enumerates the local machine's device enumerators by supplying each enumerator's name.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Enumerate_Enumerators`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Enumerate_Enumerators_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_EnumeratorsW(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulEnumIndex` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied index into the machine's list of device enumerators. For more information, see the following Remarks section. |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive an enumerator name. This buffer should be MAX_DEVICE_ID_LEN-sized (or, set Buffer to zero and obtain the actual name length in the location referenced by puLength ). |
| 2 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Caller-supplied address of a location to hold the buffer size. The caller supplies the length of the buffer pointed to by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
wchar_t bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_EnumeratorsW(0U, bufferBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_Enumerators_ExA`

**Kind:** `Function` | **Ordinal:** `55` | **RVA:** `0x26E30` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Enumerate Enumerators Ex A`; delegates to `cfgmgr32!CM_Enumerate_Enumerators_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Enumerate_EnumeratorsA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Enumerate_Enumerators_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Callers (1 across corpus):** `cfgmgr32!CM_Enumerate_EnumeratorsA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_Enumerators_ExA(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulEnumIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying enum index. |
| 1 | `buffer` | `char*` | `inout, opt` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_FLAG`
```cpp
char bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_Enumerators_ExA(0U, bufferBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Enumerate_Enumerators_ExW`

**Kind:** `Function` | **Ordinal:** `56` | **RVA:** `0x26ED0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_enumerate_enumerators_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Enumerate_Enumerators instead.] The CM_Enumerate_Enumerators_Ex function enumerates a local or a remote machine's device enumerators, by supplying each enumerator's name.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Enumerate_EnumeratorsW`
- **Callers (1 across corpus):** `cfgmgr32!CM_Enumerate_Enumerators_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Enumerate_Enumerators_ExW(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulEnumIndex` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied index into the machine's list of device enumerators. For more information, see the following Remarks section. |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive an enumerator name. This buffer should be MAX_DEVICE_ID_LEN-sized (or, set Buffer to zero and obtain the actual name length in the location referenced by puLength ). |
| 2 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Caller-supplied address of a location to hold the buffer size. The caller supplies the length of the buffer pointed to by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_NO_SUCH_VALUE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
wchar_t bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Enumerate_Enumerators_ExW(0U, bufferBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Export_Pnp_StateW`

**Kind:** `Function` | **Ordinal:** `57` | **RVA:** `0x2C970` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Export Pnp State W`; delegates to `cfgmgr32!Local_CM_Export_Pnp_State`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `pnpdiag!PnpDiagExportSystemState`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!Local_CM_Export_Pnp_State`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `pnpdiag!PnpDiagExportSystemState`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Export_Pnp_StateW(const wchar_t* outputFile, void* callback, std::uint32_t filterFlags, std::uint64_t callbackContext, void* reserved, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputFile` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying output file. |
| 1 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `filterFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling filter flags behavior. |
| 3 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 4 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved ABI parameter (`void*`); ignored by the retired stub. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Export_Pnp_StateW(L"", nullptr, 0U, 0ULL, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Find_Range`

**Kind:** `Function` | **Ordinal:** `58` | **RVA:** `0x29300` | **CC:** `stdcall` | **x86 stack:** `40B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Find Range`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Find_Range(void* pullStart, std::uint64_t ullStart, std::uint32_t ulLength, std::uint64_t ullAlignment, std::uint64_t ullEnd, std::uintptr_t rlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pullStart` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving pull start on output. |
| 1 | `ullStart` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying start. |
| 2 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of length. |
| 3 | `ullAlignment` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying alignment. |
| 4 | `ullEnd` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying end. |
| 5 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 6 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Find_Range(nullptr, 0ULL, 0U, 0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_First_Range`

**Kind:** `Function` | **Ordinal:** `59` | **RVA:** `0x294F0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM First Range`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_First_Range(std::uintptr_t rlh, void* pullStart, void* pullEnd, std::uintptr_t* preElement, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 1 | `pullStart` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving pull start on output. |
| 2 | `pullEnd` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving pull end on output. |
| 3 | `preElement` | `std::uintptr_t*` | `out` | `8/4B` | Pointer (`std::uintptr_t*`) to caller-supplied storage receiving pre element on output. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uintptr_t preElementVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_First_Range(0ULL, nullptr, nullptr, &preElementVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Log_Conf`

**Kind:** `Function` | **Ordinal:** `60` | **RVA:** `0x27F80` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_log_conf)

The CM_Free_Log_Conf function removes a logical configuration and all associated resource descriptors from the local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateLogConfHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!WPP_SF_Sd`, `cfgmgr32!Local_CM_Free_Log_Conf`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Free_Log_Conf_Ex`, `setupapi!InstallDevice`, `setupapi!pSetupProcessLogConfigSection`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Log_Conf(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lcLogConfToBeFreed` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Add_Empty_Log_Conf CM_Add_Empty_Log_Conf_Ex CM_Get_First_Log_Conf CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf... |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_LOG_CONF`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Log_Conf(0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Log_Conf_Ex`

**Kind:** `Function` | **Ordinal:** `61` | **RVA:** `0x280C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_log_conf_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Free_Log_Conf instead.] The CM_Free_Log_Conf_Ex function removes a logical configuration and all associated resource descriptors from either a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Free_Log_Conf`
- **Callers (2 across corpus):** `setupapi!pSaveCustomResSettings`, `setupapi!pSaveDevResSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Log_Conf_Ex(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lcLogConfToBeFreed` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Add_Empty_Log_Conf CM_Add_Empty_Log_Conf_Ex CM_Get_First_Log_Conf CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf... |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `CR_INVALID_LOG_CONF`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Log_Conf_Ex(0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Log_Conf_Handle`

**Kind:** `Function` | **Ordinal:** `62` | **RVA:** `0x20150` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_log_conf_handle)

The CM_Free_Log_Conf_Handle function invalidates a logical configuration handle and frees its associated memory allocation.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Direct Callees:** `cfgmgr32!ValidateLogConfHandle`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (13 across corpus):** `devmgr!CResourceList::CreateSubtreeResourceList`, `devobj!DevObjRegisterDeviceInfo`, `devobj!pSetupDupDevCompare`, `etwrundown!sub_180003F24`, `msports!DetermineComNumberFromResources`, `msports!DetermineLptNumberFromResources`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Log_Conf_Handle(std::uintptr_t lcLogConf)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied logical configuration handle. This handle must have been previously obtained by calling one of the following functions: CM_Add_Empty_Log_Conf CM_Add_Empty_Log_Conf_Ex CM_Get_First_Log_Conf CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf... |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Log_Conf_Handle(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Range_List`

**Kind:** `Function` | **Ordinal:** `63` | **RVA:** `0x295F0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Free Range List`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!DeleteRange`, `cfgmgr32!CfgMgrEndSynchronizedAccess`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!DeleteRange`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrDestroySynchronizedAccess`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Range_List(std::uintptr_t rlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_RANGE_LIST`, `CR_INVALID_FLAG`, `CR_FAILURE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Range_List(0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Res_Des`

**Kind:** `Function` | **Ordinal:** `64` | **RVA:** `0x2A9B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_res_des)

The CM_Free_Res_Des function removes a resource descriptor from a logical configuration on the local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Free_Res_Des`, `cfgmgr32!CreateLogConfHandle`, `cfgmgr32!CreateResDesHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Free_Res_Des_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Caller-supplied location to receive a handle to the configuration's previous resource descriptor. This parameter can be NULL . For more information, see the following Remarks section. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the resource descriptor to be removed. This handle must have been previously obtained by calling one of the following functions: CM_Add_Res_Des CM_Add_Res_Des_Ex CM_Get_Next_Res_Des CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des... |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_RES_DES`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Res_Des(&prdResDesVal, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Res_Des_Ex`

**Kind:** `Function` | **Ordinal:** `65` | **RVA:** `0x2AB50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_res_des_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Free_Res_Des instead.] The CM_Free_Res_Des_Ex function removes a resource descriptor from a logical configuration on either a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Free_Res_Des`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Caller-supplied location to receive a handle to the configuration's previous resource descriptor. This parameter can be NULL . For more information, see the following Remarks section. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the resource descriptor to be removed. This handle must have been previously obtained by calling one of the following functions: CM_Add_Res_Des CM_Add_Res_Des_Ex CM_Get_Next_Res_Des CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des... |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `CR_INVALID_RES_DES`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Res_Des_Ex(&prdResDesVal, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Res_Des_Handle`

**Kind:** `Function` | **Ordinal:** `66` | **RVA:** `0x20CA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_res_des_handle)

The CM_Free_Res_Des_Handle function invalidates a resource description handle and frees its associated memory allocation.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (18 across corpus):** `devmgr!CResourceList::CreateSubtreeResourceList`, `devobj!DevObjRegisterDeviceInfo`, `devobj!pSetupDupDevCompare`, `etwrundown!sub_180003F24`, `msports!DetermineComNumberFromResources`, `msports!DetermineLptNumberFromResources`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Res_Des_Handle(std::uintptr_t rdResDes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied resource descriptor handle to be freed. This handle must have been previously obtained by calling one of the following functions: CM_Add_Res_Des CM_Add_Res_Des_Ex CM_Get_Next_Res_Des CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des CM_Modify_Res_Des_Ex |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Res_Des_Handle(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Free_Resource_Conflict_Handle`

**Kind:** `Function` | **Ordinal:** `67` | **RVA:** `0x2CA60` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_free_resource_conflict_handle)

The CM_Free_Resource_Conflict_Handle function invalidates a handle to a resource conflict list, and frees the handle's associated memory allocation.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateConfListHandle`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `cfgmgr32!CM_Detect_Resource_Conflict_Ex`, `msports!RegisterDetectedSerialPort`, `setupapi!UpdateEditResConflictList`, `setupapi!pShowConflicts`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Free_Resource_Conflict_Handle(std::uintptr_t clConflictList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clConflictList` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to be freed. This conflict list handle must have been previously obtained by calling CM_Query_Resource_Conflict_List . |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Free_Resource_Conflict_Handle(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Child`

**Kind:** `Function` | **Ordinal:** `68` | **RVA:** `0x7280` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_child)

The CM_Get_Child function is used to retrieve a device instance handle to the first child node of a specified device node ( devnode ) in the local machine's device tree .

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUpcaseUnicodeString`, `cfgmgr32!DevInstTableAddDevice`, `ntdll!RtlAllocateHeap`, `kernel32!DeviceIoControlImplementation`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (23 across corpus):** `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `cfgmgr32!CM_Get_Child_Ex`, `dafescl!PrintCore::FindIppUsbDevices`, `deskmon!sub_1800022A8`, `display!AdvancedSettingSheetHelper`, `dxdiagn!CDisplayDeviceEnum::IsMarkedDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Child(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the child node that this function retrieves. The retrieved handle is bound to the local machine. See the Remarks section. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Child(&pdnDevInstVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Child_Ex`

**Kind:** `Function` | **Ordinal:** `69` | **RVA:** `0x22510` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_child_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Child instead.] The CM_Get_Child_Ex function is used to retrieve a device instance handle to the first child node of a specified device node ( devnode ) in a local or a remote machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Child`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `devmgr!CMachine::CreateDeviceTree`, `devmgr!CMachine::CreateDevices`, `hotplug!sub_1800030B0`, `hotplug!sub_180006AE4`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Child_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the child node that this function retrieves. The retrieved handle is bound to the machine handle supplied by hMachine . See the Remarks section. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Child_Ex(&pdnDevInstVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Key_NameA`

**Kind:** `Function` | **Ordinal:** `70` | **RVA:** `0x2B1C0` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Class_Key_Name_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Key Name Ex A`; delegates to `cfgmgr32!CM_Get_Class_Key_NameW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Class_Key_NameA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_Key_Name_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Key_NameA(void* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszKeyName` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for key name. |
| 2 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
char pszKeyNameBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Key_NameA(nullptr, pszKeyNameBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Key_NameW`

**Kind:** `Function` | **Ordinal:** `71` | **RVA:** `0x2B1E0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Key Name W`; delegates to `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Class_Key_Name_ExA`, `cfgmgr32!CM_Get_Class_Key_Name_ExW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Class_Key_Name_ExA`, `cfgmgr32!CM_Get_Class_Key_Name_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Key_NameW(void* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszKeyName` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for key name. |
| 2 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t pszKeyNameBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Key_NameW(nullptr, pszKeyNameBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Key_Name_ExA`

**Kind:** `Function` | **Ordinal:** `72` | **RVA:** `0x2B280` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Key Name Ex A`; delegates to `cfgmgr32!CM_Get_Class_Key_NameW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Class_Key_NameA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_Key_NameW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Class_Key_NameA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Key_Name_ExA(void* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszKeyName` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for key name. |
| 2 | `pulLength` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
char pszKeyNameBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Key_Name_ExA(nullptr, pszKeyNameBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Key_Name_ExW`

**Kind:** `Function` | **Ordinal:** `73` | **RVA:** `0x2B320` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Key Name Ex W`; delegates to `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Class_Key_Name_ExA`, `cfgmgr32!CM_Get_Class_Key_Name_ExW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Class_Key_Name_ExA`, `cfgmgr32!CM_Get_Class_Key_Name_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Key_Name_ExW(void* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszKeyName` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for key name. |
| 2 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t pszKeyNameBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Key_Name_ExW(nullptr, pszKeyNameBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_NameA`

**Kind:** `Function` | **Ordinal:** `74` | **RVA:** `0x2B330` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Class_Name_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Name Ex A`; delegates to `cfgmgr32!CM_Get_Class_Name_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Class_NameA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_Name_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_NameA(void* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
char bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_NameA(nullptr, bufferBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_NameW`

**Kind:** `Function` | **Ordinal:** `75` | **RVA:** `0x1E1D0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Name W`; delegates to `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Get_Class_Property`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Class_Name_ExW`, `drvsetup!QueryDeviceRestartRequirements`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Get_Class_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Class_Name_ExW`, `drvsetup!QueryDeviceRestartRequirements`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_NameW(void* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_NameW(nullptr, bufferBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Name_ExA`

**Kind:** `Function` | **Ordinal:** `76` | **RVA:** `0x2B350` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Name Ex A`; delegates to `cfgmgr32!CM_Get_Class_Name_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Class_NameA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_Name_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Class_NameA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Name_ExA(void* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
char bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Name_ExA(nullptr, bufferBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Name_ExW`

**Kind:** `Function` | **Ordinal:** `77` | **RVA:** `0x1E190` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Class_NameW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Name W`; delegates to `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Get_Class_Property`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Class_Name_ExW`, `drvsetup!QueryDeviceRestartRequirements`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_NameW`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Class_Name_ExA`, `devobj!DevObjClassGuidsFromName`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Name_ExW(void* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 2 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`
```cpp
wchar_t bufferBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Name_ExW(nullptr, bufferBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_PropertyW`

**Kind:** `Function` | **Ordinal:** `78` | **RVA:** `0x1E340` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_class_propertyw)

The CM_Get_Class_Property function retrieves a device property that is set for a device interface class or device setup class .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Get_Class_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (5 across corpus):** `cfgmgr32!CM_Get_Class_Property_ExW`, `drvsetup!GetDriverClassRebootRequired`, `msports!ReclaimUnusedDevicePorts`, `newdev!InstallSelectedDeviceDriver`, `setupapi!SpSignVerifyInfFile`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_PropertyW(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to retrieve a device property that is set for the device class. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device property key of the requested device class property. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device class property, where the property-data-type identifier is the bitwise OR between a base-data-type identifier and, if the base data type is... |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | Pointer to a buffer that receives the requested device class property. CM_Get_Class_Property retrieves the requested property value only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If the PropertyBuffer parameter is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_PropertyW(nullptr, nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Property_ExW`

**Kind:** `Function` | **Ordinal:** `79` | **RVA:** `0x1E2F0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_class_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Class_Property instead.] The CM_Get_Class_Property_ExW function retrieves a device property that is set for a device interface class or device setup class .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_PropertyW`
- **Callers (6 across corpus):** `devobj!DevObjGetClassDevs`, `devobj!GetDeviceInterfaceDetails`, `devobj!_DevObjGetClassProperty`, `setupapi!QueryMultiSzClassPropToArray`, `setupapi!pSetupProcessAddRegLine`, `setupapi!pSetupProcessBitRegLine`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Property_ExW(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to retrieve a device property that is set for the device class. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device property key of the requested device class property. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device class property, where the property-data-type identifier is the bitwise OR between a base-data-type identifier and, if the base data type is... |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | Pointer to a buffer that receives the requested device class property. CM_Get_Class_Property_ExW retrieves the requested property value only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If the PropertyBuffer parameter is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |
| 6 | `hMachine` | `void*` | `in` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Property_ExW(nullptr, nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Property_Keys`

**Kind:** `Function` | **Ordinal:** `80` | **RVA:** `0x2D3F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_class_property_keys)

The CM_Get_Class_Property_Keys function retrieves an array of the device property keys that represent the device properties that are set for a device interface class or device setup class .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Get_Class_Property_Keys`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Class_Property_Keys_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Property_Keys(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to retrieve the property keys for. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device class. The pointer is optional and can be NULL. |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property key flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Property_Keys(nullptr, nullptr, &propertyKeyCountVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Property_Keys_Ex`

**Kind:** `Function` | **Ordinal:** `81` | **RVA:** `0x2D4C0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_class_property_keys_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Class_Property_Keys instead.] The CM_Get_Class_Property_Keys_Ex function retrieves an array of the device property keys that represent the device properties that are set for a device interface class or device setup class .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Class_Property_Keys`
- **Callers (1 across corpus):** `devobj!_DevObjGetClassPropertyKeys`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Property_Keys_Ex(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to retrieve the property keys for. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device class. The pointer is optional and can be NULL. |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property key flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Property_Keys_Ex(nullptr, nullptr, &propertyKeyCountVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Registry_PropertyA`

**Kind:** `Function` | **Ordinal:** `82` | **RVA:** `0x2B400` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Class Registry Property A`; delegates to `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CM_Get_Class_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CM_Get_Class_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Registry_PropertyA(void* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `ERROR_INVALID_HANDLE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Registry_PropertyA(nullptr, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Class_Registry_PropertyW`

**Kind:** `Function` | **Ordinal:** `83` | **RVA:** `0x2B5A0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_class_registry_propertyw)

The CM_Get_Class_Registry_Property function retrieves a device setup class property .

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!CM_Get_Class_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CfgMgrConvertSDToText`, `cfgmgr32!StringCchLengthW`, `ntdll!memmove`, `cfgmgr32!CfgMgrExceptionHandler`, `ntdll!RtlFreeHeap`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `cfgmgr32!CM_Get_Class_Registry_PropertyA`, `cfgmgr32!CM_Get_Class_Registry_PropertyW`, `devobj!_DevObjGetClassRegistryProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Class_Registry_PropertyW(void* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | A pointer to the GUID that represents the device setup class for which to retrieve a property. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | A value of type ULONG that identifies the property to be retrieved. This value must be one of the following CM_CRP_ Xxx values that are defined in Cfgmgr32.h : CM_CRP_UPPERFILTERS Represents a REG_MULTI_SZ-type list of strings, where each string contains the... |
| 2 | `pulRegDataType` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable of type ULONG that receives the REG_ Xxx constant that represents the data type of the requested property. |
| 3 | `buffer` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the requested property data. For more information about this parameter and the buffer-size parameter pulLength , see the following Remarks section. |
| 4 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to variable of type ULONG whose value, on input, is the size, in bytes, of the buffer that is supplied by Buffer . On return, CM_Get_Class_Registry_Property sets this variable to the size, in bytes, of the requested property. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use only. Must be set to zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | A handle to a remote machine from which to retrieve the specified device class property. This parameter is optional, and, if it is set to NULL , the property is retrieved from the local machine. |

- **Returns:** If the operation succeeds, CM_Get_Class_Registry_Property returns CR_SUCCESS. Otherwise, the function returns one of the other CR_ Xxx status codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_INVALID_PROPERTY`, `ERROR_INVALID_HANDLE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Class_Registry_PropertyW(nullptr, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Depth`

**Kind:** `Function` | **Ordinal:** `84` | **RVA:** `0x21900` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_depth)

The CM_Get_Depth function is used to obtain the depth of a specified device node ( devnode ) within the local machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Depth`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Depth_Ex`, `umpnpmgr!QueueServerInstallEntry`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Depth(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulDepth` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive a depth value, where zero represents the device tree's root node, one represents the root node's children, and so on. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::uint32_t pulDepthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Depth(&pulDepthVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Depth_Ex`

**Kind:** `Function` | **Ordinal:** `85` | **RVA:** `0x26F10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_depth_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Depth instead.] The CM_Get_Depth_Ex function is used to obtain the depth of a specified device node ( devnode ) within a local or a remote machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Depth`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Depth_Ex(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulDepth` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive a depth value, where zero represents the device tree's root node, one represents the root node's children, and so on. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
std::uint32_t pulDepthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Depth_Ex(&pulDepthVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Custom_PropertyA`

**Kind:** `Function` | **Ordinal:** `86` | **RVA:** `0x2B8E0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_DevNode_Custom_Property_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Custom Property Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_DevNode_Custom_PropertyA`, `setupapi!_SetupDiGetCustomDeviceProperty`).

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Custom_Property_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Custom_PropertyA(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszCustomPropertyName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying custom property name. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Custom_PropertyA(0U, "", &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Custom_PropertyW`

**Kind:** `Function` | **Ordinal:** `87` | **RVA:** `0x9820` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Custom Property W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Custom_Property`; invoked by `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`, `fsutilext!CheckSonyMSWorker`, `shsvcs!PnPHelper::CPnPDeviceProperties::GetPropertyDataSize`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Custom_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (7 across corpus):** `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`, `fsutilext!CheckSonyMSWorker`, `shsvcs!PnPHelper::CPnPDeviceProperties::GetPropertyDataSize`, `shsvcs!PnPHelper::CPnPDeviceProperties::GetString`, `shsvcs!PnPHelper::_GetPnPCustomPropertyData`, `shsvcs!Storage::CVolume::_InitHWDeviceInst`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Custom_PropertyW(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszCustomPropertyName` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying custom property name. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul reg data type on output. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Custom_PropertyW(0U, L"", &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Custom_Property_ExA`

**Kind:** `Function` | **Ordinal:** `88` | **RVA:** `0x2B910` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Custom Property Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_DevNode_Custom_PropertyA`, `setupapi!_SetupDiGetCustomDeviceProperty`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`, `ntdll!RtlFreeHeap`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!memmove`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_DevNode_Custom_PropertyA`, `setupapi!_SetupDiGetCustomDeviceProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Custom_Property_ExA(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszCustomPropertyName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying custom property name. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul reg data type on output. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `inout, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Custom_Property_ExA(0U, "", &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`

**Kind:** `Function` | **Ordinal:** `89` | **RVA:** `0x22D90` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_DevNode_Custom_PropertyW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Custom Property W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Custom_Property`; invoked by `cfgmgr32!CM_Get_DevNode_Custom_Property_ExW`, `fsutilext!CheckSonyMSWorker`, `shsvcs!PnPHelper::CPnPDeviceProperties::GetPropertyDataSize`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Custom_PropertyW`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_DevNode_Custom_Property_ExA`, `setupapi!_SetupDiGetCustomDeviceProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Custom_Property_ExW(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pszCustomPropertyName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying custom property name. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Custom_Property_ExW(0U, L"", &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_PropertyW`

**Kind:** `Function` | **Ordinal:** `90` | **RVA:** `0x7110` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_propertyw)

The CM_Get_DevNode_Property function retrieves a device instance property.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (113 across corpus):** `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `cfgmgr32!CM_Get_DevNode_Property_ExW`, `dafescl!PrintCore::FindIppUsbDevices`, `dafescl!PrintCore::PrinterPathFromDevInst`, `devenum!sub_18000A450`, `devenum!sub_18000ACA8`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_PropertyW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device property key of the requested device instance property. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device instance property, where the property-data-type identifier is the bitwise OR between a base-data-type identifier and, if the base-data type is... |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | Pointer to a buffer that receives the requested device instance property. CM_Get_DevNode_Property retrieves the requested property only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_PropertyW(0U, nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Property_ExW`

**Kind:** `Function` | **Ordinal:** `91` | **RVA:** `0x70C0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_DevNode_Property instead.] The CM_Get_DevNode_Property_ExW function retrieves a device instance property.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_PropertyW`
- **Callers (18 across corpus):** `devobj!CheckIfDevStarted`, `devobj!DevObjGetDeviceProperty`, `devobj!DevObjRestartDevices`, `devobj!GetDevInstConfigFlags`, `devobj!GetDevInstHwConfig`, `devobj!LogDependencies`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Property_ExW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device property key of the requested device instance property. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device instance property, where the property-data-type identifier is the bitwise OR between a base-data-type identifier and, if the base-data type is... |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | Pointer to a buffer that receives the requested device instance property. CM_Get_DevNode_Property_ExW retrieves the requested property only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Property_ExW(0U, nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Property_Keys`

**Kind:** `Function` | **Ordinal:** `92` | **RVA:** `0x21E60` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_property_keys)

The CM_Get_DevNode_Property_Keys function retrieves an array of the device property keys that represent the device properties that are set for a device instance.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Property_Keys`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_DevNode_Property_Keys_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Property_Keys(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device instance. The pointer is optional and can be NULL. |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Property_Keys(0U, nullptr, &propertyKeyCountVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Property_Keys_Ex`

**Kind:** `Function` | **Ordinal:** `93` | **RVA:** `0x21E20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_property_keys_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_DevNode_Property_Keys instead.] The CM_Get_DevNode_Property_Keys_Ex function retrieves an array of the device property keys that represent the device properties that are set for a device instance.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Property_Keys`
- **Callers (1 across corpus):** `devobj!_DevObjGetDevicePropertyKeys`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Property_Keys_Ex(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device instance. The pointer is optional and can be NULL. |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Property_Keys_Ex(0U, nullptr, &propertyKeyCountVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Registry_PropertyA`

**Kind:** `Function` | **Ordinal:** `94` | **RVA:** `0x173D0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_DevNode_Registry_Property_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Registry Property Ex A`; delegates to `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CM_Get_DevNode_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_DevNode_Registry_PropertyA`).

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Registry_Property_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Registry_PropertyA(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Registry_PropertyA(0U, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Registry_PropertyW`

**Kind:** `Function` | **Ordinal:** `95` | **RVA:** `0x7EB0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_registry_propertyw)

The CM_Get_DevNode_Registry_Property function retrieves a specified device property from the registry.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Registry_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (35 across corpus):** `cfgmgr32!CM_Get_DevNode_Registry_Property_ExA`, `cfgmgr32!CM_Get_DevNode_Registry_Property_ExW`, `clipsvc!sub_1800B48C8`, `deskmon!sub_1800022A8`, `devicesetupmanager!sub_1800407E4`, `drvsetup!DevUtilsGetConfigFlags`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Registry_PropertyW(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | A caller-supplied device instance handle that is bound to the local machine. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | A CM_DRP_-prefixed constant value that identifies the device property to be obtained from the registry. These constants are defined in Cfgmgr32.h . |
| 2 | `pulRegDataType` | `std::uint32_t*` | `out, opt` | `8/4B` | Optional, can be NULL . A pointer to a location that receives the registry data type, specified as a REG_-prefixed constant defined in Winnt.h . |
| 3 | `buffer` | `void*` | `out, opt` | `8/4B` | Optional, can be NULL . A pointer to a caller-supplied buffer that receives the requested device property. If this value is NULL , the function supplies only the length of the requested data in the address pointed to by pulLength . |
| 4 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a ULONG variable into which the function stores the length, in bytes, of the requested device property. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_PROPERTY`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Registry_PropertyW(0U, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Registry_Property_ExA`

**Kind:** `Function` | **Ordinal:** `96` | **RVA:** `0x17400` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Dev Node Registry Property Ex A`; delegates to `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CM_Get_DevNode_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_DevNode_Registry_PropertyA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CM_Get_DevNode_Registry_PropertyW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`, `cfgmgr32!CM_Get_DevNode_Registry_Property_ExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_DevNode_Registry_PropertyA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Registry_Property_ExA(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Registry_Property_ExA(0U, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Registry_Property_ExW`

**Kind:** `Function` | **Ordinal:** `97` | **RVA:** `0x6830` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_DevNode_Registry_PropertyW` (the CM_Get_DevNode_Registry_Property function retrieves a specified device property from the registry).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Registry_PropertyW`
- **Callers (18 across corpus):** `cfgmgr32!CM_Get_DevNode_Registry_Property_ExA`, `cfgmgr32!CM_Get_Resource_Conflict_DetailsW`, `devmgr!GetLocationInformation`, `devobj!_DevObjGetDeviceRegistryProperty`, `fsutilext!DeviceInstIsRemovableWorker`, `hotplug!sub_18000284C`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Registry_Property_ExW(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `pulRegDataType` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reg data type storage. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_PROPERTY`
```cpp
std::uint32_t pulRegDataTypeVal{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Registry_Property_ExW(0U, 0U, &pulRegDataTypeVal, nullptr, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Status`

**Kind:** `Function` | **Ordinal:** `98` | **RVA:** `0x9260` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_status)

The CM_Get_DevNode_Status function obtains the status of a device instance from its device node ( devnode ) in the local machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_DevNode_Status`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (66 across corpus):** `acmigration!ReinstallDevice`, `cfgmgr32!CM_Get_DevNode_Status_Ex`, `clipsvc!sub_1800B48C8`, `deviceupdateagent!EnumMatchingDevices`, `devobj!CheckIfDevNeedsReboot`, `devobj!DevObjRestartDevices`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Status(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulStatus` | `std::uint32_t*` | `out` | `8/4B` | Address of a location to receive status bit flags. The function can set any combination of the DN_- prefixed bit flags defined in Cfg.h . |
| 1 | `pulProblemNumber` | `std::uint32_t*` | `out` | `8/4B` | Address of a location to receive one of the CM_PROB_ -prefixed problem values defined in Cfg.h . Used only if DN_HAS_PROBLEM is set in pulStatus . |
| 2 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::uint32_t pulStatusVal{};
std::uint32_t pulProblemNumberVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Status(&pulStatusVal, &pulProblemNumberVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_DevNode_Status_Ex`

**Kind:** `Function` | **Ordinal:** `99` | **RVA:** `0x9490` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_devnode_status_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_DevNode_Status instead.] The CM_Get_DevNode_Status_Ex function obtains the status of a device instance from its device node ( devnode ) on a local or a remote machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_DevNode_Status`
- **Callers (40 across corpus):** `devmgr!CClass::AddDevice`, `devmgr!CMachine::CmGetStatus`, `devmgr!CMachine::CreateDevices`, `devmgr!CMachine::CreateDrivers`, `devmgr!CDeviceGeneralPage::DestroyCallback`, `devmgr!CResultView::DisplaySubtree`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_DevNode_Status_Ex(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulStatus` | `std::uint32_t*` | `out` | `8/4B` | Address of a location to receive status bit flags. The function can set any combination of the DN_-prefixed bit flags defined in Cfg.h . |
| 1 | `pulProblemNumber` | `std::uint32_t*` | `out` | `8/4B` | Address of a location to receive one of the CM_PROB_-prefixed problem values defined in Cfg.h . Used only if DN_HAS_PROBLEM is set in pulStatus . |
| 2 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
std::uint32_t pulStatusVal{};
std::uint32_t pulProblemNumberVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_DevNode_Status_Ex(&pulStatusVal, &pulProblemNumberVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_IDA`

**Kind:** `Function` | **Ordinal:** `100` | **RVA:** `0x6880` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device IDA`; delegates to `cfgmgr32!CM_Get_Device_ID_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_IDA(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `buffer` | `char*` | `inout, opt` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_FAILURE`, `CR_SUCCESS`, `CR_BUFFER_SMALL`, `ERROR_ARITHMETIC_OVERFLOW`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_IDA(0U, bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_IDW`

**Kind:** `Function` | **Ordinal:** `101` | **RVA:** `0x21000` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_idw)

The CM_Get_Device_ID function retrieves the device instance ID for a specified device instance on the local machine.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_ExW`
- **Callers (61 across corpus):** `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `certprop!I_ScPnPCreateNewListNode`, `certprop!ScPnPSmartCardDeviceArrival`, `clipsvc!sub_1800B48C8`, `deskmon!sub_1800022A8`, `devobj!CheckIfDevNeedsReboot`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_IDW(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive a device instance ID string. The required buffer size can be obtained by calling CM_Get_Device_ID_Size , then incrementing the received value to allow room for the string's terminating NULL . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length, in characters, of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_BUFFER_SMALL`, `ERROR_ARITHMETIC_OVERFLOW`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_FAILURE`
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_IDW(0U, bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_ExA`

**Kind:** `Function` | **Ordinal:** `102` | **RVA:** `0x6950` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device ID Ex A`; delegates to `cfgmgr32!CM_Get_Device_ID_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_ExA(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `buffer` | `char*` | `inout, opt` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_FAILURE`, `CR_SUCCESS`, `CR_BUFFER_SMALL`, `ERROR_ARITHMETIC_OVERFLOW`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_ExA(0U, bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_ExW`

**Kind:** `Function` | **Ordinal:** `103` | **RVA:** `0x6A20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_ID instead.] The CM_Get_Device_ID_Ex function retrieves the device instance ID for a specified device instance on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `ntdll!memmove`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (19 across corpus):** `cfgmgr32!CM_Get_Device_IDA`, `cfgmgr32!CM_Get_Device_IDW`, `cfgmgr32!CM_Get_Device_ID_ExA`, `devmgr!CDevice::CDevice`, `devmgr!CMachine::CmGetDeviceIDString`, `devmgr!CMachine::CmGetHwProfileFlags`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_ExW(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive a device instance ID string. The required buffer size can be obtained by calling CM_Get_Device_ID_Size_Ex , then incrementing the received value to allow room for the string's terminating NULL . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length, in characters, of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_BUFFER_SMALL`, `ERROR_ARITHMETIC_OVERFLOW`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_FAILURE`
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_ExW(0U, bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_ListA`

**Kind:** `Function` | **Ordinal:** `104` | **RVA:** `0x23600` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_lista)

The CM_Get_Device_ID_List function retrieves a list of device instance IDs for the local computer's device instances .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_ListA(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszFilter` | `const char*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string that is either set to a subset of the computer's device instance identifiers (IDs), or to NULL . See the following description of ulFlags . |
| 1 | `buffer` | `char*` | `out` | `8/4B` | Address of a buffer to receive a set of NULL-terminated device instance identifier strings. The end of the set is terminated by an extra NULL . The required buffer size should be obtained by calling CM_Get_Device_ID_List_Size . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length, in characters, of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | One of the following caller-supplied bit flags that specifies search filters: CM_GETIDLIST_FILTER_BUSRELATIONS If this flag is set, pszFilter must specify a device instance identifier. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_ListA("", bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_ListW`

**Kind:** `Function` | **Ordinal:** `105` | **RVA:** `0x1FA90` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_listw)

The CM_Get_Device_ID_List function retrieves a list of device instance IDs for the local computer's device instances .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Internal`
- **Callers (23 across corpus):** `deviceupdateagent!PopulateDeviceList`, `difxapi!CMachine::GetDevNodesUsingDrivers`, `flightsettings!FlightDriverClientAPI::GetFlightIds`, `ism!PnpApiWrapper::Adapters::GetDeviceInstanceList`, `mdminst!sub_18000E780`, `mprddm!sub_18006E4DC`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_ListW(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszFilter` | `const wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string that is either set to a subset of the computer's device instance identifiers (IDs), or to NULL . See the following description of ulFlags . |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive a set of NULL-terminated device instance identifier strings. The end of the set is terminated by an extra NULL . The required buffer size should be obtained by calling CM_Get_Device_ID_List_Size . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length, in characters, of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | One of the following caller-supplied bit flags that specifies search filters: CM_GETIDLIST_FILTER_BUSRELATIONS If this flag is set, pszFilter must specify a device instance identifier. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_ListW(L"", bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_ExA`

**Kind:** `Function` | **Ordinal:** `106` | **RVA:** `0x23620` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device ID List Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_ID_ListA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_Device_ID_List_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_ID_ListA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_ExA(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszFilter` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying filter. |
| 1 | `buffer` | `char*` | `inout, opt` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_SUCCESS`, `CR_INVALID_POINTER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_ExA("", bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_ExW`

**Kind:** `Function` | **Ordinal:** `107` | **RVA:** `0x1FAB0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_list_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_ID_List instead.] The CM_Get_Device_ID_List_Ex function retrieves a list of device instance IDs for the device instances on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Internal`
- **Callers (5 across corpus):** `cfgmgr32!CM_Get_Device_ID_List_ExA`, `devobj!DevObjGetClassDevs`, `devobj!DevObjRegisterDeviceInfo`, `devobj!RetrieveAllDevNodesSharingDriversWithDevice`, `hotplug!sub_1800037F4`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_ExW(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszFilter` | `const wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string specifying a subset of the machine's device instance identifiers, or NULL . See the following description of ulFlags . |
| 1 | `buffer` | `wchar_t*` | `out` | `8/4B` | Address of a buffer to receive a set of NULL-terminated device instance identifier strings. The end of the set is terminated by an extra NULL . The required buffer size should be obtained by calling CM_Get_Device_ID_List_Size_Ex . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length, in characters, of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in, opt` | `4/4B` | One of the optional, caller-supplied bit flags that specify search filters. If no flags are specified, the function supplies all instance identifiers for all device instances. For a list of bit flags, see the ulFlags description for CM_Get_Device_ID_List . |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_ExW(L"", bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_SizeA`

**Kind:** `Function` | **Ordinal:** `108` | **RVA:** `0x23960` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_list_sizea)

The CM_Get_Device_ID_List_Size function retrieves the buffer size required to hold a list of device instance IDs for the local machine's device instances .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Size_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_SizeA(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Receives a value representing the required buffer size, in characters. |
| 1 | `pszFilter` | `const char*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string specifying a subset of the machine's device instance identifiers, or NULL . See the following description of ulFlags . |
| 2 | `ulFlags` | `std::uint32_t` | `in, opt` | `4/4B` | One of the optional, caller-supplied bit flags that specify search filters. If no flags are specified, the function supplies the buffer size required to hold all instance identifiers for all device instances. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_DATA`, `CR_INVALID_POINTER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_SizeA(&pulLenVal, "", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_SizeW`

**Kind:** `Function` | **Ordinal:** `109` | **RVA:** `0x22290` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_list_sizew)

The CM_Get_Device_ID_List_Size function retrieves the buffer size required to hold a list of device instance IDs for the local machine's device instances .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Size_Internal`
- **Callers (23 across corpus):** `deviceupdateagent!PopulateDeviceList`, `difxapi!CMachine::GetDevNodesUsingDrivers`, `flightsettings!FlightDriverClientAPI::GetFlightIds`, `ism!PnpApiWrapper::Adapters::GetDeviceInstanceListSize`, `mdminst!sub_18000E780`, `mprddm!sub_18006E4DC`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_SizeW(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Receives a value representing the required buffer size, in characters. |
| 1 | `pszFilter` | `const wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string specifying a subset of the machine's device instance identifiers, or NULL . See the following description of ulFlags . |
| 2 | `ulFlags` | `std::uint32_t` | `in, opt` | `4/4B` | One of the optional, caller-supplied bit flags that specify search filters. If no flags are specified, the function supplies the buffer size required to hold all instance identifiers for all device instances. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_SizeW(&pulLenVal, L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_Size_ExA`

**Kind:** `Function` | **Ordinal:** `110` | **RVA:** `0x2740` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device ID List Size Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_ID_List_Size_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_ID_List_SizeA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_ID_List_Size_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_ID_List_SizeA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_Size_ExA(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul len storage. |
| 1 | `pszFilter` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying filter. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DATA`, `CR_SUCCESS`, `CR_INVALID_POINTER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_Size_ExA(&pulLenVal, "", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_List_Size_ExW`

**Kind:** `Function` | **Ordinal:** `111` | **RVA:** `0x2D50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_list_size_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_ID_List_Size instead.] The CM_Get_Device_ID_List_Size_Ex function retrieves the buffer size required to hold a list of device instance IDs for a local or a remote machine's device instances .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_List_Size_Internal`
- **Callers (5 across corpus):** `cfgmgr32!CM_Get_Device_ID_List_Size_ExA`, `devobj!DevObjGetClassDevs`, `devobj!DevObjRegisterDeviceInfo`, `devobj!RetrieveAllDevNodesSharingDriversWithDevice`, `hotplug!sub_1800037F4`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_List_Size_ExW(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Receives a value representing the required buffer size, in characters. |
| 1 | `pszFilter` | `const wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a character string specifying a subset of the machine's device instance identifiers, or NULL . See the following description of ulFlags . |
| 2 | `ulFlags` | `std::uint32_t` | `in, opt` | `4/4B` | One of the optional, caller-supplied bit flags that specify search filters. If no flags are specified, the function supplies the buffer size required to hold all instance identifiers for all device instances. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_List_Size_ExW(&pulLenVal, L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_Size`

**Kind:** `Function` | **Ordinal:** `112` | **RVA:** `0x222A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_size)

The CM_Get_Device_ID_Size function retrieves the buffer size required to hold a device instance ID for a device instance on the local machine.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_ID_Size_Ex`
- **Callers (11 across corpus):** `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `certprop!I_ScPnPCreateNewListNode`, `certprop!ScPnPSmartCardDeviceArrival`, `display!CRegistrySettings::InitDeviceInstanceID`, `iscsicpl!MPIODevicesRefresh`, `iscsium!DiscpGetPnpDeviceId`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_Size(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Receives a value representing the required buffer size, in characters. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_FAILURE`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_Size(&pulLenVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_ID_Size_Ex`

**Kind:** `Function` | **Ordinal:** `113` | **RVA:** `0x94D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_id_size_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_ID_Size instead.] The CM_Get_Device_ID_Size_Ex function retrieves the buffer size required to hold a device instance ID for a device instance on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Device_ID_Size`, `devobj!DevObjGetDeviceInstanceId`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_ID_Size_Ex(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Receives a value representing the required buffer size, in characters. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_FAILURE`
```cpp
std::uint32_t pulLenVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_ID_Size_Ex(&pulLenVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_AliasA`

**Kind:** `Function` | **Ordinal:** `114` | **RVA:** `0x2BBE0` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Device_Interface_Alias_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device Interface Alias Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_Interface_Alias_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_Interface_AliasA`).

- **Internal Behavior / Modes:** Straight-line execution (~18 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_Alias_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_AliasA(const char* pszDeviceInterface, void* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying device interface. |
| 1 | `aliasInterfaceGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing alias interface guid storage. |
| 2 | `pszAliasDeviceInterface` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for alias device interface. |
| 3 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_OUT_OF_MEMORY`, `CR_BUFFER_SMALL`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszAliasDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_AliasA("", nullptr, pszAliasDeviceInterfaceBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_AliasW`

**Kind:** `Function` | **Ordinal:** `115` | **RVA:** `0x4640` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_aliasw)

The CM_Get_Device_Interface_Alias function returns the alias of the specified device interface instance, if the alias exists.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Get_Device_Interface_Alias`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (27 across corpus):** `cfgmgr32!CM_Get_Device_Interface_Alias_ExW`, `devenum!__acrt_get_current_directory_narrow_acp_or_utf8<...>`, `devenum!sub_18000ACA8`, `dxdiagn!GetVideoCaptureInfo`, `frameserver!FSGetAliasDeviceName2`, `frameserver!FSGetUniqueSymbolicName`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_AliasW(const wchar_t* pszDeviceInterface, void* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to the name of the device interface instance for which to retrieve an alias. The caller typically received this string from a call to CM_Get_Device_Interface_List , or in a PnP notification structure. |
| 1 | `aliasInterfaceGuid` | `void*` | `in` | `8/4B` | Pointer to a GUID specifying the interface class of the alias to retrieve. |
| 2 | `pszAliasDeviceInterface` | `wchar_t*` | `out` | `8/4B` | Specifies a pointer to a buffer, that upon successful return, points to a string containing the name of the alias. The caller must free this string when it is no longer needed. A buffer is required. Otherwise, the call will fail. |
| 3 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Supplies the count of characters in pszAliasDeviceInterface and receives the number of characters required to hold the alias device interface. On input, this parameter must be greater than 0. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Do not use. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_OUT_OF_MEMORY`, `CR_BUFFER_SMALL`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
wchar_t pszAliasDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_AliasW(L"", nullptr, pszAliasDeviceInterfaceBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_Alias_ExA`

**Kind:** `Function` | **Ordinal:** `116` | **RVA:** `0x2BC10` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device Interface Alias Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_Interface_Alias_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_Interface_AliasA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_Interface_Alias_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_Interface_AliasA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_Alias_ExA(const char* pszDeviceInterface, void* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying device interface. |
| 1 | `aliasInterfaceGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing alias interface guid storage. |
| 2 | `pszAliasDeviceInterface` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for alias device interface. |
| 3 | `pulLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_OUT_OF_MEMORY`, `CR_BUFFER_SMALL`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszAliasDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_Alias_ExA("", nullptr, pszAliasDeviceInterfaceBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_Alias_ExW`

**Kind:** `Function` | **Ordinal:** `117` | **RVA:** `0x4600` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Device_Interface_AliasW` (the CM_Get_Device_Interface_Alias function returns the alias of the specified device interface instance, if the alias exists).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_AliasW`
- **Callers (2 across corpus):** `cfgmgr32!CM_Get_Device_Interface_Alias_ExA`, `devobj!DevObjGetDeviceInterfaceAlias`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_Alias_ExW(const wchar_t* pszDeviceInterface, void* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying device interface. |
| 1 | `aliasInterfaceGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing alias interface guid storage. |
| 2 | `pszAliasDeviceInterface` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for alias device interface. |
| 3 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_OUT_OF_MEMORY`, `CR_BUFFER_SMALL`, `CR_INVALID_FLAG`
```cpp
wchar_t pszAliasDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_Alias_ExW(L"", nullptr, pszAliasDeviceInterfaceBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_ListA`

**Kind:** `Function` | **Ordinal:** `118` | **RVA:** `0x2BDA0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_lista)

The CM_Get_Device_Interface_List function retrieves a list of device interface instances that belong to a specified device interface class .

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_List_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_ListA(void* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Supplies a GUID that identifies a device interface class. |
| 1 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | Caller-supplied pointer to a NULL-terminated string that represents a device instance ID . |
| 2 | `buffer` | `char*` | `out` | `8/4B` | Caller-supplied pointer to a buffer that receives multiple, NULL-terminated Unicode strings, each representing the symbolic link name of an interface instance. |
| 3 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied value that specifies the length, in characters, of the buffer pointed to by Buffer . Call CM_Get_Device_Interface_List_Size to determine the required buffer size. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Contains one of the following caller-supplied flags: CM_GET_DEVICE_INTERFACE_LIST_ALL_DEVICES The function provides a list containing device interfaces associated with all devices that match the specified GUID and device instance ID, if any. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the error codes with the CR_ prefix as defined in Cfgmgr32.h . The following table includes some of the more common error codes that this function might return.
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pDeviceIDBuf[64]{};
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_ListA(nullptr, pDeviceIDBuf, bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_ListW`

**Kind:** `Function` | **Ordinal:** `119` | **RVA:** `0x55E0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_listw)

The CM_Get_Device_Interface_List function retrieves a list of device interface instances that belong to a specified device interface class .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Get_Device_Interface_List`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (106 across corpus):** `apx01000!Apx::ApfHelper::EnumerateExistingInterfaces`, `audioses!HWNInitialize`, `cfgmgr32!CM_Get_Device_Interface_List_ExW`, `dafescl!PrintCore::FindIppUsbDevices`, `dafescl!IsGuidDevicePresent`, `dbgeng!KdNetConnection::RestartKdNetUsbController`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_ListW(void* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Supplies a GUID that identifies a device interface class. |
| 1 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a NULL-terminated string that represents a device instance ID . |
| 2 | `buffer` | `wchar_t*` | `out` | `8/4B` | Caller-supplied pointer to a buffer that receives multiple, NULL-terminated Unicode strings, each representing the symbolic link name of an interface instance. |
| 3 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied value that specifies the length, in characters, of the buffer pointed to by Buffer . Call CM_Get_Device_Interface_List_Size to determine the required buffer size. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Contains one of the following caller-supplied flags: CM_GET_DEVICE_INTERFACE_LIST_ALL_DEVICES The function provides a list containing device interfaces associated with all devices that match the specified GUID and device instance ID, if any. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the error codes with the CR_ prefix as defined in Cfgmgr32.h . The following table includes some of the more common error codes that this function might return.
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
wchar_t pDeviceIDBuf[64]{};
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_ListW(nullptr, pDeviceIDBuf, bufferBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_ExA`

**Kind:** `Function` | **Ordinal:** `120` | **RVA:** `0x24250` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device Interface List Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_Interface_ListA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_Device_Interface_List_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_Interface_ListA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_ExA(void* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 1 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 2 | `buffer` | `char*` | `inout, opt` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |
| 3 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVICE_ID`, `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pDeviceIDBuf[64]{};
char bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_ExA(nullptr, pDeviceIDBuf, bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_ExW`

**Kind:** `Function` | **Ordinal:** `121` | **RVA:** `0x55A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Device_Interface_ListW` (the CM_Get_Device_Interface_List function retrieves a list of device interface instances that belong to a specified device interface class ).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_ListW`
- **Callers (10 across corpus):** `cfgmgr32!CM_Get_Device_Interface_List_ExA`, `cfgmgr32!CM_Get_Device_Interface_List_Size_ExA`, `devobj!DevObjGetClassDevs`, `devobj!pDevObjDeleteDeviceInterfaces`, `fsutilext!GetDeviceIDDiskFromDeviceIDVolumeWorker`, `shell32!CMountPoint::_EnumVolumesNonPrimaryProcess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_ExW(void* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 1 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 2 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 3 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying buffer len. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `CR_INVALID_FLAG`
```cpp
wchar_t pDeviceIDBuf[64]{};
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_ExW(nullptr, pDeviceIDBuf, bufferBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_SizeA`

**Kind:** `Function` | **Ordinal:** `122` | **RVA:** `0x39B0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_list_sizea)

The CM_Get_Device_Interface_List_Size function retrieves the buffer size that must be passed to the CM_Get_Device_Interface_List function.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_List_Size_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_SizeA(std::uint32_t* pulLen, void* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to a location that receives the required length, in characters, of a buffer to hold the multiple Unicode strings that will be returned by CM_Get_Device_Interface_List . |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Supplies a GUID that identifies a device interface class . |
| 2 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | Caller-supplied pointer to a NULL-terminated string that represents a device instance ID . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Contains one of the following caller-supplied flags: |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS . Otherwise, it returns one of the error codes with the CR_ prefix as defined in Cfgmgr32.h.
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_FLAG`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulLenVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_SizeA(&pulLenVal, nullptr, pDeviceIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_SizeW`

**Kind:** `Function` | **Ordinal:** `123` | **RVA:** `0x3BA0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_list_sizew)

The CM_Get_Device_Interface_List_Size function retrieves the buffer size that must be passed to the CM_Get_Device_Interface_List function.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Get_Device_Interface_List_Size`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (102 across corpus):** `apx01000!Apx::ApfHelper::EnumerateExistingInterfaces`, `audioses!HWNInitialize`, `cfgmgr32!CM_Get_Device_Interface_List_Size_ExA`, `cfgmgr32!CM_Get_Device_Interface_List_Size_ExW`, `dbgeng!KdNetConnection::RestartKdNetUsbController`, `developeroptionssettingshandlers!DM_CONTROL::EnumerateDisks`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_SizeW(std::uint32_t* pulLen, void* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to a location that receives the required length, in characters, of a buffer to hold the multiple Unicode strings that will be returned by CM_Get_Device_Interface_List . |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Supplies a GUID that identifies a device interface class . |
| 2 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | Caller-supplied pointer to a NULL-terminated string that represents a device instance ID . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Contains one of the following caller-supplied flags: |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS . Otherwise, it returns one of the error codes with the CR_ prefix as defined in Cfgmgr32.h.
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulLenVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_SizeW(&pulLenVal, nullptr, pDeviceIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_Size_ExA`

**Kind:** `Function` | **Ordinal:** `124` | **RVA:** `0x39D0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Device Interface List Size Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_Interface_List_SizeW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Get_Device_Interface_List_SizeA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_Device_Interface_List_SizeW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Get_Device_Interface_List_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_Interface_List_SizeA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_Size_ExA(std::uint32_t* pulLen, void* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul len on output. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVICE_ID`, `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_BUFFER_SMALL`, `CR_OUT_OF_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pulLenVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_Size_ExA(&pulLenVal, nullptr, pDeviceIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_List_Size_ExW`

**Kind:** `Function` | **Ordinal:** `125` | **RVA:** `0x3B60` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Device_Interface_List_SizeW` (the CM_Get_Device_Interface_List_Size function retrieves the buffer size that must be passed to the CM_Get_Device_Interface_List function).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_List_SizeW`
- **Callers (8 across corpus):** `devobj!DevObjGetClassDevs`, `devobj!pDevObjDeleteDeviceInterfaces`, `fsutilext!GetDeviceIDDiskFromDeviceIDVolumeWorker`, `shell32!CMountPoint::_EnumVolumesNonPrimaryProcess`, `shsvcs!PnPServices::EnumerateDeviceIDsForInterface<Storage:`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_List_Size_ExW(std::uint32_t* pulLen, void* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulLen` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul len storage. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulLenVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_List_Size_ExW(&pulLenVal, nullptr, pDeviceIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_PropertyW`

**Kind:** `Function` | **Ordinal:** `126` | **RVA:** `0x4940` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_propertyw)

The CM_Get_Device_Interface_Property function retrieves a device property that is set for a device interface.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!GetObjectProperty`, `cfgmgr32!MapNtstatusToConfigret`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (203 across corpus):** `btagservice!Microsoft::Bluetooth::Foundation::DeviceHandle::Devi`, `btagservice!Microsoft::Bluetooth::Foundation::Details::DeviceInt`, `btagservice!Microsoft::Bluetooth::Foundation::DevicePnpEventMoni`, `bthavctpsvc!Microsoft::Bluetooth::Foundation::Details::DeviceInt`, `bthavctpsvc!Microsoft::Bluetooth::Foundation::DevicePnpEventMoni`, `bthavrcp!Microsoft::Bluetooth::Foundation::Details::DeviceInt`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_PropertyW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to retrieve the property from. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device interface property key of the device interface property to retrieve. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device interface property. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the requested device interface property. CM_Get_Device_Interface_Property retrieves the requested property only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_FAILURE`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_INVALID_DATA`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_OBJECT_NAME_INVALID`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_PropertyW(L"", nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_Property_ExW`

**Kind:** `Function` | **Ordinal:** `127` | **RVA:** `0x48F0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_Interface_Property instead.] The CM_Get_Device_Interface_Property_ExW function retrieves a device property that is set for a device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_PropertyW`
- **Callers (2 across corpus):** `devobj!GetDeviceInterfaceDetails`, `devobj!_DevObjGetDeviceInterfaceProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_Property_ExW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to retrieve the property from. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the device interface property key of the device interface property to retrieve. |
| 2 | `propertyType` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DEVPROPTYPE -typed variable that receives the property-data-type identifier of the requested device interface property. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the requested device interface property. CM_Get_Device_Interface_Property_ExW retrieves the requested property only if the buffer is large enough to hold all the property value data. The pointer can be NULL. |
| 4 | `propertyBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, *PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_FAILURE`, `CR_NO_SUCH_DEVICE_INTERFACE`, `CR_INVALID_DATA`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_OBJECT_NAME_INVALID`
```cpp
std::uint32_t propertyTypeVal{};
std::uint32_t propertyBufferSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_Property_ExW(L"", nullptr, &propertyTypeVal, nullptr, &propertyBufferSizeVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_Property_KeysW`

**Kind:** `Function` | **Ordinal:** `128` | **RVA:** `0x23590` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_property_keysw)

The CM_Get_Device_Interface_Property_Keys function retrieves an array of device property keys that represent the device properties that are set for a device interface.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Get_Device_Interface_Property_Keys`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Device_Interface_Property_Keys_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_Property_KeysW(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to retrieve the property keys from. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device interface. The pointer is optional and can be NULL |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_Property_KeysW(L"", nullptr, &propertyKeyCountVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Device_Interface_Property_Keys_ExW`

**Kind:** `Function` | **Ordinal:** `129` | **RVA:** `0x23550` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_device_interface_property_keys_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Device_Interface_Property_Keys instead.] The CM_Get_Device_Interface_Property_Keys_ExW function retrieves an array of device property keys that represent the device properties that are set for a device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Device_Interface_Property_KeysW`
- **Callers (1 across corpus):** `devobj!_DevObjGetDeviceInterfacePropertyKeys`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Device_Interface_Property_Keys_ExW(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to retrieve the property keys from. |
| 1 | `propertyKeyArray` | `void*` | `out, opt` | `8/4B` | Pointer to a buffer that receives an array of DEVPROPKEY -typed values, where each value is a device property key that represents a device property that is set for the device interface. The pointer is optional and can be NULL |
| 2 | `propertyKeyCount` | `std::uint32_t*` | `inout` | `8/4B` | The size, in DEVPROPKEY -typed units, of the PropertyKeyArray buffer. If PropertyKeyArray is set to NULL, *PropertyKeyCount must be set to zero. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t propertyKeyCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Device_Interface_Property_Keys_ExW(L"", nullptr, &propertyKeyCountVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_First_Log_Conf`

**Kind:** `Function` | **Ordinal:** `130` | **RVA:** `0x6700` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_first_log_conf)

The CM_Get_First_Log_Conf function obtains the first logical configuration , of a specified configuration type, associated with a specified device instance on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_First_Log_Conf`, `cfgmgr32!CreateLogConfHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Get_First_Log_Conf_Ex`, `msports!DetermineComNumberFromResources`, `msports!DetermineLptNumberFromResources`, `msports!RegisterDetectedSerialPort`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_First_Log_Conf(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out, opt` | `8/4B` | Address of a location to receive the handle to a logical configuration, or NULL . See the following Remarks section. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flag value indicating the type of logical configuration being requested. One of the flags in the following table must be specified. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_First_Log_Conf(&plcLogConfVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_First_Log_Conf_Ex`

**Kind:** `Function` | **Ordinal:** `131` | **RVA:** `0x5DA0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_first_log_conf_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_First_Log_Conf instead.] The CM_Get_First_Log_Conf_Ex function obtains the first logical configuration associated with a specified device instance on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_First_Log_Conf`
- **Callers (14 across corpus):** `devmgr!CMachine::CmGetFirstLogConf`, `devmgr!CResultView::CreatePropertyPages`, `devmgr!DevicePropertiesEx`, `devobj!DevObjRegisterDeviceInfo`, `devobj!pSetupDupDevCompare`, `etwrundown!sub_180003F24`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_First_Log_Conf_Ex(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out, opt` | `8/4B` | Address of a location to receive the handle to a logical configuration, or NULL . See the Remarks section. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flag value indicating the type of logical configuration being requested. For a list of flags, see the ulFlags description for CM_Get_First_Log_Conf . |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_First_Log_Conf_Ex(&plcLogConfVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Global_State`

**Kind:** `Function` | **Ordinal:** `132` | **RVA:** `0x269F0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Global State`; delegates to `cfgmgr32!Local_CMP_GetServerSideDeviceInstallFlags`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Global_State_Ex`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CMP_GetServerSideDeviceInstallFlags`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Global_State_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Global_State(std::uint32_t* pulState, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulState` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul state on output. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulStateVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Global_State(&pulStateVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Global_State_Ex`

**Kind:** `Function` | **Ordinal:** `133` | **RVA:** `0x26A60` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Global_State` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Global State`; delegates to `cfgmgr32!Local_CMP_GetServerSideDeviceInstallFlags`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Global_State_Ex`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Global_State`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Global_State_Ex(std::uint32_t* pulState, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulState` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul state storage. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
std::uint32_t pulStateVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Global_State_Ex(&pulStateVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_HW_Prof_FlagsA`

**Kind:** `Function` | **Ordinal:** `134` | **RVA:** `0x2D640` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_hw_prof_flagsa)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Get_HW_Prof_Flags function retrieves the hardware profile -specific configuration flags for a device instance on a local machine.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Get_HW_Prof_Flags_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_HW_Prof_FlagsA(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a NULL-terminated string that contains the device instance ID of the device for which to retrieve hardware profile-specific configuration flags. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that specifies the identifier of the hardware profile for which to retrieve configuration flags. If this parameter is zero, this function retrieves the configuration flags for the current hardware profile. |
| 2 | `pulValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a caller-supplied variable of ULONG type that receives zero or a bitwise OR of the following configuration flags that are defined in Regstr.h : CSCONFIGFLAG_BITS Bitwise OR of the other CSCONFIGFLAG_Xxx flags. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use. Must be set to zero. |

- **Returns:** If the operation succeeds, CM_Get_HW_Prof_Flags returns CR_SUCCESS. Otherwise, the function returns one of the CR_ Xxx error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pDeviceIDBuf[64]{};
std::uint32_t pulValueVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_HW_Prof_FlagsA(pDeviceIDBuf, 0U, &pulValueVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_HW_Prof_FlagsW`

**Kind:** `Function` | **Ordinal:** `135` | **RVA:** `0x1AD0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_hw_prof_flagsw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Get_HW_Prof_Flags function retrieves the hardware profile -specific configuration flags for a device instance on a local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!Local_CM_Get_HW_Prof_Flags`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_HW_Prof_Flags_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_HW_Prof_FlagsW(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a NULL-terminated string that contains the device instance ID of the device for which to retrieve hardware profile-specific configuration flags. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that specifies the identifier of the hardware profile for which to retrieve configuration flags. If this parameter is zero, this function retrieves the configuration flags for the current hardware profile. |
| 2 | `pulValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a caller-supplied variable of ULONG type that receives zero or a bitwise OR of the following configuration flags that are defined in Regstr.h : CSCONFIGFLAG_BITS Bitwise OR of the other CSCONFIGFLAG_Xxx flags. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use. Must be set to zero. - pulValue.CSCONFIGFLAG_BITS Bitwise OR of the other CSCONFIGFLAG_Xxx flags. |

- **Returns:** If the operation succeeds, CM_Get_HW_Prof_Flags returns CR_SUCCESS. Otherwise, the function returns one of the CR_ Xxx error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`
```cpp
wchar_t pDeviceIDBuf[64]{};
std::uint32_t pulValueVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_HW_Prof_FlagsW(pDeviceIDBuf, 0U, &pulValueVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_HW_Prof_Flags_ExA`

**Kind:** `Function` | **Ordinal:** `136` | **RVA:** `0x2D660` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_hw_prof_flags_exa)

[This function has been deprecated and should not be used.] The CM_Get_HW_Prof_Flags_Ex function retrieves the hardware profile -specific configuration flags for a device instance on a remote machine or a local machine.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Get_HW_Prof_Flags_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_HW_Prof_FlagsA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_HW_Prof_Flags_ExA(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a NULL-terminated string that contains the device instance ID of the device for which to retrieve hardware profile-specific configuration flags. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that specifies the identifier of the hardware profile for which to retrieve configuration flags. If this parameter is zero, this function retrieves the configuration flags for the current hardware profile. |
| 2 | `pulValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a caller-supplied variable of ULONG type that receives zero or a bitwise OR of the following configuration flags that are defined in Regstr.h : CSCONFIGFLAG_BITS Bitwise OR of the other CSCONFIGFLAG_Xxx flags. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use. Must be set to zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | A machine handle that is returned by call to CM_Connect_Machine or NULL . If this parameter is set to NULL , CM_Get_HW_Prof_Flags_Ex retrieves the configuration flags on the local machine. |

- **Returns:** If the operation succeeds, CM_Get_HW_Prof_Flags returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pDeviceIDBuf[64]{};
std::uint32_t pulValueVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_HW_Prof_Flags_ExA(pDeviceIDBuf, 0U, &pulValueVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_HW_Prof_Flags_ExW`

**Kind:** `Function` | **Ordinal:** `137` | **RVA:** `0x1A90` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_hw_prof_flags_exw)

[This function has been deprecated and should not be used.] The CM_Get_HW_Prof_Flags_Ex function retrieves the hardware profile -specific configuration flags for a device instance on a remote machine or a local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_HW_Prof_FlagsW`
- **Callers (6 across corpus):** `cfgmgr32!CM_Get_HW_Prof_Flags_ExA`, `devmgr!CMachine::CmGetHwProfileFlags`, `devobj!DevObjChangeState`, `filemgmt!sub_1800278E8`, `setupapi!SetupDiChangeState`, `setupapi!SetupDiUnremoveDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_HW_Prof_Flags_ExW(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a NULL-terminated string that contains the device instance ID of the device for which to retrieve hardware profile-specific configuration flags. |
| 1 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that specifies the identifier of the hardware profile for which to retrieve configuration flags. If this parameter is zero, this function retrieves the configuration flags for the current hardware profile. |
| 2 | `pulValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a caller-supplied variable of ULONG type that receives zero or a bitwise OR of the following configuration flags that are defined in Regstr.h : CSCONFIGFLAG_BITS Bitwise OR of the other CSCONFIGFLAG_Xxx flags. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use. Must be set to zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | A machine handle that is returned by call to CM_Connect_Machine or NULL . If this parameter is set to NULL , CM_Get_HW_Prof_Flags_Ex retrieves the configuration flags on the local machine. |

- **Returns:** If the operation succeeds, CM_Get_HW_Prof_Flags returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`
```cpp
wchar_t pDeviceIDBuf[64]{};
std::uint32_t pulValueVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_HW_Prof_Flags_ExW(pDeviceIDBuf, 0U, &pulValueVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Hardware_Profile_InfoA`

**Kind:** `Function` | **Ordinal:** `138` | **RVA:** `0x2D6F0` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Hardware_Profile_Info_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Hardware Profile Info Ex A`; delegates to `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`, `cfgmgr32!StringCchLengthW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Hardware_Profile_InfoA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Get_Hardware_Profile_Info_ExA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Hardware_Profile_InfoA(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying index. |
| 1 | `pHWProfileInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing hw profile info storage. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Hardware_Profile_InfoA(0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Hardware_Profile_InfoW`

**Kind:** `Function` | **Ordinal:** `139` | **RVA:** `0x2D700` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Hardware Profile Info W`; delegates to `cfgmgr32!Local_CM_Get_Hardware_Profile_Info`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Get_Hardware_Profile_Info`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Hardware_Profile_InfoW(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying index. |
| 1 | `pHWProfileInfo` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing hw profile info storage. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Hardware_Profile_InfoW(0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Hardware_Profile_Info_ExA`

**Kind:** `Function` | **Ordinal:** `140` | **RVA:** `0x2D750` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Hardware Profile Info Ex A`; delegates to `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`, `cfgmgr32!StringCchLengthW`, `cfgmgr32!PnPUnicodeToMultiByte`; invoked by `cfgmgr32!CM_Get_Hardware_Profile_InfoA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`, `cfgmgr32!StringCchLengthW`, `cfgmgr32!PnPUnicodeToMultiByte`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Hardware_Profile_InfoA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Hardware_Profile_Info_ExA(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying index. |
| 1 | `pHWProfileInfo` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing hw profile info storage. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Hardware_Profile_Info_ExA(0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`

**Kind:** `Function` | **Ordinal:** `141` | **RVA:** `0x2D840` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Get_Hardware_Profile_InfoW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Hardware Profile Info W`; delegates to `cfgmgr32!Local_CM_Get_Hardware_Profile_Info`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Get_Hardware_Profile_Info_ExW`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Hardware_Profile_InfoW`
- **Callers (6 across corpus):** `cfgmgr32!CM_Get_Hardware_Profile_Info_ExA`, `devmgr!CMachine::CmGetCurrentHwProfile`, `setupapi!SetupDiChangeState`, `setupapi!SetupDiGetHwProfileFriendlyNameExW`, `setupapi!SetupDiGetHwProfileListExW`, `setupapi!SetupDiUnremoveDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Hardware_Profile_Info_ExW(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying index. |
| 1 | `pHWProfileInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing hw profile info storage. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Hardware_Profile_Info_ExW(0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Log_Conf_Priority`

**Kind:** `Function` | **Ordinal:** `142` | **RVA:** `0x280F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_log_conf_priority)

The CM_Get_Log_Conf_Priority function obtains the configuration priority of a specified logical configuration on the local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateLogConfHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Log_Conf_Priority`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Log_Conf_Priority_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Log_Conf_Priority(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Add_Empty_Log_Conf CM_Add_Empty_Log_Conf_Ex CM_Get_First_Log_Conf CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf... |
| 1 | `pPriority` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive a configuration priority value. For a list of priority values, see the description of Priority for CM_Add_Empty_Log_Conf . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_INVALID_LOG_CONF`, `CR_INVALID_DEVNODE`
```cpp
std::uint32_t pPriorityVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Log_Conf_Priority(0ULL, &pPriorityVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Log_Conf_Priority_Ex`

**Kind:** `Function` | **Ordinal:** `143` | **RVA:** `0x28220` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_log_conf_priority_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Log_Conf_Priority instead.] The CM_Get_Log_Conf_Priority_Ex function obtains the configuration priority of a specified logical configuration on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Log_Conf_Priority`
- **Callers (2 across corpus):** `setupapi!pGetMinLCPriority`, `setupapi!pSaveCustomResSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Log_Conf_Priority_Ex(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Add_Empty_Log_Conf CM_Add_Empty_Log_Conf_Ex CM_Get_First_Log_Conf CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf... |
| 1 | `pPriority` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive a configuration priority value. For a list of priority values, see the description of Priority for CM_Add_Empty_Log_Conf_Ex . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_LOG_CONF`, `CR_INVALID_DEVNODE`
```cpp
std::uint32_t pPriorityVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Log_Conf_Priority_Ex(0ULL, &pPriorityVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Next_Log_Conf`

**Kind:** `Function` | **Ordinal:** `144` | **RVA:** `0x28250` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_next_log_conf)

The CM_Get_Next_Log_Conf function obtains the next logical configuration associated with a specific device instance on the local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateLogConfHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Next_Log_Conf`, `cfgmgr32!CreateLogConfHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Next_Log_Conf_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Next_Log_Conf(std::uintptr_t* plcLogConf, std::uintptr_t lcLogConf, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out, opt` | `8/4B` | Address of a location to receive the handle to a logical configuration, or NULL . (See the following Remarks section. |
| 1 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Get_First_Log_Conf CM_Get_Next_Log_Conf |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_NO_MORE_LOG_CONF`, `CR_INVALID_LOG_CONF`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Next_Log_Conf(&plcLogConfVal, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Next_Log_Conf_Ex`

**Kind:** `Function` | **Ordinal:** `145` | **RVA:** `0x283A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_next_log_conf_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Next_Log_Conf instead.] The CM_Get_Next_Log_Conf_Ex function obtains the next logical configuration associated with a specific device instance on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Next_Log_Conf`
- **Callers (2 across corpus):** `setupapi!pGetMinLCPriority`, `setupapi!pInitDevResourceDlg`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Next_Log_Conf_Ex(std::uintptr_t* plcLogConf, std::uintptr_t lcLogConf, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plcLogConf` | `std::uintptr_t*` | `out, opt` | `8/4B` | Address of a location to receive the handle to a logical configuration, or NULL . (See the following Remarks section. |
| 1 | `lcLogConf` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a logical configuration. This handle must have been previously obtained by calling one of the following functions: CM_Get_First_Log_Conf_Ex CM_Get_Next_Log_Conf_Ex |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_NO_MORE_LOG_CONF`, `CR_INVALID_POINTER`, `CR_INVALID_LOG_CONF`, `CR_INVALID_FLAG`, `CR_INVALID_DEVNODE`
```cpp
std::uintptr_t plcLogConfVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Next_Log_Conf_Ex(&plcLogConfVal, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Next_Res_Des`

**Kind:** `Function` | **Ordinal:** `146` | **RVA:** `0x9B20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_next_res_des)

The CM_Get_Next_Res_Des function obtains a handle to the next resource descriptor , of a specified resource type, for a logical configuration on the local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Next_Res_Des`, `cfgmgr32!CreateResDesHandle`, `cfgmgr32!ValidateLogConfHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Get_Next_Res_Des_Ex`, `msports!DetermineComNumberFromResources`, `msports!DetermineLptNumberFromResources`, `msports!RegisterDetectedSerialPort`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Next_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Pointer to a location to receive a resource descriptor handle. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to either a resource descriptor or a logical configuration. For more information, see the following Remarks section. |
| 2 | `forResource` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier, indicating the type of resource descriptor being requested. This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `pResourceID` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer to a location to receive a resource type identifier, if ForResource specifies ResType_All . For any other ForResource value, callers should set this to NULL . |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_NO_MORE_RES_DES`
```cpp
std::uintptr_t prdResDesVal{};
std::uint32_t pResourceIDVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Next_Res_Des(&prdResDesVal, 0ULL, 0U, &pResourceIDVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Next_Res_Des_Ex`

**Kind:** `Function` | **Ordinal:** `147` | **RVA:** `0x9AE0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_next_res_des_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Next_Res_Des instead.] The CM_Get_Next_Res_Des_Ex function obtains a handle to the next resource descriptor , of a specified resource type, for a logical configuration on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Next_Res_Des`
- **Callers (6 across corpus):** `devmgr!CMachine::CmGetNextResDes`, `devobj!DevObjRegisterDeviceInfo`, `devobj!pSetupDupDevCompare`, `etwrundown!sub_180003F24`, `setupapi!pGetMatchingResDes`, `setupapi!pGetResDesDataList`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Next_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Pointer to a location to receive a resource descriptor handle. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to either a resource descriptor or a logical configuration. For more information, see the following Remarks section. |
| 2 | `forResource` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier, indicating the type of resource descriptor being requested. This must be one of the ResType_-prefixed constants defined in Cfgmgr32.h . |
| 3 | `pResourceID` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer to a location to receive a resource type identifier, if ForResource specifies ResType_All . For any other ForResource value, callers should set this to NULL . |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_NO_MORE_RES_DES`, `CR_INVALID_POINTER`
```cpp
std::uintptr_t prdResDesVal{};
std::uint32_t pResourceIDVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Next_Res_Des_Ex(&prdResDesVal, 0ULL, 0U, &pResourceIDVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Parent`

**Kind:** `Function` | **Ordinal:** `148` | **RVA:** `0x6180` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_parent)

The CM_Get_Parent function obtains a device instance handle to the parent node of a specified device node ( devnode ) in the local machine's device tree.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `kernel32!DeviceIoControlImplementation`, `ntdll!memmove`, `ntdll!RtlFreeHeap`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUpcaseUnicodeString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (42 across corpus):** `certprop!I_ScPnPCreateNewListNode`, `certprop!ScPnPSmartCardDeviceArrival`, `cfgmgr32!CM_Get_Parent_Ex`, `clipsvc!sub_1800B48C8`, `dafescl!PrintCore::GetDeviceParent`, `dxdiagn!EnumDisplayDriverComponents`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Parent(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the parent node that this function retrieves. The retrieved handle is bound to the local machine. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Parent(&pdnDevInstVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Parent_Ex`

**Kind:** `Function` | **Ordinal:** `149` | **RVA:** `0x21850` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_parent_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Parent instead.] The CM_Get_Parent_Ex function obtains a device instance handle to the parent node of a specified device node ( devnode ) in a local or a remote machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Parent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (13 across corpus):** `devmgr!GetLocationInformation`, `devobj!DevObjRegisterDeviceInfo`, `fsutilext!CheckSonyMSWorker`, `fsutilext!GetRemovableDeviceInstRecursWorker`, `hotplug!sub_180005B4C`, `hotplug!sub_1800066F0`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Parent_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the parent node that this function retrieves. The retrieved handle is bound to the machine handle specified by hMachine . |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle specified by hMachine . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Parent_Ex(&pdnDevInstVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Res_Des_Data`

**Kind:** `Function` | **Ordinal:** `150` | **RVA:** `0xB7F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_res_des_data)

The CM_Get_Res_Des_Data function retrieves the information stored in a resource descriptor on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Res_Des_Data`, `cfgmgr32!Convert32bitResDesTo64bitResDes`, `cfgmgr32!CM_Is_Version_Available`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Get_Res_Des_Data_Ex`, `msports!DetermineComNumberFromResources`, `msports!DetermineLptNumberFromResources`, `msports!RegisterDetectedSerialPort`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Res_Des_Data(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a resource descriptor, obtained by a previous call to CM_Get_Next_Res_Des . |
| 1 | `buffer` | `void*` | `out` | `8/4B` | Address of a buffer to receive the contents of a resource descriptor. The required buffer size should be obtained by calling CM_Get_Res_Des_Data_Size . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Res_Des_Data(0ULL, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Res_Des_Data_Ex`

**Kind:** `Function` | **Ordinal:** `151` | **RVA:** `0xB7B0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_res_des_data_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Res_Des_Data instead.] The CM_Get_Res_Des_Data_Ex function retrieves the information stored in a resource descriptor on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Res_Des_Data`
- **Callers (8 across corpus):** `devmgr!CMachine::CmGetResDesData`, `devobj!DevObjRegisterDeviceInfo`, `devobj!pSetupDupDevCompare`, `etwrundown!sub_180003F24`, `setupapi!InitEditResDlg`, `setupapi!pGetMatchingResDes`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Res_Des_Data_Ex(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a resource descriptor, obtained by a previous call to CM_Get_Next_Res_Des_Ex . |
| 1 | `buffer` | `void*` | `out` | `8/4B` | Address of a buffer to receive the contents of a resource descriptor. The required buffer size should be obtained by calling CM_Get_Res_Des_Data_Size_Ex . |
| 2 | `bufferLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the buffer specified by Buffer . |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Res_Des_Data_Ex(0ULL, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Res_Des_Data_Size`

**Kind:** `Function` | **Ordinal:** `152` | **RVA:** `0xB5F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_res_des_data_size)

The CM_Get_Res_Des_Data_Size function obtains the buffer size required to hold the information contained in a specified resource descriptor on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Get_Res_Des_Data_Size`, `cfgmgr32!Convert32bitResDesSizeTo64bitResDesSize`, `cfgmgr32!CM_Is_Version_Available`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Get_Res_Des_Data_Size_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Res_Des_Data_Size(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive the required buffer size. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a resource descriptor, obtained by a previous call to CM_Get_Next_Res_Des . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Res_Des_Data_Size(&pulSizeVal, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Res_Des_Data_Size_Ex`

**Kind:** `Function` | **Ordinal:** `153` | **RVA:** `0xB5C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_res_des_data_size_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Res_Des_Data_Size instead.] The CM_Get_Res_Des_Data_Size_Ex function obtains the buffer size required to hold the information contained in a specified resource descriptor on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Res_Des_Data_Size`
- **Callers (7 across corpus):** `devmgr!CMachine::CmGetResDesDataSize`, `devobj!DevObjRegisterDeviceInfo`, `etwrundown!sub_180003F24`, `setupapi!InitEditResDlg`, `setupapi!pGetMatchingResDes`, `setupapi!pGetResDesDataList`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Res_Des_Data_Size_Ex(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive the required buffer size. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a resource descriptor, obtained by a previous call to CM_Get_Next_Res_Des_Ex . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Res_Des_Data_Size_Ex(&pulSizeVal, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Resource_Conflict_Count`

**Kind:** `Function` | **Ordinal:** `154` | **RVA:** `0x2CB10` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_resource_conflict_count)

The CM_Get_Resource_Conflict_Count function obtains the number of conflicts contained in a specified resource conflict list.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateConfListHandle`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Detect_Resource_Conflict_Ex`, `msports!RegisterDetectedSerialPort`, `setupapi!UpdateEditResConflictList`, `setupapi!pShowConflicts`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Resource_Conflict_Count(std::uintptr_t clConflictList, std::uint32_t* pulCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clConflictList` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a conflict list, obtained by a previous call to CM_Query_Resource_Conflict_List . |
| 1 | `pulCount` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive the conflict count. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::uint32_t pulCountVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Resource_Conflict_Count(0ULL, &pulCountVal);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Resource_Conflict_DetailsA`

**Kind:** `Function` | **Ordinal:** `155` | **RVA:** `0x2CB70` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Get Resource Conflict Details A`; delegates to `cfgmgr32!CM_Get_Resource_Conflict_DetailsW`, `cfgmgr32!PnPUnicodeToMultiByte`, `cfgmgr32!CfgMgrExceptionHandler`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `CD_ulMask & 0xFFFFFFF0`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!CM_Get_Resource_Conflict_DetailsW`, `cfgmgr32!PnPUnicodeToMultiByte`, `cfgmgr32!CfgMgrExceptionHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Resource_Conflict_DetailsA(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clConflictList` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying cl conflict list. |
| 1 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying index. |
| 2 | `pConflictDetails` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying conflict details input data. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_CONFLICT_LIST`, `CR_INVALID_FLAG`, `CR_OUT_OF_MEMORY`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_PROPERTY`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Resource_Conflict_DetailsA(0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Resource_Conflict_DetailsW`

**Kind:** `Function` | **Ordinal:** `156` | **RVA:** `0x2CCB0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_resource_conflict_detailsw)

The CM_Get_Resource_Conflict_Details function obtains the details about one of the resource conflicts in a conflict list.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateConfListHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableAddDevice`, `cfgmgr32!CM_Get_DevNode_Registry_Property_ExW`, `cfgmgr32!StringCchCopyExW`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Get_Resource_Conflict_DetailsA`, `msports!RegisterDetectedSerialPort`, `setupapi!UpdateEditResConflictList`, `setupapi!pShowConflicts`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Resource_Conflict_DetailsW(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clConflictList` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to a conflict list, obtained by a previous call to CM_Query_Resource_Conflict_List . |
| 1 | `ulIndex` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied value used as an index into the conflict list. This value can be from zero to one less than the number returned by CM_Get_Resource_Conflict_Count . |
| 2 | `pConflictDetails` | `const void*` | `inout` | `8/4B` | Caller-supplied address of a CONFLICT_DETAILS structure to receive conflict details. The caller must supply values for the structure's CD_ulSize and CD_ulMask structures. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_CONFLICT_LIST`, `CR_INVALID_FLAG`, `CR_OUT_OF_MEMORY`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_PROPERTY`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Resource_Conflict_DetailsW(0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Sibling`

**Kind:** `Function` | **Ordinal:** `157` | **RVA:** `0x6CD0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_sibling)

The CM_Get_Sibling function obtains a device instance handle to the next sibling node of a specified device node ( devnode ) in the local machine's device tree .

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUpcaseUnicodeString`, `cfgmgr32!DevInstTableAddDevice`, `ntdll!RtlAllocateHeap`, `kernel32!DeviceIoControlImplementation`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (21 across corpus):** `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `cfgmgr32!CM_Get_Sibling_Ex`, `dafescl!PrintCore::FindIppUsbDevices`, `deskmon!sub_1800022A8`, `display!AdvancedSettingSheetHelper`, `dxdiagn!CDisplayDeviceEnum::IsMarkedDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Sibling(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the sibling node that this function retrieves. The retrieved handle is bound to the local machine. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Sibling(&pdnDevInstVal, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Sibling_Ex`

**Kind:** `Function` | **Ordinal:** `158` | **RVA:** `0x22D50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_sibling_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Get_Sibling instead.] The CM_Get_Sibling_Ex function obtains a device instance handle to the next sibling node of a specified device node, in a local or a remote machine's device tree .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Get_Sibling`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `devmgr!CMachine::CreateDeviceTree`, `hotplug!sub_1800030B0`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Get_Sibling_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | Caller-supplied pointer to the device instance handle to the sibling node that this function retrieves. The retrieved handle is bound to the machine handle specified by hMachine . |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle specified by hMachine . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pdnDevInstVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Sibling_Ex(&pdnDevInstVal, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Version`

**Kind:** `Function` | **Ordinal:** `159` | **RVA:** `0x26A90` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_version)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Get_Version function returns version 4.0 of the Plug and Play (PnP) Configuration Manager DLL ( Cfgmgr32.dll ) for a local machine.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::uint16_t CBNT_WINAPI CM_Get_Version()`

- **Returns:** If the function succeeds, it returns the major revision number in the high-order byte, and the minor revision number in the low-order byte.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Version();
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Get_Version_Ex`

**Kind:** `Function` | **Ordinal:** `160` | **RVA:** `0x26AA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_get_version_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Get_Version_Ex function returns version 4.0 of the Plug and Play (PnP) Configuration Manager DLL ( Cfgmgr32.dll ) for a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `std::uint16_t CBNT_WINAPI CM_Get_Version_Ex(void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hMachine` | `void*` | `in, opt` | `8/4B` | Supplies a machine handle that is returned by CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the function succeeds, it returns the major revision number in the high-order byte and the minor revision number in the low-order byte.
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Get_Version_Ex(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Import_PowerScheme`

**Kind:** `Function` | **Ordinal:** `161` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Import Power Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Import_PowerScheme(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Import_PowerScheme(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Install_DevNodeW`

**Kind:** `Function` | **Ordinal:** `162` | **RVA:** `0x23780` | **CC:** `stdcall` | **x86 stack:** `32B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Install Dev Node W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Install_DevNode`; invoked by `cfgmgr32!CM_Install_DevNode_ExW`, `drvsetup!InstallDriverPackageOnDevice`, `drvsetup!InstallNullDriverOnDevice`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Install_DevNode`
- **Callers (4 across corpus):** `cfgmgr32!CM_Install_DevNode_ExW`, `drvsetup!InstallDriverPackageOnDevice`, `drvsetup!InstallNullDriverOnDevice`, `newdev!InstallDriverOnDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Install_DevNodeW(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `devInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dev inst. |
| 1 | `infPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying inf path. |
| 2 | `hardwareId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying hardware id. |
| 3 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 4 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 5 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Install_DevNodeW(0U, L"", L"", nullptr, 0ULL, &needRebootVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Install_DevNode_ExW`

**Kind:** `Function` | **Ordinal:** `163` | **RVA:** `0x2DB50` | **CC:** `stdcall` | **x86 stack:** `36B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Install_DevNodeW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Install Dev Node W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Install_DevNode`; invoked by `cfgmgr32!CM_Install_DevNode_ExW`, `drvsetup!InstallDriverPackageOnDevice`, `drvsetup!InstallNullDriverOnDevice`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!CM_Install_DevNodeW`
- **Callers (1 across corpus):** `newdev!InstallNullDriver`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Install_DevNode_ExW(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `devInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dev inst. |
| 1 | `infPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying inf path. |
| 2 | `hardwareId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying hardware id. |
| 3 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 4 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 5 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 7 | `machine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Install_DevNode_ExW(0U, L"", L"", nullptr, 0ULL, &needRebootVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Install_DriverW`

**Kind:** `Function` | **Ordinal:** `164` | **RVA:** `0x23240` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Install Driver W`; delegates to `cfgmgr32!Local_CM_Install_Driver`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `drvsetup!InstallPrimitiveDriver`, `newdev!InstallPrimitiveDriver`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!Local_CM_Install_Driver`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `drvsetup!InstallPrimitiveDriver`, `newdev!InstallPrimitiveDriver`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Install_DriverW(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `infPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying inf path. |
| 1 | `hardwareId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying hardware id. |
| 2 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 3 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 4 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Install_DriverW(L"", L"", nullptr, 0ULL, &needRebootVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Intersect_Range_List`

**Kind:** `Function` | **Ordinal:** `165` | **RVA:** `0x296C0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Intersect Range List`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!InsertRange`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Intersect_Range_List(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlhOld1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old1. |
| 1 | `rlhOld2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old2. |
| 2 | `rlhNew` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh new. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Intersect_Range_List(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Invert_Range_List`

**Kind:** `Function` | **Ordinal:** `166` | **RVA:** `0x29A50` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Invert Range List`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!InsertRange`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Invert_Range_List(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint64_t ullMaxValue, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlhOld` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old. |
| 1 | `rlhNew` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh new. |
| 2 | `ullMaxValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying max value. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Invert_Range_List(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Is_Dock_Station_Present`

**Kind:** `Function` | **Ordinal:** `167` | **RVA:** `0x2D870` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_is_dock_station_present)

The CM_Is_Dock_Station_Present function identifies whether a docking station is present in a local machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_Retrieve_Dock_Device`, `cfgmgr32!Local_CM_Get_DevNode_Status`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Is_Dock_Station_Present_Ex`, `hotplug!sub_1800072C0`, `shutdownux!_CanEject`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Is_Dock_Station_Present(std::int32_t* pbPresent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbPresent` | `std::int32_t*` | `out` | `8/4B` | Pointer to a Boolean value that indicates whether a docking station is present in a local machine. The function sets * pbPresent to TRUE if a docking station is present. Otherwise, the function sets * pbPresent to FALSE . |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
std::int32_t pbPresentVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Is_Dock_Station_Present(&pbPresentVal);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Is_Dock_Station_Present_Ex`

**Kind:** `Function` | **Ordinal:** `168` | **RVA:** `0x2D930` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_is_dock_station_present_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Is_Dock_Station_Present instead.] The CM_Is_Dock_Station_Present_Ex function identifies whether a docking station is present in a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Is_Dock_Station_Present`
- **Callers (1 across corpus):** `stobject!SysTrayWndProc`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Is_Dock_Station_Present_Ex(std::int32_t* pbPresent, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbPresent` | `std::int32_t*` | `out` | `8/4B` | Pointer to a Boolean value that indicates whether a docking station is present in a local machine. |
| 1 | `hMachine` | `void*` | `in, opt` | `8/4B` | Supplies a machine handle that is returned by CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
std::int32_t pbPresentVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Is_Dock_Station_Present_Ex(&pbPresentVal, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Is_Version_Available`

**Kind:** `Function` | **Ordinal:** `169` | **RVA:** `0xC030` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_is_version_available)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Is_Version_Available function indicates whether a specified version of the Plug and Play (PnP) Configuration Manager DLL ( Cfgmgr32.dll ) is supported by a local machine.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Callers (5 across corpus):** `cfgmgr32!CM_Add_Res_Des`, `cfgmgr32!CM_Get_Res_Des_Data`, `cfgmgr32!CM_Get_Res_Des_Data_Size`, `cfgmgr32!CM_Is_Version_Available_Ex`, `cfgmgr32!CM_Modify_Res_Des`
- **Signature:** `std::int32_t CBNT_WINAPI CM_Is_Version_Available(std::uint16_t wVersion)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wVersion` | `std::uint16_t` | `in` | `2/2B` | Identifies a version of the configuration manager. The supported version of the configuration manager corresponds directly to the operating system version. |

- **Returns:** The function returns TRUE if the local machine supports the specified version of the configuration manager. Otherwise, the function returns FALSE .
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Is_Version_Available(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!CM_Is_Version_Available_Ex`

**Kind:** `Function` | **Ordinal:** `170` | **RVA:** `0x21B30` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_is_version_available_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated and should not be used.] The CM_Is_Version_Available_Ex function indicates whether a specified version of the Plug and Play (PnP) Configuration Manager DLL ( Cfgmgr32.dll ) is supported by a local or a remote machine.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Is_Version_Available`
- **Signature:** `std::int32_t CBNT_WINAPI CM_Is_Version_Available_Ex(std::uint16_t wVersion, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wVersion` | `std::uint16_t` | `in` | `2/2B` | Identifies a version of the configuration manager. The supported version of the configuration manager corresponds directly to the operating system version. |
| 1 | `hMachine` | `void*` | `in, opt` | `8/4B` | Supplies a machine handle that is returned by CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** The function returns TRUE if the function can connect to the specified machine and if the machine supports the specified version. Otherwise, the function returns FALSE .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Is_Version_Available_Ex(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!CM_Locate_DevNodeA`

**Kind:** `Function` | **Ordinal:** `171` | **RVA:** `0x22D80` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_locate_devnodea)

The CM_Locate_DevNode function obtains a device instance handle to the device node that is associated with a specified device instance ID on the local machine.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Locate_DevNode_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Locate_DevNodeA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a device instance handle that CM_Locate_DevNode retrieves. The retrieved handle is bound to the local machine. |
| 1 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | A pointer to a NULL-terminated string representing a device instance ID . If this value is NULL , or if it points to a zero-length string, the function retrieves a device instance handle to the device at the root of the device tree . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that supplies one of the following flag values that apply if the caller supplies a device instance identifier: CM_LOCATE_DEVNODE_NORMAL The function retrieves the device instance handle for the specified device only if the device is... |

- **Returns:** If the operation succeeds, CM_Locate_DevNode returns CR_SUCCESS. Otherwise, the function returns one of the CR_ Xxx error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_DEVICE_ID`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_FAILURE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t pdnDevInstVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Locate_DevNodeA(&pdnDevInstVal, pDeviceIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Locate_DevNodeW`

**Kind:** `Function` | **Ordinal:** `172` | **RVA:** `0x7690` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_locate_devnodew)

The CM_Locate_DevNode function obtains a device instance handle to the device node that is associated with a specified device instance ID on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!IsLegalDeviceId`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUpcaseUnicodeString`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableAddDevice`, `kernel32!DeviceIoControlImplementation`, `cfgmgr32!MapNtstatusToConfigret`, `kernelbase!GetLastError`, `cfgmgr32!MapWin32ErrorToConfigret`
- **Callers (161 across corpus):** `apmon!IppMon::SetPortNameInDeviceObject`, `apx01000!Apx::ApfDevice::FindOrCreateApxRootContainer`, `audioendpointbuilder!GetFxClsidsFromPropertyStore`, `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `audioendpointbuilder!UpdateFromDevQueryActionResults`, `audiosrv!GetEffectPackDevNodeRegistryRoot`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Locate_DevNodeW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a device instance handle that CM_Locate_DevNode retrieves. The retrieved handle is bound to the local machine. |
| 1 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | A pointer to a NULL-terminated string representing a device instance ID . If this value is NULL , or if it points to a zero-length string, the function retrieves a device instance handle to the device at the root of the device tree . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that supplies one of the following flag values that apply if the caller supplies a device instance identifier: CM_LOCATE_DEVNODE_NORMAL The function retrieves the device instance handle for the specified device only if the device is... |

- **Returns:** If the operation succeeds, CM_Locate_DevNode returns CR_SUCCESS. Otherwise, the function returns one of the CR_ Xxx error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`, `CR_FAILURE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
std::uint32_t pdnDevInstVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Locate_DevNodeW(&pdnDevInstVal, pDeviceIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Locate_DevNode_ExA`

**Kind:** `Function` | **Ordinal:** `173` | **RVA:** `0x29D0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Locate Dev Node Ex A`; delegates to `cfgmgr32!CM_Locate_DevNode_ExW`, `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Locate_DevNodeA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Locate_DevNode_ExW`, `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Locate_DevNodeA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Locate_DevNode_ExA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pdn dev inst storage. |
| 1 | `pDeviceID` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DEVICE_ID`, `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_FAILURE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t pdnDevInstVal{};
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Locate_DevNode_ExA(&pdnDevInstVal, pDeviceIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Locate_DevNode_ExW`

**Kind:** `Function` | **Ordinal:** `174` | **RVA:** `0x7660` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_locate_devnode_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Locate_DevNode instead.] The CM_Locate_DevNode_Ex function obtains a device instance handle to the device node that is associated with a specified device instance ID , on a local machine or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Locate_DevNodeW`
- **Callers (16 across corpus):** `cfgmgr32!CM_Locate_DevNode_ExA`, `devmgr!CMachine::CmGetRootDevNode`, `devobj!DevObjCreateDeviceInfo`, `devobj!DevObjLocateDevice`, `devobj!RetrieveAllDevNodesSharingDriversWithDevice`, `devobj!pSetupOpenAndAddNewDevInfoElem`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Locate_DevNode_ExW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdnDevInst` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the device instance handle that this function retrieves. The retrieved handle is bound to the machine handle specified by hMachine . |
| 1 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | A pointer to a NULL-terminated string representing a device instance ID . If this value is NULL , or if it points to a zero-length string, the function supplies a device instance handle to the device at the root of the device tree . |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | A variable of ULONG type that supplies one of the following flag values that apply if the caller supplies a device instance identifier: CM_LOCATE_DEVNODE_NORMAL The function retrieves the device instance handle for the specified device only if the device is... |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | A machine handle obtained from a call to CM_Connect_Machine , or a machine handle to which a device information set is bound. |

- **Returns:** If the operation succeeds, CM_Locate_DevNode returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DEVICE_ID`, `CR_FAILURE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
std::uint32_t pdnDevInstVal{};
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Locate_DevNode_ExW(&pdnDevInstVal, pDeviceIDBuf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_MapCrToSpErr`

**Kind:** `Function` | **Ordinal:** `175` | **RVA:** `0x1F630` | **CC:** `stdcall` | **x86 stack:** `8B`

Maps cr to sp err.

- **Internal Behavior / Modes:** Executes 6 conditional branch(es) and 0 loop(s) across ~81 decompiled lines.
- **Callers (19 across corpus):** `cfgmgr32!CM_MapCrToWin32Err`, `devicesetupmanager!sub_18003C6F4`, `drvsetup!GetDeviceClassGuid`, `drvsetup!GetDeviceFirmwareResourceInfo`, `drvsetup!GetDriverClassRebootRequired`, `drvsetup!ImportDriverPackageWorker`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_MapCrToSpErr(std::uint32_t cmReturnCode, std::uint32_t defaultErr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cmReturnCode` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying cm return code. |
| 1 | `defaultErr` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying default err. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_DEVNODE`, `CR_INVALID_RES_DES`, `CR_SUCCESS`, `CR_INVALID_ARBITRATOR`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_MapCrToSpErr(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_MapCrToWin32Err`

**Kind:** `Function` | **Ordinal:** `176` | **RVA:** `0x1F590` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_mapcrtowin32err)

Converts a specified CONFIGRET code to its equivalent system error code.

- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~50 decompiled lines.
- **Direct Callees:** `cfgmgr32!CM_MapCrToSpErr`
- **Callers (320 across corpus):** `apmon!IppMon::SetPortNameInDeviceObject`, `audioendpointbuilder!GetFxClsidsFromPropertyStore`, `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `audioendpointbuilder!UpdateFromDevQueryActionResults`, `audiosrv!GetEffectPackDevNodeRegistryRoot`, `audiosrv!GetFxClsidsFromPropertyStore`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_MapCrToWin32Err(std::uint32_t cmReturnCode, std::uint32_t defaultErr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cmReturnCode` | `std::uint32_t` | `in` | `4/4B` | The CONFIGRET code to be converted. CONFIGRET error codes are defined in CfgMgr32.h. |
| 1 | `defaultErr` | `std::uint32_t` | `in` | `4/4B` | A default system error code to be returned when no system error code is mapped to the specified CONFIGRET code. |

- **Returns:** The system error code that corresponds to the CONFIGRET code. System error codes are defined in Winerror.h. When there is no mapping from the specified CONFIGRET code to a system error code, CM_MapCrToWin32Err returns the value specified in the DefaultErr parameter.
- **Possible Error / Status Codes:** `CR_OUT_OF_MEMORY`, `CR_NO_SUCH_DEVNODE`, `CR_INVALID_DEVNODE`, `CR_INVALID_RES_DES`, `CR_SUCCESS`, `CR_INVALID_ARBITRATOR`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_MapCrToWin32Err(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Merge_Range_List`

**Kind:** `Function` | **Ordinal:** `177` | **RVA:** `0x29C60` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Merge Range List`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!Feature_DeviceInstall_CfgMgrRangeListFixes__private_IsEn`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!ClearRanges`, `cfgmgr32!CopyRanges`, `cfgmgr32!InsertRange`, `cfgmgr32!CfgMgrExceptionHandler`, `cfgmgr32!CfgMgrEndSynchronizedAccess`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Merge_Range_List(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rlhOld1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old1. |
| 1 | `rlhOld2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh old2. |
| 2 | `rlhNew` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh new. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Merge_Range_List(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Modify_Res_Des`

**Kind:** `Function` | **Ordinal:** `178` | **RVA:** `0x2AB80` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_modify_res_des)

The CM_Modify_Res_Des function modifies a specified resource descriptor on the local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!ValidateResDesHandle`, `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!CM_Is_Version_Available`, `cfgmgr32!Get32bitResDesFrom64bitResDes`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Modify_Res_Des`, `cfgmgr32!CreateResDesHandle`, `cfgmgr32!CfgMgrExceptionHandler`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Modify_Res_Des_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Modify_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Pointer to a location to receive a handle to the modified resource descriptor. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the resource descriptor to be modified. This handle must have been previously obtained by calling one of the following functions: CM_Add_Res_Des CM_Add_Res_Des_Ex CM_Get_Next_Res_Des CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des... |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier. This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `resourceData` | `const void*` | `in` | `8/4B` | Caller-supplied pointer to a resource descriptor, which can be one of the structures listed under the CM_Add_Res_Des function's description of ResourceData . |
| 4 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the structure pointed to by ResourceData . |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Modify_Res_Des(&prdResDesVal, 0ULL, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Modify_Res_Des_Ex`

**Kind:** `Function` | **Ordinal:** `179` | **RVA:** `0x2AE20` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_modify_res_des_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Modify_Res_Des instead.] The CM_Modify_Res_Des_Ex function modifies a specified resource descriptor on a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Modify_Res_Des`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Modify_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prdResDes` | `std::uintptr_t*` | `out` | `8/4B` | Pointer to a location to receive a handle to the modified resource descriptor. |
| 1 | `rdResDes` | `std::uintptr_t` | `in` | `8/4B` | Caller-supplied handle to the resource descriptor to be modified. This handle must have been previously obtained by calling one of the following functions: CM_Add_Res_Des CM_Add_Res_Des_Ex CM_Get_Next_Res_Des CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des... |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier. This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `resourceData` | `const void*` | `in` | `8/4B` | Caller-supplied pointer to a resource descriptor, which can be one of the structures listed under the CM_Add_Res_Des_Ex function's description of ResourceData . |
| 4 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the structure pointed to by ResourceData . |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `CR_INVALID_POINTER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uintptr_t prdResDesVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Modify_Res_Des_Ex(&prdResDesVal, 0ULL, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Move_DevNode`

**Kind:** `Function` | **Ordinal:** `180` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Move Dev Node`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Move_DevNode(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnFromDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn from dev inst. |
| 1 | `dnToDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn to dev inst. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Move_DevNode(0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Move_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `181` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Move Dev Node Ex`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Move_DevNode_Ex(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnFromDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn from dev inst. |
| 1 | `dnToDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn to dev inst. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Move_DevNode_Ex(0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Next_Range`

**Kind:** `Function` | **Ordinal:** `182` | **RVA:** `0x2A0D0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Next Range`; delegates to `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Next_Range(std::uintptr_t* preElement, void* pullStart, void* pullEnd, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `preElement` | `std::uintptr_t*` | `out, opt` | `8/4B` | Pointer (`std::uintptr_t*`) to caller-supplied storage receiving pre element on output. |
| 1 | `pullStart` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving pull start on output. |
| 2 | `pullEnd` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving pull end on output. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uintptr_t preElementVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Next_Range(&preElementVal, nullptr, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Class_KeyA`

**Kind:** `Function` | **Ordinal:** `183` | **RVA:** `0x2BDD0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Open_Class_Key_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Open Class Key Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Open_Class_Key_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Open_Class_KeyA`).

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Open_Class_Key_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Class_KeyA(void* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszClassName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying class name. |
| 2 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sam desired. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying disposition. |
| 4 | `phkClass` | `HKEY*` | `in` | `8/4B` | Pointer (`HKEY*`) referencing phk class storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DATA`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Class_KeyA(nullptr, "", 0U, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Class_KeyW`

**Kind:** `Function` | **Ordinal:** `184` | **RVA:** `0x1DEA0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_class_keyw)

The CM_Open_Class_Key function opens the device setup class registry key, the device interface class registry key, or a specific subkey of a class.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Disposition & 0xFFFFFFFE`, `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Open_Class_Key`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Open_Class_Key_ExW`, `mpssvc!FwComputeNewQuarantineStateHiddenIFCorrection`, `msports!ComDBReclaimUnusedDevicePortsEnabled`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Class_KeyW(void* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in, opt` | `8/4B` | Pointer to the GUID of the class whose registry key is to be opened. This parameter is optional and can be NULL. If this parameter is NULL, the root of the class tree is opened. |
| 1 | `pszClassName` | `const wchar_t*` | `in, opt` | `8/4B` | Reserved. Must be set to NULL. |
| 2 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The registry security access for the key to be opened. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 4 | `phkClass` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Open class key flags: CM_OPEN_CLASS_KEY_INSTALLER The key to be opened is for a device setup class. CM_OPEN_CLASS_KEY_INTERFACE The key to be opened is for a device interface class. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Class_KeyW(nullptr, L"", 0U, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Class_Key_ExA`

**Kind:** `Function` | **Ordinal:** `185` | **RVA:** `0x2BE00` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Open Class Key Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Open_Class_Key_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Open_Class_KeyA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Open_Class_Key_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Open_Class_KeyA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Class_Key_ExA(void* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszClassName` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying class name. |
| 2 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sam desired. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying disposition. |
| 4 | `phkClass` | `HKEY*` | `in` | `8/4B` | Pointer (`HKEY*`) referencing phk class storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_DATA`, `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Class_Key_ExA(nullptr, "", 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Class_Key_ExW`

**Kind:** `Function` | **Ordinal:** `186` | **RVA:** `0x1DE50` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Open_Class_KeyW` (the CM_Open_Class_Key function opens the device setup class registry key, the device interface class registry key, or a specific subkey of a class).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Open_Class_KeyW`
- **Callers (6 across corpus):** `cfgmgr32!CM_Open_Class_Key_ExA`, `devmgr!VerifyMachineName`, `devobj!DevObjOpenClassRegKey`, `devobj!pDevObjDeleteAllDeviceInterfaces`, `setupapi!SetupDiInstallClassExW`, `setupapi!_SetupDiInstallDeviceInterfaces`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Class_Key_ExW(void* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `pszClassName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying class name. |
| 2 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sam desired. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying disposition. |
| 4 | `phkClass` | `HKEY*` | `in` | `8/4B` | Pointer (`HKEY*`) referencing phk class storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Class_Key_ExW(nullptr, L"", 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_DevNode_Key`

**Kind:** `Function` | **Ordinal:** `187` | **RVA:** `0x5DD0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_devnode_key)

The CM_Open_DevNode_Key function opens a registry key for device-specific configuration information.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFCFE`, `ulFlags & 0x300`, `Disposition & 0xFFFFFFFE`, `ulFlags & 0x200`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `kernel32!DeviceIoControlImplementation`, `kernelbase!GetLastError`, `cfgmgr32!MapWin32ErrorToConfigret`, `cfgmgr32!MapNtstatusToConfigret`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (44 across corpus):** `audioendpointbuilder!GetFxClsidsFromPropertyStore`, `audioendpointbuilder!CAvEndpointBuilder::LinkApoDevices`, `audioendpointbuilder!UpdateFromDevQueryActionResults`, `audiosrv!GetEffectPackDevNodeRegistryRoot`, `audiosrv!GetFxClsidsFromPropertyStore`, `cfgmgr32!CM_Open_DevNode_Key_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_DevNode_Key(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevNode` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The registry security access that is required for the requested key. |
| 2 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | The hardware profile to open if ulFlags includes CM_REGISTRY_CONFIG. If this value is zero, the key for the current hardware profile is opened. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 4 | `phkDevice` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Open device node key flags. Indicates the scope and type of registry storage key to open. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_NO_SUCH_REGISTRY_KEY`, `CR_INVALID_DEVNODE`, `STATUS_OBJECT_NAME_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_DevNode_Key(0U, 0U, 0U, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_DevNode_Key_Ex`

**Kind:** `Function` | **Ordinal:** `188` | **RVA:** `0x5870` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Open_DevNode_Key` (the CM_Open_DevNode_Key function opens a registry key for device-specific configuration information).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Open_DevNode_Key`
- **Callers (5 across corpus):** `devmgr!GetLocationInformation`, `devobj!DevObjOpenDevRegKey`, `devobj!RetrieveUmdfDriversUsedByDevice`, `devobj!pSetupOpenOrCreateDevRegKey`, `hotplug!sub_180005B4C`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_DevNode_Key_Ex(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevNode` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev node. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sam desired. |
| 2 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hardware profile. |
| 3 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying disposition. |
| 4 | `phkDevice` | `HKEY*` | `in` | `8/4B` | Pointer (`HKEY*`) referencing phk device storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_NO_SUCH_REGISTRY_KEY`, `CR_INVALID_DEVNODE`, `STATUS_OBJECT_NAME_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_DevNode_Key_Ex(0U, 0U, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Device_Interface_KeyA`

**Kind:** `Function` | **Ordinal:** `189` | **RVA:** `0x2BEC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_device_interface_keya)

The CM_Open_Device_Interface_Key function opens the registry subkey that is used by applications and drivers to store information that is specific to a device interface.

- **Internal Behavior / Modes:** Straight-line execution (~18 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Open_Device_Interface_Key_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Device_Interface_KeyA(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to open the registry subkey for. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The requested registry security access to the registry subkey. |
| 2 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 3 | `phkDeviceInterface` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Device_Interface_KeyA("", 0U, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Device_Interface_KeyW`

**Kind:** `Function` | **Ordinal:** `190` | **RVA:** `0x4440` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_device_interface_keyw)

The CM_Open_Device_Interface_Key function opens the registry subkey that is used by applications and drivers to store information that is specific to a device interface.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Disposition & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Open_Device_Interface_Key`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (42 across corpus):** `cfgmgr32!CM_Open_Device_Interface_Key_ExW`, `frameserver!FSGetDeviceInterfaceRegistryEntry2`, `frameserver!FSSetDeviceInterfaceRegistryEntry`, `frameserverclient!FSGetDeviceInterfaceRegistryEntry2`, `frameservercore!FSGetDeviceInterfaceRegistryEntry2`, `frameservercore!FSColorInfo::InternalInitialize`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Device_Interface_KeyW(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to open the registry subkey for. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The requested registry security access to the registry subkey. |
| 2 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 3 | `phkDeviceInterface` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. - Disposition.RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. - Disposition.RegDisposition_OpenExisting Open the key only if it exists. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Device_Interface_KeyW(L"", 0U, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Device_Interface_Key_ExA`

**Kind:** `Function` | **Ordinal:** `191` | **RVA:** `0x2BEF0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_device_interface_key_exa)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Open_Device_Interface_Key instead.] The CM_Open_Device_Interface_Key_ExA function opens the registry subkey that is used by applications and drivers to store information that is specific to a device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Open_Device_Interface_Key_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Open_Device_Interface_KeyA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Device_Interface_Key_ExA(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to open the registry subkey for. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The requested registry security access to the registry subkey. |
| 2 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 3 | `phkDeviceInterface` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DATA`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Device_Interface_Key_ExA("", 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Open_Device_Interface_Key_ExW`

**Kind:** `Function` | **Ordinal:** `192` | **RVA:** `0x4400` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_open_device_interface_key_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Open_Device_Interface_Key instead.] The CM_Open_Device_Interface_Key_ExW function opens the registry subkey that is used by applications and drivers to store information that is specific to a device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Open_Device_Interface_KeyW`
- **Callers (3 across corpus):** `cfgmgr32!CM_Open_Device_Interface_Key_ExA`, `devobj!DevObjCreateDeviceInterfaceRegKey`, `devobj!DevObjOpenDeviceInterfaceRegKey`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Open_Device_Interface_Key_ExW(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance to open the registry subkey for. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | The requested registry security access to the registry subkey. |
| 2 | `disposition` | `std::uint32_t` | `in` | `4/4B` | Specifies how the registry key is to be opened. May be one of the following values: RegDisposition_OpenAlways Open the key if it exists. Otherwise, create the key. RegDisposition_OpenExisting Open the key only if it exists. |
| 3 | `phkDeviceInterface` | `HKEY*` | `out` | `8/4B` | Pointer to an HKEY that will receive the opened key upon success. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Open_Device_Interface_Key_ExW(L"", 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_And_Remove_SubTreeA`

**Kind:** `Function` | **Ordinal:** `193` | **RVA:** `0x28710` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Query_And_Remove_SubTree_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Query And Remove Sub Tree Ex A`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Query_And_Remove_SubTree_ExW`, `cfgmgr32!StringCchLengthW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Query_And_Remove_SubTreeA`).

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Query_And_Remove_SubTree_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_And_Remove_SubTreeA(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `pVetoType` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing veto type storage. |
| 2 | `pszVetoName` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for veto name. |
| 3 | `ulNameLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of name length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_And_Remove_SubTreeA(0U, nullptr, pszVetoNameBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_And_Remove_SubTreeW`

**Kind:** `Function` | **Ordinal:** `194` | **RVA:** `0x3110` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_query_and_remove_subtreew)

The CM_Query_And_Remove_SubTree function checks whether a device instance and its children can be removed and, if so, it removes them.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Query_And_Remove_SubTree`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (10 across corpus):** `cfgmgr32!CM_Query_And_Remove_SubTree_ExW`, `difxapi!CMachine::RestartDevicesUsingClassFilters`, `difxapi!CMachine::RestartDevicesUsingDeviceFilter`, `frameservermonitor!sub_180040E44`, `iscsiexe!DiscpRemoveLUNDevicesByPNP`, `mfsensorgroup!FSRemoveVirtualCameraByName`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_And_Remove_SubTreeW(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle to the device at the root of the subtree to be removed. This device instance handle is bound to the local machine. |
| 1 | `pVetoType` | `void*` | `out, opt` | `8/4B` | ( Optional ) If the caller does not pass NULL and the removal request is vetoed (that is, the function returns CR_REMOVE_VETOED), on return this points to a PNP_VETO_TYPE -typed value that indicates the reason for the veto. |
| 2 | `pszVetoName` | `wchar_t*` | `out, opt` | `8/4B` | ( Optional ) If the caller does not pass NULL and the removal request is vetoed (that is, the function returns CR_REMOVE_VETOED), on return this points to a text string that is associated with the veto type. |
| 3 | `ulNameLength` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied value representing the length (number of characters) of the string buffer supplied by pszVetoName . This should be set to MAX_PATH. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | A bitwise OR of the caller-supplied flag constants that are described in the Remarks section. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the other CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
wchar_t pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_And_Remove_SubTreeW(0U, nullptr, pszVetoNameBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_And_Remove_SubTree_ExA`

**Kind:** `Function` | **Ordinal:** `195` | **RVA:** `0x22160` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Query And Remove Sub Tree Ex A`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Query_And_Remove_SubTree_ExW`, `cfgmgr32!StringCchLengthW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Query_And_Remove_SubTreeA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Query_And_Remove_SubTree_ExW`, `cfgmgr32!StringCchLengthW`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Query_And_Remove_SubTreeA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_And_Remove_SubTree_ExA(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `pVetoType` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing veto type storage. |
| 2 | `pszVetoName` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for veto name. |
| 3 | `ulNameLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of name length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_And_Remove_SubTree_ExA(0U, nullptr, pszVetoNameBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_And_Remove_SubTree_ExW`

**Kind:** `Function` | **Ordinal:** `196` | **RVA:** `0x2100` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_query_and_remove_subtree_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Query_And_Remove_SubTree instead.] The CM_Query_And_Remove_SubTree_Ex function checks whether a device instance and its children can be removed and, if so, it removes them.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Query_And_Remove_SubTreeW`
- **Callers (7 across corpus):** `cfgmgr32!CM_Query_And_Remove_SubTree_ExA`, `devobj!DevObjChangeState`, `devobj!DevObjDeleteDevice`, `devobj!RestartAllDevicesUsingDrivers`, `devobj!RestartSingleDevice`, `setupapi!InstallNullDriver`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_And_Remove_SubTree_ExW(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle to the device at the root of the subtree to be removed. This device instance handle is bound to the machine handle supplied by hMachine . |
| 1 | `pVetoType` | `void*` | `out, opt` | `8/4B` | ( Optional ) If the caller does not pass NULL and the removal request is vetoed (that is, the function returns CR_REMOVE_VETOED), on return this points to a PNP_VETO_TYPE -typed value that indicates the reason for the veto. |
| 2 | `pszVetoName` | `wchar_t*` | `out, opt` | `8/4B` | ( Optional ) If the caller does not pass NULL and the removal request is vetoed (that is, the function returns CR_REMOVE_VETOED), on return this points to a text string that is associated with the veto type. |
| 3 | `ulNameLength` | `std::uint32_t` | `in, opt` | `4/4B` | ( Optional .) Caller-supplied value representing the length (number of characters) of the string buffer supplied by pszVetoName . This should be set to MAX_PATH. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | A bitwise OR of the caller-supplied flag constants that are described in the Remarks section. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
wchar_t pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_And_Remove_SubTree_ExW(0U, nullptr, pszVetoNameBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Arbitrator_Free_Data`

**Kind:** `Function` | **Ordinal:** `197` | **RVA:** `0x26AC0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Arbitrator Free Data`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Query_Arbitrator_Free_Data_Ex`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Query_Arbitrator_Free_Data_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Arbitrator_Free_Data(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pData` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing data storage. |
| 1 | `dataLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data len. |
| 2 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 3 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_RESOURCEID`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Arbitrator_Free_Data(nullptr, 0U, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Arbitrator_Free_Data_Ex`

**Kind:** `Function` | **Ordinal:** `198` | **RVA:** `0x26BD0` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Query_Arbitrator_Free_Data` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Arbitrator Free Data`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Query_Arbitrator_Free_Data_Ex`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Query_Arbitrator_Free_Data`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Arbitrator_Free_Data_Ex(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pData` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing data storage. |
| 1 | `dataLen` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data len. |
| 2 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 3 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_RESOURCEID`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Arbitrator_Free_Data_Ex(nullptr, 0U, 0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Arbitrator_Free_Size`

**Kind:** `Function` | **Ordinal:** `199` | **RVA:** `0x26C10` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Arbitrator Free Size`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Query_Arbitrator_Free_Size_Ex`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Query_Arbitrator_Free_Size_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Arbitrator_Free_Size(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `inout, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul size on output. |
| 1 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_DEVNODE`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_RESOURCEID`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Arbitrator_Free_Size(&pulSizeVal, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Arbitrator_Free_Size_Ex`

**Kind:** `Function` | **Ordinal:** `200` | **RVA:** `0x26D20` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Query_Arbitrator_Free_Size` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Arbitrator Free Size`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Query_Arbitrator_Free_Size_Ex`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Query_Arbitrator_Free_Size`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Arbitrator_Free_Size_Ex(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul size storage. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying resource id. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `CR_INVALID_RESOURCEID`, `CR_CALL_NOT_IMPLEMENTED`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Arbitrator_Free_Size_Ex(&pulSizeVal, 0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Remove_SubTree`

**Kind:** `Function` | **Ordinal:** `201` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Remove Sub Tree`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Remove_SubTree(std::uint32_t dnAncestor, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Remove_SubTree(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Remove_SubTree_Ex`

**Kind:** `Function` | **Ordinal:** `202` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Query Remove Sub Tree Ex`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Remove_SubTree_Ex(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Remove_SubTree_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Query_Resource_Conflict_List`

**Kind:** `Function` | **Ordinal:** `203` | **RVA:** `0x2CFB0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_query_resource_conflict_list)

The CM_Query_Resource_Conflict_List function identifies device instances having resource requirements that conflict with a specified device instance's resource description.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!Local_CM_Query_Resource_Conflict_List`, `ntdll!RtlFreeHeap`, `ntdll!RtlReAllocateHeap`, `cfgmgr32!CfgMgrExceptionHandler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `cfgmgr32!CM_Detect_Resource_Conflict_Ex`, `msports!RegisterDetectedSerialPort`, `setupapi!UpdateEditResConflictList`, `setupapi!pShowConflicts`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Query_Resource_Conflict_List(std::uintptr_t* pclConflictList, std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pclConflictList` | `std::uintptr_t*` | `out` | `8/4B` | Caller-supplied address of a location to receive a handle to a conflict list. |
| 1 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 2 | `resourceID` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied resource type identifier. This must be one of the ResType_ -prefixed constants defined in Cfgmgr32.h . |
| 3 | `resourceData` | `const void*` | `in` | `8/4B` | Caller-supplied pointer to a resource descriptor, which can be one of the structures listed under the CM_Add_Res_Des function's description of ResourceData . |
| 4 | `resourceLen` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied length of the structure pointed to by ResourceData . |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_CALL_NOT_IMPLEMENTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uintptr_t pclConflictListVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Query_Resource_Conflict_List(&pclConflictListVal, 0U, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Reenumerate_DevNode`

**Kind:** `Function` | **Ordinal:** `204` | **RVA:** `0x1FE0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_reenumerate_devnode)

The CM_Reenumerate_DevNode function enumerates the devices identified by a specified device node and all of its children.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Reenumerate_DevNode`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (8 across corpus):** `cfgmgr32!CM_Reenumerate_DevNode_Ex`, `ifsutil!DP_DRIVE::UninstallDevice`, `mispace!PuUninstallDevice`, `msports!SaveAdvancedSettings`, `sppnp!ResetDeviceEnumCallback`, `sti!RefreshDeviceParentHelper`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Reenumerate_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flags that specify how reenumeration should occur. This parameter can be set to a combination of the following flags, as noted: CM_REENUMERATE_ASYNCHRONOUS Reenumeration should occur asynchronously. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Reenumerate_DevNode(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Reenumerate_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `205` | **RVA:** `0x28740` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_reenumerate_devnode_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Reenumerate_DevNode instead.] The CM_Reenumerate_DevNode_Ex function enumerates the devices identified by a specified device node and all of its children.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Reenumerate_DevNode`
- **Callers (6 across corpus):** `devmgr!CMachine::CmReenumerate`, `mdminst!StartAddress`, `mispace!PuRescanAdapters`, `setupapi!SetupDiUnremoveDevice`, `storagewmi!PuRescanAdapters`, `storprop!IdeApplySettings`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Reenumerate_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied flags that specify how reenumeration should occur. This parameter can be set to a combination of the following flags, as noted: CM_REENUMERATE_ASYNCHRONOUS Reenumeration should occur asynchronously. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Reenumerate_DevNode_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_Driver`

**Kind:** `Function` | **Ordinal:** `206` | **RVA:** `0x28770` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Driver`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!IsLegalDeviceId`; invoked by `cfgmgr32!CM_Register_Device_Driver_Ex`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFC`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Register_Device_Driver_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_Driver(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_Driver(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_Driver_Ex`

**Kind:** `Function` | **Ordinal:** `207` | **RVA:** `0x28850` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Register_Device_Driver` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Driver`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!IsLegalDeviceId`; invoked by `cfgmgr32!CM_Register_Device_Driver_Ex`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Register_Device_Driver`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_Driver_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_Driver_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_InterfaceA`

**Kind:** `Function` | **Ordinal:** `208` | **RVA:** `0x2BF90` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Register_Device_Interface_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Interface Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Register_Device_InterfaceA`).

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Register_Device_Interface_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_InterfaceA(std::uint32_t dnDevInst, void* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pszReference` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying reference. |
| 3 | `pszDeviceInterface` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device interface. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_InterfaceA(0U, nullptr, "", pszDeviceInterfaceBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_InterfaceW`

**Kind:** `Function` | **Ordinal:** `209` | **RVA:** `0x2BFC0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Interface W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Register_Device_Interface`; invoked by `cfgmgr32!CM_Register_Device_Interface_ExW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Register_Device_Interface`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Register_Device_Interface_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_InterfaceW(std::uint32_t dnDevInst, void* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pszReference` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying reference. |
| 3 | `pszDeviceInterface` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device interface. |
| 4 | `pulLength` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
wchar_t pszDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_InterfaceW(0U, nullptr, L"", pszDeviceInterfaceBuf, &pulLengthVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_Interface_ExA`

**Kind:** `Function` | **Ordinal:** `210` | **RVA:** `0x2C0F0` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Interface Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Register_Device_InterfaceA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!Feature_DeviceInstall_CfgMgrApiFixes__private_IsEnabledD`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Register_Device_Interface_ExW`, `cfgmgr32!PnPUnicodeToMultiByte`, `cfgmgr32!CfgMgrExceptionHandler`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Register_Device_InterfaceA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_Interface_ExA(std::uint32_t dnDevInst, void* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pszReference` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying reference. |
| 3 | `pszDeviceInterface` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device interface. |
| 4 | `pulLength` | `std::uint32_t*` | `inout, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pul length on output. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_Interface_ExA(0U, nullptr, "", pszDeviceInterfaceBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Device_Interface_ExW`

**Kind:** `Function` | **Ordinal:** `211` | **RVA:** `0x2C2C0` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Register_Device_InterfaceW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Register Device Interface W`; delegates to `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Register_Device_Interface`; invoked by `cfgmgr32!CM_Register_Device_Interface_ExW`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Register_Device_InterfaceW`
- **Callers (2 across corpus):** `cfgmgr32!CM_Register_Device_Interface_ExA`, `devobj!DevObjCreateDeviceInterface`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Device_Interface_ExW(std::uint32_t dnDevInst, void* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `interfaceClassGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing interface class guid storage. |
| 2 | `pszReference` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying reference. |
| 3 | `pszDeviceInterface` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device interface. |
| 4 | `pulLength` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul length storage. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
wchar_t pszDeviceInterfaceBuf[64]{};
std::uint32_t pulLengthVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Device_Interface_ExW(0U, nullptr, L"", pszDeviceInterfaceBuf, &pulLengthVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Register_Notification`

**Kind:** `Function` | **Ordinal:** `212` | **RVA:** `0x1EE50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_register_notification)

The CM_Register_Notification function registers an application callback routine to be called when a PnP event of the specified type occurs. Use RegisterDeviceNotification instead of CM_Register_Notification if your code targets Windows 7 or earlier versions of Windows. Kernel mode callers should use IoRegisterPlugPlayNotification instead.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CMP_Register_Notification`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (147 across corpus):** `apx01000!Apx::ApfHelper::RegisterDeviceNotificationW`, `apx01000!Apx::ApfHelper::RegisterInterfaceNotification`, `audioendpointbuilder!CAudioEpbService::RegisterPnpNotifications`, `audiosrv!CAudioSrv::RegisterPnpNotifications`, `bdesvc!BdeSvcProcessWorkerQueue`, `bdesvc!ServiceMain`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Register_Notification(void* pFilter, void* pContext, void* pCallback, void** pNotifyContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFilter` | `void*` | `in` | `8/4B` | Pointer to a CM_NOTIFY_FILTER structure. |
| 1 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer to a caller-allocated buffer containing the context to be passed to the callback routine in pCallback . |
| 2 | `pCallback` | `void*` | `in` | `8/4B` | Pointer to the routine to be called when the specified PnP event occurs. See the Remarks section for the callback function's prototype. |
| 3 | `pNotifyContext` | `void**` | `out` | `8/4B` | Pointer to receive the HCMNOTIFICATION handle that corresponds to the registration call. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `ERROR_SUCCESS`, `ERROR_CANCELLED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_ALERTED`, `WAIT_TIMEOUT`, `ERROR_KERNEL_APC`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* pNotifyContextOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Register_Notification(nullptr, nullptr, nullptr, &pNotifyContextOut);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Remove_SubTree`

**Kind:** `Function` | **Ordinal:** `213` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Remove Sub Tree`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Remove_SubTree(std::uint32_t dnAncestor, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Remove_SubTree(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Remove_SubTree_Ex`

**Kind:** `Function` | **Ordinal:** `214` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Remove Sub Tree Ex`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Remove_SubTree_Ex(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnAncestor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn ancestor. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Remove_SubTree_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Device_EjectA`

**Kind:** `Function` | **Ordinal:** `215` | **RVA:** `0x28880` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Request_Device_Eject_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Request Device Eject Ex A`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Request_Device_Eject_ExW`, `cfgmgr32!StringCchLengthW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Request_Device_EjectA`).

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Request_Device_Eject_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Device_EjectA(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pVetoType` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing veto type storage. |
| 2 | `pszVetoName` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for veto name. |
| 3 | `ulNameLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of name length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Device_EjectA(0U, nullptr, pszVetoNameBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Device_EjectW`

**Kind:** `Function` | **Ordinal:** `216` | **RVA:** `0x288B0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_request_device_ejectw)

The CM_Request_Device_Eject function prepares a local device instance for safe removal, if the device is removable. If the device can be physically ejected, it will be.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Request_Device_Eject`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (2 across corpus):** `cfgmgr32!CM_Request_Device_Eject_ExW`, `devicesetupmanager!sub_18003A934`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Device_EjectW(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 1 | `pVetoType` | `void*` | `out, opt` | `8/4B` | ( Optional .) If not NULL , this points to a location that, if the removal request fails, receives a PNP_VETO_TYPE -typed value indicating the reason for the failure. |
| 2 | `pszVetoName` | `wchar_t*` | `out, opt` | `8/4B` | ( Optional .) If not NULL , this is a caller-supplied pointer to a string buffer that receives a text string. |
| 3 | `ulNameLength` | `std::uint32_t` | `in, opt` | `4/4B` | ( Optional .) Caller-supplied value representing the length of the string buffer supplied by pszVetoName . This should be set to MAX_PATH. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
wchar_t pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Device_EjectW(0U, nullptr, pszVetoNameBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Device_Eject_ExA`

**Kind:** `Function` | **Ordinal:** `217` | **RVA:** `0x28A00` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Request Device Eject Ex A`; delegates to `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Request_Device_Eject_ExW`, `cfgmgr32!StringCchLengthW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Request_Device_EjectA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!CM_Request_Device_Eject_ExW`, `cfgmgr32!StringCchLengthW`, `cfgmgr32!PnPUnicodeToMultiByte`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Request_Device_EjectA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Device_Eject_ExA(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `pVetoType` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing veto type storage. |
| 2 | `pszVetoName` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for veto name. |
| 3 | `ulNameLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of name length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Device_Eject_ExA(0U, nullptr, pszVetoNameBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Device_Eject_ExW`

**Kind:** `Function` | **Ordinal:** `218` | **RVA:** `0x28B30` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_request_device_eject_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Request_Device_Eject instead.] The CM_Request_Device_Eject_Ex function prepares a local or a remote device instance for safe removal, if the device is removable. If the device can be physically ejected, it will be.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Request_Device_EjectW`
- **Callers (2 across corpus):** `cfgmgr32!CM_Request_Device_Eject_ExA`, `hotplug!HotPlugEjectDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Device_Eject_ExW(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 1 | `pVetoType` | `void*` | `out, opt` | `8/4B` | ( Optional .) If not NULL , this points to a location that, if the removal request fails, receives a PNP_VETO_TYPE -typed value indicating the reason for the failure. |
| 2 | `pszVetoName` | `wchar_t*` | `out, opt` | `8/4B` | ( Optional .) If not NULL , this is a caller-supplied pointer to a string buffer that receives a text string. |
| 3 | `ulNameLength` | `std::uint32_t` | `in, opt` | `4/4B` | ( Optional .) Caller-supplied value representing the length of the string buffer supplied by pszVetoName . This should be set to MAX_PATH. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
wchar_t pszVetoNameBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Device_Eject_ExW(0U, nullptr, pszVetoNameBuf, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Eject_PC`

**Kind:** `Function` | **Ordinal:** `219` | **RVA:** `0x2D960` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_request_eject_pc)

The CM_Request_Eject_PC function requests that a portable PC, which is inserted in a local docking station , be ejected.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_Retrieve_Dock_Device`, `cfgmgr32!Local_CM_Request_Device_Eject`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Request_Eject_PC_Ex`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Eject_PC()`

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Eject_PC();
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Request_Eject_PC_Ex`

**Kind:** `Function` | **Ordinal:** `220` | **RVA:** `0x2DA20` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_request_eject_pc_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Request_Eject_PC instead.] The CM_Request_Eject_PC_Ex function requests that a portable PC, which is inserted in a local or a remote docking station , be ejected.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Request_Eject_PC`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Request_Eject_PC_Ex(void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hMachine` | `void*` | `in, opt` | `8/4B` | Supplies a machine handle that is returned by CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Request_Eject_PC_Ex(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_RestoreAll_DefaultPowerSchemes`

**Kind:** `Function` | **Ordinal:** `221` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `4B`

Restores all default power schemes.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_RestoreAll_DefaultPowerSchemes(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_RestoreAll_DefaultPowerSchemes(0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Restore_DefaultPowerScheme`

**Kind:** `Function` | **Ordinal:** `222` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Restore Default Power Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Restore_DefaultPowerScheme(std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Restore_DefaultPowerScheme(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Run_Detection`

**Kind:** `Function` | **Ordinal:** `223` | **RVA:** `0x26D60` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Run Detection`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFF8`.
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Run_Detection(std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Run_Detection(0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Run_Detection_Ex`

**Kind:** `Function` | **Ordinal:** `224` | **RVA:** `0x26D80` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Run Detection Ex`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Run_Detection_Ex(std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Run_Detection_Ex(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_ActiveScheme`

**Kind:** `Function` | **Ordinal:** `225` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set Active Scheme`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_ActiveScheme(std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_ActiveScheme(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Class_PropertyW`

**Kind:** `Function` | **Ordinal:** `226` | **RVA:** `0x2D500` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_class_propertyw)

The CM_Set_Class_Property function sets a class property for a device setup class or a device interface class.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!Local_CM_Set_Class_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Set_Class_Property_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Class_PropertyW(const void* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to set a device property. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device class property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device class property. To delete a property, set this to DEVPROP_TYPE_EMPTY. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device class property. If either the property or the data is to be deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_FAILURE`, `CR_INVALID_DATA`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Class_PropertyW(nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Class_Property_ExW`

**Kind:** `Function` | **Ordinal:** `227` | **RVA:** `0x2D5F0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_class_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Set_Class_Property instead.] The CM_Set_Class_Property_ExW function sets a class property for a device setup class or a device interface class.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_Class_PropertyW`
- **Callers (6 across corpus):** `devobj!DevObjSetDeviceInterfaceDefault`, `devobj!_DevObjSetClassProperty`, `setupapi!SetArrayToMultiSzClassProp`, `setupapi!pSetupProcessAddRegLine`, `setupapi!pSetupProcessBitRegLine`, `setupapi!pSetupProcessDelRegLine`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Class_Property_ExW(const void* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGUID` | `const void*` | `in` | `8/4B` | Pointer to the GUID that identifies the device interface class or device setup class for which to set a device property. For information about specifying the class type, see the ulFlags parameter. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device class property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device class property. To delete a property, set this to DEVPROP_TYPE_EMPTY . |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device class property. If either the property or the data is to be deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Class property flags: CM_CLASS_PROPERTY_INSTALLER ClassGUID specifies a device setup class. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_FAILURE`, `CR_INVALID_DATA`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Class_Property_ExW(nullptr, nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Class_Registry_PropertyA`

**Kind:** `Function` | **Ordinal:** `228` | **RVA:** `0x2C310` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set Class Registry Property A`; delegates to `cfgmgr32!CM_Set_Class_Registry_PropertyW`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!PnPMultiByteToUnicode`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_Class_Registry_PropertyW`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!PnPMultiByteToUnicode`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Class_Registry_PropertyA(void* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing class guid storage. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `buffer` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Class_Registry_PropertyA(nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Class_Registry_PropertyW`

**Kind:** `Function` | **Ordinal:** `229` | **RVA:** `0x2C480` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_class_registry_propertyw)

The CM_Set_Class_Registry_Property function sets or deletes a property of a device setup class .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwBytes & 0xFFFFFFFB`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `cfgmgr32!CfgMgrStringFromGuid`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CfgMgrConvertTextToSD`, `kernelbase!GetLastError`, `cfgmgr32!StringCbLengthW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!StringCbCopyW`, `ntdll!memmove`, `ntdll!memset`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `cfgmgr32!CM_Set_Class_Registry_PropertyA`, `devobj!_DevObjSetClassRegistryProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Class_Registry_PropertyW(void* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `classGuid` | `void*` | `in` | `8/4B` | A pointer to the GUID that represents the device setup class for which to set a property. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | A value of type ULONG that identifies the property to set. This value must be one of the CM_CRP_ Xxx values that are described for the ulProperty parameter of the CM_Get_Class_Registry_Property function. |
| 2 | `buffer` | `const void*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the property data. This parameter is optional and can be set to NULL . For more information about setting this parameter and the corresponding ulLength parameter, see the following Remarks section. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | A value of type ULONG that specifies the size, in bytes, of the property data. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for internal use only. Must be set to zero. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | A handle to a remote machine on which to set the specified device setup class property . This parameter is optional. If set to NULL , the property is set on the local machine. |

- **Returns:** If the operation succeeds, CM_Set_Class_Registry_Property returns CR_SUCCESS. Otherwise, the function returns one of the other CR_ Xxx status codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Class_Registry_PropertyW(nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Problem`

**Kind:** `Function` | **Ordinal:** `230` | **RVA:** `0x28B70` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_devnode_problem)

The CM_Set_DevNode_Problem function sets a problem code for a device that is installed in a local machine.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Set_DevNode_Problem`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (3 across corpus):** `cfgmgr32!CM_Set_DevNode_Problem_Ex`, `newdev!InstallDeviceWorker`, `umpnpmgr!SetDeviceProblem`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Problem(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the local machine. |
| 1 | `ulProblem` | `std::uint32_t` | `in` | `4/4B` | Supplies a problem code, which is zero or one of the CM_PROB_Xxx flags that are described in Device Manager Error Messages . A value of zero indicates that a problem is not set for the device. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Problem(0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Problem_Ex`

**Kind:** `Function` | **Ordinal:** `231` | **RVA:** `0x28CA0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_devnode_problem_ex)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Set_DevNode_Problem instead.] The CM_Set_DevNode_Problem_Ex function sets a problem code for a device that is installed in a local or a remote machine.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_DevNode_Problem`
- **Callers (2 across corpus):** `devobj!SetDevnodeNeedsReboot`, `setupapi!SetDevnodeNeedsReboot`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Problem_Ex(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Caller-supplied device instance handle that is bound to the machine handle supplied by hMachine . |
| 1 | `ulProblem` | `std::uint32_t` | `in` | `4/4B` | Supplies a problem code, which is zero or one of the CM_PROB_Xxx flags that are described in Device Manager Error Messages . A value of zero indicates that a problem code is not set for the device. |
| 2 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Must be set to zero. |
| 3 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle to which the caller-supplied device instance handle is bound. Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, the function returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Problem_Ex(0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_PropertyW`

**Kind:** `Function` | **Ordinal:** `232` | **RVA:** `0x3EC0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_devnode_propertyw)

The CM_Set_DevNode_Property function sets a device instance property.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Set_DevNode_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (19 across corpus):** `apmon!IppMon::SetPortNameInDeviceObject`, `cfgmgr32!CM_Set_DevNode_Property_ExW`, `devicesoftwareinstallationclient!DSICSoftwareInstaller::InstallSoftwareCallback`, `deviceupdateagent!PnpUtilsUpdateDeviceGroupUpdateStatus`, `devobj!DevUtilsUpdateRebootRequiredReason`, `drvsetup!WindowsUpdatePreInstallCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_PropertyW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device instance property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device instance property. To delete a property, this must be set to DEVPROP_TYPE_EMPTY. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device instance property. If either the property or the data is being deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_PropertyW(0U, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Property_ExW`

**Kind:** `Function` | **Ordinal:** `233` | **RVA:** `0x3E70` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_devnode_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Set_DevNode_Property instead.] The CM_Set_DevNode_Property_ExW function sets a device instance property.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_DevNode_PropertyW`
- **Callers (6 across corpus):** `devobj!DevObjCreateDeviceInfo`, `devobj!RestartAllDevicesUsingDrivers`, `devobj!SetDevnodeNeedsReinstall`, `devobj!_DevObjSetDeviceProperty`, `setupapi!pInitDevResourceDlg`, `setupapi!pSaveCustomResSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Property_ExW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device instance property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device instance property. To delete a property, this must be set to DEVPROP_TYPE_EMPTY. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device instance property. If either the property or the data is being deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Property_ExW(0U, nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Registry_PropertyA`

**Kind:** `Function` | **Ordinal:** `234` | **RVA:** `0x252B0` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Set_DevNode_Registry_Property_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Set Dev Node Registry Property Ex A`; delegates to `cfgmgr32!CM_Set_DevNode_Registry_Property_ExW`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!PnPMultiByteToUnicode`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Set_DevNode_Registry_PropertyA`).

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!CM_Set_DevNode_Registry_Property_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Registry_PropertyA(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Registry_PropertyA(0U, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Registry_PropertyW`

**Kind:** `Function` | **Ordinal:** `235` | **RVA:** `0x16F60` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_devnode_registry_propertyw)

The CM_Set_DevNode_Registry_Property function sets a specified device property in the registry.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwBytes & 0xFFFFFFFB`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!CfgMgrConvertTextToSD`, `kernelbase!GetLastError`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `cfgmgr32!StringCbCopyW`, `ntdll!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `cfgmgr32!CM_Set_DevNode_Registry_Property_ExW`, `newdev!DevUtilsSetConfigFlags`, `umpnpmgr!PnpSetDeviceRegProp`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Registry_PropertyW(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | A caller-supplied device instance handle that is bound to the local machine. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | A CM_DRP_-prefixed constant value that identifies the device property to be set in the registry. These constants are defined in Cfgmgr32.h . |
| 2 | `buffer` | `const void*` | `in, opt` | `8/4B` | A pointer to a caller-supplied buffer that supplies the requested device property, formatted appropriately for the property's data type. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | The length, in bytes, of the supplied device property. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Not used, must be zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Registry_PropertyW(0U, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Registry_Property_ExA`

**Kind:** `Function` | **Ordinal:** `236` | **RVA:** `0x252E0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set Dev Node Registry Property Ex A`; delegates to `cfgmgr32!CM_Set_DevNode_Registry_Property_ExW`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!PnPMultiByteToUnicode`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Set_DevNode_Registry_PropertyA`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_DevNode_Registry_Property_ExW`, `cfgmgr32!GetPropertyDataType`, `cfgmgr32!PnPMultiByteToUnicode`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `cfgmgr32!CM_Set_DevNode_Registry_PropertyA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Registry_Property_ExA(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `buffer` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_PROPERTY`, `CR_OUT_OF_MEMORY`, `CR_SUCCESS`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Registry_Property_ExA(0U, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_DevNode_Registry_Property_ExW`

**Kind:** `Function` | **Ordinal:** `237` | **RVA:** `0x16F20` | **CC:** `stdcall` | **x86 stack:** `24B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Set_DevNode_Registry_PropertyW` (the CM_Set_DevNode_Registry_Property function sets a specified device property in the registry).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_DevNode_Registry_PropertyW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `cfgmgr32!CM_Set_DevNode_Registry_Property_ExA`, `devobj!_DevObjSetDeviceRegistryProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_DevNode_Registry_Property_ExW(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulProperty` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying property. |
| 2 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 3 | `ulLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of length. |
| 4 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_DevNode_Registry_Property_ExW(0U, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Device_Interface_PropertyW`

**Kind:** `Function` | **Ordinal:** `238` | **RVA:** `0x3DF0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_device_interface_propertyw)

The CM_Set_Device_Interface_Property function sets a device property of a device interface.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0x7FFFFFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Set_Device_Interface_Property`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (10 across corpus):** `cfgmgr32!CM_Set_Device_Interface_Property_ExW`, `frameserver!FSSetDeviceInterfaceProperty`, `frameserverclient!FSSetDeviceInterfaceProperty`, `frameservercore!FSSetDeviceInterfaceProperty`, `frameservermonitor!sub_180012680`, `frameservermonitor!sub_180041330`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Device_Interface_PropertyW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance for which to set a property for. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device interface property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device interface property. To delete a property, this must be set to DEVPROP_TYPE_EMPTY. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device interface property. If either the property or the data is being deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_FLAG`, `CR_INVALID_POINTER`, `CR_FAILURE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Device_Interface_PropertyW(L"", nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_Device_Interface_Property_ExW`

**Kind:** `Function` | **Ordinal:** `239` | **RVA:** `0x3DA0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_set_device_interface_property_exw)

[Beginning with Windows 8 and Windows Server 2012, this function has been deprecated. Please use CM_Set_Device_Interface_Property instead.] The CM_Set_Device_Interface_Property_ExW function sets a device property of a device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_Device_Interface_PropertyW`
- **Callers (1 across corpus):** `devobj!_DevObjSetDeviceInterfaceProperty`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_Device_Interface_Property_ExW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that identifies the device interface instance for which to set a property for. |
| 1 | `propertyKey` | `const void*` | `in` | `8/4B` | Pointer to a DEVPROPKEY structure that represents the property key of the device interface property to set. |
| 2 | `propertyType` | `std::uint32_t` | `in` | `4/4B` | A DEVPROPTYPE -typed value that represents the property-data-type identifier for the device interface property. To delete a property, this must be set to DEVPROP_TYPE_EMPTY. |
| 3 | `propertyBuffer` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the property value of the device interface property. If either the property or the data is being deleted, this pointer must be set to NULL, and PropertyBufferSize must be set to zero. |
| 4 | `propertyBufferSize` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PropertyBuffer buffer. If PropertyBuffer is set to NULL, PropertyBufferSize must be set to zero. |
| 5 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |
| 6 | `hMachine` | `void*` | `in, opt` | `8/4B` | Caller-supplied machine handle, obtained from a previous call to CM_Connect_Machine . Note Using this function to access remote machines is not supported beginning with Windows 8 and Windows Server 2012, as this functionality has been removed. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_FAILURE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_Device_Interface_Property_ExW(L"", nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof`

**Kind:** `Function` | **Ordinal:** `240` | **RVA:** `0x2DA50` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hardware profile. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof_Ex`

**Kind:** `Function` | **Ordinal:** `241` | **RVA:** `0x2DA70` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof Ex`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof_Ex(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ulHardwareProfile` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hardware profile. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof_FlagsA`

**Kind:** `Function` | **Ordinal:** `242` | **RVA:** `0x2DAA0` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Set_HW_Prof_Flags_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof Flags Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Set_HW_Prof_FlagsA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Set_HW_Prof_Flags_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof_FlagsA(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 1 | `ulConfig` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying config. |
| 2 | `ulValue` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying value. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_INVALID_DEVICE_ID`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof_FlagsA(pDeviceIDBuf, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof_FlagsW`

**Kind:** `Function` | **Ordinal:** `243` | **RVA:** `0x1D00` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof Flags W`; delegates to `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Set_HW_Prof_Flags`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`; invoked by `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFFE`, `ulValue & 0xFFFFFFF8`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Set_HW_Prof_Flags`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof_FlagsW(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 1 | `ulConfig` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying config. |
| 2 | `ulValue` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying value. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_INVALID_DEVICE_ID`
```cpp
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof_FlagsW(pDeviceIDBuf, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof_Flags_ExA`

**Kind:** `Function` | **Ordinal:** `244` | **RVA:** `0x2DAC0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof Flags Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Set_HW_Prof_FlagsA`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Set_HW_Prof_FlagsA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof_Flags_ExA(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for device id. |
| 1 | `ulConfig` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying config. |
| 2 | `ulValue` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying value. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_INVALID_DEVICE_ID`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof_Flags_ExA(pDeviceIDBuf, 0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`

**Kind:** `Function` | **Ordinal:** `245` | **RVA:** `0x1780` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Set_HW_Prof_FlagsW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Set HW Prof Flags W`; delegates to `cfgmgr32!IsLegalDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Set_HW_Prof_Flags`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`; invoked by `cfgmgr32!CM_Set_HW_Prof_Flags_ExW`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Set_HW_Prof_FlagsW`
- **Callers (6 across corpus):** `cfgmgr32!CM_Set_HW_Prof_Flags_ExA`, `devobj!DevObjChangeState`, `devobj!DevObjRestartDevices`, `filemgmt!sub_1800278E8`, `setupapi!SetupDiChangeState`, `setupapi!SetupDiUnremoveDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Set_HW_Prof_Flags_ExW(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDeviceID` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for device id. |
| 1 | `ulConfig` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying config. |
| 2 | `ulValue` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying value. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `E_INVALIDARG`, `CR_INVALID_FLAG`, `CR_INVALID_DATA`, `CR_INVALID_DEVICE_ID`
```cpp
wchar_t pDeviceIDBuf[64]{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Set_HW_Prof_Flags_ExW(pDeviceIDBuf, 0U, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Setup_DevNode`

**Kind:** `Function` | **Ordinal:** `246` | **RVA:** `0x1E90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_setup_devnode)

The CM_Setup_DevNode function restarts a device instance that is not running because there is a problem with the device configuration.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ulFlags & 0xFFFFFFF0`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!CfgMgrEnableThreadPrivileges`, `cfgmgr32!Local_CM_Setup_DevNode`, `cfgmgr32!CfgMgrRestoreThreadPrivileges`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (9 across corpus):** `cfgmgr32!CM_Setup_DevNode_Ex`, `difxapi!CMachine::RestartDevicesUsingClassFilters`, `difxapi!CMachine::RestartDevicesUsingDeviceFilter`, `netsetupengine!NetSetupDevice::Restart`, `pnppolicy!pHandleDevicePolicyCheck`, `setupapi!ConfigureDeviceClass`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Setup_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | A device instance handle that is bound to the local system. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | One of the following flag values: CM_SETUP_DEVNODE_READY Restarts a device instance that is not running because of a problem with the device configuration. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise it returns one of the error codes with "CR_" prefix that are defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Setup_DevNode(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Setup_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `247` | **RVA:** `0x1E60` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Setup_DevNode` (the CM_Setup_DevNode function restarts a device instance that is not running because there is a problem with the device configuration).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Setup_DevNode`
- **Callers (6 across corpus):** `devobj!DevObjChangeState`, `devobj!DevObjDeleteDevice`, `devobj!RestartAllDevicesUsingDrivers`, `devobj!RestartSingleDevice`, `setupapi!InstallNullDriver`, `setupapi!SetupDiChangeState`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Setup_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Setup_DevNode_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Test_Range_Available`

**Kind:** `Function` | **Ordinal:** `248` | **RVA:** `0x2A1B0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Test Range Available`; delegates to `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!IsValidRangeList`, `cfgmgr32!CfgMgrBeginSynchronizedAccess`, `cfgmgr32!CfgMgrEndSynchronizedAccess`, `cfgmgr32!CfgMgrExceptionHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Test_Range_Available(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ullStartValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying start value. |
| 1 | `ullEndValue` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying end value. |
| 2 | `rlh` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying rlh. |
| 3 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_RANGE_LIST`, `CR_INVALID_FLAG`, `CR_INVALID_RANGE`, `CR_FAILURE`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Test_Range_Available(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Uninstall_DevNode`

**Kind:** `Function` | **Ordinal:** `249` | **RVA:** `0x16B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_uninstall_devnode)

The CM_Uninstall_DevNode function removes all persistent state associated with a device instance.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!PnPGetDevInstTable`, `cfgmgr32!DevInstTableDeviceIdFromDevInst`, `cfgmgr32!IsValidDeviceId`, `cfgmgr32!Local_CM_Uninstall_DevNode`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (4 across corpus):** `cfgmgr32!CM_Uninstall_DevNode_Ex`, `frameservermonitor!sub_180040E44`, `mfsensorgroup!FSRemoveVirtualCameraByName`, `netsetupengine!NetSetupDevice::Uninstall`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Uninstall_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Device instance handle that is bound to the local machine. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be set to zero. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Uninstall_DevNode(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Uninstall_DevNode_Ex`

**Kind:** `Function` | **Ordinal:** `250` | **RVA:** `0x1680` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Uninstall_DevNode` (the CM_Uninstall_DevNode function removes all persistent state associated with a device instance).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Uninstall_DevNode`
- **Callers (4 across corpus):** `devobj!DestroyDeviceInfoElement`, `devobj!DestroyDeviceInfoSet`, `devobj!DevObjCreateDeviceInfo`, `devobj!DevObjDeleteDevice`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Uninstall_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnDevInst` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying dn dev inst. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_SUCCESS`, `CR_INVALID_DEVNODE`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Uninstall_DevNode_Ex(0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Uninstall_DriverW`

**Kind:** `Function` | **Ordinal:** `251` | **RVA:** `0x27CE0` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Uninstall Driver W`; delegates to `cfgmgr32!Local_CM_Uninstall_Driver`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `drvsetup!UninstallPrimitiveDriver`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `cfgmgr32!WPP_SF_`, `cfgmgr32!Local_CM_Uninstall_Driver`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `drvsetup!UninstallPrimitiveDriver`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Uninstall_DriverW(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `infPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying inf path. |
| 1 | `hardwareId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying hardware id. |
| 2 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 3 | `callbackContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying callback context. |
| 4 | `needReboot` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing need reboot storage. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t needRebootVal{};
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Uninstall_DriverW(L"", L"", nullptr, 0ULL, &needRebootVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Unregister_Device_InterfaceA`

**Kind:** `Function` | **Ordinal:** `252` | **RVA:** `0x2C820` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Unregister_Device_Interface_ExA` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Unregister Device Interface Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Unregister_Device_Interface_ExW`, `cfgmgr32!CfgMgrExceptionHandler`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Unregister_Device_InterfaceA`).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `cfgmgr32!CM_Unregister_Device_Interface_ExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Unregister_Device_InterfaceA(const char* pszDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying device interface. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Unregister_Device_InterfaceA("", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Unregister_Device_InterfaceW`

**Kind:** `Function` | **Ordinal:** `253` | **RVA:** `0x2C830` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Unregister Device Interface W`; delegates to `cfgmgr32!Local_CM_Unregister_Device_Interface`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Unregister_Device_Interface_ExW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!Local_CM_Unregister_Device_Interface`, `cfgmgr32!CfgMgrExceptionHandler`
- **Callers (1 across corpus):** `cfgmgr32!CM_Unregister_Device_Interface_ExW`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Unregister_Device_InterfaceW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying device interface. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Unregister_Device_InterfaceW(L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Unregister_Device_Interface_ExA`

**Kind:** `Function` | **Ordinal:** `254` | **RVA:** `0x2C880` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Unregister Device Interface Ex A`; delegates to `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Unregister_Device_Interface_ExW`, `cfgmgr32!CfgMgrExceptionHandler`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cfgmgr32!CM_Unregister_Device_InterfaceA`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CfgMgrCaptureAndConvertAnsiArg`, `cfgmgr32!CM_Unregister_Device_Interface_ExW`, `cfgmgr32!CfgMgrExceptionHandler`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `cfgmgr32!CM_Unregister_Device_InterfaceA`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Unregister_Device_Interface_ExA(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying device interface. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `S_OK`, `CR_INVALID_POINTER`, `CR_INVALID_FLAG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Unregister_Device_Interface_ExA("", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Unregister_Device_Interface_ExW`

**Kind:** `Function` | **Ordinal:** `255` | **RVA:** `0x2C940` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!CM_Unregister_Device_InterfaceW` (internal/undocumented `cfgmgr32.dll` routine implementing `CM Unregister Device Interface W`; delegates to `cfgmgr32!Local_CM_Unregister_Device_Interface`, `cfgmgr32!CfgMgrExceptionHandler`; invoked by `cfgmgr32!CM_Unregister_Device_Interface_ExW`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!CM_Unregister_Device_InterfaceW`
- **Callers (3 across corpus):** `cfgmgr32!CM_Unregister_Device_Interface_ExA`, `devobj!DevObjRemoveDeviceInterface`, `devobj!pDevObjDeleteDeviceInterfaces`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Unregister_Device_Interface_ExW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDeviceInterface` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying device interface. |
| 1 | `ulFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `hMachine` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing machine storage. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_INVALID_POINTER`, `CR_INVALID_FLAG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Unregister_Device_Interface_ExW(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Unregister_Notification`

**Kind:** `Function` | **Ordinal:** `256` | **RVA:** `0x20240` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/cfgmgr32/nf-cfgmgr32-cm_unregister_notification)

Use UnregisterDeviceNotification instead of CM_Unregister_Notification if your code targets Windows 7 or earlier versions of Windows. The CM_Unregister_Notification function closes the specified HCMNOTIFICATION handle.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Acquires synchronization primitive(s): `AcquireSRWLockExclusive`.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `cfgmgr32!MicrosoftTelemetryAssertTriggeredNoArgs`, `ntdll!RtlUnsubscribeWnfNotificationWaitForCompletion`, `cfgmgr32!UnregisterClient`, `ntdll!RtlAcquireSRWLockExclusive`, `kernelbase!SleepConditionVariableSRW`, `ntdll!RtlReleaseSRWLockExclusive`, `kernelbase!CloseHandle`, `cfgmgr32!DereferenceClientContext`, `cfgmgr32!MapWin32ErrorToConfigret`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
- **Callers (199 across corpus):** `apx01000!Apx::ApfIpcIoLinkMgr::Close`, `apx01000!Apx::ApfIpcIoLinkMgr::OnCmInterfaceRemoval`, `audioendpointbuilder!MyServiceTerminate`, `audiosrv!MyServiceTerminate`, `bdesvc!BdeSvcOnWorkComplete`, `bdesvc!BdeSvcProcessWorkerQueue`
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Unregister_Notification(void* notifyContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `notifyContext` | `void*` | `in` | `8/4B` | The HCMNOTIFICATION handle returned by the CM_Register_Notification function. |

- **Returns:** If the operation succeeds, the function returns CR_SUCCESS. Otherwise, it returns one of the CR_-prefixed error codes defined in Cfgmgr32.h .
- **Possible Error / Status Codes:** `CR_SUCCESS`, `ERROR_SUCCESS`, `S_OK`, `ERROR_TIMEOUT`, `WAIT_TIMEOUT`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_UNSUCCESSFUL`, `STATUS_TOO_LATE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Unregister_Notification(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!CM_Write_UserPowerKey`

**Kind:** `Function` | **Ordinal:** `257` | **RVA:** `0x279E0` | **CC:** `stdcall` | **x86 stack:** `32B`

Internal/undocumented `cfgmgr32.dll` routine implementing `CM Write User Power Key`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CM_Write_UserPowerKey(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused4. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused5. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused6. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused7. |
| 7 | `unused8` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused8. |

- **Returns:** `CONFIGRET` (`0` = `CR_SUCCESS`; non-zero `CR_*` error code on failure).
- **Possible Error / Status Codes:** `CR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeCM_Write_UserPowerKey(0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `cfgmgr32!DevCloseObjectQuery`

**Kind:** `Function` | **Ordinal:** `258` | **RVA:** `0x20FE0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Close Object Query`; invoked by `apmon!APMon::Port::CheckAndWaitForProtocols`, `apmon!IppMon::DeviceInstallation::DiscoverViaDirectedDisco`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaDirectedDiscovery`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (227 across corpus):** `apmon!APMon::Port::CheckAndWaitForProtocols`, `apmon!IppMon::DeviceInstallation::DiscoverViaDirectedDisco`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaDirectedDiscovery`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaMulticast`, `apmon!DeviceObject::DoesDeviceExist`, `apmon!IppMon::AssocListener::Stop`
- **Signature:** `void CBNT_WINAPI DevCloseObjectQuery(void* hDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dev query storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::CfgMgr32::InvokeDevCloseObjectQuery(nullptr); !res.has_value()) { /* handle load error */ }
```

### `cfgmgr32!DevCreateObjectQuery`

**Kind:** `Function` | **Ordinal:** `259` | **RVA:** `0x19C00` | **CC:** `stdcall` | **x86 stack:** `36B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!DevCreateObjectQueryEx` (internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `apmon!APMon::Port::CheckAndWaitForProtocols`, `apmon!IppMon::DeviceInstallation::DiscoverViaDirectedDisco`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaDirectedDiscovery`).

- **Internal Behavior / Modes:** Straight-line execution (~27 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!DevCreateObjectQueryEx`
- **Callers (116 across corpus):** `audioendpointbuilder!DevQueryMEPAPOCallback`, `audioendpointbuilder!CMidiBuilder::Initialize`, `audioendpointbuilder!CAudioEpbService::RegisterEffectPackNotificationsImp`, `audioendpointbuilder!CAudioEpbService::RegisterPnpNotifications`, `audiokse!sub_180048A28`, `audiosrv!GetHidCollectionsInContainer`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQuery(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 2 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 3 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 4 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 5 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 6 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 7 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 8 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQuery(0U, 0U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevCreateObjectQueryEx`

**Kind:** `Function` | **Ordinal:** `260` | **RVA:** `0x19E50` | **CC:** `stdcall` | **x86 stack:** `44B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `apmon!APMon::Port::CheckAndWaitForProtocols`, `apmon!IppMon::DeviceInstallation::DiscoverViaDirectedDisco`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaDirectedDiscovery`.

- **Internal Behavior / Modes:** Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!DevQueryProvider`
- **Callers (62 across corpus):** `apmon!APMon::Port::CheckAndWaitForProtocols`, `apmon!IppMon::DeviceInstallation::DiscoverViaDirectedDisco`, `apmon!Ncd::TDeviceDiscovery::DiscoverViaDirectedDiscovery`, `apmon!IppMon::AssocListener::Start`, `apmon!IppMon::PnPQuery::Start`, `apmon!Ncd::PnPQuery::Start`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQueryEx(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 2 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 3 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 4 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 5 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 6 | `cExtendedParameterCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c extended parameter count. |
| 7 | `pExtendedParameters` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying extended parameters input data. |
| 8 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 9 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 10 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQueryEx(0U, 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevCreateObjectQueryFromId`

**Kind:** `Function` | **Ordinal:** `261` | **RVA:** `0x18CD0` | **CC:** `stdcall` | **x86 stack:** `40B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!DevCreateObjectQueryFromIdEx` (internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query From Id Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `apmon!Ncd::TDeviceDiscovery::DiscoverViaMulticast`, `apmon!IppMon::Port::UpdateRemoteAddress`, `apmon!Ncd::TPort::UpdateRemoteURL`).

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!DevCreateObjectQueryFromIdEx`
- **Callers (31 across corpus):** `apmon!DeviceObject::DoesDeviceExist`, `apmon!DeviceObject::WaitForDriverInstallation`, `dafwiprov!WaitForWSDDevice`, `deviceaccess!DafGetAepFriendlyName`, `deviceflows.datamodel!DeviceFlows::DataModel::DeviceObjectListnerForUIBC::`, `deviceflows.datamodel!DeviceUninstaller::StartUninstall`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQueryFromId(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszObjectId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying object id. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 6 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 7 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 8 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 9 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQueryFromId(0U, L"", 0U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevCreateObjectQueryFromIdEx`

**Kind:** `Function` | **Ordinal:** `262` | **RVA:** `0x18D40` | **CC:** `stdcall` | **x86 stack:** `48B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query From Id Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `apmon!Ncd::TDeviceDiscovery::DiscoverViaMulticast`, `apmon!IppMon::Port::UpdateRemoteAddress`, `apmon!Ncd::TPort::UpdateRemoteURL`.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!DevQueryProvider`
- **Callers (13 across corpus):** `apmon!Ncd::TDeviceDiscovery::DiscoverViaMulticast`, `apmon!IppMon::Port::UpdateRemoteAddress`, `apmon!Ncd::TPort::UpdateRemoteURL`, `cfgmgr32!DevCreateObjectQueryFromId`, `dafpos!pos::DevObjectQuery::CreateFromId`, `devdispitemprovider!CreateObjectQueryFromQueryData`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQueryFromIdEx(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszObjectId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying object id. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 6 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 7 | `cExtendedParameterCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c extended parameter count. |
| 8 | `pExtendedParameters` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying extended parameters input data. |
| 9 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 10 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 11 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQueryFromIdEx(0U, L"", 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevCreateObjectQueryFromIds`

**Kind:** `Function` | **Ordinal:** `263` | **RVA:** `0x33480` | **CC:** `stdcall` | **x86 stack:** `40B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!DevCreateObjectQueryFromIdsEx` (internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query From Ids Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `cfgmgr32!DevCreateObjectQueryFromIds`, `devdispitemprovider!CreateObjectQueryFromQueryData`).

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!DevCreateObjectQueryFromIdsEx`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQueryFromIds(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszzObjectIds` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pszz object ids. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 6 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 7 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 8 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 9 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQueryFromIds(0U, L"", 0U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevCreateObjectQueryFromIdsEx`

**Kind:** `Function` | **Ordinal:** `264` | **RVA:** `0x334F0` | **CC:** `stdcall` | **x86 stack:** `48B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Create Object Query From Ids Ex`; delegates to `cfgmgr32!DevQueryProvider`; invoked by `cfgmgr32!DevCreateObjectQueryFromIds`, `devdispitemprovider!CreateObjectQueryFromQueryData`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!DevQueryProvider`
- **Callers (2 across corpus):** `cfgmgr32!DevCreateObjectQueryFromIds`, `devdispitemprovider!CreateObjectQueryFromQueryData`
- **Signature:** `std::int32_t CBNT_WINAPI DevCreateObjectQueryFromIdsEx(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszzObjectIds` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pszz object ids. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 6 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 7 | `cExtendedParameterCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c extended parameter count. |
| 8 | `pExtendedParameters` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying extended parameters input data. |
| 9 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 10 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 11 | `phDevQuery` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ph dev query storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevCreateObjectQueryFromIdsEx(0U, L"", 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevFindProperty`

**Kind:** `Function` | **Ordinal:** `265` | **RVA:** `0x1F4B0` | **CC:** `stdcall` | **x86 stack:** `20B`

Wrapper in `cfgmgr32.dll` around `ntdll!_wcsicmp` (compares or transforms strings for ordering/collation).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!_wcsicmp`
- **Callers (100 across corpus):** `audioendpointbuilder!DevQueryCallback`, `audioendpointbuilder!DevQueryMEPAPOCallback`, `audioendpointbuilder!Microsoft::Bluetooth::Audio::Internal::AudioEndpoint`, `audioendpointbuilder!IsSidebandContainerId`, `audioendpointbuilder!MidiDriverDevQueryCallback`, `audioendpointbuilder!CBleMidiEndpointBuilder::ReadDeviceTag`
- **Signature:** `const void* CBNT_WINAPI DevFindProperty(const void* pKey, std::uint32_t store, const wchar_t* pszLocaleName, std::uint32_t cProperties, const void* pProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pKey` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying key input data. |
| 1 | `store` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying store. |
| 2 | `pszLocaleName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying locale name. |
| 3 | `cProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c properties. |
| 4 | `pProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying properties input data. |

- **Returns:** `const void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevFindProperty(nullptr, 0U, L"", 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `cfgmgr32!DevFreeObjectProperties`

**Kind:** `Function` | **Ordinal:** `266` | **RVA:** `0x1ED80` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Free Object Properties`; delegates to `cfgmgr32!operator delete`; invoked by `apmon!IppMon::PnPQuery::BuildFaxProperties`, `apmon!Ncd::NDAFUtil::GetDeviceIsPresentFromDeviceObject`, `apmon!Ncd::NDAFUtil::GetLastNotificationTimeFromDeviceObje`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!operator delete`
- **Callers (367 across corpus):** `apmon!IppMon::PnPQuery::BuildFaxProperties`, `apmon!Ncd::NDAFUtil::GetDeviceIsPresentFromDeviceObject`, `apmon!Ncd::NDAFUtil::GetLastNotificationTimeFromDeviceObje`, `apmon!Ncd::DeviceInfo::UpdateDeviceInfo`, `apmon!IppMon::PnPQuery::_FaxOutQueryCallback`, `audioendpointbuilder!DevQueryCallback`
- **Signature:** `void CBNT_WINAPI DevFreeObjectProperties(std::uint32_t cPropertyCount, const void* pProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cPropertyCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c property count. |
| 1 | `pProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying properties input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::CfgMgr32::InvokeDevFreeObjectProperties(0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `cfgmgr32!DevFreeObjects`

**Kind:** `Function` | **Ordinal:** `267` | **RVA:** `0x1F410` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Free Objects`; delegates to `cfgmgr32!operator delete`; invoked by `audioendpointbuilder!GetEffectPacksRootDeviceName`, `audioendpointbuilder!Microsoft::Bluetooth::Audio::Internal::AudioEndpoint`, `audioendpointbuilder!IsSidebandContainerId`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!operator delete`
- **Callers (145 across corpus):** `audioendpointbuilder!GetEffectPacksRootDeviceName`, `audioendpointbuilder!Microsoft::Bluetooth::Audio::Internal::AudioEndpoint`, `audioendpointbuilder!IsSidebandContainerId`, `audioendpointbuilder!CAudioDeviceManager::RemoveAudioDevice`, `audioendpointbuilder!GetEffectPacksRootDeviceName_old`, `audioendpointbuilder!wil::details::lambda_call<<lambda_cbca045e0dd913cb0a`
- **Signature:** `void CBNT_WINAPI DevFreeObjects(std::uint32_t cObjectCount, const void* pObjects)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cObjectCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c object count. |
| 1 | `pObjects` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying objects input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::CfgMgr32::InvokeDevFreeObjects(0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `cfgmgr32!DevGetObjectProperties`

**Kind:** `Function` | **Ordinal:** `268` | **RVA:** `0x1A1C0` | **CC:** `stdcall` | **x86 stack:** `28B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!DevGetObjectPropertiesEx` (internal/undocumented `cfgmgr32.dll` routine implementing `Dev Get Object Properties Ex`; delegates to `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `ntdll!EtwEventActivityIdControl`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`; invoked by `btagservice!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavctpsvc!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavrcp!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`).

- **Internal Behavior / Modes:** Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!DevGetObjectPropertiesEx`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (259 across corpus):** `apmon!IppMon::PnPQuery::BuildFaxProperties`, `apmon!Ncd::NDAFUtil::GetDeviceIsPresentFromDeviceObject`, `apmon!Ncd::NDAFUtil::GetLastNotificationTimeFromDeviceObje`, `apmon!Ncd::DeviceInfo::UpdateDeviceInfo`, `apmon!IppMon::PnPQuery::_FaxOutQueryCallback`, `audioendpointbuilder!DevQueryCallback`
- **Signature:** `std::int32_t CBNT_WINAPI DevGetObjectProperties(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t* pcPropertyCount, void** ppProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszObjectId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying object id. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `pcPropertyCount` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pc property count storage. |
| 6 | `ppProperties` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned properties. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_FAIL`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t pcPropertyCountVal{};
void* ppPropertiesOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeDevGetObjectProperties(0U, L"", 0U, 0U, nullptr, &pcPropertyCountVal, &ppPropertiesOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevGetObjectPropertiesEx`

**Kind:** `Function` | **Ordinal:** `269` | **RVA:** `0x1A210` | **CC:** `stdcall` | **x86 stack:** `36B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Get Object Properties Ex`; delegates to `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `ntdll!EtwEventActivityIdControl`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`; invoked by `btagservice!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavctpsvc!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavrcp!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `ntdll!EtwEventActivityIdControl`, `cfgmgr32!TIoctlQuery::SyncQuery`, `cfgmgr32!operator delete`, `cfgmgr32!TRpcQuery::PropertyGet`, `cfgmgr32!TInprocQuery::PropertyGet`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (56 across corpus):** `btagservice!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavctpsvc!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `bthavrcp!Microsoft::Bluetooth::Foundation::AsyncDeviceWatcher`, `capabilityaccesshandlers!WiFiDirectCapabilityHandler::GetConsentNameFromConse`, `cfgmgr32!DevGetObjectProperties`, `dafdockingprovider!DockingDevnodeHelpers::IsAssociated`
- **Signature:** `std::int32_t CBNT_WINAPI DevGetObjectPropertiesEx(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcPropertyCount, void** ppProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `pszObjectId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying object id. |
| 2 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 3 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 4 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 5 | `cExtendedParameterCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c extended parameter count. |
| 6 | `pExtendedParameters` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying extended parameters input data. |
| 7 | `pcPropertyCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pc property count on output. |
| 8 | `ppProperties` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned properties. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_FAIL`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t pcPropertyCountVal{};
void* ppPropertiesOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeDevGetObjectPropertiesEx(0U, L"", 0U, 0U, nullptr, 0U, nullptr, &pcPropertyCountVal, &ppPropertiesOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevGetObjects`

**Kind:** `Function` | **Ordinal:** `270` | **RVA:** `0x18E30` | **CC:** `stdcall` | **x86 stack:** `32B`

Wrapper in `cfgmgr32.dll` around `cfgmgr32!DevGetObjectsEx` (internal/undocumented `cfgmgr32.dll` routine implementing `Dev Get Objects Ex`; delegates to `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `cfgmgr32!SetQueryActivityId`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`; invoked by `cfgmgr32!DevGetObjects`, `das!RemoveProviderAssociations`, `microsoft.bluetooth.service!sub_1802626C8`).

- **Internal Behavior / Modes:** Straight-line execution (~25 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!DevGetObjectsEx`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (109 across corpus):** `audioendpointbuilder!GetEffectPacksRootDeviceName`, `audioendpointbuilder!Microsoft::Bluetooth::Audio::Internal::AudioEndpoint`, `audioendpointbuilder!IsSidebandContainerId`, `audioendpointbuilder!CAudioDeviceManager::RemoveAudioDevice`, `audioendpointbuilder!GetEffectPacksRootDeviceName_old`, `audiohandlers!sub_180077FF8`
- **Signature:** `std::int32_t CBNT_WINAPI DevGetObjects(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t* pcObjectCount, void** ppObjects)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 2 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 3 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 4 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 5 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 6 | `pcObjectCount` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pc object count storage. |
| 7 | `ppObjects` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned objects. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_FAIL`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t pcObjectCountVal{};
void* ppObjectsOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeDevGetObjects(0U, 0U, 0U, nullptr, 0U, nullptr, &pcObjectCountVal, &ppObjectsOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevGetObjectsEx`

**Kind:** `Function` | **Ordinal:** `271` | **RVA:** `0x18E90` | **CC:** `stdcall` | **x86 stack:** `40B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Get Objects Ex`; delegates to `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `cfgmgr32!SetQueryActivityId`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`; invoked by `cfgmgr32!DevGetObjects`, `das!RemoveProviderAssociations`, `microsoft.bluetooth.service!sub_1802626C8`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cfgmgr32!FindDispatchInfo`, `cfgmgr32!GetPreferredLanguageList`, `cfgmgr32!FixQueryDataIds`, `cfgmgr32!SetQueryActivityId`, `cfgmgr32!TIoctlQuery::ObjectEnum`, `ntdll!EtwEventActivityIdControl`, `cfgmgr32!operator delete`, `cfgmgr32!DqUtilMapError`, `cfgmgr32!TInprocQuery::ObjectEnum`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (15 across corpus):** `cfgmgr32!DevGetObjects`, `das!RemoveProviderAssociations`, `microsoft.bluetooth.service!sub_1802626C8`, `microsoft.bluetooth.service!sub_180263654`, `printerservicesadapter!PrinterSettingsAdapter::_CheckAssociation`, `systemsettings.handlers!SystemSettings::Handlers::DeviceContainerElement::Is`
- **Signature:** `std::int32_t CBNT_WINAPI DevGetObjectsEx(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcObjectCount, void** ppObjects)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `queryFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling query flags behavior. |
| 2 | `cRequestedProperties` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c requested properties. |
| 3 | `pRequestedProperties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying requested properties input data. |
| 4 | `cFilterExpressionCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c filter expression count. |
| 5 | `pFilter` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying filter input data. |
| 6 | `cExtendedParameterCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of c extended parameter count. |
| 7 | `pExtendedParameters` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying extended parameters input data. |
| 8 | `pcObjectCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pc object count on output. |
| 9 | `ppObjects` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned objects. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_FAIL`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t pcObjectCountVal{};
void* ppObjectsOut = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeDevGetObjectsEx(0U, 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, &pcObjectCountVal, &ppObjectsOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!DevSetObjectProperties`

**Kind:** `Function` | **Ordinal:** `272` | **RVA:** `0x18760` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Dev Set Object Properties`; delegates to `cfgmgr32!FindDispatchInfo`, `cfgmgr32!TIoctlQuery::PropertySet`, `cfgmgr32!TInprocQuery::PropertySet`, `cfgmgr32!TRpcQuery::PropertySet`; invoked by `apmon!Ncd::NDAFUtil::SetCertHashInDeviceObject`, `apmon!Ncd::NDAFUtil::SetPortNameInDeviceObject`, `audioendpointbuilder!DevQueryCallback`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cfgmgr32!FindDispatchInfo`, `cfgmgr32!TIoctlQuery::PropertySet`, `cfgmgr32!TInprocQuery::PropertySet`, `cfgmgr32!TRpcQuery::PropertySet`
- **Callers (38 across corpus):** `apmon!Ncd::NDAFUtil::SetCertHashInDeviceObject`, `apmon!Ncd::NDAFUtil::SetPortNameInDeviceObject`, `audioendpointbuilder!DevQueryCallback`, `audioendpointbuilder!SetModeSupportForDevInterface`, `devdispitemprovider!NsContainer::TQuery::PropertySet`, `devdispitemprovider!NsInterface::TQuery::PropertySet`
- **Signature:** `std::int32_t CBNT_WINAPI DevSetObjectProperties(std::uint32_t objectType, const wchar_t* objectId, std::uint32_t propertyCount, const void* properties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying object type. |
| 1 | `objectId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying object id. |
| 2 | `propertyCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of property count. |
| 3 | `properties` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying properties input data. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeDevSetObjectProperties(0U, L"", 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceClose`

**Kind:** `Function` | **Ordinal:** `273` | **RVA:** `0x21D00` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdeviceclose)

Closes the software device handle. When the handle is closed, if the lifetime of the SwDevice is SWDeviceLifetimeHandle , PnP will initiate the process of "unplugging" the device. The device will no longer be reported as a child of its parent device.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernel32!GetCurrentThreadId`, `kernel32!CancelIoExStub`, `ntdll!TpWaitForIoCompletion`, `ntdll!TpReleaseIoCompletion`, `kernelbase!CloseHandle`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `kernelbase!FreeLibrary`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtQueryVirtualMemory`
- **Callers (53 across corpus):** `apmon!DeviceObject::Uninstall`, `apx01000!Apx::ApfDevice::CreateApxDevice`, `apx01000!Apx::ApfDevice::FindOrCreateApxRootContainer`, `apx01000!Apx::ApfDevice::RemoveDevice`, `audioendpointbuilder!CAudioDevice::DisableSwDevice`, `audioendpointbuilder!MidiPortsRemoveByDeviceInterfaceId`
- **Signature:** `void CBNT_WINAPI SwDeviceClose(void* hSwDevice)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to close. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceClose(nullptr); !res.has_value()) { /* handle load error */ }
```

### `cfgmgr32!SwDeviceCreate`

**Kind:** `Function` | **Ordinal:** `274` | **RVA:** `0x21020` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdevicecreate)

Initiates the enumeration of a software device.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!memset`, `rpcrt4!MesEncodeDynBufferHandleCreate`, `cfgmgr32!SwdUtilGetMultiSzSize`, `rpcrt4!NdrMesTypeEncode3`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ntdll!RtlInitUnicodeString`, `ntdll!NtCreateFile`, `kernelbase!GetModuleHandleExW`, `kernelbase!CreateThreadpoolIo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (37 across corpus):** `apmon!DeviceObject::CreateAsync`, `apx01000!Apx::ApfDevice::CreateApxDevice`, `apx01000!Apx::ApfDevice::FindOrCreateApxRootContainer`, `audioendpointbuilder!CreateMidiPort`, `audioendpointbuilder!CMidiBuilder::EnumerateMidiSynth`, `audioendpointbuilder!CAudioDevice::InitializeInternal`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceCreate(const wchar_t* pszEnumeratorName, const wchar_t* pszParentDeviceInstance, const void* pCreateInfo, std::uint32_t cPropertyCount, const void* pProperties, void* pCallback, void* pContext, void* phSwDevice)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszEnumeratorName` | `const wchar_t*` | `in` | `8/4B` | A string that names the enumerator of the software device. Choose a name that represents the component that enumerates the devices. |
| 1 | `pszParentDeviceInstance` | `const wchar_t*` | `in` | `8/4B` | A string that specifies the device instance ID of the device that is the parent of the software device. |
| 2 | `pCreateInfo` | `const void*` | `in` | `8/4B` | A pointer to a SW_DEVICE_CREATE_INFO structure that describes info that PnP uses to create the device. |
| 3 | `cPropertyCount` | `std::uint32_t` | `in` | `4/4B` | The number of DEVPROPERTY structures in the pProperties array. |
| 4 | `pProperties` | `const void*` | `in, opt` | `8/4B` | An optional array of DEVPROPERTY structures. These properties are set on the device after it is created but before a notification that the device has been created are sent. For more info, see Remarks. This pointer can be NULL . |
| 5 | `pCallback` | `void*` | `in` | `8/4B` | The SW_DEVICE_CREATE_CALLBACK callback function that the operating system calls after PnP enumerates the device. |
| 6 | `pContext` | `void*` | `in, opt` | `8/4B` | An optional client context that the operating system passes to the callback function. This pointer can be NULL . |
| 7 | `phSwDevice` | `void*` | `out` | `8/4B` | A pointer to a variable that receives the HSWDEVICE handle that represents the device. Call SwDeviceClose to close this handle after the client app wants PnP to remove the device. |

- **Returns:** S_OK is returned if device enumeration was successfully initiated. This does not mean that the device has been successfully enumerated. Check the CreateResult parameter of the SW_DEVICE_CREATE_CALLBACK callback function to determine if the device was successfully enumerated.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_IO_PENDING`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_HANDLE`, `ERROR_CANT_ACCESS_FILE`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `ERROR_MOD_NOT_FOUND`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceCreate(L"", L"", nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceGetAttributes`

**Kind:** `Function` | **Ordinal:** `275` | **RVA:** `0x33C30` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Sw Device Get Attributes`; delegates to `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!MicrosoftTelemetryAssertTriggeredNoArgs`, `cfgmgr32!SwdUtilMapError`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!MicrosoftTelemetryAssertTriggeredNoArgs`, `cfgmgr32!SwdUtilMapError`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceGetAttributes(void** arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg1. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* arg1Out = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceGetAttributes(&arg1Out, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceGetLifetime`

**Kind:** `Function` | **Ordinal:** `276` | **RVA:** `0x1DBB0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdevicegetlifetime)

Gets the lifetime of a software device.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!MicrosoftTelemetryAssertTriggeredNoArgs`, `cfgmgr32!SwdUtilMapError`
- **Callers (3 across corpus):** `sensorservice!SensorSwDevice::DestroySwDeviceNode`, `windows.devices.radios!RadioDevice::CreateRadioDevice`, `windows.devices.radios!RadioDevice::DeleteSoftwareDevice`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceGetLifetime(void* hSwDevice, void* pLifetime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device to retrieve. |
| 1 | `pLifetime` | `void*` | `in` | `8/4B` | A pointer to a variable that receives a SW_DEVICE_LIFETIME -typed value that indicates the current lifetime value for the software device. Here are possible values: |

- **Returns:** S_OK is returned if SwDeviceSetLifetime successfully retrieved the lifetime.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceGetLifetime(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceInterfacePropertySet`

**Kind:** `Function` | **Ordinal:** `277` | **RVA:** `0x1CE00` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdeviceinterfacepropertyset)

Sets properties on a software device interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!MesEncodeDynBufferHandleCreate`, `rpcrt4!NdrMesTypeEncode3`, `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `rpcrt4!MesHandleFree`, `cfgmgr32!SwMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `audioendpointbuilder!CAudioDevice::DelinkFromEndpoint`, `audioendpointbuilder!CAudioDevice::LinkToEndpoint`, `audioendpointbuilder!CAudioDevice::UpdateDeviceProperty`, `das!DAS::DevnodeManagment::Interface::SetProperty`, `frameservermonitor!sub_180024764`, `localspl!DeviceObject::SetDeviceInterfaceProperties`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceInterfacePropertySet(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::uint32_t cPropertyCount, const void* pProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device of the interface to set properties for. |
| 1 | `pszDeviceInterfaceId` | `const wchar_t*` | `in` | `8/4B` | A string that identifies the interface to set properties on. |
| 2 | `cPropertyCount` | `std::uint32_t` | `in` | `4/4B` | The number of DEVPROPERTY structures in the pProperties array. |
| 3 | `pProperties` | `const void*` | `in` | `8/4B` | An array of DEVPROPERTY structures containing the properties to set on the interface. |

- **Returns:** S_OK is returned if SwDeviceInterfacePropertySet successfully set the properties on the interface; otherwise, an appropriate error value.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceInterfacePropertySet(nullptr, L"", 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceInterfaceRegister`

**Kind:** `Function` | **Ordinal:** `278` | **RVA:** `0x1D3A0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdeviceinterfaceregister)

Registers a device interface for a software device and optionally sets properties on that interface.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `rpcrt4!MesEncodeDynBufferHandleCreate`, `rpcrt4!NdrMesTypeEncode3`, `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `rpcrt4!MesHandleFree`, `ntdll!RtlFreeHeap`, `ntdll!memmove`, `cfgmgr32!SwMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (18 across corpus):** `audioendpointbuilder!AudioDeviceRegisterAlternateInterface`, `audioendpointbuilder!CAudioDevice::FinishAudioDeviceCreation`, `audioendpointbuilder!SwMidiPortCreateCallback`, `das!DAS::DevnodeManagment::Interface::Create`, `frameservermonitor!sub_180024764`, `localspl!DeviceObject::RegisterDeviceInterface`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceInterfaceRegister(void* hSwDevice, const void* pInterfaceClassGuid, const wchar_t* pszReferenceString, std::uint32_t cPropertyCount, const void* pProperties, std::int32_t fEnabled, void* ppszDeviceInterfaceId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device to register a device interface for. |
| 1 | `pInterfaceClassGuid` | `const void*` | `in` | `8/4B` | A pointer to the interface class GUID that names the contract that this interface implements. |
| 2 | `pszReferenceString` | `const wchar_t*` | `in, opt` | `8/4B` | An optional reference string that differentiates multiple interfaces of the same class for this device. This pointer can be NULL . |
| 3 | `cPropertyCount` | `std::uint32_t` | `in` | `4/4B` | The number of DEVPROPERTY structures in the pProperties array. |
| 4 | `pProperties` | `const void*` | `in, opt` | `8/4B` | An optional array of DEVPROPERTY structures for the properties to set on the interface. |
| 5 | `fEnabled` | `std::int32_t` | `in` | `4/4B` | A Boolean value that indicates whether to either enable or disable the interface. TRUE to enable; FALSE to disable. |
| 6 | `ppszDeviceInterfaceId` | `void*` | `out, opt` | `8/4B` | A pointer to a variable that receives a pointer to the device interface ID for the interface. The caller must free this value with SwMemFree . This value can be NULL if the client app doesn't need to retrieve the name. |

- **Returns:** S_OK is returned if SwDeviceInterfaceRegister successfully registered the interface; otherwise, an appropriate error value.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceInterfaceRegister(nullptr, nullptr, L"", 0U, nullptr, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceInterfaceSetState`

**Kind:** `Function` | **Ordinal:** `279` | **RVA:** `0x1D7C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdeviceinterfacesetstate)

Enables or disables a device interface for a software device.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!MesEncodeDynBufferHandleCreate`, `rpcrt4!NdrMesTypeEncode3`, `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `rpcrt4!MesHandleFree`, `cfgmgr32!SwMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `audioendpointbuilder!CAudioDevice::FinishAudioDeviceCreation`, `das!DAS::DevnodeManagment::Interface::SetState`, `frameservermonitor!sub_180024764`, `localspl!DeviceObject::EnableDeviceInterface`, `mfsensorgroup!SensorGroup::OnSWDeviceCreateCallback`, `sensorservice!Sensors::SimpleDeviceOrientationRpcServer::CreateAnd`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceInterfaceSetState(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::int32_t fEnabled)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device to register a device interface for. |
| 1 | `pszDeviceInterfaceId` | `const wchar_t*` | `in` | `8/4B` | A string that identifies the interface to enable or disable. |
| 2 | `fEnabled` | `std::int32_t` | `in` | `4/4B` | A Boolean value that indicates whether to either enable or disable the interface. TRUE to enable; FALSE to disable. |

- **Returns:** S_OK is returned if SwDeviceInterfaceSetState successfully enabled or disabled the interface; otherwise, an appropriate error value.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceInterfaceSetState(nullptr, L"", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDevicePropertySet`

**Kind:** `Function` | **Ordinal:** `280` | **RVA:** `0x1D650` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdevicepropertyset)

Sets properties on a software device.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!MesEncodeDynBufferHandleCreate`, `rpcrt4!NdrMesTypeEncode3`, `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `rpcrt4!MesHandleFree`, `cfgmgr32!SwMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `audioendpointbuilder!CAudioDevice::SetAudioDeviceSessionProperty`, `audioendpointbuilder!CAudioDevice::UpdateDeviceProperty`, `das!DAS::DevnodeManagment::Devnode::SetProperty`, `localspl!DeviceObject::SetProperties`, `microsoft.bluetooth.service!sub_180272F88`, `spoolss!DeviceObject::SetProperties`
- **Signature:** `std::int32_t CBNT_WINAPI SwDevicePropertySet(void* hSwDevice, std::uint32_t cPropertyCount, const void* pProperties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device to set properties for. |
| 1 | `cPropertyCount` | `std::uint32_t` | `in` | `4/4B` | The number of DEVPROPERTY structures in the pProperties array. |
| 2 | `pProperties` | `const void*` | `in` | `8/4B` | An array of DEVPROPERTY structures containing the properties to set. |

- **Returns:** S_OK is returned if SwDevicePropertySet successfully set the properties; otherwise, an appropriate error value.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `RPC_E_SERVER_CANTMARSHAL_DATA`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDevicePropertySet(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceSetAttributes`

**Kind:** `Function` | **Ordinal:** `281` | **RVA:** `0x33C90` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `cfgmgr32.dll` routine implementing `Sw Device Set Attributes`; delegates to `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!SwdUtilMapError`; invoked by `apmon!DeviceObject::Uninstall`, `localspl!DeviceObject::Uninstall`, `spoolss!DeviceObject::Uninstall`.

- **Internal Behavior / Modes:** Straight-line execution (~16 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!SwdUtilMapError`
- **Callers (4 across corpus):** `apmon!DeviceObject::Uninstall`, `localspl!DeviceObject::Uninstall`, `spoolss!DeviceObject::Uninstall`, `win32spl!sub_1800AB050`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceSetAttributes(void** arg1, std::int32_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg1. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* arg1Out = nullptr;
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceSetAttributes(&arg1Out, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwDeviceSetLifetime`

**Kind:** `Function` | **Ordinal:** `282` | **RVA:** `0x1D930` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swdevicesetlifetime)

Manages the lifetime of a software device.

- **Internal Behavior / Modes:** Straight-line execution (~16 decompiled lines, zero internal branches).
- **Direct Callees:** `cfgmgr32!SwdUtilSyncDeviceIoControlNoCompletion`, `cfgmgr32!SwdUtilMapError`
- **Callers (24 across corpus):** `apmon!DeviceObject::DeviceCreationCallback`, `apmon!DeviceObject::Uninstall`, `apx01000!Apx::ApfDevice::SwCreateApxRootContainerCallback`, `frameservermonitor!sub_180024764`, `localspl!DeviceObject::DeviceCreationCallback`, `localspl!DeviceObject::Uninstall`
- **Signature:** `std::int32_t CBNT_WINAPI SwDeviceSetLifetime(void* hSwDevice, std::uint32_t lifetime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSwDevice` | `void*` | `in` | `8/4B` | The HSWDEVICE handle to the software device to manage. |
| 1 | `lifetime` | `std::uint32_t` | `in` | `4/4B` | A SW_DEVICE_LIFETIME -typed value that indicates the new lifetime value for the software device. Here are possible values: |

- **Returns:** S_OK is returned if SwDeviceSetLifetime successfully updated the lifetime.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::CfgMgr32::InvokeSwDeviceSetLifetime(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `cfgmgr32!SwMemFree`

**Kind:** `Function` | **Ordinal:** `283` | **RVA:** `0x1B790` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/swdevice/nf-swdevice-swmemfree)

Frees memory that other Software Device API functions allocated.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (27 across corpus):** `audioendpointbuilder!AudioDeviceRegisterAlternateInterface`, `audioendpointbuilder!wil::details::lambda_call<<lambda_281d98f099af683a77`, `cfgmgr32!TIoctlQuery::~TIoctlQuery`, `cfgmgr32!TIoctlQuery::Create`, `cfgmgr32!TIoctlQuery::FreeQueuedActionData`, `cfgmgr32!TIoctlQuery::IoCallback`
- **Signature:** `void CBNT_WINAPI SwMemFree(void* pMem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMem` | `void*` | `in` | `8/4B` | A pointer to the block of memory to free. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::CfgMgr32::InvokeSwMemFree(nullptr); !res.has_value()) { /* handle load error */ }
```
