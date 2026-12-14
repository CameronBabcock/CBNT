# CBNT Tier 3 `crypt32.dll` Reference (`Crypt32Exports.h` — `307` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `crypt32.dll` (`CbNt::Layers::Crypt32`).

**Total Documented Entries:** `307` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `crypt32!Ordinal_1001`

**Kind:** `OrdinalOnly` | **Ordinal:** `1001` | **RVA:** `0x98AB0` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `crypt32` constant-return stub for `unicode dll main` in `crypt32.dll` (exported by ordinal `#1001`; PDB symbol `UnicodeDllMain`) (accepts `1` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_1001(HINSTANCE instance)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `instance` | `HINSTANCE` | `in` | `8/4B` | Handle (`HINSTANCE`) identifying the target instance. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1001(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!Ordinal_1002`

**Kind:** `OrdinalOnly` | **Ordinal:** `1002` | **RVA:** `0xC2300` | **CC:** `cdecl` | **x86 stack:** `0B`

Build 26340 `Debug Support` constant-return stub for `printf` in `crypt32.dll` (exported by ordinal `#1002`; PDB symbol `DbgPrintf`): returns `0` (`ERROR_SUCCESS` / `S_OK` / `FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `0`.
- **Signature:** `std::int32_t __cdecl Ordinal_1002()`

- **Returns:** Returns `std::int32_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1002();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1003`

**Kind:** `OrdinalOnly` | **Ordinal:** `1003` | **RVA:** `0xC1CD0` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `crypt32` `reg create key w stub` operation in `crypt32.dll` (exported by ordinal `#1003`; PDB symbol `RegCreateKeyWStub`); delegates to `kernelbase!RegCreateKeyExW` (creates the specified registry key); reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegCreateKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1003(void* context, const std::uint16_t* inputWords, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1003(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1004`

**Kind:** `OrdinalOnly` | **Ordinal:** `1004` | **RVA:** `0xC1CB0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winreg/nf-winreg-regcreatekeyexw)

Creates the specified registry key. If the key already exists, the function opens it. (Exported by ordinal `#1004` in `crypt32.dll` as `RegCreateKeyExWStub`.)

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegCreateKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1004(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `HKEY` | `in` | `8/4B` | A handle to an open registry key. The calling process must have KEY_CREATE_SUB_KEY access to the key. |
| 1 | `subKey` | `const wchar_t*` | `in` | `8/4B` | The name of a subkey that this function opens or creates. The subkey specified must be a subkey of the key identified by the hKey parameter; it can be up to 32 levels deep in the registry tree. |
| 2 | `reserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be zero. |
| 3 | `wideBuffer` | `wchar_t*` | `in, opt` | `8/4B` | The user-defined class type of this key. This parameter may be ignored. This parameter can be NULL . |
| 4 | `dwOptions` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following values. |
| 5 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | A mask that specifies the access rights for the key to be created. For more information, see Registry Key Security and Access Rights . |
| 6 | `securityAttributes` | `void*` | `in, opt` | `8/4B` | A pointer to a SECURITY_ATTRIBUTES structure that determines whether the returned handle can be inherited by child processes. |
| 7 | `phkResult` | `HKEY*` | `out` | `8/4B` | A pointer to a variable that receives a handle to the opened or created key. If the key is not one of the predefined registry keys, call the RegCloseKey function after you have finished using the handle. |
| 8 | `disposition` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives one of the following disposition values. If lpdwDisposition is NULL , no disposition information is returned. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is a nonzero error code defined in Winerror.h. You can use the FormatMessage function with the FORMAT_MESSAGE_FROM_SYSTEM flag to get a generic description of the error.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
wchar_t wideBufferBuf[64]{};
std::uint32_t dispositionVal{};
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1004(nullptr, L"", 0U, wideBufferBuf, 0U, 0U, nullptr, nullptr, &dispositionVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1005`

**Kind:** `OrdinalOnly` | **Ordinal:** `1005` | **RVA:** `0xC1D80` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `crypt32` `reg open key w stub` operation in `crypt32.dll` (exported by ordinal `#1005`; PDB symbol `RegOpenKeyWStub`); delegates to `kernelbase!RegOpenKeyExW` (opens the specified registry key); reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegOpenKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1005(void* context, const std::uint16_t* inputWords, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1005(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1006`

**Kind:** `OrdinalOnly` | **Ordinal:** `1006` | **RVA:** `0xC1D60` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winreg/nf-winreg-regopenkeyexw)

Opens the specified registry key. Note that key names are not case sensitive. To perform transacted registry operations on a key, call the RegOpenKeyTransacted function. (Exported by ordinal `#1006` in `crypt32.dll` as `RegOpenKeyExWStub`.)

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegOpenKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1006(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `HKEY` | `in` | `8/4B` | A handle to an open registry key. This handle is returned by the RegCreateKeyEx or RegOpenKeyEx function, or it can be one of the following predefined keys : HKEY_CLASSES_ROOT HKEY_CURRENT_CONFIG HKEY_CURRENT_USER HKEY_LOCAL_MACHINE HKEY_USERS |
| 1 | `subKey` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the registry subkey to be opened. Key names are not case sensitive. If the lpSubKey parameter is NULL or a pointer to an empty string, and if hKey is a predefined key, then the system refreshes the predefined key, and phkResult receives the same... |
| 2 | `ulOptions` | `std::uint32_t` | `in` | `4/4B` | Specifies the option to apply when opening the key. Set this parameter to zero or the following: |
| 3 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | A mask that specifies the desired access rights to the key to be opened. The function fails if the security descriptor of the key does not permit the requested access for the calling process. For more information, see Registry Key Security and Access Rights . |
| 4 | `phkResult` | `HKEY*` | `out` | `8/4B` | A pointer to a variable that receives a handle to the opened key. If the key is not one of the predefined registry keys, call the RegCloseKey function after you have finished using the handle. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is a nonzero error code defined in Winerror.h. You can use the FormatMessage function with the FORMAT_MESSAGE_FROM_SYSTEM flag to get a generic description of the error.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1006(nullptr, L"", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1007`

**Kind:** `OrdinalOnly` | **Ordinal:** `1007` | **RVA:** `0xC1C50` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `crypt32` `reg create key a stub` operation in `crypt32.dll` (exported by ordinal `#1007`; PDB symbol `RegCreateKeyAStub`); delegates to `kernelbase!RegCreateKeyExA` (creates the specified registry key); reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegCreateKeyExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1007(void* context, const char* text, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1007(nullptr, "", &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1008`

**Kind:** `OrdinalOnly` | **Ordinal:** `1008` | **RVA:** `0xC1C90` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winreg/nf-winreg-regcreatekeyexa)

Creates the specified registry key. If the key already exists, the function opens it. (Exported by ordinal `#1008` in `crypt32.dll` as `RegCreateKeyExAStub`.)

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegCreateKeyExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1008(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `HKEY` | `in` | `8/4B` | A handle to an open registry key. The calling process must have KEY_CREATE_SUB_KEY access to the key. |
| 1 | `subKey` | `const char*` | `in` | `8/4B` | The name of a subkey that this function opens or creates. The subkey specified must be a subkey of the key identified by the hKey parameter; it can be up to 32 levels deep in the registry tree. |
| 2 | `reserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be zero. |
| 3 | `buffer` | `char*` | `in, opt` | `8/4B` | The user-defined class type of this key. This parameter may be ignored. This parameter can be NULL . |
| 4 | `dwOptions` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following values. |
| 5 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | A mask that specifies the access rights for the key to be created. For more information, see Registry Key Security and Access Rights . |
| 6 | `securityAttributes` | `void*` | `in, opt` | `8/4B` | A pointer to a SECURITY_ATTRIBUTES structure that determines whether the returned handle can be inherited by child processes. |
| 7 | `phkResult` | `HKEY*` | `out` | `8/4B` | A pointer to a variable that receives a handle to the opened or created key. If the key is not one of the predefined registry keys, call the RegCloseKey function after you have finished using the handle. |
| 8 | `disposition` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives one of the following disposition values. If lpdwDisposition is NULL , no disposition information is returned. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is a nonzero error code defined in Winerror.h. You can use the FormatMessage function with the FORMAT_MESSAGE_FROM_SYSTEM flag to get a generic description of the error.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
char bufferBuf[64]{};
std::uint32_t dispositionVal{};
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1008(nullptr, "", 0U, bufferBuf, 0U, 0U, nullptr, nullptr, &dispositionVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1009`

**Kind:** `OrdinalOnly` | **Ordinal:** `1009` | **RVA:** `0xC1D10` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `crypt32` `reg open key a stub` operation in `crypt32.dll` (exported by ordinal `#1009`; PDB symbol `RegOpenKeyAStub`); delegates to `kernelbase!RegOpenKeyExA` (opens the specified registry key); reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegOpenKeyExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1009(void* context, const char* text, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1009(nullptr, "", &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1010`

**Kind:** `OrdinalOnly` | **Ordinal:** `1010` | **RVA:** `0xC1D40` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winreg/nf-winreg-regopenkeyexa)

Opens the specified registry key. Note that key names are not case sensitive. To perform transacted registry operations on a key, call the RegOpenKeyTransacted function. (Exported by ordinal `#1010` in `crypt32.dll` as `RegOpenKeyExAStub`.)

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegOpenKeyExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1010(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `HKEY` | `in` | `8/4B` | A handle to an open registry key. This handle is returned by the RegCreateKeyEx or RegOpenKeyEx function, or it can be one of the following predefined keys : HKEY_CLASSES_ROOT HKEY_CURRENT_CONFIG HKEY_CURRENT_USER HKEY_LOCAL_MACHINE HKEY_USERS |
| 1 | `subKey` | `const char*` | `in, opt` | `8/4B` | The name of the registry subkey to be opened. Key names are not case sensitive. If the lpSubKey parameter is NULL or a pointer to an empty string, and if hKey is a predefined key, then the system refreshes the predefined key, and phkResult receives the same... |
| 2 | `ulOptions` | `std::uint32_t` | `in` | `4/4B` | Specifies the option to apply when opening the key. Set this parameter to zero or the following: |
| 3 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | A mask that specifies the desired access rights to the key to be opened. The function fails if the security descriptor of the key does not permit the requested access for the calling process. For more information, see Registry Key Security and Access Rights . |
| 4 | `phkResult` | `HKEY*` | `out` | `8/4B` | A pointer to a variable that receives a handle to the opened key. If the key is not one of the predefined registry keys, call the RegCloseKey function after you have finished using the handle. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is a nonzero error code defined in Winerror.h.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1010(nullptr, "", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_1011`

**Kind:** `OrdinalOnly` | **Ordinal:** `1011` | **RVA:** `0xC1C30` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winreg/nf-winreg-regclosekey)

Closes a handle to the specified registry key. (Exported by ordinal `#1011` in `crypt32.dll` as `RegCloseKeyStub`.)

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1011(HKEY hKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `HKEY` | `in` | `8/4B` | A handle to the open key to be closed. The handle must have been opened by the RegCreateKeyEx , RegCreateKeyTransacted , RegOpenKeyEx , RegOpenKeyTransacted , or RegConnectRegistry function. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is a nonzero error code defined in Winerror.h. You can use the FormatMessage function with the FORMAT_MESSAGE_FROM_SYSTEM flag to get a generic description of the error.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_GEN_FAILURE`, `STATUS_SINGLE_STEP`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_1011(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!Ordinal_2000`

**Kind:** `OrdinalOnly` | **Ordinal:** `2000` | **RVA:** `0x73AF0` | **CC:** `stdcall` | **x86 stack:** `16B`

By-ordinal export `PfxGetProtectedPasswordBlob` (ordinal #2000) in `crypt32.dll` implements pfx get protected password blob; invokes `crypt32!_PfxGetNotEncryptedInfo`, `ntdll!RtlSetLastWin32Error`, `crypt32!PfxCloseHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_PfxGetNotEncryptedInfo`, `ntdll!RtlSetLastWin32Error`, `crypt32!PfxCloseHandle`, `crypt32!PfxGetProtectedPasswordBlobBySafeBag`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!I_PFXImportCertStoreEx`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_2000(std::uintptr_t param, std::int32_t value, void** outPointer, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for CryptoAPI certificate routine `Ordinal_2000`. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 3 | `cryptValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `Ordinal_2000` with CryptoAPI certificate output data. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* outPointerOut = nullptr;
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeOrdinal_2000(0ULL, 0, &outPointerOut, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCRLContextToStore`

**Kind:** `Function` | **Ordinal:** `1020` | **RVA:** `0x7DBE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddcrlcontexttostore)

The CertAddCRLContextToStore function adds a certificate revocation list (CRL) context to the specified certificate store .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddContextToStore`
- **Callers (160 across corpus):** `aadcloudap!CertificateStore::Add`, `aadtb!Windows::Internal::AAD::BrokerPlugin::UserCertsStati`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `appxdeploymentserver!sub_180207218`, `basecsp!CspBuildUserCertStore`, `cdp!shared::CertificateFactory::SaveCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCRLContextToStore(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure to be added. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CRL or a link to a matching CRL already exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to the decoded CRL context. This is an optional parameter and can be NULL , indicating that the calling application does not require a copy of the added or existing CRL. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCRLContextToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCRLLinkToStore`

**Kind:** `Function` | **Ordinal:** `1021` | **RVA:** `0xCAB50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddcrllinktostore)

The CertAddCRLLinkToStore function adds a link in a store to a certificate revocation list (CRL) context in a different store. Instead of creating and adding a duplicate of the CRL, this function adds a link to the original CRL context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddLinkContextToCacheStore`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCRLLinkToStore(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store where the link is to be added. |
| 1 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure to be linked. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CRL or a link to a matching CRL exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer of a copy of the link created. The ppStoreContext parameter can be NULL to indicate that a copy of the link is not needed. If a copy of the link is created, that copy must be freed using CertFreeCRLContext . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCRLLinkToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCTLContextToStore`

**Kind:** `Function` | **Ordinal:** `1022` | **RVA:** `0x7DBE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddctlcontexttostore)

The CertAddCTLContextToStore function adds a certificate trust list (CTL) context to a certificate store .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddContextToStore`
- **Callers (160 across corpus):** `aadcloudap!CertificateStore::Add`, `aadtb!Windows::Internal::AAD::BrokerPlugin::UserCertsStati`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `appxdeploymentserver!sub_180207218`, `basecsp!CspBuildUserCertStore`, `cdp!shared::CertificateFactory::SaveCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCTLContextToStore(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure to be added to the store. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CTL or a link to a matching CTL already exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | Pointer to a pointer to the decoded CTL context . This optional parameter can be NULL indicating that the calling application does not require a copy of the added or existing CTL. If a copy is made, that context must be freed using CertFreeCTLContext . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCTLContextToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCTLLinkToStore`

**Kind:** `Function` | **Ordinal:** `1023` | **RVA:** `0xCAB50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddctllinktostore)

The CertAddCTLLinkToStore function adds a link in a store to a certificate trust list (CTL) context in a different store. Instead of creating and adding a duplicate of a CTL context, this function adds a link to the original CTL context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddLinkContextToCacheStore`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCTLLinkToStore(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of the certificate store where the link is to be added. |
| 1 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure to be linked. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CTL or a link to a matching CTL already exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to a copy of the link created. ppStoreContext can be NULL to indicate that a copy of the link is not needed. If a copy of the link is created, that copy must be freed using CertFreeCTLContext . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCTLLinkToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCertificateContextToStore`

**Kind:** `Function` | **Ordinal:** `1024` | **RVA:** `0x7DBE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddcertificatecontexttostore)

The CertAddCertificateContextToStore function adds a certificate context to the certificate store .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddContextToStore`
- **Callers (160 across corpus):** `aadcloudap!CertificateStore::Add`, `aadtb!Windows::Internal::AAD::BrokerPlugin::UserCertsStati`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `appxdeploymentserver!sub_180207218`, `basecsp!CspBuildUserCertStore`, `cdp!shared::CertificateFactory::SaveCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCertificateContextToStore(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure to be added to the store. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching certificate or a link to a matching certificate already exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to the copy to be made of the certificate that was added to the store. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCertificateContextToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddCertificateLinkToStore`

**Kind:** `Function` | **Ordinal:** `1025` | **RVA:** `0x54E10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddcertificatelinktostore)

The CertAddCertificateLinkToStore function adds a link in a certificate store to a certificate context in a different store. Instead of creating and adding a duplicate of the certificate context, this function adds a link to the original certificate.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddLinkContextToCacheStore`
- **Callers (6 across corpus):** `certcli!CertificateFilterProc`, `certenroll!CertificateFilterProc`, `certenroll!CertEnroll::CX509Enrollment::CreatePFX`, `efsadu!USERLIST::OnAdd`, `fvecerts!FveCertFilterForValidCertificates`, `fveui!FveuiEnumSmartCardCerts`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddCertificateLinkToStore(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle to the certificate store where the link is to be added. |
| 1 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure to be linked. |
| 2 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action if a matching certificate or a link to a matching certificate already exists in the store. Currently defined disposition values and their uses are as follows. |
| 3 | `ppStoreContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to a copy of the link created. The ppStoreContext parameter can be NULL to indicate that a copy of the link is not needed. If a copy of the link is created, that copy must be freed using the CertFreeCertificateContext function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddCertificateLinkToStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEncodedCRLToStore`

**Kind:** `Function` | **Ordinal:** `1026` | **RVA:** `0x9CF90` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddencodedcrltostore)

The CertAddEncodedCRLToStore function creates a certificate revocation list (CRL) context from an encoded CRL and adds it to the certificate store. The function makes a copy of the CRL context before adding it to the store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (1 across corpus):** `inetcomm!CMessageBody::InternalSetOption`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEncodedCRLToStore(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded, std::uint32_t dwAddDisposition, void* ppCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 2 | `pbCrlEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the encoded CRL to be added to the certificate store . |
| 3 | `cbCrlEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCrlEncoded buffer. |
| 4 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CRL or a link to a matching CRL already exists in the store. Currently defined disposition values and their uses are as follows. |
| 5 | `ppCrlContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to the decoded CRL_CONTEXT structure. This is an optional parameter that can be NULL , indicating that the calling application does not require a copy of the new or existing CRL. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEncodedCRLToStore(nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEncodedCTLToStore`

**Kind:** `Function` | **Ordinal:** `1027` | **RVA:** `0x9E210` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddencodedctltostore)

The CertAddEncodedCTLToStore function creates a certificate trust list (CTL) context from an encoded CTL and adds it to the certificate store . The function makes a copy of the CTL context before adding it to the store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (7 across corpus):** `certca!CACreateAutoEnrollmentObjectEx`, `certca!CACreateLocalAutoEnrollmentObject`, `certmgr!sub_18005A52C`, `crypt32!GetAuthRootAutoUpdateCtlFromResource`, `crypt32!SrvAddCertInCtl`, `crypt32!SrvSyncAuthRootStoreWithEncodedCtl`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEncodedCTLToStore(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded, std::uint32_t dwAddDisposition, void* ppCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `dwMsgAndCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. Both the certificate and message encoding types must be specified by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding types... |
| 2 | `pbCtlEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the encoded CTL to be added to the certificate store. |
| 3 | `cbCtlEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCtlEncoded buffer. |
| 4 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching CTL or a link to a matching CTL already exists in the store. Currently defined disposition values and their uses are as follows |
| 5 | `ppCtlContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to the decoded CTL_CONTEXT structure. Can be NULL indicating that the calling application does not require a copy of the added or existing CTL. If a copy is made, it must be freed by using CertFreeCTLContext . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEncodedCTLToStore(nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEncodedCertificateToStore`

**Kind:** `Function` | **Ordinal:** `1028` | **RVA:** `0x2BFC0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddencodedcertificatetostore)

The CertAddEncodedCertificateToStore function creates a certificate context from an encoded certificate and adds it to the certificate store . The context created does not include any extended properties. The CertAddEncodedCertificateToStore function also makes a copy of the encoded certificate before adding the certificate to the store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (32 across corpus):** `certenroll!CertEnroll::CX509Enrollment::CreatePFX`, `certenroll!myAddCertToStore`, `crypt32!AddCertPairToStore`, `crypt32!CertImportSafeContents`, `crypt32!OpenFilenameStoreProvW`, `crypt32!CertAddEncodedCertificateToSystemStoreA`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEncodedCertificateToStore(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded, std::uint32_t dwAddDisposition, void* ppCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle to the certificate store. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 2 | `pbCertEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the encoded certificate that is to be added to the certificate store. |
| 3 | `cbCertEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCertEncoded buffer. |
| 4 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if a matching certificate or link to a matching certificate exists in the store. Currently defined disposition values and their uses are as follows. |
| 5 | `ppCertContext` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to the decoded certificate context . This is an optional parameter that can be NULL , indicating that the calling application does not require a copy of the new or existing certificate. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEncodedCertificateToStore(nullptr, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEncodedCertificateToSystemStoreA`

**Kind:** `Function` | **Ordinal:** `1029` | **RVA:** `0xCB1F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddencodedcertificatetosystemstorea)

The CertAddEncodedCertificateToSystemStore function opens the specified system store and adds the encoded certificate to it.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertOpenSystemStoreA`, `crypt32!CertAddEncodedCertificateToStore`, `crypt32!CertCloseStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEncodedCertificateToSystemStoreA(const char* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `szCertStoreName` | `const char*` | `in` | `8/4B` | A null-terminated string that contains the name of the system store for the encoded certificate. |
| 1 | `pbCertEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the encoded certificate to add. |
| 2 | `cbCertEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCertEncoded buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `CRYPT_E_EXISTS`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEncodedCertificateToSystemStoreA("", nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEncodedCertificateToSystemStoreW`

**Kind:** `Function` | **Ordinal:** `1030` | **RVA:** `0xCB270` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddencodedcertificatetosystemstorew)

The CertAddEncodedCertificateToSystemStore function opens the specified system store and adds the encoded certificate to it.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertOpenSystemStoreW`, `crypt32!CertAddEncodedCertificateToStore`, `crypt32!CertCloseStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEncodedCertificateToSystemStoreW(const wchar_t* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `szCertStoreName` | `const wchar_t*` | `in` | `8/4B` | A null-terminated string that contains the name of the system store for the encoded certificate. |
| 1 | `pbCertEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the encoded certificate to add. |
| 2 | `cbCertEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCertEncoded buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`, `E_UNEXPECTED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `CRYPT_E_PENDING_CLOSE`, `CRYPT_E_EXISTS`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEncodedCertificateToSystemStoreW(L"", nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddEnhancedKeyUsageIdentifier`

**Kind:** `Function` | **Ordinal:** `1031` | **RVA:** `0xCB6D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddenhancedkeyusageidentifier)

The CertAddEnhancedKeyUsageIdentifier function adds a usage identifier object identifier (OID) to the enhanced key usage (EKU) extended property of the certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!PkiAlloc`, `ntdll!RtlSetLastWin32Error`, `crypt32!StringCchCopyA`, `crypt32!EkuGetUsage`, `crypt32!PkiDefaultCryptFree`, `crypt32!OIDInUsages`, `crypt32!EkuMergeUsage`, `crypt32!CertSetEnhancedKeyUsage`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `cryptdlg!I_CertAddCertificateContextWithEnhancedKeyUsageToSto`, `wsmsvc!CreateSelfSignedCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddEnhancedKeyUsageIdentifier(const void* pCertContext, const char* pszUsageIdentifier)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT of the certificate for which the usage identifier is to be added. |
| 1 | `pszUsageIdentifier` | `const char*` | `in` | `8/4B` | Specifies the usage identifier OID to add. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `CRYPT_E_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddEnhancedKeyUsageIdentifier(nullptr, "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddRefServerOcspResponse`

**Kind:** `Function` | **Ordinal:** `1032` | **RVA:** `0xCCC90` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddrefserverocspresponse)

The CertAddRefServerOcspResponse function increments the reference count for an HCERT_SERVER_OCSP_RESPONSE handle.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Signature:** `void CBNT_WINAPI CertAddRefServerOcspResponse(void* hServerOcspResponse)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServerOcspResponse` | `void*` | `in` | `8/4B` | A handle to an HCERT_SERVER_OCSP_RESPONSE returned by CertOpenServerOcspResponse . |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertAddRefServerOcspResponse(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertAddRefServerOcspResponseContext`

**Kind:** `Function` | **Ordinal:** `1033` | **RVA:** `0xCCCB0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddrefserverocspresponsecontext)

The CertAddRefServerOcspResponseContext function increments the reference count for a CERT_SERVER_OCSP_RESPONSE_CONTEXT structure.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (1 across corpus):** `crypt32!CertGetServerOcspResponseContext`
- **Signature:** `void CBNT_WINAPI CertAddRefServerOcspResponseContext(const void* pServerOcspResponseContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerOcspResponseContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_SERVER_OCSP_RESPONSE_CONTEXT returned by CertGetServerOcspResponseContext . |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertAddRefServerOcspResponseContext(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertAddSerializedElementToStore`

**Kind:** `Function` | **Ordinal:** `1034` | **RVA:** `0x2DCE0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddserializedelementtostore)

The CertAddSerializedElementToStore function adds a serialized certificate , certificate revocation list (CRL), or certificate trust list (CTL) element to the store.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!LoadStoreElement`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (30 across corpus):** `adprovider!_drr_IsEncryptionCert`, `capiprovider!_drr_GetCertificateInformation`, `capiprovider!_drr_GetKeyContainerNameFromCertificate`, `certenroll!Windows::Security::Cryptography::Certificates::CUser`, `certenroll!CCredManager::PromptForClientAuthCert`, `certmgr!sub_18005C100`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddSerializedElementToStore(void* hCertStore, const std::uint8_t* pbElement, std::uint32_t cbElement, std::uint32_t dwAddDisposition, std::uint32_t dwFlags, std::uint32_t dwContextTypeFlags, std::uint32_t* pdwContextType, void** ppvContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | The handle of a certificate store where the created certificate will be stored. If hCertStore is NULL , the function creates a copy of a certificate, CRL, or CTL context with its extended properties, but the certificate, CRL, or CTL is not persisted in any... |
| 1 | `pbElement` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the certificate, CRL, or CTL information to be serialized and added to the certificate store. |
| 2 | `cbElement` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbElement buffer. |
| 3 | `dwAddDisposition` | `std::uint32_t` | `in` | `4/4B` | Specifies the action to take if the certificate, CRL, or CTL already exists in the store. Currently defined disposition values are shown in the following table. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 5 | `dwContextTypeFlags` | `std::uint32_t` | `in` | `4/4B` | Specifics the contexts that can be added. For example, to add either a certificate, CRL, or CTL, set dwContextTypeFlags to CERT_STORE_CERTIFICATE_CONTEXT_FLAG or CERT_STORE_CRL_CONTEXT_FLAG . |
| 6 | `pdwContextType` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to the context type of the added serialized element. This is an optional parameter and can be NULL , which indicates that the calling application does not require the context type. Currently defined context types are shown in the following table. |
| 7 | `ppvContext` | `void**` | `out, opt` | `8/4B` | A pointer to a pointer to the decoded certificate, CRL, or CTL context. This is an optional parameter and can be NULL , which indicates that the calling application does not require the context of the added or existing certificate, CRL, or CTL. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwContextTypeVal{};
void* ppvContextOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCertAddSerializedElementToStore(nullptr, nullptr, 0U, 0U, 0U, 0U, &pdwContextTypeVal, &ppvContextOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAddStoreToCollection`

**Kind:** `Function` | **Ordinal:** `1035` | **RVA:** `0x40C50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certaddstoretocollection)

The CertAddStoreToCollection function adds a sibling certificate store to a collection certificate store.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (38 across corpus):** `certmgr!sub_18005A804`, `certpoleng!CProviderRegistrationCache::CreateCertChainEngine`, `certprop!CertPropUpdateRootCertificates`, `crypt32!CCertChainEngine::CCertChainEngine`, `crypt32!ChainCreateCollectionIncludingCtlCertificates`, `crypt32!ChainCreateEngineStore`
- **Signature:** `std::int32_t CBNT_WINAPI CertAddStoreToCollection(void* hCollectionStore, void* hSiblingStore, std::uint32_t dwUpdateFlags, std::uint32_t dwPriority)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCollectionStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `hSiblingStore` | `void*` | `in, opt` | `8/4B` | Handle of a sibling store to be added to the collection store. For more information, see Remarks. |
| 2 | `dwUpdateFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether certificates , CRLs, and CTLs can be added to the new sibling store member of the collection store. To enable addition, set dwUpdateFlag to CERT_PHYSICAL_STORE_ADD_ENABLE_FLAG. To disable additions, set dwUpdateFlag to zero. |
| 3 | `dwPriority` | `std::uint32_t` | `in` | `4/4B` | Sets a priority level of the new store in the collection, with zero being the lowest priority. |

- **Returns:** If the function succeeds, the function returns nonzero and a new store is added to the collection of stores. If the function fails, it returns zero and the store was not added.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAddStoreToCollection(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertAlgIdToOID`

**Kind:** `Function` | **Ordinal:** `1036` | **RVA:** `0xCD370` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certalgidtooid)

Use the CryptFindOIDInfo function instead of this function because ALG_ID identifiers are no longer supported in CNG.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptFindOIDInfo`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `const char* CBNT_WINAPI CertAlgIdToOID(std::uint32_t dwAlgId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwAlgId` | `std::uint32_t` | `in` | `4/4B` | Value to be converted to an OID. |

- **Returns:** If the function succeeds, the function returns the null-terminated OID string. If no OID string corresponds to the algorithm identifier, the function returns NULL .
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertAlgIdToOID(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertCloseServerOcspResponse`

**Kind:** `Function` | **Ordinal:** `1037` | **RVA:** `0xCCCD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcloseserverocspresponse)

The CertCloseServerOcspResponse function closes an online certificate status protocol (OCSP) server response handle.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Event / Wait`, `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `kernelbase!SetEvent`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `localkdcsvc!KdcCleanupCerts`, `localkdcsvc!KdcMyStoreWaitHandler`, `schannel!CSslCredential::DeleteCredential`
- **Signature:** `void CBNT_WINAPI CertCloseServerOcspResponse(void* hServerOcspResponse, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServerOcspResponse` | `void*` | `in` | `8/4B` | The handle to close for an OCSP server response. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is not used and must be zero. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertCloseServerOcspResponse(nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertCloseStore`

**Kind:** `Function` | **Ordinal:** `1038` | **RVA:** `0x3CF50` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certclosestore)

The CertCloseStore function closes a certificate store handle and reduces the reference count on the store. There needs to be a corresponding call to CertCloseStore for each successful call to the CertOpenStore or CertDuplicateStore functions.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GetLastError`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!CloseStore`, `ntdll!RtlSetLastWin32Error`, `crypt32!CloseShareStore`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (817 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadcloudap!CertificateStore::Close`, `aadcloudap!CertificateUtil::FindAllCertificatesByOidValue`, `aadtb!CertStore::Close`, `aadwamextension!CertificateUtil::FindAllCertificatesByOidValue`, `accountsrt!sub_180020C98`
- **Signature:** `std::int32_t CBNT_WINAPI CertCloseStore(void* hCertStore, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of the certificate store to be closed. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Typically, this parameter uses the default value zero. The default is to close the store with memory remaining allocated for contexts that have not been freed. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_PENDING_CLOSE`, `E_UNEXPECTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCloseStore(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCompareCertificate`

**Kind:** `Function` | **Ordinal:** `1039` | **RVA:** `0x86BA0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcomparecertificate)

The CertCompareCertificate function determines whether two certificates are identical by comparing the issuer name and serial number of the certificates. Caution The CertCompareCertificate function must not be used for security assertions because it does not compare BLOBs .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memcmp`
- **Callers (32 across corpus):** `certenrollui!CRASignature::CertSelectFilterProc`, `certmgr!sub_18001DA58`, `certmgr!sub_180022B6C`, `certmgr!sub_180049FA4`, `certmgr!sub_1800ADD80`, `crypt32!CompareCertElement`
- **Signature:** `std::int32_t CBNT_WINAPI CertCompareCertificate(std::uint32_t dwCertEncodingType, const void* pCertId1, const void* pCertId2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pCertId1` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO for the first certificate in the comparison. |
| 2 | `pCertId2` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO for the second certificate in the comparison. |

- **Returns:** If the certificates are identical and the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCompareCertificate(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCompareCertificateName`

**Kind:** `Function` | **Ordinal:** `1040` | **RVA:** `0x87260` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcomparecertificatename)

The CertCompareCertificateName function compares two certificate CERT_NAME_BLOB structures to determine whether they are identical. The CERT_NAME_BLOB structures are used for the subject and the issuer of certificates.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `ucrtbase!memcmp`
- **Callers (48 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!LogonIdentity`, `accountsrt!sub_1800359F4`, `certpoleng!CProviderRegistrationCache::GetCertificateChain`, `certpoleng!CProviderRegistrationCache::GetTrustAnchors`, `certpoleng!CProviderEntry::IssuerMatch`
- **Signature:** `std::int32_t CBNT_WINAPI CertCompareCertificateName(std::uint32_t dwCertEncodingType, const void* pCertName1, const void* pCertName2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pCertName1` | `const void*` | `in` | `8/4B` | A pointer to a CERT_NAME_BLOB for the first name in the comparison. For more information, see CRYPT_INTEGER_BLOB . |
| 2 | `pCertName2` | `const void*` | `in` | `8/4B` | A pointer to a CERT_NAME_BLOB for the second name in the comparison. |

- **Returns:** If the names are identical and the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCompareCertificateName(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCompareIntegerBlob`

**Kind:** `Function` | **Ordinal:** `1041` | **RVA:** `0x93910` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcompareintegerblob)

The CertCompareIntegerBlob function compares two integer BLOBs to determine whether they represent equal numeric values.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memcmp`
- **Callers (5 across corpus):** `crypt32!CompareCertElement`, `crypt32!CertVerifyCRLRevocation`, `windows.accountscontrol!IterateOverIterator<XWinRT::InterfaceLifetimeTraits,`, `wintrust!_CompareAuthKeyId2`, `wintrust!_CompareAuthKeyId`
- **Signature:** `std::int32_t CBNT_WINAPI CertCompareIntegerBlob(const void* pInt1, const void* pInt2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pInt1` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_INTEGER_BLOB structure that contains the first integer in the comparison. |
| 1 | `pInt2` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_INTEGER_BLOB structure that contains the second integer in the comparison. |

- **Returns:** If the representations of the integer BLOBs are identical and the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCompareIntegerBlob(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertComparePublicKeyInfo`

**Kind:** `Function` | **Ordinal:** `1042` | **RVA:** `0x8E8A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcomparepublickeyinfo)

The CertComparePublicKeyInfo function compares two encoded public keys to determine whether they are identical.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`, `ucrtbase!memcmp`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (19 across corpus):** `certcli!myCertComparePublicKeyInfo`, `certenroll!AEVerifyCertMatchesLogonKey`, `certenroll!myCertComparePublicKeyInfo`, `certenroll!CertEnroll::CX509EndorsementKey::p_VerifyCertificate`, `cloudap!PKDecryptData`, `crypt32!CertDllVerifyBaseCertificateChainPolicy`
- **Signature:** `std::int32_t CBNT_WINAPI CertComparePublicKeyInfo(std::uint32_t dwCertEncodingType, const void* pPublicKey1, const void* pPublicKey2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pPublicKey1` | `const void*` | `in` | `8/4B` | A pointer to the CERT_PUBLIC_KEY_INFO for the first public key in the comparison. |
| 2 | `pPublicKey2` | `const void*` | `in` | `8/4B` | A pointer to the CERT_PUBLIC_KEY_INFO for the second public key in the comparison. |

- **Returns:** If the public keys are identical and the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertComparePublicKeyInfo(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertControlStore`

**Kind:** `Function` | **Ordinal:** `1043` | **RVA:** `0x652F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcontrolstore)

The CertControlStore function allows an application to be notified when there is a difference between the contents of a cached store in use and the contents of that store as it is persisted to storage.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `i & 0x10000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!CertControlStore`, `crypt32!ReleaseStoreLink`, `kernelbase!GetLastError`, `crypt32!EnableAutoResync`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (56 across corpus):** `appidsvc!sub_180002CC0`, `appidsvc!sub_180002DE8`, `appidsvc!sub_180003B90`, `axinstsv!IsAuthenticodePublisherTrusted`, `certenroll!AddCertToStore`, `certenroll!DeleteCertFromStore`
- **Signature:** `std::int32_t CBNT_WINAPI CertControlStore(void* hCertStore, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of the certificate store . |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | If the dwCtrlType parameter is set to CERT_STORE_CTRL_COMMIT, this parameter can be one of the following values. If dwCtrlType is set to CERT_STORE_CTRL_NOTIFY_CHANGE or CERT_STORE_CTRL_RESYNC, the dwFlags parameter is not used and must be set to zero. |
| 2 | `dwCtrlType` | `std::uint32_t` | `in` | `4/4B` | Control action to be taken by CertControlStore . The interpretations of pvCtrlPara and dwFlags depend on the value of dwCtrlType . Currently, the following actions are defined. |
| 3 | `pvCtrlPara` | `const void*` | `in` | `8/4B` | If dwCtrlType is CERT_STORE_NOTIFY_CHANGE, pvCtrlPara is set to the address of a handle where the system signals the notification change event when a change from the persisted state of the store is detected. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `ERROR_NOT_SUPPORTED`, `WAIT_OBJECT_0`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertControlStore(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCreateCRLContext`

**Kind:** `Function` | **Ordinal:** `1044` | **RVA:** `0x9D2A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatecrlcontext)

The CertCreateCRLContext function creates a certificate revocation list (CRL) context from an encoded CRL. The created context is not persisted to a certificate store . It makes a copy of the encoded CRL within the created context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (3 across corpus):** `certenroll!CertEnroll::CX509CertificateRevocationList::p_Decode`, `cryptnet!OcspConvertResponseToCrl`, `ikeext!IkeDecodeCertBundle`
- **Signature:** `const void* CBNT_WINAPI CertCreateCRLContext(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pbCrlEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the encoded CRL from which the context is to be created. |
| 2 | `cbCrlEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCrlEncoded buffer. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only CRL_CONTEXT .
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateCRLContext(0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertCreateCTLContext`

**Kind:** `Function` | **Ordinal:** `1045` | **RVA:** `0x9E1C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatectlcontext)

The CertCreateCTLContext function creates a certificate trust list (CTL) context from an encoded CTL. The created context is not persisted to a certificate store . The function makes a copy of the encoded CTL within the created context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (3 across corpus):** `cryptuiwizard!CryptUIWizBuildCTL`, `mssign32!SignerSignEx3_private`, `wintrust!LoadAuthrootCTL`
- **Signature:** `const void* CBNT_WINAPI CertCreateCTLContext(std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgAndCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. Both the certificate and message encoding types must be specified by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding types... |
| 1 | `pbCtlEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the encoded CTL from which the context is to be created. |
| 2 | `cbCtlEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCtlEncoded buffer. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only CTL_CONTEXT .
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateCTLContext(0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertCreateCTLEntryFromCertificateContextProperties`

**Kind:** `Function` | **Ordinal:** `1046` | **RVA:** `0xCABB0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatectlentryfromcertificatecontextproperties)

The CertCreateCTLEntryFromCertificateContextProperties function creates a certificate trust list (CTL) entry whose attributes are the properties of the certificate context.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertGetCertificateContextProperty`, `crypt32!CertEnumCTLContextProperties`, `ucrtbase!memmove`, `crypt32!PkiNonzeroAlloc`, `crypt32!AllocAndEncodeKeyProvInfo`, `crypt32!PkiDefaultCryptFree`, `crypt32!CryptEncodeObjectEx`, `ucrtbase!_o__ltoa`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertCreateCTLEntryFromCertificateContextProperties(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, void* context, const void* inputBuffer3, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT used to create the CTL. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | A DWORD . Can be set to CTL_ENTRY_FROM_PROP_CHAIN_FLAG to force the inclusion of the chain building hash properties as attributes. |
| 2 | `inputBuffer2` | `const void*` | `in` | `8/4B` | A pointer to any array of CRYPT_ATTRIBUTE attributes to be added to the CTL. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | A DWORD . Can be set to CTL_ENTRY_FROM_PROP_CHAIN_FLAG to force the inclusion of the chain building hash properties as attributes. |
| 4 | `context` | `void*` | `in` | `8/4B` | A pointer to a VOID . Reserved for future use. |
| 5 | `inputBuffer3` | `const void*` | `out` | `8/4B` | Address of a pointer to a CTL_ENTRY structure. Call this function twice to retrieve a CTL entry. |
| 6 | `outValue` | `std::uint32_t*` | `inout` | `8/4B` | Pointer to a DWORD that contains the number of bytes that must be allocated for the CTL_ENTRY structure. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `ERROR_MORE_DATA`, `CRYPT_E_NOT_FOUND`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateCTLEntryFromCertificateContextProperties(nullptr, 0U, nullptr, 0U, nullptr, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCreateCertificateChainEngine`

**Kind:** `Function` | **Ordinal:** `1047` | **RVA:** `0xAB8D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatecertificatechainengine)

The CertCreateCertificateChainEngine function creates a new, nondefault chain engine for an application.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!memmove`, `crypt32!operator new`, `crypt32!CCertChainEngine::CCertChainEngine`, `ntdll!RtlSetLastWin32Error`, `crypt32!CCertChainEngine::`scalar deleting destructor'`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertCreateCertificateChainEngine(const void* pConfig, void* phChainEngine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pConfig` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_ENGINE_CONFIG data structure that specifies the parameters for the chain engine. |
| 1 | `phChainEngine` | `void*` | `out` | `8/4B` | A pointer to the handle of the chain engine created. When you have finished using the chain engine, release the chain engine by calling the CertFreeCertificateChainEngine function. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError . The phChainEngine parameter returns the chain engine handle.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateCertificateChainEngine(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertCreateCertificateContext`

**Kind:** `Function` | **Ordinal:** `1048` | **RVA:** `0x982C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatecertificatecontext)

The CertCreateCertificateContext function creates a certificate context from an encoded certificate. The created context is not persisted to a certificate store. The function makes a copy of the encoded certificate within the created context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddEncodedContextToStore`
- **Callers (185 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CryptoHelper::LoadCertificate`, `aadtb!CertificateWin32::CertificateWin32`, `basecsp!CheckCertUsageForDefaultContainer`, `basecsp!CspBuildUserCertStore`, `bfe!BfeConnectionSerializeCertBlobEventParam`
- **Signature:** `const void* CBNT_WINAPI CertCreateCertificateContext(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pbCertEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the encoded certificate from which the context is to be created. |
| 2 | `cbCertEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbCertEncoded buffer. |

- **Returns:** If the function succeeds, the function returns a pointer to a read-only CERT_CONTEXT .
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateCertificateContext(0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertCreateContext`

**Kind:** `Function` | **Ordinal:** `1049` | **RVA:** `0x5B000` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreatecontext)

The CertCreateContext function creates the specified context from the encoded bytes. The context created does not include any extended properties.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!PkiZeroAlloc`, `crypt32!FastCreateCtlElement`, `crypt32!AddElementToStore`, `crypt32!CreateCtlElement`, `crypt32!PkiNonzeroAlloc`, `ucrtbase!memmove`, `crypt32!FreeContextElement`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (22 across corpus):** `computestorage!CiSetHintsForPackageCatalog2`, `crypt32!ExtractAutoUpdateCtlFromCab`, `crypt32!CCertChainEngine::GetAuthRootAutoUpdateCtl`, `crypt32!CCertChainEngine::GetTimeValidDisallowedCertAutoUpda`, `crypt32!CCertChainEngine::Resync`, `crypt32!SerialChainEngineIsDisallowedCertificate`
- **Signature:** `const void* CBNT_WINAPI CertCreateContext(std::uint32_t dwContextType, std::uint32_t dwEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pCreatePara)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwContextType` | `std::uint32_t` | `in` | `4/4B` | Specifies the contexts that can be created. For example, to create a certificate context , set dwContextType to CERT_STORE_CERTIFICATE_CONTEXT. Currently defined context type flags are shown in the following table. |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 2 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the existing encoded context content to be copied. |
| 3 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbEncoded buffer. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The following flag values are defined and can be combined by using a bitwise- OR operation. |
| 5 | `pCreatePara` | `const void*` | `in, opt` | `8/4B` | A pointer to a CERT_CREATE_CONTEXT_PARA structure. If pCreatePara and its pfnFree member are both non- NULL , the pfnFree member is used to free the memory specified by the pvFree member. |

- **Returns:** If the function succeeds, the return value is a pointer to the newly created context.
- **Possible Error / Status Codes:** `ERROR_CANCELLED`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateContext(0U, 0U, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertCreateSelfSignCertificate`

**Kind:** `Function` | **Ordinal:** `1050` | **RVA:** `0xB59F0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certcreateselfsigncertificate)

The CertCreateSelfSignCertificate function builds a self-signed certificate and returns a pointer to a CERT_CONTEXT structure that represents the certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetLastError`, `ucrtbase!memset`, `rpcrt4!UuidCreate`, `rpcrt4!UuidToStringW`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertFreeCertificateContext`, `cryptsp!CryptAcquireContextW`, `cryptsp!CryptGetUserKey`, `cryptsp!CryptGenKey`, `ncrypt!NCryptOpenStorageProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (13 across corpus):** `appxdeploymentserver!sub_180207218`, `cdp!shared::CertificateFactory::GenerateNewSelfSignedCer`, `cryptngc!SetNgcSelfSignedCertificate`, `dsreg!RegistrationCertHelper::GenerateDeviceJoinAutoSignin`, `efsutil!EfsUtilCreateSelfSignedCertificate`, `fvecerts!FveCertCreateSelfSignedCertificate`
- **Signature:** `const void* CBNT_WINAPI CertCreateSelfSignCertificate(std::uintptr_t hCryptProvOrNCryptKey, const void* pSubjectIssuerBlob, std::uint32_t dwFlags, const void* pKeyProvInfo, const void* pSignatureAlgorithm, SYSTEMTIME* pStartTime, SYSTEMTIME* pEndTime, const void* pExtensions)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `std::uintptr_t` | `in, opt` | `8/4B` | A handle of a cryptographic provider used to sign the certificate created. If NULL , information from the pKeyProvInfo parameter is used to acquire the needed handle. |
| 1 | `pSubjectIssuerBlob` | `const void*` | `in` | `8/4B` | A pointer to a BLOB that contains the distinguished name (DN) for the certificate subject. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that override the default behavior of this function. This can be zero or a combination of one or more of the following values. |
| 3 | `pKeyProvInfo` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_KEY_PROV_INFO structure. Before a certificate is created, the CSP is queried for the key provider, key provider type, and the key container name. |
| 4 | `pSignatureAlgorithm` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_ALGORITHM_IDENTIFIER structure. If NULL , the default algorithm, SHA1RSA, is used. |
| 5 | `pStartTime` | `SYSTEMTIME*` | `in, opt` | `8/4B` | A pointer to a SYSTEMTIME structure. If NULL , the system current time is used by default. |
| 6 | `pEndTime` | `SYSTEMTIME*` | `in, opt` | `8/4B` | A pointer to a SYSTEMTIME structure. If NULL , the pStartTime value plus one year will be used by default. |
| 7 | `pExtensions` | `const void*` | `in, opt` | `8/4B` | A pointer to a CERT_EXTENSIONS array of CERT_EXTENSION structures. By default, the array is empty. An alternate subject name, if desired, can be specified as one of these extensions. |

- **Returns:** If the function succeeds, a PCCERT_CONTEXT variable that points to the created certificate is returned. If the function fails, it returns NULL . For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_BAD_KEYSET`, `NTE_INVALID_HANDLE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `EINVAL`, `STATUS_RXACT_STATE_CREATED`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertCreateSelfSignCertificate(0ULL, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertDeleteCRLFromStore`

**Kind:** `Function` | **Ordinal:** `1051` | **RVA:** `0x4A660` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certdeletecrlfromstore)

The CertDeleteCRLFromStore function deletes the specified certificate revocation list (CRL) context from the certificate store .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!DeleteContextElement`
- **Callers (81 across corpus):** `aadcloudap!CertificateStore::Delete`, `aadtb!CertStore::Delete`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `cdp!shared::CertificateFactory::DeleteCertificate`, `certca!CADeleteLocalAutoEnrollmentObject`, `certenroll!AEArchiveObsoleteCertificates`
- **Signature:** `std::int32_t CBNT_WINAPI CertDeleteCRLFromStore(const void* pCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure to be deleted. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDeleteCRLFromStore(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertDeleteCTLFromStore`

**Kind:** `Function` | **Ordinal:** `1052` | **RVA:** `0x4A660` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certdeletectlfromstore)

The CertDeleteCTLFromStore function deletes the specified certificate trust list (CTL) context from a certificate store .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!DeleteContextElement`
- **Callers (81 across corpus):** `aadcloudap!CertificateStore::Delete`, `aadtb!CertStore::Delete`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `cdp!shared::CertificateFactory::DeleteCertificate`, `certca!CADeleteLocalAutoEnrollmentObject`, `certenroll!AEArchiveObsoleteCertificates`
- **Signature:** `std::int32_t CBNT_WINAPI CertDeleteCTLFromStore(const void* pCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure to be deleted. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDeleteCTLFromStore(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertDeleteCertificateFromStore`

**Kind:** `Function` | **Ordinal:** `1053` | **RVA:** `0x4A660` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certdeletecertificatefromstore)

The CertDeleteCertificateFromStore function deletes the specified certificate context from the certificate store .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!DeleteContextElement`
- **Callers (81 across corpus):** `aadcloudap!CertificateStore::Delete`, `aadtb!CertStore::Delete`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `cdp!shared::CertificateFactory::DeleteCertificate`, `certca!CADeleteLocalAutoEnrollmentObject`, `certenroll!AEArchiveObsoleteCertificates`
- **Signature:** `std::int32_t CBNT_WINAPI CertDeleteCertificateFromStore(const void* pCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure to be deleted. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDeleteCertificateFromStore(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertDuplicateCRLContext`

**Kind:** `Function` | **Ordinal:** `1054` | **RVA:** `0xCAA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certduplicatecrlcontext)

The CertDuplicateCRLContext function duplicates a certificate revocation list (CRL) context by incrementing its reference count .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (410 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadauthhelper!DeviceRegistrationStateApi::PopulateJoinInfo`, `aadcloudap!CertificateStore::Delete`, `aadcloudap!CertificateStore::FindAll`, `aadcloudap!CertificateStore::FindAllByIssuerAndSubject`, `aadcloudap!CertificateUtil::FindAllCertificatesByOidValue`
- **Signature:** `const void* CBNT_WINAPI CertDuplicateCRLContext(const void* pCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure for which the reference count is being incremented. |

- **Returns:** Currently, a copy is not made of the context, and the returned context is the same as the context that was input. If the pointer passed into this function is NULL , NULL is returned.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDuplicateCRLContext(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertDuplicateCTLContext`

**Kind:** `Function` | **Ordinal:** `1055` | **RVA:** `0x556E0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certduplicatectlcontext)

The CertDuplicateCTLContext function duplicates a certificate trust list (CTL) context by incrementing its reference count .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AddRefContextElement`
- **Callers (15 across corpus):** `certmgr!sub_180045424`, `certmgr!sub_180066D98`, `certmgr!sub_180067DAC`, `crypt32!CSSCtlObject::CSSCtlObject`, `crypt32!CCertChainEngine::FindAuthRootAutoUpdateMatchingCtlE`, `crypt32!CCertChainEngine::GetAuthRootAutoUpdateCtl`
- **Signature:** `const void* CBNT_WINAPI CertDuplicateCTLContext(const void* pCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure for which the reference count is being incremented. |

- **Returns:** Currently, a copy is not made of the context, and the returned pointer to CTL_CONTEXT is the same as pointer input. If the pointer passed into this function is NULL , NULL is returned.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDuplicateCTLContext(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertDuplicateCertificateChain`

**Kind:** `Function` | **Ordinal:** `1056` | **RVA:** `0x9AA20` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certduplicatecertificatechain)

The CertDuplicateCertificateChain function duplicates a pointer to a certificate chain by incrementing the chain's reference count .

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (24 across corpus):** `certpoleng!CProviderRegistrationCache::SelectCert`, `cloudrecoverydownloadtool!sub_180147753`, `cryptdlg!I_BuildChain`, `cryptdlg!I_UpdateCertProvChain`, `ikeext!IkeCompareChainWithTrustCAAndCRP`, `ikeext!IkeIsCertChainAcceptable`
- **Signature:** `const void* CBNT_WINAPI CertDuplicateCertificateChain(const void* pChainContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pChainContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_CONTEXT chain context to be duplicated. |

- **Returns:** If the function succeeds, a pointer is returned to the chain context. This pointer has the same value as the pChainContext passed into the function.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDuplicateCertificateChain(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertDuplicateCertificateContext`

**Kind:** `Function` | **Ordinal:** `1057` | **RVA:** `0xCAA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certduplicatecertificatecontext)

The CertDuplicateCertificateContext function duplicates a certificate context by incrementing its reference count .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (410 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadauthhelper!DeviceRegistrationStateApi::PopulateJoinInfo`, `aadcloudap!CertificateStore::Delete`, `aadcloudap!CertificateStore::FindAll`, `aadcloudap!CertificateStore::FindAllByIssuerAndSubject`, `aadcloudap!CertificateUtil::FindAllCertificatesByOidValue`
- **Signature:** `const void* CBNT_WINAPI CertDuplicateCertificateContext(const void* pCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure for which the reference count is incremented. |

- **Returns:** Currently, a copy is not made of the context , and the returned pointer to a context has the same value as the pointer to a context that was input.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDuplicateCertificateContext(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertDuplicateStore`

**Kind:** `Function` | **Ordinal:** `1058` | **RVA:** `0x95840` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certduplicatestore)

The CertDuplicateStore function duplicates a store handle by incrementing the store's reference count .

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (44 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CAddO`, `certenroll!CertEnroll::CX509Enrollment::p_InstallCACertificate`, `certenroll!CertEnroll::CX509Enrollment::p_InstallEECertificate`, `cloudrecoverydownloadtool!sub_180127EF3`, `cloudrecoverydownloadtool!sub_1801311F0`, `cloudrecoverydownloadtool!sub_180132E26`
- **Signature:** `void* CBNT_WINAPI CertDuplicateStore(void* hCertStore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of the certificate store for which the reference count is being incremented. |

- **Returns:** Currently, a copy is not made of the handle, and the returned handle is the same as the handle that was input. If NULL is passed in, the called function will raise an access violation exception.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertDuplicateStore(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertEnumCRLContextProperties`

**Kind:** `Function` | **Ordinal:** `1059` | **RVA:** `0xA1F20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumcrlcontextproperties)

The CertEnumCRLContextProperties function retrieves the first or next extended property associated with a certificate revocation list (CRL) context. Used in a loop, this function can retrieve in sequence all extended properties associated with a CRL context.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!EnumProperties`
- **Callers (6 across corpus):** `certenroll!myAddCertToStore`, `certenroll!CertEnroll::CCertProperties::p_CopyCertificateContex`, `certenroll!CertEnroll::scCopyCertProperties`, `crypt32!CertExportSafeContents`, `crypt32!CertCreateCTLEntryFromCertificateContextProperties`, `cryptuiwizard!sub_180015D10`
- **Signature:** `std::uint32_t CBNT_WINAPI CertEnumCRLContextProperties(const void* pCrlContext, std::uint32_t dwPropId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to a CRL_CONTEXT structure. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Property number of the last property enumerated. To get the first property, dwPropId is zero. |

- **Returns:** The return value is a DWORD value that identifies a CRL context's property. The DWORD value returned by one call of the function can be supplied as the dwPropId in a subsequent call to the function. If there are no more properties to be enumerated or if the function fails, zero is returned.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCRLContextProperties(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertEnumCRLsInStore`

**Kind:** `Function` | **Ordinal:** `1060` | **RVA:** `0x98E20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumcrlsinstore)

The CertEnumCRLsInStore function retrieves the first or next certificate revocation list (CRL) context in a certificate store . Used in a loop, this function can retrieve in sequence all CRL contexts in a certificate store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`
- **Callers (8 across corpus):** `certmgr!sub_18005B02C`, `crypt32!CommitAllToSerializedRegistry`, `crypt32!InitSaveAsPKCS7Info`, `cryptnet!I_ValidateObjectForSubject`, `cryptnet!ObjectContextEnumObjectsInStore`, `cryptnet!CreateObjectContext`
- **Signature:** `const void* CBNT_WINAPI CertEnumCRLsInStore(void* hCertStore, const void* pPrevCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pPrevCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the previous CRL_CONTEXT structure found. The pPrevCrlContext parameter must be NULL to get the first CRL in the store. |

- **Returns:** If the function succeeds, the return value is a pointer to the next CRL_CONTEXT in the store. NULL is returned if the function fails. For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCRLsInStore(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertEnumCTLContextProperties`

**Kind:** `Function` | **Ordinal:** `1061` | **RVA:** `0xA1F20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumctlcontextproperties)

The CertEnumCTLContextProperties function retrieves the first or next extended property associated with a certificate trust list (CTL) context. Used in a loop, this function can retrieve in sequence all extended properties associated with a CTL context.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!EnumProperties`
- **Callers (6 across corpus):** `certenroll!myAddCertToStore`, `certenroll!CertEnroll::CCertProperties::p_CopyCertificateContex`, `certenroll!CertEnroll::scCopyCertProperties`, `crypt32!CertExportSafeContents`, `crypt32!CertCreateCTLEntryFromCertificateContextProperties`, `cryptuiwizard!sub_180015D10`
- **Signature:** `std::uint32_t CBNT_WINAPI CertEnumCTLContextProperties(const void* pCtlContext, std::uint32_t dwPropId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to a CTL_CONTEXT structure. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Property number of the last property enumerated. To get the first property, dwPropId is zero. |

- **Returns:** The return value is a DWORD value that identifies a CTL context's property. The DWORD value returned by one call of the function can be supplied as the dwPropId in a subsequent call to the function. If there are no more properties to be enumerated or if the function fails, zero is returned.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCTLContextProperties(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertEnumCTLsInStore`

**Kind:** `Function` | **Ordinal:** `1062` | **RVA:** `0x97B70` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumctlsinstore)

The CertEnumCTLsInStore function retrieves the first or next certificate trust list (CTL) context in a certificate store . Used in a loop, this function can retrieve in sequence all CTL contexts in a certificate store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`
- **Callers (10 across corpus):** `certmgr!sub_18005B0D4`, `crypt32!CCertObjectCache::AddKnownStores`, `crypt32!CommitAllToSerializedRegistry`, `crypt32!CChainPathObject::FindAndAddCtlIssuersFromAdditional`, `crypt32!SSCtlPopulateCacheFromCertStore`, `cryptnet!I_ValidateObjectForSubject`
- **Signature:** `const void* CBNT_WINAPI CertEnumCTLsInStore(void* hCertStore, const void* pPrevCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pPrevCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the previous CTL_CONTEXT structure found. It must be NULL to get the first CTL in the store. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only CTL_CONTEXT . If the function fails and a CTL is not found, the return value is NULL . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCTLsInStore(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertEnumCertificateContextProperties`

**Kind:** `Function` | **Ordinal:** `1063` | **RVA:** `0xA1F20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumcertificatecontextproperties)

The CertEnumCertificateContextProperties function retrieves the first or next extended property associated with a certificate context . Used in a loop, this function can retrieve in sequence all of the extended properties associated with a certificate context .

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!EnumProperties`
- **Callers (6 across corpus):** `certenroll!myAddCertToStore`, `certenroll!CertEnroll::CCertProperties::p_CopyCertificateContex`, `certenroll!CertEnroll::scCopyCertProperties`, `crypt32!CertExportSafeContents`, `crypt32!CertCreateCTLEntryFromCertificateContextProperties`, `cryptuiwizard!sub_180015D10`
- **Signature:** `std::uint32_t CBNT_WINAPI CertEnumCertificateContextProperties(const void* pCertContext, std::uint32_t dwPropId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure of the certificate containing the properties to be enumerated. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Property number of the last property enumerated. To get the first property, dwPropId is zero. |

- **Returns:** The return value is a DWORD value that identifies a certificate context's property. The DWORD value returned by one call of the function can be supplied as the dwPropId in a subsequent call to the function. If there are no more properties to be enumerated or if the function fails, zero is returned.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCertificateContextProperties(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertEnumCertificatesInStore`

**Kind:** `Function` | **Ordinal:** `1064` | **RVA:** `0x2EA90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumcertificatesinstore)

The CertEnumCertificatesInStore function retrieves the first or next certificate in a certificate store . Used in a loop, this function can retrieve in sequence all certificates in a certificate store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`
- **Callers (216 across corpus):** `aadcloudap!CertificateStore::FindAll`, `aadcloudap!CertificateStore::FindAllByIssuerAndSubject`, `accountsrt!sub_180020C98`, `activesyncprovider!sub_1800A81C0`, `activesyncprovider!sub_1800CA738`, `appidsvc!sub_180009A28`
- **Signature:** `const void* CBNT_WINAPI CertEnumCertificatesInStore(void* hCertStore, const void* pPrevCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of a certificate store . |
| 1 | `pPrevCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT of the previous certificate context found. This parameter must be NULL to begin the enumeration and get the first certificate in the store. |

- **Returns:** If the function succeeds, the function returns a pointer to the next CERT_CONTEXT in the store. If no more certificates exist in the store, the function returns NULL . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`, `ERROR_NO_MORE_FILES`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumCertificatesInStore(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertEnumPhysicalStore`

**Kind:** `Function` | **Ordinal:** `1065` | **RVA:** `0xCFBF0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumphysicalstore)

The CertEnumPhysicalStore function retrieves the physical stores on a computer. The function calls the provided callback function for each physical store found.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!EnumPhysicalStore`
- **Callers (2 across corpus):** `certmgr!sub_1800372AC`, `cryptui!SelectStoreDialogProc`
- **Signature:** `std::int32_t CBNT_WINAPI CertEnumPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, void* pvArg, void* pfnEnum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvSystemStore` | `const void*` | `in` | `8/4B` | If CERT_SYSTEM_STORE_RELOCATE_FLAG is set in dwFlags , pvSystemStore points to a CERT_SYSTEM_STORE_RELOCATE_PARA structure that indicates both the name and the location of the system store to be enumerated. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Specifies the location of the system store. The following flag values are defined: CERT_SYSTEM_STORE_CURRENT_USER CERT_SYSTEM_STORE_CURRENT_SERVICE CERT_SYSTEM_STORE_LOCAL_MACHINE CERT_SYSTEM_STORE_LOCAL_MACHINE_GROUP_POLICY... |
| 2 | `pvArg` | `void*` | `in` | `8/4B` | A pointer to a void that allows the application to declare, define, and initialize a structure to hold any information to be passed to the callback enumeration function. |
| 3 | `pfnEnum` | `void*` | `in` | `8/4B` | A pointer to the callback function used to show the details for each physical store. |

- **Returns:** If the function succeeds and another physical store was found, the return value is TRUE .
- **Possible Error / Status Codes:** `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumPhysicalStore(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertEnumSubjectInSortedCTL`

**Kind:** `Function` | **Ordinal:** `1066` | **RVA:** `0x53D80` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumsubjectinsortedctl)

The CertEnumSubjectInSortedCTL function retrieves the first or next TrustedSubject in a sorted certificate trust list (CTL). A sorted CTL is a CTL created with the CERT_CREATE_CONTEXT_SORTED_FLAG set. Used in a loop, this function can retrieve in sequence all TrustedSubjects in a sorted CTL.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetCacheElement`, `crypt32!Asn1UtilExtractValues`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!_UpdateHpkpCtls`
- **Signature:** `std::int32_t CBNT_WINAPI CertEnumSubjectInSortedCTL(const void* pCtlContext, void** ppvNextSubject, const void* pSubjectIdentifier, const void* pEncodedAttributes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure to be searched. |
| 1 | `ppvNextSubject` | `void**` | `inout` | `8/4B` | A pointer to the address of the last TrustedSubject found. To start the enumeration, ppvNextSubject must point to a pointer set to NULL . |
| 2 | `pSubjectIdentifier` | `const void*` | `out` | `8/4B` | A pointer to a CRYPT_DER_BLOB structure, uniquely identifying a TrustedSubject. The information in this structure can be a hash or any unique byte sequence. |
| 3 | `pEncodedAttributes` | `const void*` | `out` | `8/4B` | A pointer to a CRYPT_DER_BLOB structure containing a byte count and a pointer to the TrustedSubject's encoded attributes. |

- **Returns:** If the function succeeds, the return value is TRUE , with ppvNextSubject updated to point to the next TrustedSubject in the encoded sequence. If the function fails, the return value is FALSE . The return value is FALSE if there are no more subjects or there is an argument that is not valid.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* ppvNextSubjectOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumSubjectInSortedCTL(nullptr, &ppvNextSubjectOut, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertEnumSystemStore`

**Kind:** `Function` | **Ordinal:** `1067` | **RVA:** `0x91C50` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumsystemstore)

The CertEnumSystemStore function retrieves the system stores available. The function calls the provided callback function for each system store found.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x273F`, `dwFlags & 0x800`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!IsSystemStoreLocationInRegistry`, `crypt32!ParseSystemStorePara`, `crypt32!OpenSystemRegPathKey`, `kernelbase!RegQueryInfoKeyW`, `crypt32!FormatSystemNamePath`, `crypt32!PkiDefaultCryptFree`, `crypt32!PkiNonzeroAlloc`, `crypt32!ILS_CloseRegistryKey`, `crypt32!FreeSystemNameInfo`, `crypt32!CryptGetOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (7 across corpus):** `certmgr!sub_180020C70`, `certmgr!sub_1800368B4`, `certmgr!sub_18003BECC`, `certmgr!sub_18007B594`, `crypt32!EnumServicesOrUsersSystemStore`, `cryptui!SelectStoreDialogProc`
- **Signature:** `std::int32_t CBNT_WINAPI CertEnumSystemStore(std::uint32_t dwFlags, void* pvSystemStoreLocationPara, void* pvArg, void* pfnEnum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Specifies the location of the system store. This parameter can be one of the following flags: CERT_SYSTEM_STORE_CURRENT_USER CERT_SYSTEM_STORE_CURRENT_SERVICE CERT_SYSTEM_STORE_LOCAL_MACHINE CERT_SYSTEM_STORE_LOCAL_MACHINE_GROUP_POLICY... |
| 1 | `pvSystemStoreLocationPara` | `void*` | `in, opt` | `8/4B` | If CERT_SYSTEM_STORE_RELOCATE_FLAG is set in the dwFlags parameter, pvSystemStoreLocationPara points to a CERT_SYSTEM_STORE_RELOCATE_PARA structure that indicates both the name and the location of the system store. |
| 2 | `pvArg` | `void*` | `in` | `8/4B` | A pointer to a void that allows the application to declare, define, and initialize a structure to hold any information to be passed to the callback enumeration function. |
| 3 | `pfnEnum` | `void*` | `in` | `8/4B` | A pointer to the callback function used to show the details for each system store. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_GEN_FAILURE`, `ERROR_FILE_NOT_FOUND`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumSystemStore(0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertEnumSystemStoreLocation`

**Kind:** `Function` | **Ordinal:** `1068` | **RVA:** `0xB2060` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certenumsystemstorelocation)

The CertEnumSystemStoreLocation function retrieves all of the system store locations. The function calls the provided callback function for each system store location found.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x273F`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlIsStateSeparationEnabled`, `crypt32!CryptEnumOIDFunction`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertEnumSystemStoreLocation(std::uint32_t dwFlags, void* pvArg, void* pfnEnum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; must be zero. |
| 1 | `pvArg` | `void*` | `in` | `8/4B` | A pointer to a void that allows the application to declare, define, and initialize a structure to hold any information to be passed to the callback enumeration function. |
| 2 | `pfnEnum` | `void*` | `in` | `8/4B` | A pointer to the callback function used to show the details for each store location. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertEnumSystemStoreLocation(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFindAttribute`

**Kind:** `Function` | **Ordinal:** `1069` | **RVA:** `0x52BE0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindattribute)

The CertFindAttribute function finds the first attribute in the CRYPT_ATTRIBUTE array, as identified by its object identifier (OID).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (47 across corpus):** `certcli!myParseV2ChallengeAttributes`, `certenroll!CertEnroll::CX509SCEPEnrollment::CreateChallengeAnsw`, `certenroll!CertEnroll::CX509SCEPEnrollment::_CreateAikClaim`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsS`, `certenroll!myParseV2ChallengeAttributes`, `certenroll!CertEnroll::CX509SCEPEnrollment::s_FindAttributeValu`
- **Signature:** `const void* CBNT_WINAPI CertFindAttribute(const char* pszObjId, std::uint32_t cAttr, void* rgAttr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszObjId` | `const char*` | `in` | `8/4B` | A pointer to the object identifier (OID) to use in the search. |
| 1 | `cAttr` | `std::uint32_t` | `in` | `4/4B` | Number of attributes in the rgAttr array. |
| 2 | `rgAttr` | `void*` | `in` | `8/4B` | Array of CRYPT_ATTRIBUTE structures. |

- **Returns:** Returns a pointer to the attribute, if one is found. Otherwise, NULL is returned.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindAttribute("", 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindCRLInStore`

**Kind:** `Function` | **Ordinal:** `1070` | **RVA:** `0x9A460` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindcrlinstore)

The CertFindCRLInStore function finds the first or next certificate revocation list (CRL) context in a certificate store that matches a search criterion established by the dwFindType parameter and the associated pvFindPara parameter.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~29 decompiled lines.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`
- **Callers (2 across corpus):** `cryptnet!GetTimeValidCrl`, `cryptuiwizard!sub_180015908`
- **Signature:** `const void* CBNT_WINAPI CertFindCRLInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of the certificate store to be searched. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | This parameter is not currently used. It must be set to zero. |
| 2 | `dwFindFlags` | `std::uint32_t` | `in` | `4/4B` | If dwFindType is CRL_FIND_ISSUED_BY, by default, only issuer name matching is done. The following flags can be used to do additional filtering. |
| 3 | `dwFindType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of search being made. The value of dwFindType determines the data type, contents, and use of the pvFindPara parameter. Currently defined search types and their pvFindPara requirements are as follows. |
| 4 | `pvFindPara` | `const void*` | `in` | `8/4B` | This parameter is determined by the value of dwFindType . For details, see the table earlier in this topic. |
| 5 | `pPrevCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the last CRL_CONTEXT returned by this function. Must be NULL to get the first CRL in the store meeting the search criteria. |

- **Returns:** If the function succeeds, the function returns a pointer to a read-only CRL context.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindCRLInStore(nullptr, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindCTLInStore`

**Kind:** `Function` | **Ordinal:** `1071` | **RVA:** `0xCB0B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindctlinstore)

The CertFindCTLInStore function finds the first or next certificate trust list (CTL) context that matches search criteria established by the dwFindType and its associated pvFindPara . This function can be used in a loop to find all of the CTL contexts in a certificate store that match the specified find criteria.

- **Internal Behavior / Modes:** Straight-line execution (~27 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CheckAutoResyncAndFindElementInStore`
- **Callers (8 across corpus):** `certca!CADeleteLocalAutoEnrollmentObject`, `certenroll!AEMarkACRS`, `certmgr!sub_180067DAC`, `cryptnet!CertDllVerifyCTLUsage`, `cryptnet!ObjectContextFindCorrespondingObject`, `cryptuiwizard!sub_180015A5C`
- **Signature:** `const void* CBNT_WINAPI CertFindCTLInStore(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of the certificate store to be searched. |
| 1 | `dwMsgAndCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used on the CTL. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING... |
| 2 | `dwFindFlags` | `std::uint32_t` | `in` | `4/4B` | Can be set when dwFindType is set to CTL_FIND_USAGE. For details, see the comments under CTL_FIND_USAGE, following. |
| 3 | `dwFindType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of search being made. The search type determines the data type, contents, and the use of pvFindPara . This parameter can be one of the following values. |
| 4 | `pvFindPara` | `const void*` | `in` | `8/4B` | A pointer to the search value associated with the dwFindType parameter. |
| 5 | `pPrevCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the last CTL_CONTEXT returned by this function. It must be NULL to get the first CTL in the store. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only CTL context . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindCTLInStore(nullptr, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindCertificateInCRL`

**Kind:** `Function` | **Ordinal:** `1072` | **RVA:** `0x53810` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindcertificateincrl)

The CertFindCertificateInCRL function searches the certificate revocation list (CRL) for the specified certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!GetCacheElement`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ucrtbase!_o_bsearch`, `crypt32!PkiNonzeroAlloc`, `ucrtbase!_o_qsort`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (2 across corpus):** `cryptnet!MicrosoftCertDllVerifyRevocation`, `cryptnet!_RetrieveCrlPreFetchCrl`
- **Signature:** `std::int32_t CBNT_WINAPI CertFindCertificateInCRL(const void* pCert, const void* pCrlContext, std::uint32_t dwFlags, void* pvReserved, void* ppCrlEntry)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCert` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT of the certificate to be searched for in the CRL. |
| 1 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT to be searched. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. Must be set to zero. |
| 3 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use. Must be set to zero. |
| 4 | `ppCrlEntry` | `void*` | `out` | `8/4B` | If the certificate is found in the CRL, this pointer is updated with a pointer to the entry. Otherwise, it is set to NULL . The returned entry is not allocated and must not be freed. |

- **Returns:** TRUE if the list was searched; otherwise FALSE .
- **Possible Error / Status Codes:** `ERROR_ARITHMETIC_OVERFLOW`, `EINVAL`, `ERANGE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindCertificateInCRL(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFindCertificateInStore`

**Kind:** `Function` | **Ordinal:** `1073` | **RVA:** `0x93610` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindcertificateinstore)

The CertFindCertificateInStore function finds the first or next certificate context in a certificate store that matches a search criteria established by the dwFindType and its associated pvFindPara . This function can be used in a loop to find all of the certificates in a certificate store that match the specified find criteria.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (320 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadcloudap!CertificateUtil::FindAllCertificatesByOidValue`, `aadcloudap!CertificateStore::FindByKeyId`, `aadtb!CertStore::FindByThumbprint`, `aadwamextension!CertificateUtil::FindAllCertificatesByOidValue`, `activesyncprovider!sub_18009A480`
- **Signature:** `const void* CBNT_WINAPI CertFindCertificateInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of the certificate store to be searched. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of encoding used. Both the certificate and message encoding types must be specified by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding types... |
| 2 | `dwFindFlags` | `std::uint32_t` | `in` | `4/4B` | Used with some dwFindType values to modify the search criteria. For most dwFindType values, dwFindFlags is not used and should be set to zero. For detailed information, see Remarks. |
| 3 | `dwFindType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of search being made. The search type determines the data type, contents, and the use of pvFindPara . |
| 4 | `pvFindPara` | `const void*` | `in` | `8/4B` | Points to a data item or structure used with dwFindType . |
| 5 | `pPrevCertContext` | `const void*` | `in` | `8/4B` | A pointer to the last CERT_CONTEXT structure returned by this function. This parameter must be NULL on the first call of the function. |

- **Returns:** If the function succeeds, the function returns a pointer to a read-only CERT_CONTEXT structure.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindCertificateInStore(nullptr, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindChainInStore`

**Kind:** `Function` | **Ordinal:** `1074` | **RVA:** `0xA8C90` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindchaininstore)

The CertFindChainInStore function finds the first or next certificate in a store that meets the specified criteria.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!ChainReleaseInternalChainContext`, `crypt32!CertEnumCertificatesInStore`, `ntdll!RtlSetLastWin32Error`, `crypt32!FindChainByIssuer`, `crypt32!CertFreeCertificateContext`, `crypt32!CertDuplicateCRLContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (20 across corpus):** `appvpublishing!sub_180043DC4`, `appvreporting!sub_18003FD9C`, `daotpcredentialprovider!sub_180029E1C`, `davclnt!sub_18000CCDC`, `doclient!FindCertificateContext`, `domiprov!FindCertificateContext`
- **Signature:** `const void* CBNT_WINAPI CertFindChainInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevChainContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | The handle of the store to be searched for a certificate upon which a chain is built. This handle is passed as an additional store to the CertGetCertificateChain function as the chain is built. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encode the store. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 2 | `dwFindFlags` | `std::uint32_t` | `in` | `4/4B` | Contains additional options for the search. The possible values for this parameter depend on the value of the dwFindType parameter. |
| 3 | `dwFindType` | `std::uint32_t` | `in` | `4/4B` | Determines what criteria to use to find a certificate in the store. This parameter can be the following currently defined value. |
| 4 | `pvFindPara` | `const void*` | `in` | `8/4B` | A pointer that contains additional search criteria. The type and format of the data this parameter points to depends on the value of the dwFindType parameter. |
| 5 | `pPrevChainContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_CONTEXT structure returned from a previous call to this function. |

- **Returns:** If the first or next chain context is not built, NULL is returned. Otherwise, a pointer to a read-only CERT_CHAIN_CONTEXT structure is returned.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `ERROR_NO_MORE_FILES`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindChainInStore(nullptr, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindExtension`

**Kind:** `Function` | **Ordinal:** `1075` | **RVA:** `0x54B50` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindextension)

The CertFindExtension function finds the first extension in the CERT_EXTENSION array, as identified by its object identifier (OID).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (208 across corpus):** `aadauthhelper!CertificateUtil::FindExtensionByOid`, `aadcloudap!CertificateUtil::FindExtensionByOid`, `aadwamextension!CertificateUtil::FindExtensionByOid`, `capiprovider!_drr_GetCertificateInformation`, `certca!DumpChainTemplate`, `certca!DumpSubjectAltName`
- **Signature:** `const void* CBNT_WINAPI CertFindExtension(const char* pszObjId, std::uint32_t cExtensions, void* rgExtensions)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszObjId` | `const char*` | `in` | `8/4B` | A pointer to the object identifier (OID) to use in the search. |
| 1 | `cExtensions` | `std::uint32_t` | `in` | `4/4B` | Number of extensions in the rgExtensions array. |
| 2 | `rgExtensions` | `void*` | `in` | `8/4B` | Array of CERT_EXTENSION structures. |

- **Returns:** Returns a pointer to the extension, if one is found. Otherwise, NULL is returned.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindExtension("", 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindRDNAttr`

**Kind:** `Function` | **Ordinal:** `1076` | **RVA:** `0xCD3C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindrdnattr)

The CertFindRDNAttr function finds the first RDN attribute identified by its object identifier (OID) in a list of the Relative Distinguished Names (RDN).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (3 across corpus):** `msoert2!SzGetCertificateEmailAddress`, `mssign32!SignIsGlueCert`, `wintrust!GetNameFromBlob`
- **Signature:** `const void* CBNT_WINAPI CertFindRDNAttr(const char* pszObjId, const void* pName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszObjId` | `const char*` | `in` | `8/4B` | A pointer to the object identifier (OID) to use In the search. |
| 1 | `pName` | `const void*` | `in` | `8/4B` | A pointer to a CERT_NAME_INFO structure containing the list of the Relative Distinguished Names to be searched. |

- **Returns:** Returns a pointer to the attribute, if one is found. Otherwise, NULL is returned.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindRDNAttr("", nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindSubjectInCTL`

**Kind:** `Function` | **Ordinal:** `1077` | **RVA:** `0x53AC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindsubjectinctl)

The CertFindSubjectInCTL function attempts to find the specified subject in a certificate trust list (CTL). A subject can be identified either by the certificate's whole context or by any unique identifier of the certificate's subject such as the SHA1 hash of the certificate's issuer and serial number.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!CertOIDToAlgId`, `crypt32!CertGetCertificateContextProperty`, `crypt32!GetCacheElement`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ucrtbase!_o_bsearch`, `crypt32!PkiNonzeroAlloc`, `ucrtbase!_o_qsort`, `crypt32!CompareAlgorithmIdentifier`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (9 across corpus):** `crypt32!ChainGetAuthRootAutoUpdateStatus`, `crypt32!CompareCtlSubject`, `crypt32!CSSCtlObject::GetTrustListInfo`, `crypt32!CCertChainEngine::IsCertificateInAuthRootCtl`, `crypt32!AddCertInCtlToStore`, `crypt32!SrvSyncAuthRootStoreWithCtl`
- **Signature:** `const void* CBNT_WINAPI CertFindSubjectInCTL(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pCtlContext, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 1 | `dwSubjectType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of subject to be searched for in the CTL. May be NULL for a default search. |
| 2 | `pvSubject` | `void*` | `in` | `8/4B` | Pointer used in conjunction with the dwSubjectType parameter. |
| 3 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure being searched. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |

- **Returns:** If the function succeeds, the return value is the entry, if it is found. If the function fails, the return value is NULL . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `NTE_BAD_ALGID`, `ERROR_MORE_DATA`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindSubjectInCTL(0U, 0U, nullptr, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertFindSubjectInSortedCTL`

**Kind:** `Function` | **Ordinal:** `1078` | **RVA:** `0x54050` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfindsubjectinsortedctl)

The CertFindSubjectInSortedCTL function attempts to find the specified subject in a sorted certificate trust list (CTL). A subject can be identified either by the certificate's whole context or by any unique identifier of the certificate's subject, such as the SHA1 hash of the certificate's issuer and serial number.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetCacheElement`, `crypt32!Asn1UtilExtractValues`, `ucrtbase!memcmp`, `crypt32!IsTrustedSubject`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `crypt32!SerialChainEngineIsDisallowedCertificate`, `crypt32!_FindSiteHpkpRulesForServerName`, `crypt32!_FindSitePinRulesForServerName`, `crypt32!_GetDomainAttrHpkpRulesMatchStatus`, `wintrust!CatalogAllocSortedMember`, `wintrust!CryptCATAdminEnumCatalogFromHash`
- **Signature:** `std::int32_t CBNT_WINAPI CertFindSubjectInSortedCTL(const void* pSubjectIdentifier, const void* pCtlContext, std::uint32_t dwFlags, void* pvReserved, const void* pEncodedAttributes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectIdentifier` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_DATA_BLOB structure uniquely identifying the subject. The information in this structure can be a hash or any unique byte sequence. |
| 1 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure to be searched. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be NULL . |
| 3 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 4 | `pEncodedAttributes` | `const void*` | `out` | `8/4B` | A pointer to a CRYPT_DER_BLOB structure containing a byte count and a pointer to the subject's encoded attributes. |

- **Returns:** If the function succeeds and the subject identifier exists in the CTL, the return value is TRUE . If the function fails and does not locate a matching subject identifier, the return value is FALSE .
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFindSubjectInSortedCTL(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFreeCRLContext`

**Kind:** `Function` | **Ordinal:** `1079` | **RVA:** `0xE9D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreecrlcontext)

The CertFreeCRLContext function frees a certificate revocation list (CRL) context by decrementing its reference count .

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Direct Callees:** `crypt32!ReleaseContextElement`
- **Callers (1,636 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadauthhelper!CertificateUtil::FreeCertificates`, `aadauthhelper!RegistrationCertStatus::GetCertificates`, `aadauthhelper!DeviceRegistrationStateApi::PopulateJoinInfo`, `aadauthhelper!DsrFreeAccountInfoContent`
- **Signature:** `std::int32_t CBNT_WINAPI CertFreeCRLContext(const void* pCrlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT to be freed. |

- **Returns:** The function always returns TRUE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFreeCRLContext(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFreeCTLContext`

**Kind:** `Function` | **Ordinal:** `1080` | **RVA:** `0xE9D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreectlcontext)

The CertFreeCTLContext function frees a certificate trust list (CTL) context by decrementing its reference count .

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Direct Callees:** `crypt32!ReleaseContextElement`
- **Callers (1,636 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadauthhelper!CertificateUtil::FreeCertificates`, `aadauthhelper!RegistrationCertStatus::GetCertificates`, `aadauthhelper!DeviceRegistrationStateApi::PopulateJoinInfo`, `aadauthhelper!DsrFreeAccountInfoContent`
- **Signature:** `std::int32_t CBNT_WINAPI CertFreeCTLContext(const void* pCtlContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT to be freed. |

- **Returns:** The function always returns TRUE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFreeCTLContext(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFreeCertificateChain`

**Kind:** `Function` | **Ordinal:** `1081` | **RVA:** `0x9E520` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreecertificatechain)

The CertFreeCertificateChain function frees a certificate chain by reducing its reference count .

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `crypt32!ChainFreeInternalChainContext`
- **Signature:** `void CBNT_WINAPI CertFreeCertificateChain(const void* pChainContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pChainContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_CONTEXT certificate chain context to be freed. If the reference count on the context reaches zero, the storage allocated for the context is freed. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertFreeCertificateChain(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertFreeCertificateChainEngine`

**Kind:** `Function` | **Ordinal:** `1082` | **RVA:** `0x5D620` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreecertificatechainengine)

The CertFreeCertificateChainEngine function frees a certificate trust engine.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `crypt32!CDefaultChainEngineMgr::FlushDefaultEngine`, `crypt32!SerialChainFlushEngine`, `crypt32!CCertChainEngine::Release`
- **Callers (44 across corpus):** `accountsrt!sub_1800354FC`, `appxdeploymentserver!sub_1803B4964`, `appxpackaging!Appx::Packaging::FreeCertificateChainEngine`, `appxsip!sub_1800385AC`, `capauthz!sub_180008DEC`, `certca!myVerifyEKOrAIKCertContext`
- **Signature:** `void CBNT_WINAPI CertFreeCertificateChainEngine(void* hChainEngine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hChainEngine` | `void*` | `in` | `8/4B` | Handle of the chain engine to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertFreeCertificateChainEngine(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertFreeCertificateChainList`

**Kind:** `Function` | **Ordinal:** `1083` | **RVA:** `0xB4090` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreecertificatechainlist)

The CertFreeCertificateChainList function frees the array of pointers to chain contexts.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (21 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CFind`, `certenroll!FindClientAuthCertificatesInMyStore`, `certpoleng!CCertChainList::Destroy`, `dnsclientcsp!DnsGrantZtAccessToAllPrivateKeys`, `dnsclientcsp!GetCertChainContext`
- **Signature:** `void CBNT_WINAPI CertFreeCertificateChainList(void* prgpSelection)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `prgpSelection` | `void*` | `in` | `8/4B` | A pointer to a PCCERT_CHAIN_CONTEXT structure returned by the CertSelectCertificateChains function. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertFreeCertificateChainList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertFreeCertificateContext`

**Kind:** `Function` | **Ordinal:** `1084` | **RVA:** `0xE9D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreecertificatecontext)

The CertFreeCertificateContext function frees a certificate context by decrementing its reference count .

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Direct Callees:** `crypt32!ReleaseContextElement`
- **Callers (1,636 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadauthhelper!CertificateUtil::FreeCertificates`, `aadauthhelper!RegistrationCertStatus::GetCertificates`, `aadauthhelper!DeviceRegistrationStateApi::PopulateJoinInfo`, `aadauthhelper!DsrFreeAccountInfoContent`
- **Signature:** `std::int32_t CBNT_WINAPI CertFreeCertificateContext(const void* pCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT to be freed. |

- **Returns:** The function always returns nonzero.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertFreeCertificateContext(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertFreeServerOcspResponseContext`

**Kind:** `Function` | **Ordinal:** `1085` | **RVA:** `0xCCD40` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certfreeserverocspresponsecontext)

The CertFreeServerOcspResponseContext function decrements the reference count for a CERT_SERVER_OCSP_RESPONSE_CONTEXT structure. If the reference count becomes zero, memory allocated for the structure is released.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `crypt32!CertFreeCertificateContext`, `crypt32!PkiDefaultCryptFree`
- **Callers (9 across corpus):** `crypt32!FreeSrvOcspResp`, `crypt32!UpdateSrvOcspResp`, `localkdcsvc!KdcCheckPkinitPreAuthData`, `schannel!CTls13ServerContext::~CTls13ServerContext`, `schannel!CTls13ServerContext::CleanupConnectedState`, `schannel!CSsl3TlsServerContext::GenerateClientHelloResponse`
- **Signature:** `void CBNT_WINAPI CertFreeServerOcspResponseContext(const void* pServerOcspResponseContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerOcspResponseContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_SERVER_OCSP_RESPONSE_CONTEXT structure that contains a value returned by the CertGetServerOcspResponseContext function. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertFreeServerOcspResponseContext(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertGetCRLContextProperty`

**Kind:** `Function` | **Ordinal:** `1086` | **RVA:** `0x9D9E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetcrlcontextproperty)

The CertGetCRLContextProperty function gets an extended property for the specified certificate revocation list (CRL) context.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!GetProperty`
- **Callers (20 across corpus):** `certca!DumpChainCRL`, `certenroll!DumpChainCRL`, `certenrollui!DumpChainCRL`, `certmgr!sub_180067950`, `certmgr!sub_180067B84`, `certmgr!sub_180067DAC`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetCRLContextProperty(const wchar_t* CNGHashAlgid, std::uint32_t flags, void* context, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `CNGHashAlgid` | `const wchar_t*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to be retrieved. Currently defined identifiers and the data type to be returned in pvData are listed in the following table. |
| 2 | `context` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the data as determined by dwPropId . Structures pointed to by members of a structure returned are also returned following the base structure. |
| 3 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | `std::uint32_t*` argument forwarded by `CertGetCRLContextProperty` directly into `GetProperty` (slot 3) during CryptoAPI certificate or message processing. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . Note that errors from the called function CryptHashCertificate can be propagated to this function. For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetCRLContextProperty(L"", 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetCRLFromStore`

**Kind:** `Function` | **Ordinal:** `1087` | **RVA:** `0x87620` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetcrlfromstore)

The CertGetCRLFromStore function gets the first or next certificate revocation list (CRL) context from the certificate store for the specified issuer. The function also performs the enabled verification checks on the CRL. The new Certificate Chain Verification Functions are recommended instead of this function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FindElementInStore`, `crypt32!AutoResyncStore`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertFreeCertificateContext`, `crypt32!VerifyCrl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (9 across corpus):** `certmgr!sub_18005B360`, `crypt32!VerifySubjectCertRevocation`, `cryptnet!ObjectContextDeleteAllObjectsFromStore`, `cryptnet!ObjectContextFindCorrespondingObject`, `cryptuiwizard!sub_180015908`, `cryptuiwizard!sub_180015FB4`
- **Signature:** `const void* CBNT_WINAPI CertGetCRLFromStore(void* hCertStore, const void* pIssuerContext, const void* pPrevCrlContext, std::uint32_t* pdwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store. |
| 1 | `pIssuerContext` | `const void*` | `in, opt` | `8/4B` | A pointer to an issuer CERT_CONTEXT . The pIssuerContext pointer can come from this store or another store, or could have been created by the calling CertCreateCertificateContext . If NULL is passed for this parameter, all the CRLs in the store are found. |
| 2 | `pPrevCrlContext` | `const void*` | `in` | `8/4B` | A pointer to a CRL_CONTEXT . An issuer can have multiple CRLs. For example, it can generate delta CRLs by using an X.509 version 3 extension. |
| 3 | `pdwFlags` | `std::uint32_t*` | `inout` | `8/4B` | The following flag values are defined to enable verification checks on the returned CRL. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only CRL_CONTEXT .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwFlagsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetCRLFromStore(nullptr, nullptr, nullptr, &pdwFlagsVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertGetCTLContextProperty`

**Kind:** `Function` | **Ordinal:** `1088` | **RVA:** `0x9D9E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetctlcontextproperty)

The CertGetCTLContextProperty function retrieves an extended property of a certificate trust list (CTL) context.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!GetProperty`
- **Callers (20 across corpus):** `certca!DumpChainCRL`, `certenroll!DumpChainCRL`, `certenrollui!DumpChainCRL`, `certmgr!sub_180067950`, `certmgr!sub_180067B84`, `certmgr!sub_180067DAC`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetCTLContextProperty(const void* inputBuffer, std::uint32_t flags, void* context, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to be retrieved. Currently defined identifiers and the data type to be returned in pvData are listed in the following table. |
| 2 | `context` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the data as determined by dwPropId . Structures pointed to by members of a structure returned are also returned following the base structure. |
| 3 | `cryptoValueOut` | `std::uint32_t*` | `inout` | `8/4B` | Read-write `std::uint32_t*` CryptoAPI certificate or message state updated in place by `CertGetCTLContextProperty`. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . Errors from the called function, CryptHashCertificate , can be propagated to this function. For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetCTLContextProperty(nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetCertificateChain`

**Kind:** `Function` | **Ordinal:** `1089` | **RVA:** `0x573C0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetcertificatechain)

The CertGetCertificateChain function builds a certificate chain context starting from an end certificate and going back, if possible, to a trusted root certificate.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwErrorStatus & 0x800000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL); Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `InitOnce`, `Interlocked Atomic`
- **Direct Callees:** `crypt32!CertDiagPushEvent`, `crypt32!I_CertIsSupportedSerialChain`, `crypt32!I_CertGetCertificateSerialChain`, `crypt32!CDefaultChainEngineMgr::GetDefaultEngine`, `crypt32!CCertChainEngine::GetChainContext`, `crypt32!CertDuplicateStore`, `crypt32!CCertChainEngine::Release`, `crypt32!CertDiagGetCertificateChainEnd`, `ntdll!RtlSetLastWin32Error`, `crypt32!wil::details::FeatureImpl<...>::ReportUsage`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (163 across corpus):** `aadcloudap!CryptoHelper::GetSignerCertificateInfo`, `accountsrt!sub_1800359F4`, `appxdeploymentserver!sub_180101664`, `appxdeploymentserver!sub_1803B3734`, `appxpackaging!Appx::Packaging::GetCertificateChain`, `appxpackaging!Appx::Packaging::GetCertificateChainFromTrustedAppIn`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetCertificateChain(void* hChainEngine, const void* pCertContext, FILETIME* pTime, void* hAdditionalStore, const void* pChainPara, std::uint32_t dwFlags, void* pvReserved, void* ppChainContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hChainEngine` | `void*` | `in, opt` | `8/4B` | A handle of the chain engine (namespace and cache) to be used. If *hChainEngine* is NULL, the default chain engine, HCCE_CURRENT_USER, is used. This parameter can be set to HCCE_LOCAL_MACHINE. |
| 1 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT of the end certificate, the certificate for which a chain is being built. This certificate context will be the zero-index element in the first simple chain. |
| 2 | `pTime` | `FILETIME*` | `in, opt` | `8/4B` | A pointer to a FILETIME variable that indicates the time for which the chain is to be validated. |
| 3 | `hAdditionalStore` | `void*` | `in` | `8/4B` | A handle to any additional store to search for supporting certificates and certificate trust lists (CTLs). This parameter can be NULL if no additional store is to be searched. |
| 4 | `pChainPara` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_PARA structure that includes chain-building parameters. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flag values that indicate special processing. This parameter can be a combination of one or more of the following flags. |
| 6 | `pvReserved` | `void*` | `in` | `8/4B` | This parameter is reserved and must be NULL. |
| 7 | `ppChainContext` | `void*` | `out` | `8/4B` | The address of a pointer to the chain context created. When you have finished using the chain context, release the chain by calling the CertFreeCertificateChain function. |

- **Returns:** If the function succeeds, the function returns nonzero (TRUE). If the function fails, it returns zero (FALSE). For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `NTE_BAD_ALGID`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertGetCertificateChain(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetCertificateContextProperty`

**Kind:** `Function` | **Ordinal:** `1090` | **RVA:** `0x30670` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetcertificatecontextproperty)

The CertGetCertificateContextProperty function retrieves the information contained in an extended property of a certificate context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetProperty`
- **Callers (581 across corpus):** `aadauthhelper!CertificateUtil::GetCertificateThumbprintBytes`, `aadcloudap!CertificateContext::AcquirePrivateKey`, `aadcloudap!CertificateUtil::GetCertificateThumbprintBytes`, `aadtb!PrivateKeyCertificate::Open`, `aadwamextension!CertificateUtil::GetCertificateThumbprintBytes`, `accountsrt!sub_1800355F8`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetCertificateContextProperty(const void* pCertContext, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure of the certificate that contains the property to be retrieved. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | The property to be retrieved. Currently defined identifiers and the data type to be returned in *pvData* are listed in the following table. |
| 2 | `pvData` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the data as determined by *dwPropId*. Structures pointed to by members of a structure returned are also returned following the base structure. |
| 3 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the buffer pointed to by the *pvData* parameter. |

- **Returns:** If the function succeeds, the function returns TRUE. If the function fails, it returns FALSE.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`
```cpp
std::uint32_t pcbDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetCertificateContextProperty(nullptr, 0U, nullptr, &pcbDataVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetEnhancedKeyUsage`

**Kind:** `Function` | **Ordinal:** `1091` | **RVA:** `0x81FC0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetenhancedkeyusage)

The CertGetEnhancedKeyUsage function returns information from the enhanced key usage (EKU) extension or the EKU extended property of a certificate. EKUs indicate valid uses of the certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!strcmp`, `crypt32!CertGetCertificateContextProperty`, `kernelbase!GetLastError`, `crypt32!CryptDecodeObjectEx`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiAlloc`, `crypt32!EkuGetIntersectedUsageViaGetValidUsages`, `crypt32!EkuDecodeCertPoliciesAndConvertToUsage`, `crypt32!EkuGetDecodedUsageSizes`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (102 across corpus):** `accountsrt!sub_1800356F8`, `appidapi!AipIsLifetimeSigningCert`, `appidsvc!sub_18000B0E8`, `appxdeploymentextensions.onecore!OSIntegration::DEH::PackageMachineComplianceExtensio`, `appxdeploymentserver!sub_1800E41EC`, `appxdeploymentserver!sub_1803B4C4C`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetEnhancedKeyUsage(const void* pCertContext, std::uint32_t dwFlags, const void* pUsage, std::uint32_t* pcbUsage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT certificate context. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether the function will report on extensions of a certificate, its extended properties, or both. |
| 2 | `pUsage` | `const void*` | `out` | `8/4B` | A pointer to a CERT_ENHKEY_USAGE structure ( CERT_ENHKEY_USAGE is an alternate typedef name for the CTL_USAGE structure) that receives the valid uses of the certificate. |
| 3 | `pcbUsage` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the structure pointed to by pUsage . When the function returns, the DWORD contains the size, in bytes, of the structure. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `ERROR_MORE_DATA`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbUsageVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetEnhancedKeyUsage(nullptr, 0U, nullptr, &pcbUsageVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetIntendedKeyUsage`

**Kind:** `Function` | **Ordinal:** `1092` | **RVA:** `0x54980` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetintendedkeyusage)

The CertGetIntendedKeyUsage function acquires the intended key usage bytes from a certificate. The intended key usage can be in either the szOID_KEY_USAGE ("2.5.29.15") or szOID_KEY_ATTRIBUTES ("2.5.29.2") extension.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!strcmp`, `crypt32!CryptDecodeObjectEx`, `ucrtbase!memmove`, `crypt32!PkiDefaultCryptFree`, `ucrtbase!memset`, `crypt32!CertFindExtension`, `ntdll!RtlSetLastWin32Error`, `crypt32!I_CertAllocAndDecodeObject`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (20 across corpus):** `biocredprov!<lambda_7592bb4096f89f3f5d2dfc2d8f834ebc>::operator(`, `certca!cpCertMatchFilter`, `certcli!cpCertMatchFilter`, `certenroll!cpCertMatchFilter`, `certenroll!Windows::Security::Cryptography::Certificates::CCert`, `certmgr!sub_18004AB90`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetIntendedKeyUsage(std::uint32_t dwCertEncodingType, const void* pCertInfo, std::uint8_t* pbKeyUsage, std::uint32_t cbKeyUsage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pCertInfo` | `const void*` | `in` | `8/4B` | A pointer to CERT_INFO structure of the specified certificate. |
| 2 | `pbKeyUsage` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the intended key usage. The following list shows currently defined values. |
| 3 | `cbKeyUsage` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the buffer pointed to by pbKeyUsage . Currently, the intended key usage occupies 1 or 2 bytes of data. |

- **Returns:** If the certificate does not have any intended key usage bytes, FALSE is returned and pbKeyUsage is zeroed.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertGetIntendedKeyUsage(0U, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetIssuerCertificateFromStore`

**Kind:** `Function` | **Ordinal:** `1093` | **RVA:** `0x87150` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetissuercertificatefromstore)

The CertGetIssuerCertificateFromStore function retrieves the certificate context from the certificate store for the first or next issuer of the specified subject certificate. The new Certificate Chain Verification Functions are recommended instead of the use of this function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertCompareCertificateName`, `crypt32!FindElementInStore`, `crypt32!VerifySubjectCert`, `crypt32!AutoResyncStore`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertFreeCertificateContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (11 across corpus):** `certenroll!CertEnroll::CX509SCEPEnrollment::s_FindCACert`, `cryptnet!FindIssuerCertInStores`, `inetcomm!GetParameters`, `provcore!GetChainDepth`, `rdpbase!CertHelper::FindIssuerCertificate`, `tpmcoreprovisioning!IsEkSignedByIntermediateInStore`
- **Signature:** `const void* CBNT_WINAPI CertGetIssuerCertificateFromStore(void* hCertStore, const void* pSubjectContext, const void* pPrevIssuerContext, std::uint32_t* pdwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle of a certificate store . |
| 1 | `pSubjectContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT structure that contains the subject information. This parameter can be obtained from any certificate store or can be created by the calling application using the CertCreateCertificateContext function. |
| 2 | `pPrevIssuerContext` | `const void*` | `in, opt` | `8/4B` | A pointer to a CERT_CONTEXT structure that contains the issuer information. An issuer can have multiple certificates, especially when a validity period is about to change. |
| 3 | `pdwFlags` | `std::uint32_t*` | `inout` | `8/4B` | The following flags enable verification checks on the returned certificate. They can be combined using a bitwise- OR operation to enable multiple verifications. |

- **Returns:** If the function succeeds, the return value is a pointer to a read-only issuer CERT_CONTEXT .
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `CRYPT_E_SELF_SIGNED`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwFlagsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetIssuerCertificateFromStore(nullptr, nullptr, nullptr, &pdwFlagsVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertGetNameStringA`

**Kind:** `Function` | **Ordinal:** `1094` | **RVA:** `0x9ABD0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetnamestringa)

The CertGetNameString function obtains the subject or issuer name from a certificate CERT_CONTEXT structure and converts it to a null -terminated character string.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertGetNameStringW`, `crypt32!PkiNonzeroAlloc`, `crypt32!ConvertUnicodeStringToAscii`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `wlidcli!CertGetSubjectName`, `wlidsvc!CertGetSubjectName`
- **Signature:** `std::uint32_t CBNT_WINAPI CertGetNameStringA(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, char* pszNameString, std::uint32_t cchNameString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT certificate context that includes a subject and issuer name to be converted. |
| 1 | `dwType` | `std::uint32_t` | `in` | `4/4B` | DWORD indicating how the name is to be found and how the output is to be formatted. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the type of processing needed. |
| 3 | `pvTypePara` | `void*` | `in` | `8/4B` | A pointer to either a DWORD containing the dwStrType or an object identifier (OID) specifying the name attribute. The type pointed to is determined by the value of dwType . |
| 4 | `pszNameString` | `char*` | `out` | `8/4B` | A pointer to an allocated buffer to receive the returned string. If pszNameString is not NULL and cchNameString is not zero, pszNameString is a null -terminated string. |
| 5 | `cchNameString` | `std::uint32_t` | `in` | `4/4B` | Size, in characters, allocated for the returned string. The size must include the terminating NULL character. |

- **Returns:** Returns the number of characters converted, including the terminating zero character.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszNameStringBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetNameStringA(nullptr, 0U, 0U, nullptr, pszNameStringBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertGetNameStringW`

**Kind:** `Function` | **Ordinal:** `1095` | **RVA:** `0x2CD20` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetnamestringw)

The CertGetNameString function obtains the subject or issuer name from a certificate CERT_CONTEXT structure and converts it to a null -terminated character string.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `pvTypePara & 0x10000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`, `crypt32!PkiDefaultCryptFree`, `crypt32!PutStrW`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertNameInfoToStrW`, `crypt32!AllocAndGetAltDirNameInfo`, `crypt32!CertGetCertificateContextProperty`, `crypt32!PkiZeroAlloc`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (185 across corpus):** `accountsrt!sub_180035528`, `activesyncprovider!sub_1800A7C88`, `apds!sub_180004398`, `appidapi!AipCertGetNameString`, `appidsvc!sub_18000A29C`, `appxdeploymentserver!sub_1802089C0`
- **Signature:** `std::uint32_t CBNT_WINAPI CertGetNameStringW(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, wchar_t* pszNameString, std::uint32_t cchNameString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT certificate context that includes a subject and issuer name to be converted. |
| 1 | `dwType` | `std::uint32_t` | `in` | `4/4B` | DWORD indicating how the name is to be found and how the output is to be formatted. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the type of processing needed. |
| 3 | `pvTypePara` | `void*` | `in` | `8/4B` | A pointer to either a DWORD containing the dwStrType or an object identifier (OID) specifying the name attribute. The type pointed to is determined by the value of dwType . |
| 4 | `pszNameString` | `wchar_t*` | `out` | `8/4B` | A pointer to an allocated buffer to receive the returned string. If pszNameString is not NULL and cchNameString is not zero, pszNameString is a null -terminated string. |
| 5 | `cchNameString` | `std::uint32_t` | `in` | `4/4B` | Size, in characters, allocated for the returned string. The size must include the terminating NULL character. |

- **Returns:** Returns the number of characters converted, including the terminating zero character.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t pszNameStringBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetNameStringW(nullptr, 0U, 0U, nullptr, pszNameStringBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertGetPublicKeyLength`

**Kind:** `Function` | **Ordinal:** `1096` | **RVA:** `0x39800` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetpublickeylength)

The CertGetPublicKeyLength function acquires the bit length of public/private keys from a public key BLOB .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptFindOIDInfo`, `crypt32!I_CryptGetDefaultCryptProv`, `crypt32!GetDllProcAddr`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`, `cryptsp!CryptImportKey`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `cryptsp!CryptGetKeyParam`, `cryptsp!CryptDestroyKey`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (22 across corpus):** `certenroll!CertEnroll::CX509PublicKey::p_Initialize`, `certenroll!CertEnroll::CX509PrivateKey::s_CreateFromCertificate`, `certmgr!sub_18004ACE0`, `cloudap!_EncryptWithSCard`, `crypt32!CertDiagPrvWalkX509Objects`, `crypt32!CertDiagPrvXmlFormatChainElementElement`
- **Signature:** `std::uint32_t CBNT_WINAPI CertGetPublicKeyLength(std::uint32_t dwCertEncodingType, const void* pPublicKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pPublicKey` | `const void*` | `in` | `8/4B` | A pointer to the public key BLOB containing the keys for which the length is being retrieved. |

- **Returns:** Returns the length of the public/private keys in bits. If unable to determine the key's length, returns zero. Call GetLastError to see the reason for any failures.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_ASN1_LARGE`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertGetPublicKeyLength(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertGetServerOcspResponseContext`

**Kind:** `Function` | **Ordinal:** `1097` | **RVA:** `0xCCD80` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetserverocspresponsecontext)

The CertGetServerOcspResponseContext function retrieves a non-blocking, time valid online certificate status protocol (OCSP) response context for the specified handle.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlEnterCriticalSection`, `kernelbase!GetSystemTimeAsFileTime`, `crypt32!I_CryptSubtractFileTimes`, `kernelbase!GetLastError`, `crypt32!CertAddRefServerOcspResponseContext`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `localkdcsvc!KdcGetKdcCertificate`, `schannel!CSsl3TlsServerContext::GenerateClientHelloResponse`, `schannel!CTls13ServerContext::GenerateClientHelloResponse`
- **Signature:** `const void* CBNT_WINAPI CertGetServerOcspResponseContext(void* hServerOcspResponse, std::uint32_t dwFlags, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServerOcspResponse` | `void*` | `in` | `8/4B` | The OCSP server response handle for which to retrieve a response context. This handle is returned by the CertOpenServerOcspResponse function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use and must be zero. |
| 2 | `pvReserved` | `void*` | `in` | `8/4B` | This parameter is reserved for future use and must be NULL . |

- **Returns:** If the function succeeds, it returns a pointer to a CERT_SERVER_OCSP_RESPONSE_CONTEXT structure.
- **Possible Error / Status Codes:** `CRYPT_E_REVOCATION_OFFLINE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertGetServerOcspResponseContext(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertGetStoreProperty`

**Kind:** `Function` | **Ordinal:** `1098` | **RVA:** `0x69130` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetstoreproperty)

The CertGetStoreProperty function retrieves a store property. In `crypt32.dll`, it accepts 4 parameter(s) (`hCertStore`, `dwPropId`, `pvData`, `pcbData`); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `i & 0x10000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `crypt32!GetCallerProperty`, `ntdll!RtlLeaveCriticalSection`, `crypt32!ReleaseStoreLink`, `crypt32!CertGetStoreProperty`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (11 across corpus):** `certmgr!sub_18005B6D0`, `crypt32!OpenPhysicalStoreCallback`, `crypt32!CertGetStoreProperty`, `cryptui!GetCertLocation`, `cryptui!GetStoreName`, `cryptui!EnumPhyCallback`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetStoreProperty(void* hCertStore, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of an open certificate store . |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Indicates one of a range of store properties. There is one predefined store property, CERT_STORE_LOCALIZED_NAME_PROP_ID, the localized name of the store. |
| 2 | `pvData` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the data as determined by dwPropId . For CERT_STORE_LOCALIZED_NAME_PROP_ID, this is the localized name of the store, and pvData points to a null-terminated Unicode wide-character string. |
| 3 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the pvData buffer. When the function returns, the DWORD value contains the number of bytes stored in the buffer. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t pcbDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetStoreProperty(nullptr, 0U, nullptr, &pcbDataVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertGetSubjectCertificateFromStore`

**Kind:** `Function` | **Ordinal:** `1099` | **RVA:** `0xF150` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetsubjectcertificatefromstore)

The CertGetSubjectCertificateFromStore function returns from a certificate store a subject certificate context uniquely identified by its issuer and serial number.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!AutoResyncStore`, `crypt32!FindElementInStore`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (23 across corpus):** `appxdeploymentextensions.onecore!Appx::Packaging::GetSignedMessageCertificateContext`, `appxdeploymentserver!sub_1800F5DFC`, `appxpackaging!Appx::Packaging::GetSignedMessageCertificateContext`, `appxsip!sub_180035878`, `certenroll!Windows::Security::Cryptography::Certificates::CVeri`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsA`
- **Signature:** `const void* CBNT_WINAPI CertGetSubjectCertificateFromStore(void* hCertStore, std::uint32_t dwCertEncodingType, const void* pCertId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | A handle of a certificate store . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding... |
| 2 | `pCertId` | `const void*` | `in` | `8/4B` | A pointer to a CERT_INFO structure. Only the Issuer and SerialNumber members are used. |

- **Returns:** If the function succeeds, the function returns a pointer to a read-only CERT_CONTEXT .
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertGetSubjectCertificateFromStore(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertGetValidUsages`

**Kind:** `Function` | **Ordinal:** `1100` | **RVA:** `0x815A0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certgetvalidusages)

The CertGetValidUsages function returns an array of usages that consist of the intersection of the valid usages for all certificates in an array of certificates.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `crypt32!CertGetEnhancedKeyUsage`, `kernelbase!GetLastError`, `crypt32!AllocAndCopyStr`, `crypt32!PkiDefaultCryptFree`, `crypt32!PkiAlloc`, `ntdll!RtlSetLastWin32Error`, `crypt32!OIDExistsInArray`, `crypt32!IntersectUsages`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `crypt32!EkuGetIntersectedUsageViaGetValidUsages`, `crypt32!IFC_IsEndCertValidForUsages`, `cryptui!IsValidUsage`, `cryptui!BuildChainEKUList`, `cryptuiwizard!sub_180004974`, `cryptuiwizard!sub_180005FC4`
- **Signature:** `std::int32_t CBNT_WINAPI CertGetValidUsages(std::uint32_t cCerts, void* rghCerts, std::int32_t* cNumOIDs, void* rghOIDs, std::uint32_t* pcbOIDs)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cCerts` | `std::uint32_t` | `in` | `4/4B` | The number of certificates in the array to be checked. |
| 1 | `rghCerts` | `void*` | `in` | `8/4B` | An array of certificates to be checked for valid usage. |
| 2 | `cNumOIDs` | `std::int32_t*` | `out` | `8/4B` | The number of valid usages found as the intersection of the valid usages of all certificates in the array. If all of the certificates are valid for all usages, cNumOIDs is set to negative one (–1). |
| 3 | `rghOIDs` | `void*` | `out` | `8/4B` | An array of the object identifiers (OIDs) of the valid usages that are shared by all of the certificates in the rghCerts array. |
| 4 | `pcbOIDs` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the rghOIDs array and the strings pointed to. When the function returns, the DWORD value contains the number of bytes needed for the array. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_NOT_FOUND`, `E_OUTOFMEMORY`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::int32_t cNumOIDsVal{};
std::uint32_t pcbOIDsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertGetValidUsages(0U, nullptr, &cNumOIDsVal, nullptr, &pcbOIDsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertIsRDNAttrsInCertificateName`

**Kind:** `Function` | **Ordinal:** `1101` | **RVA:** `0xB2BB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certisrdnattrsincertificatename)

The CertIsRDNAttrsInCertificateName function compares the attributes in the certificate name with the specified CERT_RDN to determine whether all attributes are included there. The comparison iterates through the CERT_RDN and looks for an attribute match in any of the CERT_RDN s of the certificate name.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!I_CertAllocAndDecodeObject`, `kernelbase!CompareStringW`, `kernelbase!CompareStringA`, `ucrtbase!memcmp`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `crypt32!CompareCertElement`, `crypt32!SelectCertBySubjectAttr`, `crypt32!SelectChainByIssuerAttr`, `xboxnetapisvc!Windows::Xbox::Networking::EnsureRDNIsSubset`
- **Signature:** `std::int32_t CBNT_WINAPI CertIsRDNAttrsInCertificateName(std::uint32_t dwCertEncodingType, std::uint32_t dwFlags, const void* pCertName, const void* pRDN)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CERT_UNICODE_IS_RDN_ATTRS_FLAG must be set if the pRDN was initialized with Unicode strings as in CryptEncodeObject with lpszStructType set to X509_UNICODE_NAME. |
| 2 | `pCertName` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_INTEGER_BLOB that contains the encoded subject or issuer name. |
| 3 | `pRDN` | `const void*` | `in` | `8/4B` | Array of CERT_RDN structures that contain the attributes to be found in the name. |

- **Returns:** If the function succeeds and all of the RDN values in the specified CERT_RDN are in the certificate name, the return value is nonzero ( TRUE ).
- **Possible Error / Status Codes:** `CRYPT_E_NO_MATCH`, `ERROR_FILE_NOT_FOUND`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertIsRDNAttrsInCertificateName(0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertIsStrongHashToSign`

**Kind:** `Function` | **Ordinal:** `1102` | **RVA:** `0xA2A10` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certisstronghashtosign)

Determines whether the specified hash algorithm and the public key in the signing certificate can be used to perform strong signing.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!I_CertCheckStrongSignature`
- **Callers (2 across corpus):** `wintrust!_CheckCryptoPolicy`, `wintrust!CryptCATAdminAcquireContext_Internal`
- **Signature:** `std::int32_t CBNT_WINAPI CertIsStrongHashToSign(const void* pStrongSignPara, const wchar_t* pwszCNGHashAlgid, const void* pSigningCert)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStrongSignPara` | `const void*` | `in` | `8/4B` | Pointer to a CERT_STRONG_SIGN_PARA structure that contains information about supported signing and hashing algorithms. |
| 1 | `pwszCNGHashAlgid` | `const wchar_t*` | `in` | `8/4B` | Pointer to a Unicode string that contains the name of the hashing algorithm. The following algorithms are supported: L"MD5" (BCRYPT_MD5_ALGORITHM) L"SHA1" (BCRYPT_SHA1_ALGORITHM) L"SHA256" (BCRYPT_SHA256_ALGORITHM) L"SHA256" (BCRYPT_SHA256_ALGORITHM)... |
| 2 | `pSigningCert` | `const void*` | `in, opt` | `8/4B` | Pointer to a CERT_CONTEXT structure that contains the signing certificate. The public key algorithm in the signing certificate is checked for strength. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError . This function has the following error codes.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `NTE_BAD_ALGID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertIsStrongHashToSign(nullptr, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertIsValidCRLForCertificate`

**Kind:** `Function` | **Ordinal:** `1103` | **RVA:** `0x967D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certisvalidcrlforcertificate)

The CertIsValidCRLForCertificate function checks a CRL to find out if it is a CRL that would include a specific certificate if that certificate were revoked. If the CRL has an issuing distribution point (IDP) extension, the function checks whether that IDP is valid for the certificate being checked.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!strcmp`, `crypt32!CertGetCertificateContextProperty`, `ucrtbase!memcmp`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `crypt32!CryptDecodeObjectEx`, `crypt32!CertFindExtension`, `crypt32!IsSameAltNameEntry`, `crypt32!I_CertAllocAndDecodeObject`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `cryptnet!CTVOCache::FindCacheEntry`, `cryptnet!GetTimeValidCrl`, `cryptnet!CTVOAgent::GetTimeValidObject`, `cryptnet!CTVOAgent::GetTimeValidObjectByUrl`, `cryptnet!ObjectContextIsValidForSubject`
- **Signature:** `std::int32_t CBNT_WINAPI CertIsValidCRLForCertificate(const void* pCert, const void* pCrl, std::uint32_t dwFlags, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCert` | `const void*` | `in` | `8/4B` | A pointer to a certificate context . |
| 1 | `pCrl` | `const void*` | `in` | `8/4B` | A pointer to a CRL. The function checks this CRL to determine whether it could contain the certificate context pointed to by pCert . The function does not look for the certificate in the CRL. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Currently not used and must be set to zero. |
| 3 | `pvReserved` | `void*` | `in` | `8/4B` | Currently not used and must be set to NULL . |

- **Returns:** The function returns TRUE if the CRL is a valid CRL to be searched for the specific certificate. It returns FALSE if the CRL is not a valid CRL for searching for the certificate.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertIsValidCRLForCertificate(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertIsWeakHash`

**Kind:** `Function` | **Ordinal:** `1104` | **RVA:** `0xDB00` | **CC:** `stdcall` | **x86 stack:** `24B`

Tests whether weak hash within the X.509 certificate store; delegates to `crypt32!CDefaultChainEngineMgr::GetDefaultCurrentUserEngine`, `crypt32!operator new`, `crypt32!CChainCallContext::CChainCallContext`, `kernelbase!CompareStringW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CDefaultChainEngineMgr::GetDefaultCurrentUserEngine`, `crypt32!operator new`, `crypt32!CChainCallContext::CChainCallContext`, `kernelbase!CompareStringW`, `crypt32!CallContextFreeCallObject`, `crypt32!CCertChainEngine::Release`, `crypt32!CCertChainEngine::CheckWeakHashConfig`, `ntdll!RtlSetLastWin32Error`, `crypt32!CDefaultChainEngineMgr::GetDefaultLocalMachineEngine`, `crypt32!ILS_ReadSZValueFromRegistry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `wintrust!_CatAdminCalcHashFromFileHandle`, `wintrust!IsWeakHashObjectIdentifier`, `wintrust!_IsWeakFileHash`
- **Signature:** `std::int32_t CBNT_WINAPI CertIsWeakHash(std::uint32_t dwHashUseType, const wchar_t* pwszCNGHashAlgid, std::uint32_t dwChainFlags, const void* pSignerChainContext, FILETIME* pTimeStamp, const wchar_t* pwszFileName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwHashUseType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hash use type. |
| 1 | `pwszCNGHashAlgid` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz cng hash algid. |
| 2 | `dwChainFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling chain flags behavior. |
| 3 | `pSignerChainContext` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying signer chain context input data. |
| 4 | `pTimeStamp` | `FILETIME*` | `in` | `8/4B` | Pointer (`FILETIME*`) referencing time stamp storage. |
| 5 | `pwszFileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz file name. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertIsWeakHash(0U, L"", 0U, nullptr, nullptr, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertNameToStrA`

**Kind:** `Function` | **Ordinal:** `1105` | **RVA:** `0x9AB30` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certnametostra)

The CertNameToStr function converts an encoded name in a CERT_NAME_BLOB structure to a null-terminated character string. The string representation follows the distinguished name specifications in RFC 1779 . The exceptions to this rule are listed in the Remarks section, below.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertNameToStrW`, `crypt32!PkiNonzeroAlloc`, `crypt32!ConvertUnicodeStringToAscii`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `crypt32!CompareNameStrA`, `daotpcredentialprovider!sub_180029E1C`, `inetcomm!CSMime::GetCertificateName`, `schannel!SslCrackCertificate`, `wininet!ConvertSecurityInfoIntoCertInfoStruct`
- **Signature:** `std::uint32_t CBNT_WINAPI CertNameToStrA(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, char* psz, std::uint32_t csz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encode the name. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 1 | `pName` | `const void*` | `in` | `8/4B` | A pointer to the CERT_NAME_BLOB structure to be converted. |
| 2 | `dwStrType` | `std::uint32_t` | `in` | `4/4B` | This parameter specifies the format of the output string. This parameter also specifies other options for the contents of the string. |
| 3 | `psz` | `char*` | `out` | `8/4B` | A pointer to a character buffer that receives the returned string. The size of this buffer is specified in the csz parameter. |
| 4 | `csz` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the psz buffer. The size must include the terminating null character. |

- **Returns:** Returns the number of characters converted, including the terminating null character. If psz is NULL or csz is zero, returns the required size of the destination string.
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertNameToStrA(0U, nullptr, 0U, pszBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertNameToStrW`

**Kind:** `Function` | **Ordinal:** `1106` | **RVA:** `0x34DA0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certnametostrw)

The CertNameToStr function converts an encoded name in a CERT_NAME_BLOB structure to a null-terminated character string. The string representation follows the distinguished name specifications in RFC 1779 . The exceptions to this rule are listed in the Remarks section, below.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwStrType & 0x10000`, `dwStrType & 0x200000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`, `crypt32!CertNameInfoToStrW`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (73 across corpus):** `aadcloudap!CertificateContext::GetStringField`, `appxdeploymentserver!sub_1803B38F8`, `appxpackaging!Appx::Packaging::GetDecodedSubjectName`, `appxpackaging!Appx::Packaging::Manifest::ManifestReaderBase::Valid`, `appxsip!sub_1800355CC`, `bfe!BfeConnectionSerializeCertBlobEventParam`
- **Signature:** `std::uint32_t CBNT_WINAPI CertNameToStrW(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, wchar_t* psz, std::uint32_t csz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encode the name. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 1 | `pName` | `const void*` | `in` | `8/4B` | A pointer to the CERT_NAME_BLOB structure to be converted. |
| 2 | `dwStrType` | `std::uint32_t` | `in` | `4/4B` | This parameter specifies the format of the output string. This parameter also specifies other options for the contents of the string. |
| 3 | `psz` | `wchar_t*` | `out` | `8/4B` | A pointer to a character buffer that receives the returned string. The size of this buffer is specified in the csz parameter. |
| 4 | `csz` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the psz buffer. The size must include the terminating null character. |

- **Returns:** Returns the number of characters converted, including the terminating null character. If psz is NULL or csz is zero, returns the required size of the destination string.
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t pszBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertNameToStrW(0U, nullptr, 0U, pszBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertOIDToAlgId`

**Kind:** `Function` | **Ordinal:** `1107` | **RVA:** `0x54860` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certoidtoalgid)

Use the CryptFindOIDInfo function instead of this function because ALG_ID identifiers are no longer supported in CNG.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptFindOIDInfo`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (6 across corpus):** `crypt32!CertFindSubjectInCTL`, `pwrshsip!SipCryptProvider::GetAlgId`, `wintrust!_CheckTrustedCodeHash`, `wintrust!I_VerifyTrust`, `wintrust!_UpdateSignatureStateFromFileHash`, `wshext!sub_180002360`
- **Signature:** `std::uint32_t CBNT_WINAPI CertOIDToAlgId(const char* pszObjId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszObjId` | `const char*` | `in` | `8/4B` | Pointer to the ASN.1 OID to be converted to an algorithm identifier. |

- **Returns:** Returns the ALG_ID that corresponds to the object identifier (OID) or zero if no ALG_ID corresponds to the OID.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertOIDToAlgId("");
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertOpenServerOcspResponse`

**Kind:** `Function` | **Ordinal:** `1108` | **RVA:** `0xA9140` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certopenserverocspresponse)

The CertOpenServerOcspResponse function opens a handle to an online certificate status protocol (OCSP) response associated with a server certificate chain.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `crypt32!InitSrvOcspRespPara`, `crypt32!PkiZeroAlloc`, `crypt32!Pki_InitializeCriticalSection`, `crypt32!FreeSrvOcspResp`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!memmove`, `kernel32!GetCurrentThread`, `kernelbase!OpenThreadToken`, `crypt32!_HasOcspAIAUrl`, `crypt32!AddSrvOcspResp`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `localkdcsvc!KdcMyStoreWaitHandler`, `schannel!CSslCredential::CreateCredential`
- **Signature:** `void* CBNT_WINAPI CertOpenServerOcspResponse(const void* pChainContext, std::uint32_t dwFlags, const void* pOpenPara)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pChainContext` | `const void*` | `in` | `8/4B` | The address of a CERT_CHAIN_CONTEXT structure that contains the certificate chain. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `pOpenPara` | `const void*` | `in` | `8/4B` | This parameter is not used and must be NULL . |

- **Returns:** Returns a handle to the OCSP response associated with a server certificate chain if successful; otherwise, NULL .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `CRYPT_E_NOT_IN_REVOCATION_DATABASE`, `ERROR_CANT_OPEN_ANONYMOUS`, `ERROR_NO_TOKEN`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_GEN_FAILURE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertOpenServerOcspResponse(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertOpenStore`

**Kind:** `Function` | **Ordinal:** `1109` | **RVA:** `0x3AD50` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certopenstore)

The CertOpenStore function opens a certificate store by using a specified store provider type. While this function can open a certificate store for most purposes, CertOpenSystemStore is recommended to open the most common certificate stores. CertOpenStore is required for more complex options and special cases.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x10`, `dwFlags & 0x1000`, `dwFlags & 0x100`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `crypt32!Pki_InitializeCriticalSection`, `crypt32!CertDiagOpenStoreStart`, `crypt32!GetDllProcAddr`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertCloseStore`, `kernelbase!CompareStringA`, `crypt32!FindShareStore`, `crypt32!CreateShareStore`, `crypt32!CertDiagOpenStoreEnd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (585 across corpus):** `aadauthhelper!CertificateUtil::FindAllCertificatesByOidValue`, `aadcloudap!CertificateUtil::FindAllCertificatesByOidValue`, `aadcloudap!CertificateStore::Open`, `aadtb!Windows::Internal::AAD::BrokerPlugin::UserCertsStati`
- **Signature:** `void* CBNT_WINAPI CertOpenStore(const char* storeProvider, std::uint32_t dwEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const void* pvPara)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `storeProvider` | `const char*` | `in` | `8/4B` | A pointer to a null-terminated ANSI string that contains the store provider type. |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the certificate encoding type and message encoding type . Encoding is used only when the dwSaveAs parameter of the CertSaveStore function contains CERT_STORE_SAVE_AS_PKCS7 . |
| 2 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle to a cryptographic provider. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | These values consist of high-word and low-word values combined by using a bitwise- OR operation. |
| 4 | `pvPara` | `const void*` | `in` | `8/4B` | A 32-bit value that can contain additional information for this function. The contents of this parameter depends on the value of the lpszStoreProvider and other parameters. |

- **Returns:** If the function succeeds, the function returns a handle to the certificate store .
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`, `E_UNEXPECTED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `CRYPT_E_PENDING_CLOSE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertOpenStore("", 0U, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertOpenSystemStoreA`

**Kind:** `Function` | **Ordinal:** `1110` | **RVA:** `0xA3CC0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certopensystemstorea)

The CertOpenSystemStore function is a simplified function that opens the most common system certificate store . To open certificate stores with more complex requirements, such as file-based or memory-based stores, use CertOpenStore .

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `kernelbase!CompareStringA`, `crypt32!CertOpenStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `crypt32!CertAddEncodedCertificateToSystemStoreA`, `wintrust!FindCertsByIssuer`, `wintrust!GetMyStoreList`
- **Signature:** `void* CBNT_WINAPI CertOpenSystemStoreA(std::uintptr_t hProv, const char* szSubsystemProtocol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to 0 . Windows Server 2003 and Windows XP: A handle of a cryptographic service provider (CSP). |
| 1 | `szSubsystemProtocol` | `const char*` | `in` | `8/4B` | A string that names a system store. If the system store name provided in this parameter is not the name of an existing system store, a new system store will be created and used. |

- **Returns:** If the function succeeds, the function returns a handle to the certificate store. If the function fails, it returns NULL . For extended error information, call GetLastError . Note Errors from the called function CertOpenStore are propagated to this function.
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertOpenSystemStoreA(0ULL, "");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertOpenSystemStoreW`

**Kind:** `Function` | **Ordinal:** `1111` | **RVA:** `0xA2100` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certopensystemstorew)

The CertOpenSystemStore function is a simplified function that opens the most common system certificate store . To open certificate stores with more complex requirements, such as file-based or memory-based stores, use CertOpenStore .

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `kernelbase!CompareStringW`, `crypt32!CertOpenStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (22 across corpus):** `biocredprov!NgcUtils::GetUserAndKeyNameFromCertHashInternal`, `certprop!CertPropHandleReaderActionInternal`, `combase!CSSL::DefaultCert`, `crypt32!CertAddEncodedCertificateToSystemStoreW`, `cryptoss!winstore_open`, `davclnt!sub_18000CCDC`
- **Signature:** `void* CBNT_WINAPI CertOpenSystemStoreW(std::uintptr_t hProv, const wchar_t* szSubsystemProtocol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to 0 . Windows Server 2003 and Windows XP: A handle of a cryptographic service provider (CSP). |
| 1 | `szSubsystemProtocol` | `const wchar_t*` | `in` | `8/4B` | A string that names a system store. If the system store name provided in this parameter is not the name of an existing system store, a new system store will be created and used. |

- **Returns:** If the function succeeds, the function returns a handle to the certificate store. If the function fails, it returns NULL . For extended error information, call GetLastError . Note Errors from the called function CertOpenStore are propagated to this function.
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`, `E_UNEXPECTED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `CRYPT_E_PENDING_CLOSE`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertOpenSystemStoreW(0ULL, L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CertRDNValueToStrA`

**Kind:** `Function` | **Ordinal:** `1112` | **RVA:** `0xCFFF0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certrdnvaluetostra)

The CertRDNValueToStr function converts a name in a CERT_RDN_VALUE_BLOB to a null -terminated character string.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertRDNValueToStrW`, `crypt32!PkiNonzeroAlloc`, `kernelbase!WideCharToMultiByte`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `msoert2!SzConvertRDNString`
- **Signature:** `std::uint32_t CBNT_WINAPI CertRDNValueToStrA(std::uint32_t dwValueType, const void* pValue, char* psz, std::uint32_t csz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwValueType` | `std::uint32_t` | `in` | `4/4B` | Indicates the kind of RDN value to be converted. This can be one of the following values: CERT_RDN_ANY_TYPE CERT_RDN_ENCODED_BLOB CERT_RDN_OCTET_STRING CERT_RDN_NUMERIC_STRING CERT_RDN_PRINTABLE_STRING CERT_RDN_TELETEX_STRING CERT_RDN_T61_STRING... |
| 1 | `pValue` | `const void*` | `in` | `8/4B` | A pointer to an CERT_RDN_VALUE_BLOB of a type appropriate for the dwValueType . |
| 2 | `psz` | `char*` | `out` | `8/4B` | A pointer to a buffer to receive the returned string. |
| 3 | `csz` | `std::uint32_t` | `in` | `4/4B` | Size, in characters, allocated for the returned string. The size must include the terminating NULL character. |

- **Returns:** Returns the number of characters converted, including the terminating NULL character. If psz is NULL or csz is zero, returns the required size of the destination string.
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
char pszBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertRDNValueToStrA(0U, nullptr, pszBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertRDNValueToStrW`

**Kind:** `Function` | **Ordinal:** `1113` | **RVA:** `0x79830` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certrdnvaluetostrw)

The CertRDNValueToStr function converts a name in a CERT_RDN_VALUE_BLOB to a null -terminated character string.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwValueType & 0x1000000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!Asn1ToWideChar`, `ucrtbase!memmove`, `crypt32!GetSurrogatePairCountFromUniversalString`
- **Callers (7 across corpus):** `certpoleng!GetCertName`, `crypt32!CertRDNValueToStrA`, `enterprisecsps!sub_18002A3B4`, `ikeext!IkeSubjectRDNMatch`, `lsasrv!GetCertName`, `microsoftaccountcloudap!sub_180012464`
- **Signature:** `std::uint32_t CBNT_WINAPI CertRDNValueToStrW(std::uint32_t dwValueType, const void* pValue, wchar_t* psz, std::uint32_t csz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwValueType` | `std::uint32_t` | `in` | `4/4B` | Indicates the kind of RDN value to be converted. This can be one of the following values: CERT_RDN_ANY_TYPE CERT_RDN_ENCODED_BLOB CERT_RDN_OCTET_STRING CERT_RDN_NUMERIC_STRING CERT_RDN_PRINTABLE_STRING CERT_RDN_TELETEX_STRING CERT_RDN_T61_STRING... |
| 1 | `pValue` | `const void*` | `in` | `8/4B` | A pointer to an CERT_RDN_VALUE_BLOB of a type appropriate for the dwValueType . |
| 2 | `psz` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer to receive the returned string. |
| 3 | `csz` | `std::uint32_t` | `in` | `4/4B` | Size, in characters, allocated for the returned string. The size must include the terminating NULL character. |

- **Returns:** Returns the number of characters converted, including the terminating NULL character. If psz is NULL or csz is zero, returns the required size of the destination string.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t pszBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCertRDNValueToStrW(0U, nullptr, pszBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CertRegisterPhysicalStore`

**Kind:** `Function` | **Ordinal:** `1114` | **RVA:** `0x91640` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certregisterphysicalstore)

The CertRegisterPhysicalStore function adds a physical store to a registry system store collection.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xD7FF`, `dwFlags & 0x800`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!IsSystemStoreLocationInRegistry`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `crypt32!_IsAppContainerCertStore`, `crypt32!ParseSystemStorePara`, `crypt32!HasBackslash`, `crypt32!ILS_EnableBackupRestorePrivileges`, `crypt32!OpenSystemRegPathKey`, `ucrtbase!_o__ltoa`, `kernelbase!RegSetValueExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `certenroll!AEMarkACRS`, `pautoenr!sub_180003D00`
- **Signature:** `std::int32_t CBNT_WINAPI CertRegisterPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName, const void* pStoreInfo, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvSystemStore` | `const void*` | `in` | `8/4B` | The system store collection to which the physical store is added. This parameter points either to a null -terminated Unicode string or to a CERT_SYSTEM_STORE_RELOCATE_PARA structure. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The high word of the dwFlags parameter specifies the location of the system store. |
| 2 | `pwszStoreName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a Unicode string that names the physical store to be added to the system store collection. To remove a physical store from the system store collection, call the CertUnregisterPhysicalStore function. |
| 3 | `pStoreInfo` | `const void*` | `in` | `8/4B` | A pointer to a CERT_PHYSICAL_STORE_INFO structure that provides basic information about the physical store. |
| 4 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be set to NULL . |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertRegisterPhysicalStore(nullptr, 0U, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertRegisterSystemStore`

**Kind:** `Function` | **Ordinal:** `1115` | **RVA:** `0xCFC10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certregistersystemstore)

The CertRegisterSystemStore function registers a system store. In `crypt32.dll`, it accepts 4 parameter(s) (`pvSystemStore`, `dwFlags`, `pStoreInfo`, `pvReserved`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xD7FF`, `dwFlags & 0x800`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!IsSystemStoreLocationInRegistry`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_EnableBackupRestorePrivileges`, `crypt32!OpenSystemStore`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `certpoleng!CProviderEntry::ReadInfoFromRegistry`
- **Signature:** `std::int32_t CBNT_WINAPI CertRegisterSystemStore(const void* pvSystemStore, std::uint32_t dwFlags, const void* pStoreInfo, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvSystemStore` | `const void*` | `in, opt` | `8/4B` | Identifies the system store to be registered. If CERT_SYSTEM_STORE_RELOCATE_FLAG is set in the dwFlags parameter, pvSystemStore points to a CERT_SYSTEM_STORE_RELOCATE_PARA structure. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The high word of the dwFlags parameter is used to specify the location of the system store. |
| 2 | `pStoreInfo` | `const void*` | `in` | `8/4B` | Reserved for future use and must be set to NULL . |
| 3 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be set to NULL . |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertRegisterSystemStore(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertRemoveEnhancedKeyUsageIdentifier`

**Kind:** `Function` | **Ordinal:** `1116` | **RVA:** `0xCB890` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certremoveenhancedkeyusageidentifier)

The CertRemoveEnhancedKeyUsageIdentifier function removes a usage identifier object identifier (OID) from the enhanced key usage (EKU) extended property of the certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!EkuGetUsage`, `ntdll!RtlSetLastWin32Error`, `crypt32!EkuSetProperty`, `crypt32!CertSetEnhancedKeyUsage`, `kernelbase!GetLastError`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `cryptdlg!I_DeleteCertificateFromOtherStore`
- **Signature:** `std::int32_t CBNT_WINAPI CertRemoveEnhancedKeyUsageIdentifier(const void* pCertContext, const char* pszUsageIdentifier)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT of the certificate for which the usage identifier OID is to be removed. |
| 1 | `pszUsageIdentifier` | `const char*` | `in` | `8/4B` | A pointer to the usage identifier OID to remove. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertRemoveEnhancedKeyUsageIdentifier(nullptr, "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertRemoveStoreFromCollection`

**Kind:** `Function` | **Ordinal:** `1117` | **RVA:** `0x40B00` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certremovestorefromcollection)

The CertRemoveStoreFromCollection function removes a sibling certificate store from a collection store.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!ReleaseStoreLink`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `crypt32!CCertChainEngine::ReleaseCrossCertDistPointEntry`, `crypt32!CCertChainEngine::Resync`, `crypt32!SSCtlOnRemovalFromCache`
- **Signature:** `void CBNT_WINAPI CertRemoveStoreFromCollection(void* hCollectionStore, void* hSiblingStore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCollectionStore` | `void*` | `in` | `8/4B` | A handle of the collection certificate store. |
| 1 | `hSiblingStore` | `void*` | `in` | `8/4B` | Handle of the sibling certificate store to be removed from the collection store. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCertRemoveStoreFromCollection(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CertResyncCertificateChainEngine`

**Kind:** `Function` | **Ordinal:** `1118` | **RVA:** `0xFAE90` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certresynccertificatechainengine)

Resyncs the certificate chain engine, which resynchronizes the stores the store's engine and updates the engine caches.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `crypt32!CallContextCreateCallObject`, `ntdll!RtlEnterCriticalSection`, `crypt32!CCertChainEngine::Resync`, `ntdll!RtlLeaveCriticalSection`, `crypt32!CallContextFreeCallObject`, `crypt32!CCertChainEngine::Release`, `crypt32!CDefaultChainEngineMgr::GetDefaultEngine`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI CertResyncCertificateChainEngine(void* hChainEngine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hChainEngine` | `void*` | `in, opt` | `8/4B` | The chain engine to resynchronize. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertResyncCertificateChainEngine(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertRetrieveLogoOrBiometricInfo`

**Kind:** `Function` | **Ordinal:** `1119` | **RVA:** `0xD10F0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certretrievelogoorbiometricinfo)

The CertRetrieveLogoOrBiometricInfo function performs a URL retrieval of logo or biometric information specified in either the szOID_LOGOTYPE_EXT or szOID_BIOMETRIC_EXT certificate extension.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!DecodeAndFindBiometricHashedUrl`, `crypt32!DecodeAndFindLogotypeHashedUrl`, `kernelbase!GetLastError`, `ntdll!RtlSetLastWin32Error`, `crypt32!CryptFindOIDInfo`, `crypt32!ChainRetrieveObjectByUrlW`, `crypt32!CryptHashCertificate2`, `crypt32!PkiNonzeroAlloc`, `ucrtbase!memcmp`, `crypt32!ChainGetCryptnetModule`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertRetrieveLogoOrBiometricInfo(const void* inputBuffer, const char* ansiText, std::uint32_t flags, std::uint32_t flags2, std::uint32_t flags3, void* context, void** outPointer, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | The address of a CERT_CONTEXT structure that contains the certificate. |
| 1 | `ansiText` | `const char*` | `in` | `8/4B` | The address of a null-terminated ANSI string that contains an object identifier (OID) string that identifies the type of information to retrieve. This parameter may also contain one of the following predefined values. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is not used and must be zero. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The maximum amount of time, in milliseconds, to wait for the retrieval. |
| 4 | `flags3` | `std::uint32_t` | `in` | `4/4B` | This parameter is not used and must be zero. |
| 5 | `context` | `void*` | `in` | `8/4B` | This parameter is not used and must be NULL . |
| 6 | `outPointer` | `void**` | `out` | `8/4B` | The address of a BYTE pointer that receives the logotype or biometric data. This memory must be freed when it is no longer needed by passing this pointer to the CryptMemFree function. |
| 7 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD variable that receives the number of bytes in the ppbData buffer. |
| 8 | `context2` | `void*` | `out` | `8/4B` | The address of a pointer to a null-terminated Unicode string that receives the Multipurpose Internet Mail Extensions (MIME) type of the data. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError . Possible error codes returned by the GetLastError function include, but are not limited to, the following.
- **Possible Error / Status Codes:** `CRYPT_E_HASH_VALUE`, `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `ERROR_INVALID_DATA`, `ERROR_NOT_SUPPORTED`, `NTE_BAD_ALGID`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `ERROR_PROC_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_MOD_NOT_FOUND`, `ERROR_DLL_INIT_FAILED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `STATUS_THREAD_WAS_SUSPENDED`, `STATUS_RXACT_STATE_CREATED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* outPointerOut = nullptr;
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertRetrieveLogoOrBiometricInfo(nullptr, "", 0U, 0U, 0U, nullptr, &outPointerOut, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSaveStore`

**Kind:** `Function` | **Ordinal:** `1120` | **RVA:** `0x98AF0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsavestore)

The CertSaveStore function saves the certificate store to a file or to a memory BLOB .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!SaveAsStore`, `ntdll!RtlSetLastWin32Error`, `crypt32!MkWStr`, `crypt32!CertSaveStore`, `crypt32!ICM_Free`, `crypt32!SaveAsPKCS12`, `kernelbase!CreateFileW`, `kernelbase!GetLastError`, `kernelbase!CloseHandle`, `crypt32!SaveAsPKCS7`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (28 across corpus):** `basecsp!CspWriteRootCertStore`, `cdp!shared::CertificateFactory::DeleteCertificate`, `cdp!shared::CertificateFactory::SaveCertificate`, `certenroll!CertEnroll::CX509SCEPEnrollment::Initialize`, `certenroll!CertEnroll::CX509AttributeArchiveKeyImpl::_GetEncryp`, `certpkicmdlet!sub_1800093A8`
- **Signature:** `std::int32_t CBNT_WINAPI CertSaveStore(void* hCertStore, std::uint32_t dwEncodingType, std::uint32_t dwSaveAs, std::uint32_t dwSaveTo, void* pvSaveToPara, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | The handle of the certificate store to be saved. |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the certificate encoding type and message encoding type . Encoding is used only when dwSaveAs contains CERT_STORE_SAVE_AS_PKCS7 . |
| 2 | `dwSaveAs` | `std::uint32_t` | `in` | `4/4B` | Specifies how to save the certificate store. This parameter can be one of the following values. |
| 3 | `dwSaveTo` | `std::uint32_t` | `in` | `4/4B` | Specifies where and how to save the certificate store. The contents of this parameter determines the format of the pvSaveToPara parameter. This parameter can be one of the following values. |
| 4 | `pvSaveToPara` | `void*` | `inout` | `8/4B` | A pointer that represents where the store should be saved to. The contents of this parameter depends on the value of the dwSaveTo parameter. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use and must be set to zero. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `CRYPT_E_FILE_ERROR`, `E_INVALIDARG`, `INVALID_HANDLE_VALUE`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSaveStore(nullptr, 0U, 0U, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSelectCertificateChains`

**Kind:** `Function` | **Ordinal:** `1121` | **RVA:** `0x85EA0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certselectcertificatechains)

The CertSelectCertificateChains function retrieves certificate chains based on specified selection criteria.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~35 decompiled lines.
- **Direct Callees:** `crypt32!I_CryptIsAppContainerToken`, `crypt32!I_CertSelectCertificateChains2`, `crypt32!_CertSelectAppContainerCertificateChains`
- **Callers (17 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CFind`, `certenroll!FindClientAuthCertificatesInMyStore`, `certpoleng!CProviderRegistrationCache::GetCertificates`, `certpoleng!CProviderRegistrationCache::GetHomeGroupTrustAnchors`, `certpoleng!CProviderRegistrationCache::GetTrustAnchors`
- **Signature:** `std::int32_t CBNT_WINAPI CertSelectCertificateChains(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, const void* inputBuffer3, void* context, std::uint32_t* outValue, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in, opt` | `8/4B` | A pointer to the GUID of the certificate selection scenario to use for this call. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags for controlling the certificate selection process. This parameter can be a combination of zero or more of the following flags: |
| 2 | `inputBuffer2` | `const void*` | `in, opt` | `8/4B` | A pointer to a CERT_SELECT_CHAIN_PARA structure to specify parameters for chain building. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the array pointed to by the rgpCriteria array. |
| 4 | `inputBuffer3` | `const void*` | `in, opt` | `8/4B` | A pointer to an array of CERT_SELECT_CRITERIA structures that define the selection criteria. If this parameter is set to NULL , the value of the cCriteria parameter must be zero. |
| 5 | `context` | `void*` | `in` | `8/4B` | The handle to a store from which to select the certificates. |
| 6 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD value to receive the number of elements in the array pointed to by the pprgpSelection parameter. |
| 7 | `outPointer` | `void**` | `out` | `8/4B` | A pointer to a pointer to a location to receive an array of CERT_CHAIN_CONTEXT structure. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns zero (FALSE).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCertSelectCertificateChains(nullptr, 0U, nullptr, 0U, nullptr, nullptr, &outValueVal, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSerializeCRLStoreElement`

**Kind:** `Function` | **Ordinal:** `1122` | **RVA:** `0xA0CB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certserializecrlstoreelement)

The CertSerializeCRLStoreElement function serializes an encoded certificate revocation list (CRL) context and the encoded representation of its properties. The result can be persisted to storage so that the CRL and properties can be retrieved at a later time.

- **Internal Behavior / Modes:** Straight-line execution (~17 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SerializeContextElement`
- **Callers (12 across corpus):** `certcredprovider!sub_1800051C0`, `certenroll!Windows::Security::Cryptography::Certificates::CCert`, `certenroll!CertEnroll::scSerializeCertContext`, `davclnt!sub_1800113A4`, `httpsdatasource!SetupDODownloader`, `lsasrv!LsapPersistMachineCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertSerializeCRLStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure being serialized. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 2 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the serialized output, including the encoded CRL, and possibly its properties. |
| 3 | `pcbElement` | `std::uint32_t*` | `inout` | `8/4B` | `std::uint32_t*` argument forwarded by `CertSerializeCRLStoreElement` directly into `SerializeContextElement` (slot 3) during CryptoAPI certificate or message processing. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertSerializeCRLStoreElement(nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSerializeCTLStoreElement`

**Kind:** `Function` | **Ordinal:** `1123` | **RVA:** `0xA0CB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certserializectlstoreelement)

The CertSerializeCTLStoreElement function serializes an encoded certificate trust list (CTL) context and the encoded representation of its properties. The result can be persisted to storage so that the CTL and properties can be retrieved later.

- **Internal Behavior / Modes:** Straight-line execution (~17 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SerializeContextElement`
- **Callers (12 across corpus):** `certcredprovider!sub_1800051C0`, `certenroll!Windows::Security::Cryptography::Certificates::CCert`, `certenroll!CertEnroll::scSerializeCertContext`, `davclnt!sub_1800113A4`, `httpsdatasource!SetupDODownloader`, `lsasrv!LsapPersistMachineCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertSerializeCTLStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure being serialized. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 2 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the serialized output, including the encoded CTL and, possibly, its properties. |
| 3 | `outValue` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the buffer that is pointed to by the pbElement parameter. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertSerializeCTLStoreElement(nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSerializeCertificateStoreElement`

**Kind:** `Function` | **Ordinal:** `1124` | **RVA:** `0xA0CB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certserializecertificatestoreelement)

The CertSerializeCertificateStoreElement function serializes a certificate context's encoded certificate and its encoded properties. The result can be persisted to storage so that the certificate and properties can be retrieved at a later time.

- **Internal Behavior / Modes:** Straight-line execution (~17 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SerializeContextElement`
- **Callers (12 across corpus):** `certcredprovider!sub_1800051C0`, `certenroll!Windows::Security::Cryptography::Certificates::CCert`, `certenroll!CertEnroll::scSerializeCertContext`, `davclnt!sub_1800113A4`, `httpsdatasource!SetupDODownloader`, `lsasrv!LsapPersistMachineCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CertSerializeCertificateStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT to be serialized. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 2 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the serialized output, including the encoded certificate and possibly its properties. |
| 3 | `cryptoValueOut` | `std::uint32_t*` | `inout` | `8/4B` | Read-write `std::uint32_t*` CryptoAPI certificate or message state updated in place by `CertSerializeCertificateStoreElement`. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertSerializeCertificateStoreElement(nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetCRLContextProperty`

**Kind:** `Function` | **Ordinal:** `1125` | **RVA:** `0x248A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetcrlcontextproperty)

The CertSetCRLContextProperty function sets an extended property for the specified certificate revocation list (CRL) context.

- **Internal Behavior / Modes:** Straight-line execution (~18 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SetProperty`
- **Callers (122 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CryptoHelper::SetCertificatePrivateKey`, `aadtb!CertificateWin32::SetPrivateKey`, `basecsp!CspBuildUserCertStore`, `certenroll!AEArchiveObsoleteCertificates`, `certenroll!AEUpdateRetryProperty`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetCRLContextProperty(const void* pCrlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCrlContext` | `const void*` | `in` | `8/4B` | A pointer to the CRL_CONTEXT structure. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to be set. The value of dwPropId determines the type and content of the pvData parameter. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CERT_STORE_NO_CRYPT_RELEASE_FLAG can be set for the CERT_KEY_PROV_HANDLE_PROP_ID or CERT_KEY_CONTEXT_PROP_ID dwPropId properties. |
| 3 | `pvData` | `const void*` | `in` | `8/4B` | A pointer to a data type that is determined by the value passed in dwPropId . Note For any dwPropId , setting pvData to NULL deletes the property. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetCRLContextProperty(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetCTLContextProperty`

**Kind:** `Function` | **Ordinal:** `1126` | **RVA:** `0x248A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetctlcontextproperty)

The CertSetCTLContextProperty function sets an extended property for the specified certificate trust list (CTL) context.

- **Internal Behavior / Modes:** Straight-line execution (~18 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SetProperty`
- **Callers (122 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CryptoHelper::SetCertificatePrivateKey`, `aadtb!CertificateWin32::SetPrivateKey`, `basecsp!CspBuildUserCertStore`, `certenroll!AEArchiveObsoleteCertificates`, `certenroll!AEUpdateRetryProperty`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetCTLContextProperty(const void* pCtlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCtlContext` | `const void*` | `in` | `8/4B` | A pointer to the CTL_CONTEXT structure. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to be set. The value of dwPropId determines the type and content of the pvData parameter. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CERT_STORE_NO_CRYPT_RELEASE_FLAG can be set for the CERT_KEY_PROV_HANDLE_PROP_ID or CERT_KEY_CONTEXT_PROP_ID dwPropId properties. |
| 3 | `pvData` | `const void*` | `in` | `8/4B` | A pointer to a data type that is determined by the value passed in dwPropId . Note For any dwPropId , setting pvData to NULL deletes the property. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetCTLContextProperty(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetCertificateContextPropertiesFromCTLEntry`

**Kind:** `Function` | **Ordinal:** `1127` | **RVA:** `0x232D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetcertificatecontextpropertiesfromctlentry)

The CertSetCertificateContextPropertiesFromCTLEntry function sets the properties on the certificate context by using the attributes in the specified certificate trust list (CTL) entry.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!SetProperty`, `ntdll!strncmp`, `ucrtbase!_o_strtoul`, `crypt32!Asn1UtilDecodeLength`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiNonzeroAlloc`, `ucrtbase!memmove`, `crypt32!DecodeKeyProvInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `crypt32!ChainGetAuthRootAutoUpdateStatus`, `crypt32!AddCertInCtlToStore`, `crypt32!SrvSyncAuthRootCertProperties`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetCertificateContextPropertiesFromCTLEntry(const void* pCertContext, const void* pCtlEntry, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT whose attributes are to be set. |
| 1 | `pCtlEntry` | `const void*` | `in` | `8/4B` | A pointer to the CTL_ENTRY structure used to set the attributes on the certificate. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A DWORD . This parameter can be set to CERT_SET_PROPERTY_IGNORE_PERSIST_ERROR_FLAG to ignore any persisted error flags. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetCertificateContextPropertiesFromCTLEntry(nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetCertificateContextProperty`

**Kind:** `Function` | **Ordinal:** `1128` | **RVA:** `0x248A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetcertificatecontextproperty)

The CertSetCertificateContextProperty function sets an extended property for a specified certificate context .

- **Internal Behavior / Modes:** Straight-line execution (~18 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!SetProperty`
- **Callers (122 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CryptoHelper::SetCertificatePrivateKey`, `aadtb!CertificateWin32::SetPrivateKey`, `basecsp!CspBuildUserCertStore`, `certenroll!AEArchiveObsoleteCertificates`, `certenroll!AEUpdateRetryProperty`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetCertificateContextProperty(const void* pCertContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT structure. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | The property to be set. The value of dwPropId determines the type and content of the pvData parameter. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CERT_STORE_NO_CRYPT_RELEASE_FLAG can be set for the CERT_KEY_PROV_HANDLE_PROP_ID or CERT_KEY_CONTEXT_PROP_ID dwPropId properties. |
| 3 | `pvData` | `const void*` | `in` | `8/4B` | A pointer to a data type determined by the value of dwPropId . Note For any dwPropId , setting pvData to NULL deletes the property. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, the function returns FALSE . For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetCertificateContextProperty(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetEnhancedKeyUsage`

**Kind:** `Function` | **Ordinal:** `1129` | **RVA:** `0xB1D10` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetenhancedkeyusage)

The CertSetEnhancedKeyUsage function sets the enhanced key usage (EKU) property for the certificate.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!EkuSetProperty`, `crypt32!EkuEncodeUsage`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `crypt32!CertAddEnhancedKeyUsageIdentifier`, `crypt32!CertRemoveEnhancedKeyUsageIdentifier`, `cryptui!ViewPageSetPropertiesGeneral`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetEnhancedKeyUsage(const void* pCertContext, const void* pUsage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCertContext` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT of the specified certificate. |
| 1 | `pUsage` | `const void*` | `in` | `8/4B` | Pointer to a CERT_ENHKEY_USAGE structure (equivalent to a CTL_USAGE structure) that contains an array of EKU object identifiers (OIDs) to be set as extended properties of the certificate. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetEnhancedKeyUsage(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertSetStoreProperty`

**Kind:** `Function` | **Ordinal:** `1130` | **RVA:** `0x48AF0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certsetstoreproperty)

The CertSetStoreProperty function sets a store property. In `crypt32.dll`, it accepts 4 parameter(s) (`hCertStore`, `dwPropId`, `dwFlags`, `pvData`); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `crypt32!SetCallerProperty`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `certcli!myOpenCertStores`, `crypt32!OpenFilenameStoreProvW`, `crypt32!SetLocalizedNameStoreProperty`
- **Signature:** `std::int32_t CBNT_WINAPI CertSetStoreProperty(void* hCertStore, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Handle for the certificate store . |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Indicates one of a range of store properties. Values for user-defined properties must be outside the current range of predefined context property values. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 3 | `pvData` | `const void*` | `in` | `8/4B` | The type definition for pvData depends on the dwPropId value. If dwPropId is CERT_STORE_LOCALIZED_NAME_PROP_ID, pvData points to a CRYPT_DATA_BLOB structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertSetStoreProperty(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertStrToNameA`

**Kind:** `Function` | **Ordinal:** `1131` | **RVA:** `0xD00D0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certstrtonamea)

The CertStrToName function converts a null-terminated X.500 string to an encoded certificate name.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!MkWStr`, `crypt32!CertStrToNameW`, `kernelbase!GetLastError`, `crypt32!PkiNonzeroAlloc`, `kernelbase!WideCharToMultiByte`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!ICM_Free`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `ikeext!CgaGetCgaCertSubject`
- **Signature:** `std::int32_t CBNT_WINAPI CertStrToNameA(std::uint32_t dwCertEncodingType, const char* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, const char** ppszError)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encode the string. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 1 | `pszX500` | `const char*` | `in` | `8/4B` | A pointer to the null-terminated X.500 string to be converted. The format of this string is specified by the dwStrType parameter. This string is expected to be formatted the same as the output from the CertNameToStr function. |
| 2 | `dwStrType` | `std::uint32_t` | `in` | `4/4B` | This parameter specifies the type of the string. This parameter also specifies other options for the contents of the string. |
| 3 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use and must be NULL . |
| 4 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the encoded structure. The size of this buffer is specified in the pcbEncoded parameter. |
| 5 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that, before calling the function, contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |
| 6 | `ppszError` | `const char**` | `out, opt` | `8/4B` | A pointer to a string pointer that receives additional error information about an input string that is not valid. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_PENDING`, `S_OK`, `E_INVALIDARG`, `E_UNEXPECTED`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertStrToNameA(0U, "", 0U, nullptr, nullptr, &pcbEncodedVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertStrToNameW`

**Kind:** `Function` | **Ordinal:** `1132` | **RVA:** `0x1B1D0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certstrtonamew)

The CertStrToName function converts a null-terminated X.500 string to an encoded certificate name.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwStrType & 0xFFFE0000`, `dwStrType & 0x40000`, `dwStrType & 0x80000`, `dwStrType & 0x40000000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `crypt32!PkiNonzeroAlloc`, `crypt32!X500KeyToOID`, `ucrtbase!strcmp`, `crypt32!UnicodeNameInfoEncode`, `crypt32!ChainIsWhiteSpace`, `crypt32!CryptEncodeObjectEx`, `crypt32!GetX500OID`, `crypt32!PkiRealloc`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (28 across corpus):** `appxdeploymentserver!sub_180207218`, `appxpackaging!Appx::Packaging::GetEncodedSubjectName`, `cdp!shared::CertificateFactory::GenerateNewSelfSignedCer`, `certcli!dsGetCAConfig`, `certenroll!myCertStrToName`
- **Signature:** `std::int32_t CBNT_WINAPI CertStrToNameW(std::uint32_t dwCertEncodingType, const wchar_t* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, const wchar_t** ppszError)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encode the string. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 1 | `pszX500` | `const wchar_t*` | `in` | `8/4B` | A pointer to the null-terminated X.500 string to be converted. The format of this string is specified by the dwStrType parameter. This string is expected to be formatted the same as the output from the CertNameToStr function. |
| 2 | `dwStrType` | `std::uint32_t` | `in` | `4/4B` | This parameter specifies the type of the string. This parameter also specifies other options for the contents of the string. |
| 3 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use and must be NULL . |
| 4 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the encoded structure. The size of this buffer is specified in the pcbEncoded parameter. |
| 5 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that, before calling the function, contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |
| 6 | `ppszError` | `const wchar_t**` | `out, opt` | `8/4B` | A pointer to a string pointer that receives additional error information about an input string that is not valid. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_PENDING`, `S_OK`, `E_INVALIDARG`, `E_UNEXPECTED`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertStrToNameW(0U, L"", 0U, nullptr, nullptr, &pcbEncodedVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertUnregisterPhysicalStore`

**Kind:** `Function` | **Ordinal:** `1133` | **RVA:** `0x922C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certunregisterphysicalstore)

The CertUnregisterPhysicalStore function removes a physical store from a specified system store collection. CertUnregisterPhysicalStore can also be used to delete the physical store.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xB7EF`, `dwFlags & 0x800`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!IsSystemStoreLocationInRegistry`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `crypt32!_IsAppContainerCertStore`, `crypt32!ILS_EnableBackupRestorePrivileges`, `crypt32!OpenPhysicalStores`, `crypt32!RecursiveDeleteSubKey`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_CloseRegistryKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!I_CertDllOpenPhysicalStoreProvW`
- **Signature:** `std::int32_t CBNT_WINAPI CertUnregisterPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvSystemStore` | `const void*` | `in` | `8/4B` | A pointer to an identifier of the system store collection from which the physical store is to be removed. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The high word of the dwFlags parameter specifies the location of the system store. |
| 2 | `pwszStoreName` | `const wchar_t*` | `in` | `8/4B` | Null-terminated Unicode string that contains the name of the physical store. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertUnregisterPhysicalStore(nullptr, 0U, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertUnregisterSystemStore`

**Kind:** `Function` | **Ordinal:** `1134` | **RVA:** `0xCFD10` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certunregistersystemstore)

The CertUnregisterSystemStore function unregisters a specified system store.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xB7EF`, `dwFlags & 0x800`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!IsSystemStoreLocationInRegistry`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `crypt32!ParseSystemStorePara`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_EnableBackupRestorePrivileges`, `crypt32!OpenSystemRegPathKey`, `crypt32!DeleteAllFromRegistry`, `kernelbase!RegCloseKey`, `crypt32!RecursiveDeleteSubKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!I_CertDllOpenSystemStoreProvW`
- **Signature:** `std::int32_t CBNT_WINAPI CertUnregisterSystemStore(const void* pvSystemStore, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvSystemStore` | `const void*` | `in` | `8/4B` | Identifies the system store to be unregistered. It points either to a null-terminated Unicode string or to a CERT_SYSTEM_STORE_RELOCATE_PARA structure. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The high word of the dwFlags parameter specifies the location of the system store. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertUnregisterSystemStore(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyCRLRevocation`

**Kind:** `Function` | **Ordinal:** `1135` | **RVA:** `0xCD430` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifycrlrevocation)

The CertVerifyCRLRevocation function check a certificate revocation list (CRL) to determine whether a subject's certificate has or has not been revoked. The new Certificate Chain Verification Functions are recommended instead of the use of this function.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 1 loop(s) across ~35 decompiled lines.
- **Direct Callees:** `crypt32!CertCompareIntegerBlob`
- **Callers (1 across corpus):** `crypt32!VerifySubjectCertRevocation`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyCRLRevocation(std::uint32_t dwCertEncodingType, const void* pCertId, std::uint32_t cCrlInfo, void* rgpCrlInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pCertId` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO structure of the certificate to be checked against the CRL. |
| 2 | `cCrlInfo` | `std::uint32_t` | `in` | `4/4B` | Number of CRL_INFO pointers in the rgpCrlInfo array. |
| 3 | `rgpCrlInfo` | `void*` | `in` | `8/4B` | Array of pointers to CRL_INFO structures. |

- **Returns:** Returns TRUE if the certificate is not on the CRL and therefore is valid. It returns FALSE if the certificate is on the list and therefore has been revoked and is not valid.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyCRLRevocation(0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyCRLTimeValidity`

**Kind:** `Function` | **Ordinal:** `1136` | **RVA:** `0xCD4C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifycrltimevalidity)

The CertVerifyCRLTimeValidity function verifies the time validity of a CRL.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetSystemTime`, `kernelbase!SystemTimeToFileTime`, `kernelbase!CompareFileTime`
- **Callers (1 across corpus):** `crypt32!VerifyCrl`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyCRLTimeValidity(FILETIME* pTimeToVerify, const void* pCrlInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pTimeToVerify` | `FILETIME*` | `in` | `8/4B` | A pointer to FILETIME structure containing the time to be used in the verification. If set to NULL , the current time is used. |
| 1 | `pCrlInfo` | `const void*` | `in` | `8/4B` | A pointer to a CRL_INFO structure containing the CRL for which the time is to be verified. |

- **Returns:** Returns a minus one (–1) if the comparison time is before the ThisUpdate member of the CRL_INFO pointed to by pCrlInfo . Returns a plus one (+1) if the comparison time is after the NextUpdate time. Returns zero for valid time for the CRL.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyCRLTimeValidity(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyCTLUsage`

**Kind:** `Function` | **Ordinal:** `1137` | **RVA:** `0xD1940` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifyctlusage)

The CertVerifyCTLUsage function verifies that a subject is trusted for a specified usage by finding a signed and time-valid certificate trust list (CTL) with the usage identifiers that contain the subject.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!VerifyOIDUsage`, `crypt32!VerifyDefaultUsage`, `crypt32!UpdateUsageError`, `crypt32!ZeroUsageStatus`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyCTLUsage(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pSubjectUsage, std::uint32_t dwFlags, const void* pVerifyUsagePara, const void* pVerifyUsageStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types can be added in the future. For either current encoding type, use X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 1 | `dwSubjectType` | `std::uint32_t` | `in` | `4/4B` | If the dwSubjectType parameter is set to CTL_CERT_SUBJECT_TYPE, pvSubject points to a CERT_CONTEXT structure. |
| 2 | `pvSubject` | `void*` | `in` | `8/4B` | Value used in conjunction with the dwSubjectType parameter. |
| 3 | `pSubjectUsage` | `const void*` | `in` | `8/4B` | A pointer to a CTL_USAGE structure used to specify the intended usage of the subject. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | If the CERT_VERIFY_INHIBIT_CTL_UPDATE_FLAG is not set, a CTL whose time is no longer valid in one of the stores specified by rghCtlStore in CTL_VERIFY_USAGE_PARA can be replaced. |
| 5 | `pVerifyUsagePara` | `const void*` | `in, opt` | `8/4B` | A pointer to a CTL_VERIFY_USAGE_PARA structure that specifies the stores to be searched to find the CTL and the stores that contain acceptable CTL signers. Setting the ListIdentifier member further limits the search. |
| 6 | `pVerifyUsageStatus` | `const void*` | `inout` | `8/4B` | A pointer to a CTL_VERIFY_USAGE_STATUS structure. The cbSize member of the structure must to be set to the size, in bytes, of the structure, and all other fields must be set to zero before CertVerifyCTLUsage is called. |

- **Returns:** If the subject is trusted for the specified usage, TRUE is returned. Otherwise, FALSE is returned. GetLastError can return one of the following error codes. The dwError member of the CTL_VERIFY_USAGE_PARA pointed to by pVerifyUsageStatus is set to the same error code.
- **Possible Error / Status Codes:** `CRYPT_E_NO_VERIFY_USAGE_DLL`, `CRYPT_E_NO_VERIFY_USAGE_CHECK`, `CRYPT_E_VERIFY_USAGE_OFFLINE`, `CRYPT_E_NOT_IN_CTL`, `CRYPT_E_NO_TRUSTED_SIGNER`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyCTLUsage(0U, 0U, nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyCertificateChainPolicy`

**Kind:** `Function` | **Ordinal:** `1138` | **RVA:** `0x28AB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifycertificatechainpolicy)

The CertVerifyCertificateChainPolicy function checks a certificate chain to verify its validity, including its compliance with any specified validity policy criteria.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!CertDiagPushEvent`, `crypt32!GetCertDiagPinRulesInfo`, `kernel32!TlsGetValue`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `kernelbase!GetLastError`, `crypt32!CertDiagCheckEvent`, `ucrtbase!memmove`, `crypt32!CertDiagXmlFormatVerifyCertificateChainPolicyApi`, `crypt32!CertDiagLogEvent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (183 across corpus):** `advapi32!AiVerifyTrustedPublisherPolicy`, `appraiser!Windows::Compat::Appraiser::Utilities::VerifySignatu`, `appxdeploymentserver!sub_1800E3D4C`, `appxdeploymentserver!sub_1803B4240`, `appxdeploymentserver!sub_1803B431C`, `appxdeploymentserver!sub_1803B49CC`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyCertificateChainPolicy(const char* pszPolicyOID, const void* pChainContext, const void* pPolicyPara, const void* pPolicyStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszPolicyOID` | `const char*` | `in` | `8/4B` | Current predefined verify chain policy structures are listed in the following table. |
| 1 | `pChainContext` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_CONTEXT structure that contains a chain to be verified. |
| 2 | `pPolicyPara` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CHAIN_POLICY_PARA structure that provides the policy verification criteria for the chain. |
| 3 | `pPolicyStatus` | `const void*` | `inout` | `8/4B` | A pointer to a CERT_CHAIN_POLICY_STATUS structure where status information on the chain is returned. OID-specific extra status can be returned in the pvExtraPolicyStatus member of this structure. |

- **Returns:** The return value indicates whether the function was able to check for the policy, it does not indicate whether the policy check failed or passed.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_FILE_NOT_FOUND`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyCertificateChainPolicy("", nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyRevocation`

**Kind:** `Function` | **Ordinal:** `1139` | **RVA:** `0x27500` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifyrevocation)

The CertVerifyRevocation function checks the revocation status of the certificates contained in the rgpvContext array.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!memmove`, `kernelbase!GetSystemTimeAsFileTime`, `crypt32!CertDiagPushEvent`, `crypt32!VerifyDefaultRevocation`, `crypt32!CertDiagVerifyRevocationEnd`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (10 across corpus):** `appvpublishing!sub_180043DC4`, `appvreporting!sub_18003FD9C`, `certmgr!sub_18008F124`, `crypt32!CChainPathObject::CalculateRevocationStatus`, `crypt32!RetrieveSrvOcspRespEle`, `crypt32!_CreateCertSslOcspRespEntry`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyRevocation(std::uint32_t dwEncodingType, std::uint32_t dwRevType, std::uint32_t cContext, void** rgpvContext, std::uint32_t dwFlags, const void* pRevPara, const void* pRevStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 1 | `dwRevType` | `std::uint32_t` | `in` | `4/4B` | Indicates the type of the context structure passed in rgpvContext . Currently only CERT_CONTEXT_REVOCATION_TYPE, the revocation of certificates, is defined. |
| 2 | `cContext` | `std::uint32_t` | `in` | `4/4B` | Count of elements in the rgpvContext array. |
| 3 | `rgpvContext` | `void**` | `in` | `8/4B` | When the dwRevType is CERT_CONTEXT_REVOCATION_TYPE, rgpvContext is an array of pointers to CERT_CONTEXT structures. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates any special processing needs. This parameter can be one of the following flags. |
| 5 | `pRevPara` | `const void*` | `in, opt` | `8/4B` | Optionally set to assist in finding the issuer. For details, see the CERT_REVOCATION_PARA structure. |
| 6 | `pRevStatus` | `const void*` | `inout` | `8/4B` | Only the cbSize member of the CERT_REVOCATION_STATUS pointed to by pRevStatus needs to be set before CertVerifyRevocation is called. |

- **Returns:** If the function successfully checks all of the contexts and none were revoked, the function returns TRUE .
- **Possible Error / Status Codes:** `CRYPT_E_NO_REVOCATION_CHECK`, `CRYPT_E_NO_REVOCATION_DLL`, `CRYPT_E_NOT_IN_REVOCATION_DATABASE`, `CRYPT_E_REVOCATION_OFFLINE`, `CRYPT_E_REVOKED`, `ERROR_SUCCESS`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* rgpvContextOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyRevocation(0U, 0U, 0U, &rgpvContextOut, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifySubjectCertificateContext`

**Kind:** `Function` | **Ordinal:** `1140` | **RVA:** `0x87100` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifysubjectcertificatecontext)

The CertVerifySubjectCertificateContext function performs the enabled verification checks on a certificate by checking the validity of the certificate's issuer. The new Certificate Chain Verification Functions are recommended instead of this function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!VerifySubjectCert`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (26 across corpus):** `biocredprov!<lambda_7592bb4096f89f3f5d2dfc2d8f834ebc>::operator(`, `certenroll!myIsCertSelfSigned`, `certenroll!CertEnroll::CCertificationAuthority::p_GetTypeFromHC`, `certenroll!CertEnroll::CCertificationAuthority::p_TryContactCAD`, `certenroll!CertEnroll::CX509SCEPEnrollment::s_VerifyCertAgainst`, `dcntel!NgcPinManagement::ValidateAadCert`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifySubjectCertificateContext(const void* pSubject, const void* pIssuer, std::uint32_t* pdwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubject` | `const void*` | `in` | `8/4B` | A pointer to a CERT_CONTEXT structure containing the subject's certificate. |
| 1 | `pIssuer` | `const void*` | `in, opt` | `8/4B` | A pointer to a CERT_CONTEXT containing the issuer's certificate. When checking just CERT_STORE_TIME_VALIDITY_FLAG, pIssuer can be NULL . |
| 2 | `pdwFlags` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value contain verification check flags. The following flags can be set to enable verification checks on the subject certificate. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwFlagsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifySubjectCertificateContext(nullptr, nullptr, &pdwFlagsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyTimeValidity`

**Kind:** `Function` | **Ordinal:** `1141` | **RVA:** `0x87450` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifytimevalidity)

The CertVerifyTimeValidity function verifies the time validity of a certificate.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!CompareFileTime`, `kernelbase!GetSystemTime`, `kernelbase!SystemTimeToFileTime`
- **Callers (42 across corpus):** `aadcloudap!CertificateContext::TimeIsValid`, `appvpublishing!sub_180043DC4`, `appvreporting!sub_18003FD9C`, `certmgr!sub_18008D998`, `certmgr!sub_18008F4C0`, `certmgr!sub_18008F570`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyTimeValidity(FILETIME* pTimeToVerify, const void* pCertInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pTimeToVerify` | `FILETIME*` | `in` | `8/4B` | A pointer to a FILETIME structure containing the comparison time. If NULL , the current time is used. |
| 1 | `pCertInfo` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO structure of the certificate for which the time is being verified. |

- **Returns:** Returns a minus one if the comparison time is before the NotBefore member of the CERT_INFO structure. Returns a plus one if the comparison time is after the NotAfter member. Returns zero for valid time for the certificate.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyTimeValidity(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CertVerifyValidityNesting`

**Kind:** `Function` | **Ordinal:** `1142` | **RVA:** `0xAB440` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-certverifyvaliditynesting)

The CertVerifyValidityNesting function verifies that a subject certificate's time validity nests correctly across its issuer's time validity.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `kernelbase!CompareFileTime`
- **Callers (1 across corpus):** `wintrust!_SetConfidenceOnIssuer`
- **Signature:** `std::int32_t CBNT_WINAPI CertVerifyValidityNesting(const void* pSubjectInfo, const void* pIssuerInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO structure of the subject certificate. |
| 1 | `pIssuerInfo` | `const void*` | `in` | `8/4B` | A pointer to the CERT_INFO structure of the issuer certificate. |

- **Returns:** Returns TRUE if the NotBefore time of the subject's certificate is after the NotBefore time of the issuer's certificate and the NotAfter time of the subject's certificate is not after the NotAfter time of the issuer's certificate. Otherwise, returns FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCertVerifyValidityNesting(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptAcquireCertificatePrivateKey`

**Kind:** `Function` | **Ordinal:** `1143` | **RVA:** `0x524B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptacquirecertificateprivatekey)

The CryptAcquireCertificatePrivateKey function obtains the private key for a certificate.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xC0`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!GetCacheElement`, `ntdll!RtlEnterCriticalSection`, `crypt32!GetCacheKeyContext`, `ntdll!RtlLeaveCriticalSection`, `crypt32!AllocAndGetProperty`, `crypt32!AcquireKeyContext`, `crypt32!CryptDiagAcquireCertificatePrivateKey`, `crypt32!PkiDefaultCryptFree`, `crypt32!FindPropElement`, `crypt32!SetProperty`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (95 across corpus):** `aadcloudap!P2PCertificatesHelper::AclCertificateForNetworkServi`, `aadcloudap!CryptoHelper::GetSignerCertificateInfo`, `aadcloudap!CryptoHelper::SignDataWithCert`, `aadcloudap!CryptoHelper::TestCertificatePrivateKey`, `aadtb!PrivateKeyCertificate::Open`, `certcli!CPrivateKeyVerify::p_AcquireContext`
- **Signature:** `std::int32_t CBNT_WINAPI CryptAcquireCertificatePrivateKey(const void* pCert, std::uint32_t dwFlags, void* pvParameters, std::uintptr_t* phCryptProvOrNCryptKey, std::uint32_t* pdwKeySpec, std::int32_t* pfCallerFreeProvOrNCryptKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCert` | `const void*` | `in` | `8/4B` | The address of a CERT_CONTEXT structure that contains the certificate context for which a private key will be obtained. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values. |
| 2 | `pvParameters` | `void*` | `in, opt` | `8/4B` | If the CRYPT_ACQUIRE_WINDOW_HANDLE_FLAG is set, then this is the address of an HWND . |
| 3 | `phCryptProvOrNCryptKey` | `std::uintptr_t*` | `out` | `8/4B` | The address of an HCRYPTPROV_OR_NCRYPT_KEY_HANDLE variable that receives the handle of either the CryptoAPI provider or the CNG key. |
| 4 | `pdwKeySpec` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD variable that receives additional information about the key. This can be one of the following values. |
| 5 | `pfCallerFreeProvOrNCryptKey` | `std::int32_t*` | `out` | `8/4B` | The address of a BOOL variable that receives a value that indicates whether the caller must free the handle returned in the phCryptProvOrNCryptKey variable. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ). For extended error information, call GetLastError . One possible error code is the following.
- **Possible Error / Status Codes:** `NTE_BAD_PUBLIC_KEY`, `NTE_SILENT_CONTEXT`, `E_INVALIDARG`, `ERROR_CANCELLED`, `NTE_BAD_PROV_TYPE`, `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uintptr_t phCryptProvOrNCryptKeyVal{};
std::uint32_t pdwKeySpecVal{};
std::int32_t pfCallerFreeProvOrNCryptKeyVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptAcquireCertificatePrivateKey(nullptr, 0U, nullptr, &phCryptProvOrNCryptKeyVal, &pdwKeySpecVal, &pfCallerFreeProvOrNCryptKeyVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptBinaryToStringA`

**Kind:** `Function` | **Ordinal:** `1144` | **RVA:** `0x61430` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptbinarytostringa)

The CryptBinaryToString function converts an array of bytes into a formatted string.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40000000`, `dwFlags & 0x80000000`, `dwFlags & 0x10000000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!Base64EncodeA`, `crypt32!StringCchCopyA`, `crypt32!HexEncode`, `ntdll!RtlSetLastWin32Error`, `crypt32!BinaryEncode`, `crypt32!CryptHashCertificate`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (37 across corpus):** `certca!myCryptBinaryToStringA`, `certenrollui!CFileOpenSave::SaveData`, `crypt32!CryptBinaryToStringW`, `cryptoss!ExtractCtLogList`, `cryptui!GetFileContentFromCert`, `cryptuiwizard!sub_18001138C`
- **Signature:** `std::int32_t CBNT_WINAPI CryptBinaryToStringA(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, char* pszString, std::uint32_t* pcchString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbBinary` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the array of bytes to be converted into a string. |
| 1 | `cbBinary` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pbBinary array. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Specifies the format of the resulting formatted string. This parameter can be one of the following values. In addition to the values above, one or more of the following values can be specified to modify the behavior of the function. |
| 3 | `pszString` | `char*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the converted string. To calculate the number of characters that must be allocated to hold the returned string, set this parameter to NULL . |
| 4 | `pcchString` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in TCHAR s, of the pszString buffer. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszStringBuf[64]{};
std::uint32_t pcchStringVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptBinaryToStringA(nullptr, 0U, 0U, pszStringBuf, &pcchStringVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptBinaryToStringW`

**Kind:** `Function` | **Ordinal:** `1145` | **RVA:** `0x612E0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptbinarytostringw)

The CryptBinaryToString function converts an array of bytes into a formatted string.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x3FFFFFFF`; Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `crypt32!CryptBinaryToStringA`, `kernelbase!LocalAlloc`, `kernelbase!GetACP`, `kernelbase!MultiByteToWideChar`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (205 across corpus):** `aadauthhelper!CertificateUtil::FindExtensionStrValueByOid`, `aadcloudap!BinaryToString`, `aadcloudap!CertificateUtil::FindExtensionStrValueByOid`, `aadwamextension!CertificateUtil::FindExtensionStrValueByOid`, `apmon!NCoreLibrary::GetSecurePrinterCertificateHash`, `apmon!Ncd::NUtil::GetStringFromBLOB`
- **Signature:** `std::int32_t CBNT_WINAPI CryptBinaryToStringW(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, wchar_t* pszString, std::uint32_t* pcchString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbBinary` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the array of bytes to be converted into a string. |
| 1 | `cbBinary` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pbBinary array. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Specifies the format of the resulting formatted string. This parameter can be one of the following values. In addition to the values above, one or more of the following values can be specified to modify the behavior of the function. |
| 3 | `pszString` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the converted string. To calculate the number of characters that must be allocated to hold the returned string, set this parameter to NULL . |
| 4 | `pcchString` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in TCHAR s, of the pszString buffer. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
wchar_t pszStringBuf[64]{};
std::uint32_t pcchStringVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptBinaryToStringW(nullptr, 0U, 0U, pszStringBuf, &pcchStringVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptCloseAsyncHandle`

**Kind:** `Function` | **Ordinal:** `1146` | **RVA:** `0xD22A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `CryptoAPI cryptographic` constant-return stub for `close async handle` in `crypt32.dll` (accepts `1` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptCloseAsyncHandle(void* hAsync)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsync` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing async storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptCloseAsyncHandle(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptCreateAsyncHandle`

**Kind:** `Function` | **Ordinal:** `1147` | **RVA:** `0xD22D0` | **CC:** `stdcall` | **x86 stack:** `8B`

Creates async handle within the CryptoAPI cryptographic; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptCreateAsyncHandle(std::uint32_t dwFlags, void* phAsync)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `phAsync` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving ph async on output. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptCreateAsyncHandle(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptCreateKeyIdentifierFromCSP`

**Kind:** `Function` | **Ordinal:** `1148` | **RVA:** `0xD0A90` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptcreatekeyidentifierfromcsp)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~40 decompiled lines.
- **Direct Callees:** `crypt32!CryptCreatePublicKeyInfo`, `crypt32!CryptHashPublicKeyInfo`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptCreateKeyIdentifierFromCSP(std::uint32_t dwCertEncodingType, const char* pszPubKeyOID, const void* pPubKeyStruc, std::uint32_t cbPubKeyStruc, std::uint32_t dwFlags, void* pvReserved, std::uint8_t* pbHash, std::uint32_t* pcbHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pszPubKeyOID` | `const char*` | `in` | `8/4B` | A pointer to the public key object identifier (OID). A value that is not NULL overrides the default OID obtained from the aiKeyAlg member of the structure pointed to by pPubKeyStruc . To use the default OID, set pszPubKeyOID to NULL . |
| 2 | `pPubKeyStruc` | `const void*` | `in` | `8/4B` | A pointer to a PUBLICKEYSTRUC structure. In the default case, the aiKeyAlg member of the structure pointed to by pPubKeyStruc is used to find the public key OID. When the value of pszPubKeyOID is not NULL , it overrides the default. |
| 3 | `cbPubKeyStruc` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the PUBLICKEYSTRUC . |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 5 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 6 | `pbHash` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the hash of the public key and the key identifier. To get the size of this information for memory allocation purposes, set this parameter to NULL . For more information, see Retrieving Data of Unknown Length . |
| 7 | `pcbHash` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbHash parameter. When the function returns, the DWORD contains the number of bytes stored in the buffer. Using SHA1 hashing, the length of the required buffer is twenty. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `CRYPT_E_BAD_ENCODE`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptCreateKeyIdentifierFromCSP(0U, "", nullptr, 0U, 0U, nullptr, nullptr, &pcbHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptDecodeMessage`

**Kind:** `Function` | **Ordinal:** `1149` | **RVA:** `0xD35C0` | **CC:** `stdcall` | **x86 stack:** `52B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptdecodemessage)

The CryptDecodeMessage function decodes, decrypts, and verifies a cryptographic message.

- **Internal Behavior / Modes:** Straight-line execution (~36 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!DecodeMsg`
- **Signature:** `std::int32_t CBNT_WINAPI CryptDecodeMessage(std::uint32_t flags, const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags2, const std::uint8_t* inputData, std::uint32_t flags3, std::uint32_t flags4, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputData, std::uint32_t* outValue3, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Indicates the message type. Message types can be combined with the bitwise- OR operator. |
| 1 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_DECRYPT_MESSAGE_PARA structure that contains decryption parameters. |
| 2 | `inputBuffer2` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_VERIFY_MESSAGE_PARA structure that contains verification parameters. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Indicates which signer, among the possible many signers of a message, is to be verified. |
| 4 | `inputData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded BLOB that is to be decoded. |
| 5 | `flags3` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encoded BLOB. |
| 6 | `flags4` | `std::uint32_t` | `in` | `4/4B` | Only applicable when processing nested cryptographic messages. When processing an outer cryptographic message, it must be set to zero. |
| 7 | `outValue` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD that specifies the message type returned. This parameter can be one of the following message types: CMSG_DATA CMSG_SIGNED CMSG_ENVELOPED CMSG_SIGNED_AND_ENVELOPED CMSG_HASHED |
| 8 | `outValue2` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD that specifies the type of an inner message. The message type codes used for pdwMsgType are used here, also. If there is no cryptographic nesting, CMSG_DATA is returned. |
| 9 | `outputData` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer to receive the decoded message. This parameter can be NULL if the decoded message is not required or to set the size of the decoded message for memory allocation purposes. |
| 10 | `outValue3` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a variable that specifies the size, in bytes, of the buffer pointed to by the pbDecoded parameter. |
| 11 | `context` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to a CERT_CONTEXT structure with a certificate that corresponds to the private exchange key needed to decode the message. This parameter is only set for message types CMSG_ENVELOPED and CMSG_SIGNED_AND_ENVELOPED. |
| 12 | `context2` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to a CERT_CONTEXT structure of the certificate context of the signer. This parameter is only set for message types CMSG_SIGNED and CMSG_SIGNED_AND_ENVELOPED. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptDecodeMessage(0U, nullptr, nullptr, 0U, nullptr, 0U, 0U, &outValueVal, &outValue2Val, nullptr, &outValue3Val, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptDecodeObject`

**Kind:** `Function` | **Ordinal:** `1150` | **RVA:** `0x36260` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptdecodeobject)

The CryptDecodeObject function decodes a structure of the type indicated by the lpszStructType parameter. The use of CryptDecodeObjectEx is recommended as an API that performs the same function with significant performance improvements.

- **Internal Behavior / Modes:** Straight-line execution (~22 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (136 across corpus):** `certcli!myGetNameIdExtension`, `certenc!CCertEncodeDateArray::Decode`, `certenc!CCertEncodeLongArray::Decode`, `certenroll!AEValidRAPolicyWithProperty`, `certenroll!CertEnroll::CX509CertificateRevocationList::get_CAVe`, `certenroll!CertEnroll::CX509CertificateRevocationListEntry::get`
- **Signature:** `std::int32_t CBNT_WINAPI CryptDecodeObject(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, void* pvStructInfo, std::uint32_t* pcbStructInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding... |
| 1 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an OID defining the structure type. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies the integer identifier for the type of the specified structure. |
| 2 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded structure to be decoded. |
| 3 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | Number of bytes pointed to by pbEncoded . |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The following flags are defined. They can be combined with a bitwise- OR operation. |
| 5 | `pvStructInfo` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the decoded structure. When the buffer that is specified is not large enough to receive the decoded structure, the function sets the ERROR_MORE_DATA code and stores the required buffer size, in bytes, in the variable pointed... |
| 6 | `pcbStructInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value specifying the size, in bytes, of the buffer pointed to by the pvStructInfo parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbStructInfoVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptDecodeObject(0U, "", nullptr, 0U, 0U, nullptr, &pcbStructInfoVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptDecodeObjectEx`

**Kind:** `Function` | **Ordinal:** `1151` | **RVA:** `0x36320` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptdecodeobjectex)

The CryptDecodeObjectEx function decodes a structure of the type indicated by the lpszStructType parameter. CryptDecodeObjectEx offers a significant performance improvement over CryptDecodeObject by supporting memory allocation with the CRYPT_DECODE_ALLOC_FLAG value.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x8000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Event / Wait`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `kernelbase!GetLastError`, `crypt32!ReleaseDll`, `ucrtbase!_o_atol`, `kernelbase!CompareStringA`, `crypt32!AddRefDll`, `crypt32!LoadRegFunc`, `crypt32!GetRegOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (300 across corpus):** `aadauthhelper!CertificateUtil::FindExtensionGuidValueByOid`, `aadauthhelper!CertificateUtil::FindExtensionStrValueByOid`, `aadcloudap!CertificateUtil::FindExtensionGuidValueByOid`, `aadcloudap!CertificateUtil::FindExtensionStrValueByOid`, `aadcloudap!P2PCertificatesHelper::GetGroupsSIDsFromCert`, `aadwamextension!CertificateUtil::FindExtensionGuidValueByOid`
- **Signature:** `std::int32_t CBNT_WINAPI CryptDecodeObjectEx(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pDecodePara, void* pvStructInfo, std::uint32_t* pcbStructInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding... |
| 1 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an object identifier (OID) that defines the structure type. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies the integer identifier for the type of the specified structure. |
| 2 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the data to be decoded. The structure must be of the type specified by lpszStructType . |
| 3 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The number of bytes pointed to by pbEncoded . This is the number of bytes to be decoded. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one or more of the following flags. The flags can be combined by using a bitwise- OR operation. |
| 5 | `pDecodePara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_DECODE_PARA structure that contains decoding paragraph information. |
| 6 | `pvStructInfo` | `void*` | `out` | `8/4B` | If the dwFlags CRYPT_ENCODE_ALLOC_FLAG is set, pvStructInfo is not a pointer to a buffer but is the address of a pointer to the buffer. |
| 7 | `pcbStructInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in bytes, of the buffer pointed to by the pvStructInfo parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbStructInfoVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptDecodeObjectEx(0U, "", nullptr, 0U, 0U, nullptr, nullptr, &pcbStructInfoVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptDecryptAndVerifyMessageSignature`

**Kind:** `Function` | **Ordinal:** `1152` | **RVA:** `0xD3660` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptdecryptandverifymessagesignature)

The CryptDecryptAndVerifyMessageSignature function decrypts a message and verifies its signature.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!DecodeMsg`, `crypt32!PkiAlloc`, `crypt32!CertFreeCertificateContext`, `crypt32!PkiDefaultCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI CryptDecryptAndVerifyMessageSignature(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_DECRYPT_MESSAGE_PARA structure that contains decryption parameters. |
| 1 | `inputBuffer2` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_VERIFY_MESSAGE_PARA structure that contains verification parameters. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Identifies a particular signer of the message. A message can be signed by more than one signer and this function can be called multiple times changing this parameter to check for several signers. |
| 3 | `inputData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the signed, encoded, and encrypted message to be decrypted and verified. |
| 4 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encrypted message. |
| 5 | `outputData` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer to receive the decrypted message. This parameter can be NULL if the decrypted message is not required or to set the size of the decrypted message for memory allocation purposes. |
| 6 | `outValue` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbDecrypted parameter. |
| 7 | `context` | `void*` | `out, opt` | `8/4B` | A pointer to a CERT_CONTEXT structure of the certificate that corresponds to the private exchange key needed to decrypt the message. |
| 8 | `context2` | `void*` | `out, opt` | `8/4B` | A pointer to a CERT_CONTEXT structure of the certificate of the signer. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptDecryptAndVerifyMessageSignature(nullptr, nullptr, 0U, nullptr, 0U, nullptr, &outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptDecryptMessage`

**Kind:** `Function` | **Ordinal:** `1153` | **RVA:** `0xB6B50` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptdecryptmessage)

The CryptDecryptMessage function decodes and decrypts a message. In `crypt32.dll`, it accepts 6 parameter(s) (`pDecryptPara`, `pbEncryptedBlob`, `cbEncryptedBlob`, `pbDecrypted` (+2 more)); delegates to `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!DecodeMsg`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!DecodeMsg`
- **Callers (5 across corpus):** `certenroll!myCryptDecryptMessage`, `enterprisecsps!sub_1801C075C`, `ncryptprov!KspImportPKCS7Blob`, `qmgr!VerifyCertificateAccess`, `remoteremediationcsp!DecryptUsingCertStore`
- **Signature:** `std::int32_t CBNT_WINAPI CryptDecryptMessage(const void* pDecryptPara, const std::uint8_t* pbEncryptedBlob, std::uint32_t cbEncryptedBlob, std::uint8_t* pbDecrypted, std::uint32_t* pcbDecrypted, void* ppXchgCert)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDecryptPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_DECRYPT_MESSAGE_PARA structure that contains decryption parameters. |
| 1 | `pbEncryptedBlob` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the encoded and encrypted message to be decrypted. |
| 2 | `cbEncryptedBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encoded and encrypted message. |
| 3 | `pbDecrypted` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the decrypted message. To set the size of this information for memory allocation purposes, this parameter can be NULL . |
| 4 | `pcbDecrypted` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbDecrypted parameter. |
| 5 | `ppXchgCert` | `void*` | `out, opt` | `8/4B` | A pointer to a CERT_CONTEXT structure of a certificate that corresponds to the private exchange key needed to decrypt the message. To indicate that the function should not return the certificate context used to decrypt, set this parameter to NULL . |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_UNEXPECTED_MSG_TYPE`, `NTE_BAD_ALGID`, `CRYPT_E_NO_DECRYPT_CERT`
```cpp
std::uint32_t pcbDecryptedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptDecryptMessage(nullptr, nullptr, 0U, nullptr, &pcbDecryptedVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEncodeObject`

**Kind:** `Function` | **Ordinal:** `1154` | **RVA:** `0x1A690` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencodeobject)

The CryptEncodeObject function encodes a structure of the type indicated by the value of the lpszStructType parameter. The use of CryptEncodeObjectEx is recommended as an API that performs the same function with significant performance improvements.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptEncodeObjectEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (62 across corpus):** `aadcloudap!CheckVsmBindingKeys`, `aadcloudap!CryptoHelper::ConstructCSR`, `aadtb!CertificateRequest::CertificateRequest`, `appidsvc!sub_180009E2C`, `appidsvc!sub_18000A3A8`, `appxsip!sub_1800178A8`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEncodeObject(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding... |
| 1 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an OID defining the structure type. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies the integer identifier for the type of the specified structure. |
| 2 | `pvStructInfo` | `const void*` | `in` | `8/4B` | A pointer to the structure to be encoded. The structure must be of a type specified by lpszStructType . |
| 3 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the encoded structure. When the buffer that is specified is not large enough to receive the decoded structure, the function sets the ERROR_MORE_DATA code and stores the required buffer size, in bytes, in the variable pointed... |
| 4 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptEncodeObject(0U, "", nullptr, nullptr, &pcbEncodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEncodeObjectEx`

**Kind:** `Function` | **Ordinal:** `1155` | **RVA:** `0x1A6C0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencodeobjectex)

The CryptEncodeObjectEx function encodes a structure of the type indicated by the value of the lpszStructType parameter. This function offers a significant performance improvement over CryptEncodeObject by supporting memory allocation with the CRYPT_ENCODE_ALLOC_FLAG value.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x8000`, `dwFlags & 0xFFFF7FFF`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!CryptGetOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`, `crypt32!CryptFreeOIDFunctionAddress`, `crypt32!PkiGetEncodeAllocFunction`, `crypt32!PkiGetEncodeFreeFunction`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (134 across corpus):** `certca!myEncodeObject`, `certcli!myEncodeObject`, `certenc!ceEncodeObject`, `certenc!ceVerifyAltNameString`, `certenroll!CertEnroll::CX509SignatureInformation::GetSignatureA`, `certenroll!myEncodeObject`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEncodeObjectEx(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint32_t dwFlags, const void* pEncodePara, void* pvEncoded, std::uint32_t* pcbEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type and message encoding type to use to encode the object. This parameter can be a combination of one or more of the following values. |
| 1 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an object identifier (OID) that defines the structure type. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies an integer identifier for the type of the specified structure. |
| 2 | `pvStructInfo` | `const void*` | `in` | `8/4B` | A pointer to the structure to be encoded. The structure must be of the type specified by lpszStructType . |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Specifies options for the encoding. This parameter can be zero or a combination of one or more of the following values. |
| 4 | `pEncodePara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ENCODE_PARA structure that contains encoding information. This parameter can be NULL . |
| 5 | `pvEncoded` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the encoded structure. The size of this buffer is specified in the pcbEncoded parameter. |
| 6 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in bytes, of the buffer pointed to by the pvEncoded parameter. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptEncodeObjectEx(0U, "", nullptr, 0U, nullptr, nullptr, &pcbEncodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEncryptMessage`

**Kind:** `Function` | **Ordinal:** `1156` | **RVA:** `0xB6C10` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencryptmessage)

The CryptEncryptMessage function encrypts and encodes a message. In `crypt32.dll`, it accepts 7 parameter(s) (`inputBuffer`, `flags`, `context`, `inputData` (+3 more)); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!CryptFindOIDInfo`, `kernelbase!CompareStringW`, `crypt32!InitAuthEnvelopedMsgEncodeInfo`, `crypt32!InitEnvelopedMsgEncodeInfo`, `crypt32!EncodeMsg`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (9 across corpus):** `certenroll!CertEnroll::CX509AttributeArchiveKeyImpl::_GetEncryp`, `certenroll!myCryptEncryptMessage`, `crypt32!CryptSignAndEncryptMessage`, `crypttpmeksvc!_EncryptContent`, `crypttpmeksvc!_GetEkInfo`, `localkdcsvc!ScHelperEncryptMessage`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEncryptMessage(const void* inputBuffer, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ENCRYPT_MESSAGE_PARA structure that contains the encryption parameters. The CryptEncryptMessage function does not support the SHA2 OIDs, szOID_DH_SINGLE_PASS_STDDH_SHA256_KDF and szOID_DH_SINGLE_PASS_STDDH_SHA384_KDF . |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Number of elements in the rgpRecipientCert array. |
| 2 | `context` | `void*` | `in` | `8/4B` | Array of pointers to CERT_CONTEXT structures that contain the certificates of intended recipients of the message. |
| 3 | `inputData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the message that is to be encrypted. |
| 4 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the message that is to be encrypted. |
| 5 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to BLOB that contains a buffer that receives the encrypted and encoded message. To set the size of this information for memory allocation purposes, this parameter can be NULL . For more information, see Retrieving Data of Unknown Length . |
| 6 | `outValue` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbEncryptedBlob parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `STATUS_WORKING_SET_LIMIT_RANGE`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptEncryptMessage(nullptr, 0U, nullptr, nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEnumKeyIdentifierProperties`

**Kind:** `Function` | **Ordinal:** `1157` | **RVA:** `0xCB110` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptenumkeyidentifierproperties)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x20`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!I_CryptIsAppContainerToken`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_ReadKeyIdElement`, `crypt32!KeyIdElementCallback`, `crypt32!PkiDefaultCryptFree`, `crypt32!ILS_OpenAllKeyIdElements`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEnumKeyIdentifierProperties(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvArg, void* pfnEnum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pKeyIdentifier` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_HASH_BLOB structure that contains the key identifier. If pKeyIdentifier is NULL , the function enumerates all key identifiers. If pKeyIdentifier is not NULL , the callback function pfnEnum is only called for the specified key identifier. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Indicates the property identifier to be listed. If dwPropId is set to zero, this function calls the callback function with all the properties. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | By default, the list of key identifiers for the CurrentUser is searched. If CRYPT_KEYID_MACHINE_FLAG is set, the list of key identifiers of the LocalMachine (if pwszComputerName is NULL ) or of a remote computer (if pwszComputerName is not NULL ) is searched. |
| 3 | `pwszComputerName` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to the name of a remote computer to be searched. If CRYPT_KEYID_MACHINE_FLAG is set in dwFlags , the remote computer is searched for a list of key identifiers. |
| 4 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 5 | `pvArg` | `void*` | `in, opt` | `8/4B` | A pointer to data to be passed to the callback function. The type is a void that allows the application to declare, define, and initialize a structure or argument to hold any information. |
| 6 | `pfnEnum` | `void*` | `in` | `8/4B` | A pointer to an application-defined callback function that is executed for each key identifier entry that matches the input parameters. For details about the callback functions parameters, see CRYPT_ENUM_KEYID_PROP . |

- **Returns:** The CryptEnumKeyIdentifierProperties function repeatedly calls the CRYPT_ENUM_KEYID_PROP callback function until the last key identifier is enumerated or the callback function returns FALSE .
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptEnumKeyIdentifierProperties(nullptr, 0U, 0U, L"", nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEnumOIDFunction`

**Kind:** `Function` | **Ordinal:** `1158` | **RVA:** `0x2C040` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptenumoidfunction)

The CryptEnumOIDFunction function enumerates the registered object identifier (OID) functions.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `kernelbase!RegOpenKeyExA`, `ucrtbase!memset`, `kernelbase!RegCloseKey`, `kernelbase!RegEnumKeyExA`, `crypt32!GetRegValues`, `crypt32!PkiDefaultCryptFree`, `kernelbase!CompareStringA`, `ucrtbase!_o_atol`, `crypt32!EncodingTypeToRegName`, `ucrtbase!_o__ltoa`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (5 across corpus):** `crypt32!LoadRegFunc`, `crypt32!_QueryRegisteredIsMyFileType`, `crypt32!CertEnumSystemStoreLocation`, `crypt32!LoadFromRegistryAndResources`, `crypt32!LoadLocalizedNamesFromRegAndResources`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEnumOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDFunc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to match. Setting this parameter to CRYPT_MATCH_ANY_ENCODING_TYPE matches any encoding type. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of a function for which a case insensitive match search is performed. Setting this parameter to NULL results in a match being found for any function name. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | If the high-order word of pszOID is nonzero, pszOID specifies the object identifier for which a case insensitive match search is performed. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 4 | `pvArg` | `void*` | `in` | `8/4B` | A pointer to arguments to be passed through to the CRYPT_ENUM_OID_FUNCTION callback function. |
| 5 | `pfnEnumOIDFunc` | `void*` | `in` | `8/4B` | A pointer to the callback function that is executed for each OID function that matches the input parameters. For details, see CRYPT_ENUM_OID_FUNCTION . |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptEnumOIDFunction(0U, "", "", 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptEnumOIDInfo`

**Kind:** `Function` | **Ordinal:** `1159` | **RVA:** `0xB6E10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptenumoidinfo)

The CryptEnumOIDInfo function enumerates predefined and registered object identifier (OID) CRYPT_OID_INFO structures.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!LoadFromRegistryAndResources`, `crypt32!EnumGroup`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!EnumDsGroup`
- **Callers (14 across corpus):** `certca!myGetOIDNameA`, `certenroll!myGetOIDNameA`, `certenroll!CertEnroll::CCspAlgorithms::s_AddAvailableAlgorithms`, `certenroll!CertEnroll::CObjectId::s_PreferCNGValid`, `certenrollui!CCertificateExtensions::DisplayEnhancedKeyUsage`, `certenrollui!myGetOIDNameA`
- **Signature:** `std::int32_t CBNT_WINAPI CryptEnumOIDInfo(std::uint32_t dwGroupId, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwGroupId` | `std::uint32_t` | `in` | `4/4B` | Indicates which OID groups to be matched. Setting dwGroupId to zero matches all groups. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. It must be zero. |
| 2 | `pvArg` | `void*` | `in` | `8/4B` | A pointer to arguments to be passed through to the callback function. |
| 3 | `pfnEnumOIDInfo` | `void*` | `in` | `8/4B` | A pointer to the callback function that is executed for each OID information entry enumerated. For information about the callback parameters, see CRYPT_ENUM_OID_INFO . |

- **Returns:** If the callback function completes the enumeration, this function returns TRUE . If the callback function has stopped the enumeration, this function returns FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptEnumOIDInfo(0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptExportPKCS8`

**Kind:** `Function` | **Ordinal:** `1160` | **RVA:** `0x100D10` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptexportpkcs8)

[The CryptExportPKCS8 function is no longer available for use as of Windows Server 2008 and Windows Vista.

- **Internal Behavior / Modes:** Straight-line execution (~22 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptExportPKCS8Ex`
- **Callers (1 across corpus):** `certenroll!myCopyKeysUsingPKCS8`
- **Signature:** `std::int32_t CBNT_WINAPI CryptExportPKCS8(std::uintptr_t hCryptProv, std::uint32_t dwKeySpec, char* pszPrivateKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, std::uint8_t* pbPrivateKeyBlob, std::uint32_t* pcbPrivateKeyBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | An HCRYPTPROV variable that contains the cryptographic service provider (CSP). This is a handle to the CSP obtained by calling CryptAcquireContext . |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | A DWORD variable that contains the key specification. The following dwKeySpec values are defined for the default provider. |
| 2 | `pszPrivateKeyObjId` | `char*` | `in` | `8/4B` | An LPSTR variable that contains the private key object identifier (OID). |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter should be zero if pbPrivateKeyBlob is NULL and 0x8000 otherwise. |
| 4 | `pvAuxInfo` | `void*` | `in, opt` | `8/4B` | This parameter must be set to NULL . |
| 5 | `pbPrivateKeyBlob` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to an array of BYTE structures to receive the private key to be exported. |
| 6 | `pcbPrivateKeyBlob` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that may contain, on input, the size, in bytes, of the memory allocation needed to contain the pbPrivateKeyBlob . |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `ERROR_UNSUPPORTED_TYPE`, `ERROR_MORE_DATA`
```cpp
char pszPrivateKeyObjIdBuf[64]{};
std::uint32_t pcbPrivateKeyBlobVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptExportPKCS8(0ULL, 0U, pszPrivateKeyObjIdBuf, 0U, nullptr, nullptr, &pcbPrivateKeyBlobVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptExportPublicKeyInfo`

**Kind:** `Function` | **Ordinal:** `1161` | **RVA:** `0x8DBC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptexportpublickeyinfo)

The CryptExportPublicKeyInfo function exports the public key information associated with the corresponding private key of the provider. For an updated version of this function, see CryptExportPublicKeyInfoEx .

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptExportPublicKeyInfoEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (17 across corpus):** `aadcloudap!CertificatePrivateKeyHelper::ExportPublicKeyInfo`, `aadtb!PrivateKey::ExportPublicKeyBlob`, `crypttpmeksvc!_ConvertPublicKeyBlob`, `crypttpmeksvc!_ConvertRsaPublicKeyBlob`, `crypttpmeksvc!_GetPublicKeyInfo`, `deviceregistration!sub_1800121F4`
- **Signature:** `std::int32_t CBNT_WINAPI CryptExportPublicKeyInfo(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t* pcbInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `std::uintptr_t` | `in` | `8/4B` | Handle of the cryptographic service provider (CSP) to use when exporting the public key information. |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | Identifies the private key to use from the container of the provider. It can be AT_KEYEXCHANGE or AT_SIGNATURE. This parameter is ignored if an NCRYPT_KEY_HANDLE is used in the hCryptProvOrNCryptKey parameter. |
| 2 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 3 | `pInfo` | `const void*` | `out` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure to receive the public key information to be exported. To set the size of this information for memory allocation purposes, this parameter can be NULL . For more information, see Retrieving Data of Unknown Length . |
| 4 | `pcbInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pInfo parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbInfoVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptExportPublicKeyInfo(0ULL, 0U, 0U, nullptr, &pcbInfoVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptExportPublicKeyInfoEx`

**Kind:** `Function` | **Ordinal:** `1162` | **RVA:** `0x8E160` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptexportpublickeyinfoex)

The CryptExportPublicKeyInfoEx function exports the public key information associated with the provider's corresponding private key . This function allows the application to specify the public key algorithm , overriding the default provided by the cryptographic service provider (CSP).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!NCryptIsKeyHandle`, `crypt32!I_CryptCNGExportPublicKeyInfoEx2`, `crypt32!ExportCspPublicKeyInfoEx`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (14 across corpus):** `certcli!myCryptExportPublicKeyInfo2`, `certenroll!myCryptExportPublicKeyInfo2`, `crypt32!CertCreateSelfSignCertificate`, `crypt32!CryptExportPublicKeyInfo`, `crypt32!GetPublicKeyInfo`, `crypt32!I_CertCompareCertAndProviderPublicKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptExportPublicKeyInfoEx(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `std::uintptr_t` | `in` | `8/4B` | A handle of the CSP to use when exporting the public key information. This handle must be an HCRYPTPROV handle that has been created by using the CryptAcquireContext function or an NCRYPT_KEY_HANDLE handle that has been created by using the NCryptOpenKey... |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | Identifies the private key to use from the provider's container. It can be AT_KEYEXCHANGE or AT_SIGNATURE. This parameter is ignored if an NCRYPT_KEY_HANDLE is used in the hCryptProvOrNCryptKey parameter. |
| 2 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 3 | `pszPublicKeyObjId` | `char*` | `in` | `8/4B` | Specifies the public key algorithm. Note pszPublicKeyObjId and dwCertEncodingType are used together to determine the installable CRYPT_OID_EXPORT_PUBLIC_KEY_INFO_FUNC to call. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A DWORD flag value that indicates how the public key information is exported. The flag value is passed directly to the CryptFindOIDInfo function when mapping the public key object identifier to the corresponding CNG public key algorithm Unicode string. |
| 5 | `pvAuxInfo` | `void*` | `in` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 6 | `pInfo` | `const void*` | `out` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure to receive the public key information to be exported. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 7 | `pcbInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pInfo parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszPublicKeyObjIdBuf[64]{};
std::uint32_t pcbInfoVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptExportPublicKeyInfoEx(0ULL, 0U, 0U, pszPublicKeyObjIdBuf, 0U, nullptr, nullptr, &pcbInfoVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptExportPublicKeyInfoFromBCryptKeyHandle`

**Kind:** `Function` | **Ordinal:** `1163` | **RVA:** `0x8CE70` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptexportpublickeyinfofrombcryptkeyhandle)

The CryptExportPublicKeyInfoFromBCryptKeyHandle function exports the public key information associated with a provider's corresponding private key .

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!I_CryptCNGExportPublicKeyInfoEx2`
- **Callers (7 across corpus):** `cloudap!GenerateKeyBindingKeyPair`, `cryptowinrt!Windows::Security::Cryptography::Core::ExportX509Pub`, `dpapisrv!ValidateRecoveryPrivateKey`, `edgehtml!CAsymmetricAlgorithm::ExportKeySPKI`, `mshtml!CAsymmetricAlgorithm::ExportKeySPKI`, `ncryptprov!VBSAttestationSerializePublicKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptExportPublicKeyInfoFromBCryptKeyHandle(void* hBCryptKey, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hBCryptKey` | `void*` | `in` | `8/4B` | The handle of the key from which to export the public key information. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. This value can be a bitwise combination of the currently defined encoding types: X509_ASN_ENCODING PKCS_7_ASN_ENCODING |
| 2 | `pszPublicKeyObjId` | `char*` | `in, opt` | `8/4B` | A pointer to the object identifier (OID) that identifies the installable function to use to export the key. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A DWORD value that indicates how the public key information is exported. |
| 4 | `pvAuxInfo` | `void*` | `in, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 5 | `pInfo` | `const void*` | `out, opt` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure to receive the public key information to be exported. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pInfo parameter. When the function returns, the DWORD contains the number of bytes stored in the buffer. |

- **Returns:** The function returns TRUE if it succeeds; otherwise, it returns FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
char pszPublicKeyObjIdBuf[64]{};
std::uint32_t pcbInfoVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(nullptr, 0U, pszPublicKeyObjIdBuf, 0U, nullptr, nullptr, &pcbInfoVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptFindCertificateKeyProvInfo`

**Kind:** `Function` | **Ordinal:** `1164` | **RVA:** `0xCD590` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfindcertificatekeyprovinfo)

The CryptFindCertificateKeyProvInfo function enumerates the cryptographic providers and their containers to find the private key that corresponds to the certificate's public key .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!HasValidKeyProvInfo`, `crypt32!CryptFindOIDInfo`, `crypt32!I_CryptCNGFindCertificateKeyProvInfo`, `kernelbase!GetLastError`, `crypt32!I_CryptCAPI1FindCertificateKeyProvInfo`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (6 across corpus):** `certmgr!sub_18002D7EC`, `certpkicmdlet!ImportPFXCertificate`, `crypt32!CertCreateSelfSignCertificate`, `cryptuiwizard!CryptUIWizImportInternal`, `xboxnetapisvc!CertKeyPair::OpenCertContextLegacyCryptKeyPair`, `xboxnetapisvc!CertKeyPair::OpenCertContextNCryptKeyPair`
- **Signature:** `std::int32_t CBNT_WINAPI CryptFindCertificateKeyProvInfo(const void* pCert, std::uint32_t dwFlags, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCert` | `const void*` | `in` | `8/4B` | A pointer to the CERT_CONTEXT structure of the certificate to use when exporting public key information. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or one of the following values. |
| 2 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |

- **Returns:** TRUE if the function finds a private key that corresponds to the certificate's public key within a searched container ; FALSE if the function fails to find a container or a private key within a container. GetLastError returns the following error:
- **Possible Error / Status Codes:** `NTE_NO_KEY`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptFindCertificateKeyProvInfo(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptFindLocalizedName`

**Kind:** `Function` | **Ordinal:** `1165` | **RVA:** `0xAAB70` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfindlocalizedname)

The CryptFindLocalizedName function finds the localized name for the specified name, such as the localize name of the "Root" system store. This function can be used before displaying any UI that included a name that might have a localized form.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!LoadLocalizedNamesFromRegAndResources`, `kernelbase!CompareStringW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `certmgr!sub_18005B6D0`, `certmgr!sub_1800AF574`, `crypt32!SetLocalizedNameStoreProperty`, `cryptui!EnumPhyCallback`, `cryptui!EnumSysCallback`
- **Signature:** `const wchar_t* CBNT_WINAPI CryptFindLocalizedName(const wchar_t* pwszCryptName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszCryptName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a specified name. An internal table is searched to compare a predefined localized name to the specified name. |

- **Returns:** If the specified name is found, a pointer to the localized name is returned. The returned pointer must not be freed. If the specified name is not found, NULL is returned.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptFindLocalizedName(L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptFindOIDInfo`

**Kind:** `Function` | **Ordinal:** `1166` | **RVA:** `0x35A30` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfindoidinfo)

The CryptFindOIDInfo function retrieves the first predefined or registered CRYPT_OID_INFO structure that matches a specified key type and key.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwGroupId & 0x40000000`, `dwGroupId & 0x80000000`; Acquires synchronization primitive(s): `EnterCriticalSection`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!LoadFromRegistryAndResources`, `crypt32!CompareOIDInfo`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!SearchGroup`, `crypt32!LoadDsGroup`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!CryptFindOIDInfo`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (202 across corpus):** `aadcloudap!WSTrustCertificateTokenRequest::CryptXMLSignInternal`, `appxdeploymentserver!sub_1803B4404`, `appxpackaging!Appx::Packaging::HashProvider::Create`, `appxsip!sub_180001E48`, `appxsip!sub_1800174A0`, `certca!CCertTypeInfo::GetProperty`
- **Signature:** `const void* CBNT_WINAPI CryptFindOIDInfo(std::uint32_t dwKeyType, void* pvKey, std::uint32_t dwGroupId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwKeyType` | `std::uint32_t` | `in` | `4/4B` | Specifies the key type to use when finding OID information. This parameter can be one of the following key types. |
| 1 | `pvKey` | `void*` | `in` | `8/4B` | The address of a buffer that contains additional search information. This parameter depends on the value of the dwKeyType parameter. For more information, see the table under dwKeyType . |
| 2 | `dwGroupId` | `std::uint32_t` | `in` | `4/4B` | The group identifier to use when finding OID information. Setting this parameter to zero searches all groups according to the dwKeyType parameter. |

- **Returns:** Returns a pointer to a constant structure of type CRYPT_OID_INFO . The returned pointer must not be freed. When the specified key and group is not found, NULL is returned.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptFindOIDInfo(0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptFormatObject`

**Kind:** `Function` | **Ordinal:** `1167` | **RVA:** `0x9E090` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptformatobject)

The CryptFormatObject function formats the encoded data and returns a Unicode string in the allocated buffer according to the certificate encoding type.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFormatStrType & 0x10`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (13 across corpus):** `certca!myCryptFormatObject`, `certenroll!myCryptFormatObject`, `certenrollui!myCryptFormatObject`, `crypt32!ChainFormatNameConstraintsAltNameEntryFixup`, `cryptdlg!ViewPageTrustCryptUI`, `crypttpmeksvc!_CryptFormatObject`
- **Signature:** `std::int32_t CBNT_WINAPI CryptFormatObject(std::uint32_t dwCertEncodingType, std::uint32_t dwFormatType, std::uint32_t dwFormatStrType, void* pFormatStruct, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, void* pbFormat, std::uint32_t* pcbFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Type of encoding used on the certificate. The currently defined certificate encoding type used is X509_ASN_ENCODING. |
| 1 | `dwFormatType` | `std::uint32_t` | `in` | `4/4B` | Format type values. Not used. Set to zero. |
| 2 | `dwFormatStrType` | `std::uint32_t` | `in` | `4/4B` | Structure format type values. This parameter can be zero, or you can specify one or more of the following flags by using the bitwise- OR operator to combine them. |
| 3 | `pFormatStruct` | `void*` | `in` | `8/4B` | A pointer to the format of the structure. Not used. Set to NULL . |
| 4 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an OID that defines the encoded data. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies the integer identifier for the type of the given structure. |
| 5 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded data to be formatted. If lpszStructType is one of the OIDs listed above, the pbEncoded is the encoded extension. |
| 6 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbEncoded structure. |
| 7 | `pbFormat` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the formatted string. When the buffer that is specified is not large enough to receive the decoded structure, the function sets ERROR_MORE_DATA and stores the required buffer size, in bytes, into the variable pointed to by... |
| 8 | `pcbFormat` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a variable that specifies the size, in bytes, of the buffer pointed to by the pbFormat parameter. |

- **Returns:** If the function succeeds, the return value is TRUE . If it does not succeed, the return value is FALSE . To retrieve extended error information, use the GetLastError function.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbFormatVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptFormatObject(0U, 0U, 0U, nullptr, "", nullptr, 0U, nullptr, &pcbFormatVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptFreeOIDFunctionAddress`

**Kind:** `Function` | **Ordinal:** `1168` | **RVA:** `0x3A650` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfreeoidfunctionaddress)

The CryptFreeOIDFunctionAddress function releases a handle returned by CryptGetOIDFunctionAddress or CryptGetDefaultOIDFunctionAddress by decrementing the reference count on the function handle. In some cases, the DLL file associated with the function is unloaded. For details, see Remarks.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Event / Wait`
- **Direct Callees:** `kernelbase!GetLastError`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`, `crypt32!DuplicateLibrary`, `crypt32!ILS_RegisterWaitForSingleObject`, `kernelbase!FreeLibrary`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (73 across corpus):** `certca!myGetHashAlgorithmOIDInfoFromSignatureAlgorithm`, `crypt32!CertDiagPrvXmlFormatIPAddressElement`, `crypt32!CertSslHandshakeUninitialize`, `crypt32!CloseStore`, `crypt32!CryptObjectLocatorRelease`, `crypt32!EnumPhysicalStore`
- **Signature:** `std::int32_t CBNT_WINAPI CryptFreeOIDFunctionAddress(void* hFuncAddr, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hFuncAddr` | `void*` | `in` | `8/4B` | Handle of the function previously obtained from a call to CryptGetOIDFunctionAddress or CryptGetDefaultOIDFunctionAddress . |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_PROC_NOT_FOUND`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptFreeOIDFunctionAddress(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetAsyncParam`

**Kind:** `Function` | **Ordinal:** `1169` | **RVA:** `0xD2300` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves async param within the CryptoAPI cryptographic; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetAsyncParam(void* hAsync, char* pszParamOid, void** ppvParam, void* ppfnFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsync` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing async storage. |
| 1 | `pszParamOid` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for param oid. |
| 2 | `ppvParam` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv param. |
| 3 | `ppfnFree` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving ppfn free on output. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszParamOidBuf[64]{};
void* ppvParamOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetAsyncParam(nullptr, pszParamOidBuf, &ppvParamOut, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetDefaultOIDDllList`

**Kind:** `Function` | **Ordinal:** `1170` | **RVA:** `0x96090` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetdefaultoiddlllist)

The CryptGetDefaultOIDDllList function acquires the list of the names of DLL files that contain registered default object identifier (OID) functions for a specified function set and encoding type.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memmove`, `crypt32!LoadRegFunc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `crypt32!IPR_ProtectedRootMessageBox`, `crypt32!I_LocatorGetInitializeInfo`, `crypt32!VerifyDefaultUsage`, `crypt32!_CryptProtectPrompt`, `crypt32!_LogWatsonMismatchPinRules`, `cryptsvc!CryptSvcCtrlInitFunc`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetDefaultOIDDllList(void* hFuncSet, std::uint32_t dwEncodingType, wchar_t* pwszDllList, std::uint32_t* pcchDllList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hFuncSet` | `void*` | `in` | `8/4B` | Function set handle previously obtained by a call to CryptInitOIDFunctionSet . |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 2 | `pwszDllList` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer to receive the list of zero or more null-terminated file names. |
| 3 | `pcchDllList` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in wide characters, of the returned list pointed to by the pwszDllList parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError . This function has the following error codes.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t pwszDllListBuf[64]{};
std::uint32_t pcchDllListVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetDefaultOIDDllList(nullptr, 0U, pwszDllListBuf, &pcchDllListVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetDefaultOIDFunctionAddress`

**Kind:** `Function` | **Ordinal:** `1171` | **RVA:** `0x64710` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetdefaultoidfunctionaddress)

The CryptGetDefaultOIDFunctionAddress function loads the DLL that contains a default function address. It can also return the address of the first or next installed default object identifier (OID) function in an initialized function set and load the DLL that contains the address of that function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!GetDefaultRegOIDFunctionAddress`, `crypt32!LoadRegFunc`, `kernelbase!CompareStringA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (8 across corpus):** `crypt32!IPR_ProtectedRootMessageBox`, `crypt32!I_LocatorGetInitializeInfo`, `crypt32!VerifyDefaultUsage`, `crypt32!_CryptProtectPrompt`, `crypt32!_InitOIDFunction`, `crypt32!_LogWatsonMismatchPinRules`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetDefaultOIDFunctionAddress(void* hFuncSet, std::uint32_t dwEncodingType, const wchar_t* pwszDll, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hFuncSet` | `void*` | `in` | `8/4B` | Function set handle previously obtained from a call to CryptInitOIDFunctionSet . |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. To match both current encoding types, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING |
| 2 | `pwszDll` | `const wchar_t*` | `in, opt` | `8/4B` | Name of the DLL to load. Normally, the DLL name is obtained from the list returned by CryptGetDefaultOIDDllList . If pwszDll is NULL , a search is performed on the list of installed default functions. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 4 | `ppvFuncAddr` | `void**` | `out` | `8/4B` | A pointer to the address of the return function. If the function fails, a NULL is returned in ppvFuncAddr . |
| 5 | `phFuncAddr` | `void*` | `inout` | `8/4B` | Used only if pwszDll is NULL . On the first call to the function, * phFuncAddr must be NULL to acquire the first installed function. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* ppvFuncAddrOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetDefaultOIDFunctionAddress(nullptr, 0U, L"", 0U, &ppvFuncAddrOut, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetKeyIdentifierProperty`

**Kind:** `Function` | **Ordinal:** `1172` | **RVA:** `0x48D30` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetkeyidentifierproperty)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs. Microsoft may remove this API in future releases. The CryptGetKeyIdentifierProperty acquires a specific property from a specified key identifier.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x20`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!I_CryptIsAppContainerToken`, `ntdll!RtlSetLastWin32Error`, `crypt32!FreeKeyIdElement`, `crypt32!PkiDefaultCryptFree`, `crypt32!ILS_ReadKeyIdElement`, `crypt32!DecodeKeyIdElement`, `crypt32!GetCallerProperty`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!GetKeyIdentifierKeyProvInfo`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetKeyIdentifierProperty(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvData, std::uint32_t* pcbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pKeyIdentifier` | `const void*` | `in` | `8/4B` | A pointer to the CRYPT_HASH_BLOB that contains the key identifier. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to retrieve. The value of dwPropId determines the type and content of the pvData parameter. Any certificate property ID can be used. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The following flags can be used. They can be combined with a bitwise- OR operation. |
| 3 | `pwszComputerName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the name of a remote computer to be searched. If CRYPT_KEYID_MACHINE_FLAG flag is set, searches the remote computer for a list of key identifiers. If the local computer is to be searched and not a remote computer, set pwszComputerName to NULL . |
| 4 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 5 | `pvData` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the data as determined by dwPropId . Elements pointed to by fields in the pvData structure follow the structure. |
| 6 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pvData parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetKeyIdentifierProperty(nullptr, 0U, 0U, L"", nullptr, nullptr, &pcbDataVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetMessageCertificates`

**Kind:** `Function` | **Ordinal:** `1173` | **RVA:** `0xAACB0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetmessagecertificates)

The CryptGetMessageCertificates function returns the handle of an open certificate store containing the message's certificates and CRLs . This function calls CertOpenStore using provider type CERT_STORE_PROV_PKCS7 as its lpszStoreProvider parameter.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CertOpenStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `kerberos!ScHelperVerifyPkcsMessage`, `localkdcsvc!ScHelperVerifyPkcsMessage`, `pku2u!sub_180018FC0`
- **Signature:** `void* CBNT_WINAPI CryptGetMessageCertificates(std::uint32_t dwMsgAndCertEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgAndCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: Handle of the CSP passed to CertOpenStore . |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags passed to CertOpenStore . For more information, see CertOpenStore . |
| 3 | `pbSignedBlob` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffered CRYPT_INTEGER_BLOB structure that contains the signed message. |
| 4 | `cbSignedBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the signed message. |

- **Returns:** Returns the certificate store containing the message's certificates and CRLs. For an error, NULL is returned.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `ERROR_CALL_NOT_IMPLEMENTED`, `E_UNEXPECTED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `CRYPT_E_PENDING_CLOSE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetMessageCertificates(0U, 0ULL, 0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptGetMessageSignerCount`

**Kind:** `Function` | **Ordinal:** `1174` | **RVA:** `0xD38B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetmessagesignercount)

The CryptGetMessageSignerCount function returns the number of signers of a signed message. This function may return a count of duplicate signers and therefore may not be sufficient to avert attacks. We recommend using the sid (SignerIdentifier) field from SignerInfo to identify duplicate signers in a message.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptMsgOpenToDecode`, `crypt32!CryptMsgUpdate`, `crypt32!CryptMsgGetParam`, `crypt32!CryptMsgClose`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetMessageSignerCount(std::uint32_t dwMsgEncodingType, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pbSignedBlob` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the signed message. |
| 2 | `cbSignedBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the signed message. |

- **Returns:** Returns the number of signers of a signed message, zero when there are no signers, and minus one (–1) for an error.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_NOT_DECRYPTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetMessageSignerCount(0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetOIDFunctionAddress`

**Kind:** `Function` | **Ordinal:** `1175` | **RVA:** `0x392C0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetoidfunctionaddress)

The CryptGetOIDFunctionAddress function searches the list of registered and installed functions for an encoding type and object identifier (OID) match.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ucrtbase!_o_atol`, `kernelbase!CompareStringA`, `crypt32!AddRefDll`, `crypt32!LoadRegFunc`, `crypt32!LoadDll`, `kernelbase!GetProcAddress`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (60 across corpus):** `certca!myGetHashAlgorithmOIDInfoFromSignatureAlgorithm`, `crypt32!CertDiagPrvXmlFormatIPAddressElement`, `crypt32!EnumPhysicalStore`, `crypt32!ICM_CAPI1DefaultImportKeyTrans`, `crypt32!ICM_CAPI1ExportKeyAgree`, `crypt32!ICM_CAPI1ExportKeyTrans`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetOIDFunctionAddress(void* hFuncSet, std::uint32_t dwEncodingType, const char* pszOID, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hFuncSet` | `void*` | `in` | `8/4B` | The function set handle previously obtained from a call to the CryptInitOIDFunctionSet function. |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are used; however, additional encoding types can be added in the future. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | If the high-order word of the OID is nonzero, pszOID is a pointer to either an OID string such as "2.5.29.1" or an ASCII string such as "file". |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be the following value. |
| 4 | `ppvFuncAddr` | `void**` | `out` | `8/4B` | A pointer to a pointer to a function address. If a match is found, ppvFuncAddr points to the function address. |
| 5 | `phFuncAddr` | `void*` | `out` | `8/4B` | If a match is found, phFuncAddr points to the function handle. The reference count for the handle is incremented. |

- **Returns:** If the function succeeds and a match is found, the function returns nonzero ( TRUE ). If the function fails or no match is found, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* ppvFuncAddrOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetOIDFunctionAddress(nullptr, 0U, "", 0U, &ppvFuncAddrOut, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptGetOIDFunctionValue`

**Kind:** `Function` | **Ordinal:** `1176` | **RVA:** `0x63470` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptgetoidfunctionvalue)

The CryptGetOIDFunctionValue function queries a value associated with an OID. The query is made for a specific named value associated with an OID, function name, and encoding type. The function can return the type of queried value, the value, itself, or both.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!FormatOIDFuncRegName`, `kernelbase!RegOpenKeyExA`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `crypt32!ILS_CloseRegistryKey`, `kernelbase!RegQueryValueExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (2 across corpus):** `crypt32!GetDefaultDllList`, `cryptnet!GetCDPOIDFunctionValue`
- **Signature:** `std::int32_t CBNT_WINAPI CryptGetOIDFunctionValue(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t* pdwValueType, std::uint8_t* pbValueData, std::uint32_t* pcbValueData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | A pointer to the null-terminated string that contains the name of the OID function set. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | If the high-order word of the OID is nonzero, pszOID is a pointer to either a null-terminated OID string such as "2.5.29.1" or a null-terminated ASCII string such as "file." If the high-order word of the OID is zero, the low-order word specifies the numeric... |
| 3 | `pwszValueName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the value to be queried. |
| 4 | `pdwValueType` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable to receive the value's type. The type returned through this parameter will be one of the following. The pdwValueType parameter can be NULL if a returned type is not required. |
| 5 | `pbValueData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the value associated with the pwszValueName parameter. |
| 6 | `pcbValueData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbValueData . |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError . This function has the following error code.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
std::uint32_t pdwValueTypeVal{};
std::uint32_t pcbValueDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptGetOIDFunctionValue(0U, "", "", L"", &pdwValueTypeVal, nullptr, &pcbValueDataVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptHashCertificate`

**Kind:** `Function` | **Ordinal:** `1177` | **RVA:** `0x19740` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-crypthashcertificate)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs. Microsoft may remove this API in future releases. The CryptHashCertificate function hashes the entire encoded content of a certificate including its signature.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!MD5Init`, `ntdll!MD5Update`, `ntdll!MD5Final`, `ntdll!A_SHAInit`, `ntdll!A_SHAUpdate`, `ntdll!A_SHAFinal`, `crypt32!I_CryptGetDefaultCryptProv`, `cryptsp!CryptCreateHash`, `cryptsp!CryptHashData`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (49 across corpus):** `aadauthhelper!CertificateContext::GetThumbprint`, `aadcloudap!CertificateContext::GetThumbprint`, `aadtb!CertificateWin32::GetThumbprint`, `adprovider!CCADProvider::ValidateToken`, `appidsvc!sub_180009874`, `appidsvc!sub_180009A28`
- **Signature:** `std::int32_t CBNT_WINAPI CryptHashCertificate(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle of the cryptographic service provider (CSP) to use to compute the hash. |
| 1 | `algid` | `std::uint32_t` | `in` | `4/4B` | An ALG_ID structure that specifies the hash algorithm to use. If Algid is zero, the default hash algorithm, SHA1, is used. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Value to be passed to the hash API. For details, see CryptCreateHash . |
| 3 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | Address of the encoded content to be hashed. |
| 4 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encoded content. |
| 5 | `pbComputedHash` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the computed hash. To set the size of this information for memory allocation purposes, this parameter can be NULL . For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbComputedHash` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbComputedHash parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError . Note Errors from the called functions CryptCreateHash , CryptGetHashParam and CryptHashData might be propagated to this function.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptHashCertificate(0ULL, 0U, 0U, nullptr, 0U, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptHashCertificate2`

**Kind:** `Function` | **Ordinal:** `1178` | **RVA:** `0xC270` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-crypthashcertificate2)

The CryptHashCertificate2 function hashes a block of data by using a CNG hash provider.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `kernelbase!CompareStringW`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!VerifyStackAvailable`, `bcrypt!BCryptCreateHash`, `bcrypt!BCryptHashData`, `bcrypt!BCryptFinishHash`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `bcrypt!BCryptDestroyHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (54 across corpus):** `capauthz!sub_180008A08`, `certenroll!CertEnroll::CX509PublicKey::ComputeKeyIdentifier`, `certenroll!myCryptHashCertificate2`, `certenroll!CertEnroll::CX509PrivateKey::p_OpenCNGKey`, `certpoleng!GetClientNameHash`, `crypt32!CertDllVerifyMicrosoftRootCertificateChainPolicy`
- **Signature:** `std::int32_t CBNT_WINAPI CryptHashCertificate2(const wchar_t* pwszCNGHashAlgid, std::uint32_t dwFlags, void* pvReserved, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszCNGHashAlgid` | `const wchar_t*` | `in` | `8/4B` | The address of a null-terminated Unicode string that contains the CNG hash algorithm identifier of the hash algorithm to use to hash the certificate. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |
| 2 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 3 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | The address of an array of bytes to be hashed. The cbEncoded parameter contains the size of this array. |
| 4 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pbEncoded array. |
| 5 | `pbComputedHash` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that receives the computed hash. The variable pointed to by the pcbComputedHash parameter contains the size of this buffer. |
| 6 | `pcbComputedHash` | `std::uint32_t*` | `inout` | `8/4B` | The address of a DWORD variable that, on entry, contains the size, in bytes, of the pbComputedHash buffer. After this function returns, this variable contains the number of bytes copied to the pbComputedHash buffer. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptHashCertificate2(L"", 0U, nullptr, nullptr, 0U, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptHashMessage`

**Kind:** `Function` | **Ordinal:** `1179` | **RVA:** `0xD3960` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-crypthashmessage)

The CryptHashMessage function creates a hash of the message. In `crypt32.dll`, it accepts 9 parameter(s) (`pHashPara`, `fDetachedHash`, `cToBeHashed`, `rgpbToBeHashed` (+5 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!I_CryptGetAlgorithmIdentifierHashLength`, `crypt32!CryptMsgCalculateEncodedLength`, `crypt32!CryptMsgOpenToEncode`, `crypt32!CryptMsgUpdate`, `crypt32!CryptMsgGetParam`, `kernelbase!GetLastError`, `crypt32!CryptMsgClose`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptHashMessage(const void* pHashPara, std::int32_t fDetachedHash, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbHashedBlob, std::uint32_t* pcbHashedBlob, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pHashPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_HASH_MESSAGE_PARA structure that contains the hash parameters. |
| 1 | `fDetachedHash` | `std::int32_t` | `in` | `4/4B` | If this parameter is set to TRUE , only pbComputedHash is encoded in pbHashedBlob . Otherwise, both rgpbToBeHashed and pbComputedHash are encoded. |
| 2 | `cToBeHashed` | `std::uint32_t` | `in` | `4/4B` | The number of array elements in rgpbToBeHashed and rgcbToBeHashed . This parameter can only be one unless fDetachedHash is set to TRUE . |
| 3 | `rgpbToBeHashed` | `const void*` | `in` | `8/4B` | An array of pointers to buffers that contain the contents to be hashed. |
| 4 | `rgcbToBeHashed` | `void*` | `in` | `8/4B` | An array of sizes, in bytes, of the buffers pointed to by rgpbToBeHashed . |
| 5 | `pbHashedBlob` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the hashed message encoded for transmission. This parameter can be NULL if the hashed message is not needed for additional processing or to set the size of the hashed message for memory allocation purposes. |
| 6 | `pcbHashedBlob` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbHashedBlob parameter. |
| 7 | `pbComputedHash` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer to receive the newly created hash value. This parameter can be NULL if the newly created hash is not needed for additional processing, or to set the size of the hash for memory allocation purposes. |
| 8 | `pcbComputedHash` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the buffer pointed to by the pbComputedHash parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_MORE_DATA`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_UNKNOWN_ALGO`, `CRYPT_E_OID_FORMAT`, `E_OUTOFMEMORY`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_NOT_DECRYPTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbHashedBlobVal{};
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptHashMessage(nullptr, 0, 0U, nullptr, nullptr, nullptr, &pcbHashedBlobVal, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptHashPublicKeyInfo`

**Kind:** `Function` | **Ordinal:** `1180` | **RVA:** `0x1BED0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-crypthashpublickeyinfo)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptEncodeObjectEx`, `crypt32!CryptHashCertificate`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (15 across corpus):** `certca!myCertHashMatch`, `certcli!myCertHashMatch`, `certenroll!CertEnroll::CX509PublicKey::ComputeKeyIdentifier`, `certenroll!myCertHashMatch`, `codeintegrityaggregator!Microsoft::Diagnostics::WintrustAggregation::Populat`, `crypt32!CryptCreateKeyIdentifierFromCSP`
- **Signature:** `std::int32_t CBNT_WINAPI CryptHashPublicKeyInfo(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle of the cryptographic service provider (CSP) to use to compute the hash.This parameter's data type is HCRYPTPROV . |
| 1 | `algid` | `std::uint32_t` | `in` | `4/4B` | An ALG_ID structure that specifies the CryptoAPI hash algorithm to use. If Algid is zero, the default hash algorithm, MD5, is used. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Values to be passed on to CryptCreateHash . |
| 3 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 4 | `pInfo` | `const void*` | `in` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure that contains the public key information to be encoded and hashed. |
| 5 | `pbComputedHash` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the computed hash. To set the size of this information for memory allocation purposes, this parameter can be NULL . For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbComputedHash` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbComputedHash parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `CRYPT_E_BAD_ENCODE`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptHashPublicKeyInfo(0ULL, 0U, 0U, 0U, nullptr, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptHashToBeSigned`

**Kind:** `Function` | **Ordinal:** `1181` | **RVA:** `0x89820` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-crypthashtobesigned)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`, `crypt32!CryptFindOIDInfo`, `crypt32!I_CryptCNGHashToBeSigned`, `kernelbase!GetLastError`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!DefaultHashCertificate`, `cryptsp!CryptCreateHash`, `cryptsp!CryptHashData`, `cryptsp!CryptGetHashParam`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!GetProperty`
- **Signature:** `std::int32_t CBNT_WINAPI CryptHashToBeSigned(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle of the cryptographic service provider (CSP) to use to compute the hash.This parameter's data type is HCRYPTPROV . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 2 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | Address of a buffer that contains the content to be hashed. This is the encoded form of a CERT_SIGNED_CONTENT_INFO . |
| 3 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the buffer. |
| 4 | `pbComputedHash` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the computed hash. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 5 | `pcbComputedHash` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbComputedHash parameter. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `NTE_BAD_ALGID`, `CRYPT_E_BAD_ENCODE`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_RXACT_STATE_CREATED`, `STATUS_THREAD_WAS_SUSPENDED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptHashToBeSigned(0ULL, 0U, nullptr, 0U, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptImportPKCS8`

**Kind:** `Function` | **Ordinal:** `1182` | **RVA:** `0x100D70` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptimportpkcs8)

[The CryptImportPKCS8 function is no longer available for use as of Windows Server 2008 and Windows Vista.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x8000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `crypt32!WPP_SF_`, `crypt32!CryptDecodeObjectEx`, `kernelbase!LocalAlloc`, `cryptsp!CryptAcquireContextA`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `kernelbase!GetLastError`, `cryptsp!CryptReleaseContext`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!ImportCAPIKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptImportPKCS8(CryptPkcs8ImportParams privateKeyAndParams, std::uint32_t flags, std::uintptr_t* cryptProvOut, void* auxInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `privateKeyAndParams` | `CryptPkcs8ImportParams` | `in` | `4/4B` | A CRYPT_PKCS8_IMPORT_PARAMS structure that contains the private key BLOB and corresponding parameters. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | A DWORD value. This parameter can be one of the following values, a combination of them, or a null value. |
| 2 | `cryptProvOut` | `std::uintptr_t*` | `out, opt` | `8/4B` | A pointer to the HCRYPTPROV to receive the handle of the provider into which the key is imported by calling the CryptImportPKCS8 function. |
| 3 | `auxInfo` | `void*` | `in, opt` | `8/4B` | This parameter must be NULL . |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_UNSUPPORTED_TYPE`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uintptr_t cryptProvOutVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptImportPKCS8(CbNt::Layers::CryptPkcs8ImportParams{}, 0U, &cryptProvOutVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptImportPublicKeyInfo`

**Kind:** `Function` | **Ordinal:** `1183` | **RVA:** `0x3BD70` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptimportpublickeyinfo)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetDllProcAddr`, `crypt32!CryptFreeOIDFunctionAddress`, `cryptsp!CryptImportKey`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!ReleaseDll`, `ucrtbase!_o_atol`, `kernelbase!CompareStringA`, `crypt32!GetRegOIDFunctionAddress`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (11 across corpus):** `certcli!fsCryptImportPublicKeyInfo`, `certenroll!fsCryptImportPublicKeyInfo`, `iedkcs32!sub_18003BE3C`, `iedkcs32!sub_180040224`, `ieframe!CCertificateManagement::GetCurrentKey`, `ieframe!CSignatureUtility::_GetPublicKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptImportPublicKeyInfo(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uintptr_t* phKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | The handle of the cryptographic service provider (CSP) to use when importing the public key. This handle must have already been created using CryptAcquireContext . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 2 | `pInfo` | `const void*` | `in` | `8/4B` | The address of a CERT_PUBLIC_KEY_INFO structure that contains the public key to import into the provider. |
| 3 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | The address of an HCRYPTKEY variable that receives the handle of the imported public key. When you have finished using the public key, release the handle by calling the CryptDestroyKey function. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `EINVAL`, `ERANGE`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptImportPublicKeyInfo(0ULL, 0U, nullptr, &phKeyVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptImportPublicKeyInfoEx`

**Kind:** `Function` | **Ordinal:** `1184` | **RVA:** `0x39FA0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptimportpublickeyinfoex)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlEnterCriticalSection`, `crypt32!AddRefDll`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`, `cryptsp!CryptImportKey`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `crypt32!ReleaseDll`, `ucrtbase!_o_atol`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (6 across corpus):** `crypt32!ICM_CAPI1DefaultExportEncryptKey`, `crypt32!ICM_CAPI1DefaultExportKeyTrans`, `crypt32!ICM_CAPI1VerifySignature`, `crypt32!I_CryptCAPI1VerifyCertificateSignedContent`, `schannel!DssGetCertPublicKeyBlob`, `sppcext!sub_18003B84C`
- **Signature:** `std::int32_t CBNT_WINAPI CryptImportPublicKeyInfoEx(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t aiKeyAlg, std::uint32_t dwFlags, void* pvAuxInfo, std::uintptr_t* phKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | The handle of the CSP to receive the imported public key. This handle must have already been created using CryptAcquireContext . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 2 | `pInfo` | `const void*` | `in` | `8/4B` | the address of a CERT_PUBLIC_KEY_INFO structure that contains the public key to import into the provider. |
| 3 | `aiKeyAlg` | `std::uint32_t` | `in` | `4/4B` | An ALG_ID structure that contains a CSP-specific algorithm to override the CALG_RSA_KEYX default algorithm. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |
| 5 | `pvAuxInfo` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 6 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | The address of an HCRYPTKEY variable that receives the handle of the imported public key. When you have finished using the public key, release the handle by calling the CryptDestroyKey function. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `EINVAL`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptImportPublicKeyInfoEx(0ULL, 0U, nullptr, 0U, 0U, nullptr, &phKeyVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptImportPublicKeyInfoEx2`

**Kind:** `Function` | **Ordinal:** `1185` | **RVA:** `0x9C290` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptimportpublickeyinfoex2)

The CryptImportPublicKeyInfoEx2 function imports a public key into the CNG asymmetric provider that corresponds to the public key object identifier (OID) and returns a CNG handle to the key.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `kernelbase!GetLastError`, `crypt32!ConvertCNGPublicKeyInfo`, `crypt32!CryptFindOIDInfo`, `crypt32!I_CryptExtractFromParameterSetAlgorithmName`, `bcrypt!BCryptOpenAlgorithmProvider`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!I_CryptReleaseCNGAlgorithmProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (60 across corpus):** `aadcloudap!CryptoHelper::ExportCertificateNCryptPublicKey`, `aadcloudap!GetCertificatePublicKeyHash`, `certcli!fsCryptImportPublicKeyInfoEx2`, `certenroll!fsCryptImportPublicKeyInfoEx2`, `certmgr!sub_1800148D0`, `clipsvc!sub_180053534`
- **Signature:** `std::int32_t CBNT_WINAPI CryptImportPublicKeyInfoEx2(std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t dwFlags, void* pvAuxInfo, void* phKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encrypt the subject. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 1 | `pInfo` | `const void*` | `in` | `8/4B` | The address of a CERT_PUBLIC_KEY_INFO structure that contains the public key information to import into the provider. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values. |
| 3 | `pvAuxInfo` | `void*` | `in` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `phKey` | `void*` | `out` | `8/4B` | The address of a BCRYPT_KEY_HANDLE variable that receives the handle of the imported key. When this handle is no longer needed, you must release it by calling the BCryptDestroyKey function. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError . Possible error codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptImportPublicKeyInfoEx2(0U, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptInitOIDFunctionSet`

**Kind:** `Function` | **Ordinal:** `1186` | **RVA:** `0x65D70` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptinitoidfunctionset)

The CryptInitOIDFunctionSet initializes and returns the handle of the OID function set identified by a supplied function set name. If the set already exists, the handle of the existing set is returned. If the set does not exist, it is created. This allows different DLLs to install OID functions for the same function set name.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `crypt32!PkiZeroAlloc`, `ucrtbase!memmove`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (12 across corpus):** `certca!myGetHashAlgorithmOIDInfoFromSignatureAlgorithm`, `crypt32!CryptObjectLocatorInitialize`, `crypt32!IPR_ProtectedRootMessageBox`, `crypt32!CryptInstallOIDFunctionAddress`, `crypt32!LibCertCheckCertificateHygiene`, `crypt32!_CryptProtectPrompt`
- **Signature:** `void* CBNT_WINAPI CryptInitOIDFunctionSet(const char* pszFuncName, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the OID function set. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use and must be zero. |

- **Returns:** Returns the handle of the OID function set identified by pszFuncName , or NULL if the function fails.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptInitOIDFunctionSet("", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptInstallDefaultContext`

**Kind:** `Function` | **Ordinal:** `1187` | **RVA:** `0xE6650` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptinstalldefaultcontext)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs. Microsoft may remove this API in future releases. The CryptInstallDefaultContext function installs a specific provider to be the default context provider for the specified algorithm.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!PkiZeroAlloc`, `ucrtbase!memmove`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!I_CryptGetTls`, `crypt32!I_CryptSetTls`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `cryptdlg!I_BuildChain`
- **Signature:** `std::int32_t CBNT_WINAPI CryptInstallDefaultContext(std::uintptr_t hCryptProv, std::uint32_t dwDefaultType, const void* pvDefaultPara, std::uint32_t dwFlags, void* pvReserved, void* phDefaultContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | The handle of the cryptographic service provider to be used as the default context. This handle is obtained by using the CryptAcquireContext function. |
| 1 | `dwDefaultType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of context to install. This must be one of the following values. |
| 2 | `pvDefaultPara` | `const void*` | `in` | `8/4B` | Specifies the object or objects to install the default context provider for. The format of this parameter depends on the contents of the dwDefaultType parameter. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values. |
| 4 | `pvReserved` | `void*` | `in` | `8/4B` | This parameter is reserved for future use. |
| 5 | `phDefaultContext` | `void*` | `out` | `8/4B` | The address of an HCRYPTDEFAULTCONTEXT variable that receives the default context handle. This handle is passed to the CryptUninstallDefaultContext function to uninstall the default context provider. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptInstallDefaultContext(0ULL, 0U, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptInstallOIDFunctionAddress`

**Kind:** `Function` | **Ordinal:** `1188` | **RVA:** `0x65D00` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptinstalloidfunctionaddress)

The CryptInstallOIDFunctionAddress function installs a set of callable object identifier (OID) function addresses.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptInitOIDFunctionSet`, `crypt32!InstallOIDFunctionAddress`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `cryptnet!RPORDllMain`
- **Signature:** `std::int32_t CBNT_WINAPI CryptInstallOIDFunctionAddress(HMODULE hModule, std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t cFuncEntry, const void* rgFuncEntry, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hModule` | `HMODULE` | `in` | `8/4B` | This parameter is updated with the hModule parameter passed to DllMain to prevent the DLL that contains the function addresses from being unloaded by CryptGetOIDFunctionAddress or CryptFreeOIDFunctionAddress . |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 2 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function set being installed. |
| 3 | `cFuncEntry` | `std::uint32_t` | `in` | `4/4B` | Number of array elements in rgFuncEntry []. |
| 4 | `rgFuncEntry` | `const void*` | `in` | `8/4B` | Array of CRYPT_OID_FUNC_ENTRY structures, each containing an OID and the starting address of its correlated routine. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | By default, a new function set is installed at the end of the list of function sets. Setting the CRYPT_INSTALL_OID_FUNC_BEFORE_FLAG flag installs the function set at the beginning of the list. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptInstallOIDFunctionAddress(nullptr, 0U, "", 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptLoadSip`

**Kind:** `Function` | **Ordinal:** `1189` | **RVA:** `0x10B320` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `CryptLoadSip` in the CryptoAPI certificate and PKI library (`crypt32.dll`) loads sip; invokes `ntdll!RtlSetLastWin32Error`, `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (16 across corpus):** `appidapi!AipCalcHashFromFileHandle`, `codeintegrityaggregator!CalcSipHashFromFileName`, `crypt32!GetEmbeddedPKCS7`, `crypt32!CryptLoadSip`, `cryptui!I_GetSignature`, `mssign32!GetSignedMessageSignerInfoSubj`
- **Signature:** `std::int32_t CBNT_WINAPI CryptLoadSip(const void* pgSubject, std::uint32_t dwFlags, void* pSipDispatch)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pgSubject` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying pg subject input data. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `pSipDispatch` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sip dispatch storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptLoadSip(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMemAlloc`

**Kind:** `Function` | **Ordinal:** `1190` | **RVA:** `0x96CA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmemalloc)

The CryptMemAlloc function allocates memory for a buffer. It is used by all Crypt32.lib functions that return allocated buffers.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (18 across corpus):** `cryptnet!CCryptUrlArray::AddUrl`, `cryptnet!CCryptUrlArray::AllocUrl`, `cryptnet!CCryptBlobArray::GetArrayInSingleBufferEncodedForm`, `cryptnet!CCryptUrlArray::GetArrayInSingleBufferEncodedForm`, `cryptnet!InetCreateResponseInfo`, `cryptnet!InetHttpQueryAndAllocateStringHeader`
- **Signature:** `void* CBNT_WINAPI CryptMemAlloc(std::uint32_t cbSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cbSize` | `std::uint32_t` | `in` | `4/4B` | Number of bytes to be allocated. |

- **Returns:** Returns a pointer to the buffer allocated. If the function fails, NULL is returned. When you have finished using the buffer, free the memory by calling the CryptMemFree function.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMemAlloc(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptMemFree`

**Kind:** `Function` | **Ordinal:** `1191` | **RVA:** `0xFAA0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmemfree)

The CryptMemFree function frees memory allocated by CryptMemAlloc or CryptMemRealloc .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (749 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CCmsS`, `crypt32!CCertObject::CCertObject`, `crypt32!CBlobList::~CBlobList`, `crypt32!CCertChainEngine::~CCertChainEngine`, `crypt32!CCertObject::~CCertObject`, `crypt32!CChainPathObject::~CChainPathObject`
- **Signature:** `void CBNT_WINAPI CryptMemFree(void* pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in` | `8/4B` | A pointer to the buffer to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCryptMemFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CryptMemRealloc`

**Kind:** `Function` | **Ordinal:** `1192` | **RVA:** `0xB2150` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmemrealloc)

The CryptMemRealloc function frees the memory currently allocated for a buffer and allocates memory for a new buffer.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!PkiRealloc`
- **Callers (1 across corpus):** `cryptnet!InetSendReceiveUrlRequest`
- **Signature:** `void* CBNT_WINAPI CryptMemRealloc(void* pv, std::uint32_t cbSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in` | `8/4B` | A pointer to a currently allocated buffer. |
| 1 | `cbSize` | `std::uint32_t` | `in` | `4/4B` | Number of bytes to be allocated. |

- **Returns:** Returns a pointer to the buffer allocated. If the function fails, NULL is returned. When you have finished using the buffer, free the memory by calling the CryptMemFree function.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMemRealloc(nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptMsgCalculateEncodedLength`

**Kind:** `Function` | **Ordinal:** `1193` | **RVA:** `0xA6110` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgcalculateencodedlength)

The CryptMsgCalculateEncodedLength function calculates the maximum number of bytes needed for an encoded cryptographic message given the message type, encoding parameters, and total length of the data to be encoded. Note that the result will always be greater than or equal to the actual number of bytes needed.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwMsgEncodingType & 0xFFFF0000`, `dwFlags & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!ICM_LengthAuthEnveloped`, `crypt32!ICM_LengthDigested`, `crypt32!ICM_LengthEnveloped`, `crypt32!ICM_LengthSigned`, `crypt32!ICM_GetLengthOctets`, `crypt32!ICM_LengthContentInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CSign`, `crypt32!EncodePKCS7`, `crypt32!CryptHashMessage`, `crypt32!CryptMsgSignCTL`, `crypt32!EncodeMsg`, `dmenrollengine!Pkcs7SignRequest`
- **Signature:** `std::uint32_t CBNT_WINAPI CryptMsgCalculateEncodedLength(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, std::uint32_t cbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Currently defined flags are shown in the following table. |
| 2 | `dwMsgType` | `std::uint32_t` | `in` | `4/4B` | Currently defined message types are shown in the following table. |
| 3 | `pvMsgEncodeInfo` | `const void*` | `in` | `8/4B` | A pointer to the data to be encoded. The type of data pointed to depends on the value of dwMsgType . For details, see the dwMsgType table. |
| 4 | `pszInnerContentObjID` | `char*` | `in, opt` | `8/4B` | When calling CryptMsgCalculateEncodedLength with data provided to CryptMsgUpdate already encoded, the appropriate object identifier is passed in pszInnerContentObjID . |
| 5 | `cbData` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the content. |

- **Returns:** Returns the required length for an encoded cryptographic message. This length might not be the exact length but it will not be less than the required length.
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszInnerContentObjIDBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgCalculateEncodedLength(0U, 0U, 0U, nullptr, pszInnerContentObjIDBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!CryptMsgClose`

**Kind:** `Function` | **Ordinal:** `1194` | **RVA:** `0xF3D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgclose)

The CryptMsgClose function closes a cryptographic message handle. At each call to this function, the reference count on the message is reduced by one. When the reference count reaches zero, the message is fully released.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GetLastError`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `bcrypt!BCryptDestroyKey`, `crypt32!PkiDefaultCryptFree`, `crypt32!ICM_FreeOssCmsRecipientInfos`, `crypt32!ICM_GetDecoder`, `crypt32!ICM_IsAddInnerContentOctetWrapper`, `crypt32!ICM_GetEncoder`, `msasn1!ASN1_FreeEncoded`, `crypt32!PkiAsn1FreeInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (123 across corpus):** `appxdeploymentextensions.onecore!Appx::Packaging::CloseCryptMsg`, `appxdeploymentserver!sub_18014A090`, `appxdeploymentserver!sub_18020544C`, `appxpackaging!Appx::Packaging::CloseCryptMsg`, `appxsip!sub_180015990`, `capauthz!sub_180008DEC`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgClose(void* hCryptMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be closed. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgClose(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgControl`

**Kind:** `Function` | **Ordinal:** `1195` | **RVA:** `0x80B80` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgcontrol)

The CryptMsgControl function performs a control operation after a message has been decoded by a final call to the CryptMsgUpdate function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlSetLastWin32Error`, `crypt32!ICM_ControlDelSigner`, `crypt32!ICM_ControlAddSigner`, `crypt32!ICM_ControlVerifyDigest`, `crypt32!ICM_ControlPkcsDecrypt`, `crypt32!ICM_ControlVerifySignature`, `crypt32!ICM_ControlAddUnauthAttr`, `crypt32!ICM_GetTaggedBlobAndAdvanceIndex`, `crypt32!ICM_DelBlobByIndex`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (32 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CVeri`, `certenroll!CertEnroll::CX509CertificateRequestPkcs7::_CheckSign`, `certenroll!CertEnroll::X509CertificateResponse::p_CheckSignatur`, `crypt32!CSSCtlObject::GetSigner`, `crypt32!ICM_GetAndVerifySigner`, `crypt32!CryptMsgCountersign`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgControl(void* hCryptMsg, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | A handle of a cryptographic message for which a control is to be applied. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The following value is defined when the dwCtrlType parameter is one of the following: CMSG_CTRL_DECRYPT CMSG_CTRL_KEY_TRANS_DECRYPT CMSG_CTRL_KEY_AGREE_DECRYPT CMSG_CTRL_MAIL_LIST_DECRYPT If the dwCtrlType parameter does not specify a decrypt operation, set... |
| 2 | `dwCtrlType` | `std::uint32_t` | `in` | `4/4B` | The type of operation to be performed. Currently defined message control types and the type of structure that should be passed to the pvCtrlPara parameter are shown in the following table. |
| 3 | `pvCtrlPara` | `const void*` | `in` | `8/4B` | A pointer to a structure determined by the value of dwCtrlType . |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero and the GetLastError function returns an Abstract Syntax Notation One (ASN.1) encoding/decoding error.
- **Possible Error / Status Codes:** `CRYPT_E_ALREADY_DECRYPTED`, `CRYPT_E_AUTH_ATTR_MISSING`, `CRYPT_E_BAD_ENCODE`, `CRYPT_E_CONTROL_TYPE`, `CRYPT_E_HASH_VALUE`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_RECIPIENT_NOT_FOUND`, `CRYPT_E_SIGNER_NOT_FOUND`, `CRYPT_E_UNKNOWN_ALGO`, `CRYPT_E_UNEXPECTED_ENCODING`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgControl(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgCountersign`

**Kind:** `Function` | **Ordinal:** `1196` | **RVA:** `0x113F10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgcountersign)

The CryptMsgCountersign function countersigns an existing signature in a message. Countersignatures are used to sign an existing signature's encrypted hash of the message. Countersignatures can be used for various purposes including time stamping a message.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!CryptMsgGetParam`, `crypt32!PkiAlloc`, `crypt32!CryptMsgCountersignEncoded`, `crypt32!CryptMsgControl`, `kernelbase!GetLastError`, `crypt32!PkiDefaultCryptFree`, `crypt32!ICM_SetLastError`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgCountersign(void* hCryptMsg, std::uint32_t dwIndex, std::uint32_t cCountersigners, const void* rgCountersigners)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `inout` | `8/4B` | Cryptographic message handle to be used. |
| 1 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | Zero-based index of the signer in the signed or signed-and-enveloped message to be countersigned. |
| 2 | `cCountersigners` | `std::uint32_t` | `in` | `4/4B` | Number of countersigners in the rgCountersigners array. |
| 3 | `rgCountersigners` | `const void*` | `in` | `8/4B` | Array of countersigners' CMSG_SIGNER_ENCODE_INFO structures. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_MORE_DATA`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_NOT_DECRYPTED`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgCountersign(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgCountersignEncoded`

**Kind:** `Function` | **Ordinal:** `1197` | **RVA:** `0x1140A0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgcountersignencoded)

The CryptMsgCountersignEncoded function countersigns an existing PKCS #7 message signature. The pbCountersignature BYTE buffer it creates is a PKCS #7 encoded SignerInfo that can be used as an unauthenticated Countersignature attribute of a PKCS #9 signed-data or signed-and-enveloped-data message.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwEncodingType & 0xFFFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `crypt32!ICM_GetDecoder`, `crypt32!ICM_GetEncoder`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!PkiAsn1FreeInfo`, `crypt32!CryptMsgClose`, `crypt32!PkiDefaultCryptFree`, `msasn1!ASN1_FreeEncoded`, `crypt32!ICM_SetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `crypt32!CryptMsgCountersign`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgCountersignEncoded(std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint32_t cCountersigners, const void* rgCountersigners, std::uint8_t* pbCountersignature, std::uint32_t* pcbCountersignature)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 1 | `pbSignerInfo` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded SignerInfo that is to be countersigned. |
| 2 | `cbSignerInfo` | `std::uint32_t` | `in` | `4/4B` | Count, in bytes, of the encoded SignerInfo data. |
| 3 | `cCountersigners` | `std::uint32_t` | `in` | `4/4B` | Number of countersigners in the rgCountersigners array. |
| 4 | `rgCountersigners` | `const void*` | `in` | `8/4B` | Array of countersigners' CMSG_SIGNER_ENCODE_INFO structures. |
| 5 | `pbCountersignature` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive an encoded PKCS #9 countersignature attribute. On input, this parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbCountersignature` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a variable that specifies the size, in bytes, of the buffer pointed to by the pbCountersignature parameter. When the function returns, the variable pointed to by the pcbCountersignature parameter contains the number of bytes stored in the buffer. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_OID_FORMAT`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_UNKNOWN_ALGO`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_NOT_DECRYPTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbCountersignatureVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgCountersignEncoded(0U, nullptr, 0U, 0U, nullptr, nullptr, &pcbCountersignatureVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgDuplicate`

**Kind:** `Function` | **Ordinal:** `1198` | **RVA:** `0x9EF80` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgduplicate)

The CryptMsgDuplicate function duplicates a cryptographic message handle by incrementing its reference count .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (4 across corpus):** `certenroll!Microsoft::WRL::Details::MakeAndInitialize<...>`, `cryptui!AllocAndCopyViewSignaturesStruct`, `wintrust!_SetSubjectInfo`, `wintrust!SortedCatalogNoContentMsgDecode`
- **Signature:** `void* CBNT_WINAPI CryptMsgDuplicate(void* hCryptMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be duplicated. Duplication is done by incrementing the reference count of the message. A copy of the message is not made. |

- **Returns:** The returned handle is the same as the handle input. A copy of the message is not created. When you have finished using the duplicated message handle, decrease the reference count by calling the CryptMsgClose function.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgDuplicate(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptMsgEncodeAndSignCTL`

**Kind:** `Function` | **Ordinal:** `1199` | **RVA:** `0x114490` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgencodeandsignctl)

The CryptMsgEncodeAndSignCTL function encodes a CTL and creates a signed message containing the encoded CTL. This function first encodes the CTL pointed to by pCtlInfo and then calls CryptMsgSignCTL to sign the encoded message.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!CryptEncodeObjectEx`, `crypt32!CryptMsgSignCTL`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `certca!BuildAutoEnrollmentCTL`, `certmgr!sub_1800045D8`, `cryptsvc!_EncodeDomainCtl`, `cryptsvc!_EncodeHeaderCtl`, `cryptuiwizard!sub_180007AA0`, `wintrust!CatalogSaveP7UData`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgEncodeAndSignCTL(std::uint32_t dwMsgEncodingType, const void* pCtlInfo, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pCtlInfo` | `const void*` | `in` | `8/4B` | A pointer to the CTL_INFO structure containing the CTL to be encoded and signed. |
| 2 | `pSignInfo` | `const void*` | `in` | `8/4B` | A pointer to a CMSG_SIGNED_ENCODE_INFO structure that contains an array of a CMSG_SIGNER_ENCODE_INFO structures. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CMSG_ENCODE_SORTED_CTL_FLAG is set if the CTL entries are to be sorted before encoding. |
| 4 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the encoded, signed message created. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 5 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that specifies the size, in bytes, of the pbEncoded buffer. When the function returns, the DWORD contains the number of bytes stored or to be stored in the buffer. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ). To get extended error information, call GetLastError . Errors can be propagated from calls to CryptMsgOpenToEncode and CryptMsgUpdate .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_UNKNOWN_ALGO`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgEncodeAndSignCTL(0U, nullptr, nullptr, 0U, nullptr, &pcbEncodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgGetAndVerifySigner`

**Kind:** `Function` | **Ordinal:** `1200` | **RVA:** `0x805B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsggetandverifysigner)

The CryptMsgGetAndVerifySigner function verifies a cryptographic message's signature.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptMsgGetParam`, `crypt32!ICM_GetAndVerifySigner`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (9 across corpus):** `certenroll!CertEnroll::CX509CertificateRequestPkcs7::_CheckSign`, `certenroll!CertEnroll::CX509CertificateRequestPkcs7::_DecodeSig`, `certenroll!CertEnroll::CX509SCEPEnrollment::p_DecodeSignedPkcs7`, `crypt32!CertDiagCacheX509Object`, `crypt32!_VerifyMsgSigner`, `cryptnet!VerifyCtl`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgGetAndVerifySigner(void* hCryptMsg, std::uint32_t cSignerStore, void* rghSignerStore, std::uint32_t dwFlags, void* ppSigner, std::uint32_t* pdwSignerIndex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of a cryptographic message. |
| 1 | `cSignerStore` | `std::uint32_t` | `in` | `4/4B` | Number of stores in the rghSignerStore array. |
| 2 | `rghSignerStore` | `void*` | `in, opt` | `8/4B` | Array of certificate store handles that can be searched for a signer's certificate. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates particular use of the function. |
| 4 | `ppSigner` | `void*` | `out, opt` | `8/4B` | If the signature is verified, ppSigner is updated to point to the signer's certificate context . |
| 5 | `pdwSignerIndex` | `std::uint32_t*` | `inout, opt` | `8/4B` | If the signature is verified, pdwSigner is updated to point to the index of the signer in the array of signers. This parameter can be NULL if the application has no need for the index of the signer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_NOT_DECRYPTED`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `E_INVALIDARG`, `ERROR_MORE_DATA`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t pdwSignerIndexVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgGetAndVerifySigner(nullptr, 0U, nullptr, 0U, nullptr, &pdwSignerIndexVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgGetParam`

**Kind:** `Function` | **Ordinal:** `1201` | **RVA:** `0x105A0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsggetparam)

The CryptMsgGetParam function acquires a message parameter after a cryptographic message has been encoded or decoded. This function is called after the final CryptMsgUpdate call.

- **Internal Behavior / Modes:** Dispatches `switch (dwParamType)` across 5 case(s) (incl. `2`, `3`, `5`, `7`, `1`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `ntdll!RtlSetLastWin32Error`, `crypt32!ICM_GetSignerParamEncoding`, `crypt32!I_GetICMAsn1Module`, `crypt32!I_CryptGetAsn1Encoder`, `crypt32!PkiAsn1SetEncodingRule`, `crypt32!PkiAsn1Encode`, `crypt32!ICM_CopyOssObjectIdentifier`, `msasn1!ASN1_FreeEncoded`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (135 across corpus):** `appxdeploymentextensions.onecore!Appx::Packaging::GetSignedMessageCertificateContext`, `appxdeploymentserver!sub_1800F5DFC`, `appxdeploymentserver!sub_1802089C0`, `appxdeploymentserver!sub_18020B18C`, `appxpackaging!Appx::Packaging::GetEmbeddedSigningCertificateContex`, `appxpackaging!Appx::Packaging::GetSignedMessageCertificateContext`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgGetParam(void* hCryptMsg, std::uint32_t dwParamType, std::uint32_t dwIndex, void* pvData, std::uint32_t* pcbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of a cryptographic message. |
| 1 | `dwParamType` | `std::uint32_t` | `in` | `4/4B` | Indicates the parameter types of data to be retrieved. The type of data to be retrieved determines the type of structure to use for pvData . |
| 2 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | Index for the parameter being retrieved, where applicable. When a parameter is not being retrieved, this parameter is ignored and is set to zero. |
| 3 | `pvData` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the data retrieved. The form of this data will vary depending on the value of the dwParamType parameter. |
| 4 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a variable that specifies the size, in bytes, of the buffer pointed to by the pvData parameter. When the function returns, the variable pointed to by the pcbData parameter contains the number of bytes stored in the buffer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_NOT_DECRYPTED`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `E_INVALIDARG`, `ERROR_MORE_DATA`, `ERROR_INVALID_DATA`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t pcbDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgGetParam(nullptr, 0U, 0U, nullptr, &pcbDataVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgOpenToDecode`

**Kind:** `Function` | **Ordinal:** `1202` | **RVA:** `0x11DA0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgopentodecode)

The CryptMsgOpenToDecode function opens a cryptographic message for decoding and returns a handle of the opened message.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwMsgEncodingType & 0xFFFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!PkiDefaultCryptFree`, `crypt32!ICM_SetLastError`, `crypt32!PkiZeroAlloc`, `crypt32!I_CryptGetDefaultCryptProv`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!ICM_DupMem`, `crypt32!Pki_InitializeCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (41 across corpus):** `appxdeploymentserver!sub_18020B18C`, `certcli!myDecodePKCS7Ex`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsA`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsD`, `certenroll!myDecodePKCS7Ex`, `certmgr!sub_18006809C`
- **Signature:** `void* CBNT_WINAPI CryptMsgOpenToDecode(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, std::uintptr_t hCryptProv, const void* pRecipientInfo, const void* pStreamInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following flags. |
| 2 | `dwMsgType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of message to decode. In most cases, the message type is determined from the message header and zero is passed for this parameter. |
| 3 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: Specifies a handle for the cryptographic provider to use for hashing the message. |
| 4 | `pRecipientInfo` | `const void*` | `in` | `8/4B` | This parameter is reserved for future use and must be NULL . |
| 5 | `pStreamInfo` | `const void*` | `in, opt` | `8/4B` | When streaming is not being used, this parameter must be set to NULL . Note Streaming is not used with CMSG_HASHED messages. |

- **Returns:** If the function succeeds, the function returns the handle of the opened message. If the function fails, it returns NULL . For extended error information, call GetLastError . The following table lists the error codes most commonly returned by the GetLastError function.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgOpenToDecode(0U, 0U, 0U, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptMsgOpenToEncode`

**Kind:** `Function` | **Ordinal:** `1203` | **RVA:** `0xA5FB0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgopentoencode)

The CryptMsgOpenToEncode function opens a cryptographic message for encoding and returns a handle of the opened message. The message remains open until CryptMsgClose is called.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwMsgEncodingType & 0xFFFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!ICM_OpenToEncodeAuthEnvelopedData`, `crypt32!ICM_OpenToEncodeDigestedData`, `ntdll!RtlSetLastWin32Error`, `crypt32!ICM_OpenToEncodeEnvelopedData`, `crypt32!ICM_OpenToEncodeSignedData`, `crypt32!ICM_OpenToEncodeData`, `crypt32!Pki_InitializeCriticalSection`, `crypt32!CryptMsgClose`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (17 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CSign`, `certenroll!CertEnroll::CX509CertificateRequestPkcs7::_EncodePkc`, `crypt32!EncodePKCS7`, `crypt32!CryptHashMessage`, `crypt32!CryptMsgCountersignEncoded`
- **Signature:** `void* CBNT_WINAPI CryptMsgOpenToEncode(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, const void* pStreamInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Currently defined dwFlags are shown in the following table. |
| 2 | `dwMsgType` | `std::uint32_t` | `in` | `4/4B` | Indicates the message type. This must be one of the following values. |
| 3 | `pvMsgEncodeInfo` | `const void*` | `in` | `8/4B` | The address of a structure that contains the encoding information. The type of data depends on the value of the dwMsgType parameter. For details, see dwMsgType . |
| 4 | `pszInnerContentObjID` | `char*` | `in, opt` | `8/4B` | If CryptMsgCalculateEncodedLength is called and the data for CryptMsgUpdate has already been message encoded, the appropriate object identifier (OID) is passed in pszInnerContentObjID . |
| 5 | `pStreamInfo` | `const void*` | `in` | `8/4B` | When streaming is being used, this parameter is the address of a CMSG_STREAM_INFO structure. |

- **Returns:** If the function succeeds, it returns a handle to the opened message. This handle must be closed when it is no longer needed by passing it to the CryptMsgClose function.
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszInnerContentObjIDBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgOpenToEncode(0U, 0U, 0U, nullptr, pszInnerContentObjIDBuf, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptMsgSignCTL`

**Kind:** `Function` | **Ordinal:** `1204` | **RVA:** `0x114590` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgsignctl)

The CryptMsgSignCTL function creates a signed message containing an encoded CTL.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptMsgCalculateEncodedLength`, `crypt32!CryptMsgOpenToEncode`, `crypt32!CryptMsgUpdate`, `crypt32!CryptMsgGetParam`, `crypt32!CryptMsgClose`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `crypt32!CryptMsgEncodeAndSignCTL`, `mssign32!SignerSignEx3_private`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgSignCTL(std::uint32_t dwMsgEncodingType, std::uint8_t* pbCtlContent, std::uint32_t cbCtlContent, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `pbCtlContent` | `std::uint8_t*` | `in` | `8/4B` | The encoded CTL_INFO that can be a member of a CTL_CONTEXT structure or can be created using the CryptEncodeObject function. |
| 2 | `cbCtlContent` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the content pointed to by pbCtlContent . |
| 3 | `pSignInfo` | `const void*` | `in` | `8/4B` | A pointer to a CMSG_SIGNED_ENCODE_INFO structure containing an array of a CMSG_SIGNER_ENCODE_INFO structures. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | If CMS_PKCS7 is defined, can be set to CMSG_CMS_ENCAPSULATED_CTL_FLAG to encode a CMS compatible V3 SignedData message. |
| 5 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receives the encoded message. This parameter can be NULL to get the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD specifying the size, in bytes, of the pbEncoded buffer. When the function returns, the DWORD contains the number of bytes stored or to be stored in the buffer. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ). For extended error information, call GetLastError . This function can return errors propagated from calls to CryptMsgOpenToEncode and CryptMsgUpdate .
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `CRYPT_E_OID_FORMAT`, `E_OUTOFMEMORY`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_NOT_DECRYPTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgSignCTL(0U, nullptr, 0U, nullptr, 0U, nullptr, &pcbEncodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgUpdate`

**Kind:** `Function` | **Ordinal:** `1205` | **RVA:** `0x119D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgupdate)

The CryptMsgUpdate function adds contents to a cryptographic message. The use of this function allows messages to be constructed piece by piece through repetitive calls of CryptMsgUpdate . The added message content is either encoded or decoded depending on whether the message was opened with CryptMsgOpenToEncode or CryptMsgOpenToDecode .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlSetLastWin32Error`, `crypt32!wil::details::FeatureImpl<...>::__private_IsEnabled`, `crypt32!ICM_UpdateEncodingAuthEnvelopedData`, `crypt32!ICM_UpdateEncodingDigestedData`, `crypt32!ICM_UpdateEncodingEnvelopedData`, `crypt32!ICM_UpdateEncodingSignedData`, `crypt32!ICM_UpdateEncodingData`, `crypt32!ICM_GetDecoder`, `crypt32!ICMS_UpdateDecoding`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (60 across corpus):** `appxdeploymentserver!sub_18020B18C`, `certcli!myDecodePKCS7Ex`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsA`, `certenroll!Windows::Security::Cryptography::Certificates::CCmsD`, `certenroll!Windows::Security::Cryptography::Certificates::CSign`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgUpdate(void* hCryptMsg, const std::uint8_t* pbData, std::uint32_t cbData, std::int32_t fFinal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Cryptographic message handle of the message to be updated. |
| 1 | `pbData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the buffer holding the data to be encoded or decoded. |
| 2 | `cbData` | `std::uint32_t` | `in` | `4/4B` | Number of bytes of data in the pbData buffer. |
| 3 | `fFinal` | `std::int32_t` | `in` | `4/4B` | Indicates that the last block of data for encoding or decoding is being processed. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgUpdate(nullptr, nullptr, 0U, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgVerifyCountersignatureEncoded`

**Kind:** `Function` | **Ordinal:** `1206` | **RVA:** `0x114430` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgverifycountersignatureencoded)

The CryptMsgVerifyCountersignatureEncoded function verifies a countersignature in terms of the SignerInfo structure (as defined by PKCS #7).

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptMsgVerifyCountersignatureEncodedEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `cryptui!VerifyCounterSignature`, `mssign32!I_TimeStampByHandle`, `mssign32!AddTimeStampSubj`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgVerifyCountersignatureEncoded(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, const void* pciCountersigner)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: NULL or the handle of the cryptographic provider to use to hash the encryptedDigest field of pbSignerInfo .This parameter's data type is HCRYPTPROV . |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 2 | `pbSignerInfo` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded BLOB that contains the signer of the contents of a message to be countersigned. |
| 3 | `cbSignerInfo` | `std::uint32_t` | `in` | `4/4B` | Count, in bytes, of the encoded BLOB for the signer of the contents. |
| 4 | `pbSignerInfoCountersignature` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded BLOB containing the countersigner information. |
| 5 | `cbSignerInfoCountersignature` | `std::uint32_t` | `in` | `4/4B` | Count, in bytes, of the encoded BLOB for the countersigner of the message. |
| 6 | `pciCountersigner` | `const void*` | `in` | `8/4B` | A pointer to a CERT_INFO that includes with the issuer and serial number of the countersigner. For more information, see Remarks. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_AUTH_ATTR_MISSING`, `CRYPT_E_HASH_VALUE`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgVerifyCountersignatureEncoded(0ULL, 0U, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptMsgVerifyCountersignatureEncodedEx`

**Kind:** `Function` | **Ordinal:** `1207` | **RVA:** `0x74E50` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgverifycountersignatureencodedex)

The CryptMsgVerifyCountersignatureEncodedEx function verifies that the pbSignerInfoCounterSignature parameter contains the encrypted hash of the encryptedDigest field of the pbSignerInfo parameter structure. The signer can be a CERT_PUBLIC_KEY_INFO structure, a certificate context , or a chain context.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwEncodingType & 0xFFFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!ICM_GetDecoder`, `msasn1!ASN1_Decode`, `crypt32!ICM_GetCapiOIDInfoFromAlgidBlob`, `crypt32!ICM_CreateHash`, `crypt32!ICM_UpdateHash`, `crypt32!ICM_GetComputedHash`, `crypt32!ICM_GetAttrValue`, `crypt32!Asn1UtilExtractContentEx`, `ucrtbase!memcmp`, `crypt32!ICM_GetAttrsHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `crypt32!CryptMsgVerifyCountersignatureEncoded`, `wintrust!_VerifyCountersignatureWithChainPubKeyParaInheritanc`
- **Signature:** `std::int32_t CBNT_WINAPI CryptMsgVerifyCountersignatureEncodedEx(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, std::uint32_t dwSignerType, void* pvSigner, std::uint32_t dwFlags, void* pvExtra)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in, opt` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: NULL or the handle of the cryptographic provider to use to hash the encryptedDigest field of pbSignerInfo .This parameter's data type is HCRYPTPROV . |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | The encoding type used. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. For either current encoding type, use: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING. |
| 2 | `pbSignerInfo` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded BLOB that contains the signer of the contents of a message to be countersigned. |
| 3 | `cbSignerInfo` | `std::uint32_t` | `in` | `4/4B` | The count, in bytes, of the encoded BLOB for the signer of the contents. |
| 4 | `pbSignerInfoCountersignature` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded BLOB containing the countersigner information. |
| 5 | `cbSignerInfoCountersignature` | `std::uint32_t` | `in` | `4/4B` | The count, in bytes, of the encoded BLOB for the countersigner of the message. |
| 6 | `dwSignerType` | `std::uint32_t` | `in` | `4/4B` | The structure that contains the signer information. The following table shows the predefined values and the structures indicated. |
| 7 | `pvSigner` | `void*` | `in` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure, a certificate context, or a chain context depending on the value of dwSignerType . |
| 8 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the function behavior. This can be zero or the following value. |
| 9 | `pvExtra` | `void*` | `in` | `8/4B` | If you set the dwFlags parameter to CMSG_VERIFY_COUNTER_SIGN_ENABLE_STRONG_FLAG , set this parameter ( pvExtra ) to point to a CERT_STRONG_SIGN_PARA structure that contains the parameters used to check the signature strength. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_AUTH_ATTR_MISSING`, `CRYPT_E_HASH_VALUE`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptMsgVerifyCountersignatureEncodedEx(0ULL, 0U, nullptr, 0U, nullptr, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorFree`

**Kind:** `Function` | **Ordinal:** `1012` | **RVA:** `0xFEF90` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `CryptObjectLocatorFree` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator free; invokes `kernelbase!GetLastError`, `crypt32!I_FreeCryptObjectElementAndRemoveFromTable`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `kernelbase!GetLastError`, `crypt32!I_FreeCryptObjectElementAndRemoveFromTable`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `schannel!CCredentialGroup::DeleteCredentialGroup`, `schannel!FreeSchannelCred`, `schannel!LoadImplicitCredentials`, `schannel!CCredentialGroup::RenewImplicitCertificates`
- **Signature:** `void CBNT_WINAPI CryptObjectLocatorFree(void* targetObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing target object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CryptObjectLocatorGet`

**Kind:** `Function` | **Ordinal:** `1013` | **RVA:** `0xFEFE0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `CryptObjectLocatorGet` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator get; invokes `crypt32!I_CryptObjectLocatorGet`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!I_CryptObjectLocatorGet`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `schannel!LoadImplicitCredentials`
- **Signature:** `void* CBNT_WINAPI CryptObjectLocatorGet(void* objectContext, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorGet(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorGetContent`

**Kind:** `Function` | **Ordinal:** `1014` | **RVA:** `0xFF020` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `CryptObjectLocatorGetContent` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator get content; invokes `crypt32!PkiAlloc`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!PkiAlloc`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!memmove`, `crypt32!CertDuplicateStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `schannel!LoadCertificatesFromLocator`, `schannel!LoadImplicitCredentials`
- **Signature:** `void* CBNT_WINAPI CryptObjectLocatorGetContent(void* objectContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `NTE_BAD_DATA`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorGetContent(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorGetUpdated`

**Kind:** `Function` | **Ordinal:** `1015` | **RVA:** `0xFF0D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `CryptObjectLocatorGetUpdated` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator get updated; invokes `ntdll!RtlSetLastWin32Error`, `crypt32!I_CryptObjectLocatorGet`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!I_CryptObjectLocatorGet`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `schannel!CCredentialGroup::RenewImplicitCertificates`
- **Signature:** `void* CBNT_WINAPI CryptObjectLocatorGetUpdated(void* objectContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorGetUpdated(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorInitialize`

**Kind:** `Function` | **Ordinal:** `1016` | **RVA:** `0xFF120` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `CryptObjectLocatorInitialize` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator initialize; invokes `kernelbase!LocalAlloc`, `ntdll!RtlRunOnceInitialize`, `crypt32!CryptInitOIDFunctionSet`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!RtlRunOnceInitialize`, `crypt32!CryptInitOIDFunctionSet`, `kernelbase!GetLastError`, `crypt32!WPP_SF_Ds`, `crypt32!I_LocatorGetInitializeInfo`, `crypt32!I_CryptCreateLruCache`, `crypt32!WPP_SF_D`, `crypt32!CryptObjectLocatorRelease`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CSslGlobals::InitializeCryptLocatorHandles`
- **Signature:** `void* CBNT_WINAPI CryptObjectLocatorInitialize(const char* text, std::uint32_t flags, std::uint32_t flags2, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `NTE_BAD_DATA`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorInitialize("", 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorIsChanged`

**Kind:** `Function` | **Ordinal:** `1017` | **RVA:** `0xFF4A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `CryptObjectLocatorIsChanged` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator is changed; is called by `schannel!CCredentialGroup::RenewImplicitCertificates`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `schannel!CCredentialGroup::RenewImplicitCertificates`
- **Signature:** `std::int32_t CBNT_WINAPI CryptObjectLocatorIsChanged(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::int32_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorIsChanged(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptObjectLocatorRelease`

**Kind:** `Function` | **Ordinal:** `1018` | **RVA:** `0xFF4D0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `CryptObjectLocatorRelease` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements object locator release; invokes `kernelbase!GetLastError`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `AcquireSRWLockExclusive`.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `kernelbase!GetLastError`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `crypt32!I_CryptFreeLruCache`, `crypt32!CryptFreeOIDFunctionAddress`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtTraceEvent`
- **Callers (2 across corpus):** `crypt32!CryptObjectLocatorInitialize`, `schannel!CSslGlobals::CleanupCryptLocatorHandles`
- **Signature:** `void CBNT_WINAPI CryptObjectLocatorRelease(std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeCryptObjectLocatorRelease(0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!CryptProtectData`

**Kind:** `Function` | **Ordinal:** `1208` | **RVA:** `0x995C0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dpapi/nf-dpapi-cryptprotectdata)

The CryptProtectData function performs encryption on the data in a DATA_BLOB) structure. Typically, only a user with the same logon credential as the user who encrypted the data can decrypt the data. In addition, the encryption and decryption usually must be done on the same computer. For information about exceptions, see Remarks.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dpapi!CryptProtectDataNoUI`, `kernelbase!GetLastError`, `crypt32!_UIProtect`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (175 across corpus):** `aadcloudap!CookieCache::Encrypt`, `aadcloudap!TokenBindingHelper::SaveBindingKeyCreationInfo`, `aadtb!ProtectDataWin32::Protect`, `actioncenter!CCheckInternal::EncryptAndSaveSetting`, `adpsvc!sub_180033D90`, `cdp!cdp::CloudDataEncryptionKeyFactory::ToLocalKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptProtectData(void* pDataIn, const wchar_t* szDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataIn` | `void*` | `in` | `8/4B` | A pointer to a DATA_BLOB) structure that contains the plaintext to be encrypted. |
| 1 | `szDataDescr` | `const wchar_t*` | `in, opt` | `8/4B` | A string with a readable description of the data to be encrypted. This description string is included with the encrypted data. This parameter is optional and can be set to NULL. |
| 2 | `pOptionalEntropy` | `void*` | `in, opt` | `8/4B` | A pointer to a DATA_BLOB) structure that contains a password or other additional entropy used to encrypt the data. |
| 3 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be set to NULL. |
| 4 | `pPromptStruct` | `void*` | `in, opt` | `8/4B` | A pointer to a CRYPTPROTECT_PROMPTSTRUCT structure that provides information about where and when prompts are to be displayed and what the content of those prompts should be. This parameter can be set to NULL in both the encryption and decryption phases. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following flags. If no flags are required, this parameter can be set to 0. |
| 6 | `pDataOut` | `void*` | `out` | `8/4B` | A pointer to a DATA_BLOB) structure that receives the encrypted data. When you have finished using the DATA_BLOB structure, free its pbData member by calling the LocalFree function. |

- **Returns:** If the function succeeds, the function returns TRUE. If the function fails, it returns FALSE. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptProtectData(nullptr, L"", nullptr, nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptProtectMemory`

**Kind:** `Forwarded` | **Ordinal:** `1209` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `DPAPI.CryptProtectMemory` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dpapi/nf-dpapi-cryptprotectmemory)

The CryptProtectMemory function encrypts memory to prevent others from viewing sensitive information in your process. (Forwarded directly from `crypt32!CryptProtectMemory` to `DPAPI.CryptProtectMemory`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `dpapi!CryptProtectMemory`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `dpapi!CryptProtectMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CryptProtectMemory(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataIn` | `void*` | `inout` | `8/4B` | A pointer to the block of memory to encrypt. The cbDataIn parameter specifies the number of bytes that will be encrypted. |
| 1 | `cbDataIn` | `std::uint32_t` | `in` | `4/4B` | Number of bytes of memory pointed to by the pData parameter to encrypt. The number of bytes must be a multiple of the CRYPTPROTECTMEMORY_BLOCK_SIZE constant defined in Wincrypt.h. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following flags. You must specify the same flag when encrypting and decrypting the memory. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_FAIL`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptProtectMemory(nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptQueryObject`

**Kind:** `Function` | **Ordinal:** `1210` | **RVA:** `0x46240` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptqueryobject)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwExpectedFormatTypeFlags & 0xE`, `dwExpectedContentTypeFlags & 0x7FFE`, `dwExpectedContentTypeFlags & 0x400`, `FileInformation & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!I_CryptQueryObject`, `crypt32!DecodeBlobA`, `crypt32!Pki_strnicmp`, `crypt32!RetrieveBLOBFromFile`, `kernelbase!GetFileAttributesExW`, `crypt32!DecodeBlobW`, `crypt32!CryptSIPRetrieveSubjectGuidForCatalogFile`, `crypt32!DecodeAsciiHex`, `kernelbase!GetLastError`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
- **Callers (79 across corpus):** `appxdeploymentextensions.onecore!Appx::Packaging::GetSigningCertificateContext`, `appxdeploymentextensions.onecore!OSIntegration::DEH::Internal::CertificatesParsedCert`, `appxdeploymentserver!sub_1800E38BC`, `appxdeploymentserver!sub_1802089C0`, `appxpackaging!Appx::Packaging::GetEmbeddedSigningCertificateContex`, `appxpackaging!Appx::Packaging::GetSigningCertificateContext`
- **Signature:** `std::int32_t CBNT_WINAPI CryptQueryObject(std::uint32_t dwObjectType, const void* pvObject, std::uint32_t dwExpectedContentTypeFlags, std::uint32_t dwExpectedFormatTypeFlags, std::uint32_t dwFlags, std::uint32_t* pdwMsgAndCertEncodingType, std::uint32_t* pdwContentType, std::uint32_t* pdwFormatType, void* phCertStore, void* phMsg, void** ppvContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwObjectType` | `std::uint32_t` | `in` | `4/4B` | Indicates the type of the object to be queried. This must be one of the following values. |
| 1 | `pvObject` | `const void*` | `in` | `8/4B` | A pointer to the object to be queried. The type of data pointer depends on the contents of the dwObjectType parameter. |
| 2 | `dwExpectedContentTypeFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the expected content type. This can be one of the following values. |
| 3 | `dwExpectedFormatTypeFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the expected format of the content. This parameter can be a combination of one or more of the following flags. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use and must be set to zero. |
| 5 | `pdwMsgAndCertEncodingType` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD value that receives the type of encoding used in the message. If this information is not needed, set this parameter to NULL . This parameter can receives a combination of one or more of the following values. |
| 6 | `pdwContentType` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD value that receives the actual type of the content. If this information is not needed, set this parameter to NULL . The returned content type can be one of the following values. |
| 7 | `pdwFormatType` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD value that receives the actual format type of the content. If this information is not needed, set this parameter to NULL . The returned format type can be one of the following values. |
| 8 | `phCertStore` | `void*` | `out` | `8/4B` | A pointer to an HCERTSTORE value that receives a handle to a certificate store that includes all of the certificates, CRLs, and CTLs in the object. |
| 9 | `phMsg` | `void*` | `out` | `8/4B` | A pointer to an HCRYPTMSG value that receives the handle of an opened message. This parameter only receives a message handle when the dwContentType parameter receives one of the following values. |
| 10 | `ppvContext` | `void**` | `out` | `8/4B` | A pointer to a pointer that receives additional information about the object. The format of this data depends on the value received by the dwContentType parameter. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `ERROR_TRANSACTIONAL_CONFLICT`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SECURITY_DESCR`, `E_UNEXPECTED`, `ERROR_BAD_LENGTH`, `STATUS_NO_MEMORY`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NAME_TOO_LONG`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_SECURITY_DESCR`
```cpp
std::uint32_t pdwMsgAndCertEncodingTypeVal{};
std::uint32_t pdwContentTypeVal{};
std::uint32_t pdwFormatTypeVal{};
void* ppvContextOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeCryptQueryObject(0U, nullptr, 0U, 0U, 0U, &pdwMsgAndCertEncodingTypeVal, &pdwContentTypeVal, &pdwFormatTypeVal, nullptr, nullptr, &ppvContextOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptRegisterDefaultOIDFunction`

**Kind:** `Function` | **Ordinal:** `1211` | **RVA:** `0xDD390` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptregisterdefaultoidfunction)

The CryptRegisterDefaultOIDFunction registers a DLL containing the default function to be called for the specified encoding type and function name. Unlike CryptRegisterOIDFunction , the function name to be exported by the DLL cannot be overridden.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetDefaultDllList`, `crypt32!VerifyStackAvailable`, `crypt32!AdjustDefaultListLength`, `kernelbase!CompareStringW`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!memmove`, `crypt32!CryptSetOIDFunctionValue`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `cryptnet!RPORDllRegisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI CryptRegisterDefaultOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t dwIndex, const wchar_t* pwszDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function being registered. |
| 2 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | Index location for the insertion of the DLL in the list of DLLs. If dwIndex is zero, the DLL is inserted at the beginning of the list. If it is CRYPT_REGISTER_LAST_INDEX, the DLL is appended at the end of the list. |
| 3 | `pwszDll` | `const wchar_t*` | `in, opt` | `8/4B` | Optional environment-variable string to be expanded using ExpandEnvironmentStrings function before loading the DLL. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `ERROR_FILE_EXISTS`, `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptRegisterDefaultOIDFunction(0U, "", 0U, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptRegisterOIDFunction`

**Kind:** `Function` | **Ordinal:** `1212` | **RVA:** `0x8CF60` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptregisteroidfunction)

The CryptRegisterOIDFunction function registers a DLL that contains the function to be called for the specified encoding type, function name, and object identifier (OID).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptSetOIDFunctionValue`, `crypt32!MkWStr`, `crypt32!ICM_Free`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (4 across corpus):** `crypt32!_RegisterSIPFunc`, `cryptdlg!DllRegisterServer`, `cryptnet!RPORDllRegisterServer`, `wintrust!ASNRegisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI CryptRegisterOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszDll, const char* pszOverrideFuncName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function being registered. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | OID of the function to be registered. If the high-order word of the OID is nonzero, pszOID is a pointer to either an OID string such as "2.5.29.1" or an ASCII string such as "file." If the high-order word of the OID is zero, the low-order word specifies the... |
| 3 | `pwszDll` | `const wchar_t*` | `in` | `8/4B` | Name of the DLL file to be registered. It can contain environment-variable strings to be expanded by using the ExpandEnvironmentStrings function before loading the DLL. |
| 4 | `pszOverrideFuncName` | `const char*` | `in` | `8/4B` | String that specifies a name for the function exported in the DLL. If pszOverrideFuncName is NULL , the function name specified by pszFuncName is used. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptRegisterOIDFunction(0U, "", "", L"", "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptRegisterOIDInfo`

**Kind:** `Function` | **Ordinal:** `1213` | **RVA:** `0xDDB60` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptregisteroidinfo)

The CryptRegisterOIDInfo function registers the OID information specified in the CRYPT_OID_INFO structure, persisting it to the registry.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FormatOIDGroupString`, `crypt32!CryptSetOIDFunctionValue`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `certenroll!CertEnroll::CObjectId::_RegisterOidInfo`
- **Signature:** `std::int32_t CBNT_WINAPI CryptRegisterOIDInfo(const void* pInfo, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pInfo` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_OID_INFO structure with the OID information to register. Specify the group that the OID information is to be registered for by setting the dwGroupId member of the structure. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | By default, the registered OID information is installed after Crypt32.dll's OID entries. If CRYPT_INSTALL_OID_INFO_BEFORE_FLAG is set, new OID information is install before Crypt32.dll's entries. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptRegisterOIDInfo(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptRetrieveTimeStamp`

**Kind:** `Function` | **Ordinal:** `1214` | **RVA:** `0x10B7C0` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptretrievetimestamp)

The CryptRetrieveTimeStamp function encodes a time stamp request and retrieves the time stamp token from a location specified by a URL to a Time Stamping Authority (TSA).

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `crypt32!CryptFindOIDInfo`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `crypt32!PkiDefaultCryptFree`, `crypt32!CryptHashCertificate2`, `crypt32!PkiAlloc`, `crypt32!I_TimeStampFormatPOSTRequest`, `crypt32!I_RetrieveObjectByUrlW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptRetrieveTimeStamp(const wchar_t* wszUrl, std::uint32_t dwRetrievalFlags, std::uint32_t dwTimeout, const char* pszHashId, const void* pPara, const std::uint8_t* pbData, std::uint32_t cbData, void* ppTsContext, void* ppTsSigner, void* phStore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wszUrl` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated wide character string that contains the URL of the TSA to which to send the request. |
| 1 | `dwRetrievalFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that specify how the time stamp is retrieved. |
| 2 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | A DWORD value that specifies the maximum number of milliseconds to wait for retrieval. If this parameter is set to zero, this function does not time out. |
| 3 | `pszHashId` | `const char*` | `in` | `8/4B` | A pointer to a null-terminated character string that contains the hash algorithm object identifier (OID). |
| 4 | `pPara` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_TIMESTAMP_PARA structure that contains additional parameters for the request. |
| 5 | `pbData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to an array of bytes to be time stamped. |
| 6 | `cbData` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the array pointed to by the pbData parameter. |
| 7 | `ppTsContext` | `void*` | `out` | `8/4B` | A pointer to a PCRYPT_TIMESTAMP_CONTEXT structure. When you have finished using the context, you must free it by calling the CryptMemFree function. |
| 8 | `ppTsSigner` | `void*` | `out, opt` | `8/4B` | A pointer to a PCERT_CONTEXT that receives the certificate of the signer. When you have finished using this structure, you must free it by passing this pointer to the CertFreeCertificateContext function. |
| 9 | `phStore` | `void*` | `out, opt` | `8/4B` | The handle of a certificate store initialized with certificates from the time stamp response. |

- **Returns:** If the function is unable to retrieve, decode, and validate the time stamp context, it returns FALSE . For extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `NTE_BAD_ALGID`, `NTE_BAD_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `E_INVALIDARG`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptRetrieveTimeStamp(L"", 0U, 0U, "", nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPAddProvider`

**Kind:** `Function` | **Ordinal:** `1215` | **RVA:** `0x10B330` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipaddprovider)

The CryptSIPAddProvider function registers functions that are exported by a given DLL file that implements a Subject Interface Package (SIP).

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!_RegisterSIPFunc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `appxsip!DllRegisterServer`, `esdsip!DllRegisterServer`, `pwrshsip!DllRegisterServer`, `wintrust!mssip32DllRegisterServer`, `wshext!sub_18000AA7C`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPAddProvider(void* psNewProv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `psNewProv` | `void*` | `in` | `8/4B` | A pointer to a SIP_ADD_NEWPROVIDER structure that specifies the DLL file and function names to register. |

- **Returns:** The return value is TRUE if the function succeeds; FALSE if the function fails. If the function fails, call the GetLastError function to determine the reason for failure.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPAddProvider(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPCreateIndirectData`

**Kind:** `Function` | **Ordinal:** `1216` | **RVA:** `0x45BA0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipcreateindirectdata)

The SIP_SUBJECTINFO structure, the digest algorithm, and an encoding attribute. The hash can be used as an indirect reference to the data.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPCreateIndirectData(void* pSubjectInfo, std::uint32_t* pcbIndirectData, void* pIndirectData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `in` | `8/4B` | A pointer to a SIP_SUBJECTINFO structure that contains the subject to which the indirect data reference will point. |
| 1 | `pcbIndirectData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a SIP_INDIRECT_DATA structure. |
| 2 | `pIndirectData` | `void*` | `out` | `8/4B` | A pointer to a SIP_INDIRECT_DATA structure to receive the catalog item. |

- **Returns:** The return value is TRUE if the function succeeds; otherwise, FALSE . If this function returns FALSE , additional error information can be obtained by calling the GetLastError function. GetLastError will return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_BAD_FORMAT`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `NTE_BAD_ALGID`, `TRUST_E_SUBJECT_FORM_UNKNOWN`, `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbIndirectDataVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPCreateIndirectData(nullptr, &pcbIndirectDataVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPGetCaps`

**Kind:** `Function` | **Ordinal:** `1217` | **RVA:** `0x45D20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipgetcaps)

The CryptSIPGetCaps function retrieves the capabilities of a subject interface package (SIP).

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `mssign32!I_IsMultiSigSupported`, `mssign32!I_IsSealingSupported`, `wintrust!I_IsSealingSupported`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPGetCaps(void* pSubjInfo, void* pCaps)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjInfo` | `void*` | `in` | `8/4B` | Pointer to a SIP_SUBJECTINFO structure that specifies subject information data to the SIP APIs. |
| 1 | `pCaps` | `void*` | `inout` | `8/4B` | Pointer to a SIP_CAP_SET structure that defines the capabilities of an SIP. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPGetCaps(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPGetSealedDigest`

**Kind:** `Function` | **Ordinal:** `1218` | **RVA:** `0x10B500` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `CryptSIPGetSealedDigest` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements SIP get sealed digest; invokes `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `mssign32!I_ComputeSealingSignature`, `wintrust!CheckSealingSignatureTrust_`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPGetSealedDigest(void* pSubjectInfo, const std::uint8_t* pSig, std::uint32_t dwSig, std::uint8_t* pbDigest, std::uint32_t* pcbDigest)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing subject info storage. |
| 1 | `pSig` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying sig input data. |
| 2 | `dwSig` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sig. |
| 3 | `pbDigest` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb digest storage. |
| 4 | `pcbDigest` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing digest storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbDigestVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPGetSealedDigest(nullptr, nullptr, 0U, nullptr, &pcbDigestVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPGetSignedDataMsg`

**Kind:** `Function` | **Ordinal:** `1219` | **RVA:** `0x45F10` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipgetsigneddatamsg)

The CryptSIPGetSignedDataMsg function retrieves an Authenticode signature from the file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPGetSignedDataMsg(void* pSubjectInfo, std::uint32_t* pdwEncodingType, std::uint32_t dwIndex, std::uint32_t* pcbSignedDataMsg, std::uint8_t* pbSignedDataMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `in` | `8/4B` | A pointer to a SIP_SUBJECTINFO structure that contains information about the message subject. |
| 1 | `pdwEncodingType` | `std::uint32_t*` | `out` | `8/4B` | The encoding type of the Authenticode signature. This parameter can be a combination of one or more of the following values. |
| 2 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and should be set to zero. |
| 3 | `pcbSignedDataMsg` | `std::uint32_t*` | `inout` | `8/4B` | The length, in bytes, of the buffer pointed to by the pbSignedDataMsg parameter. |
| 4 | `pbSignedDataMsg` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the returned Authenticode signature. To determine the size of the buffer needed, set the pbSignedDataMsg parameter to NULL and call the CryptSIPGetSignedDataMsg function. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `CRYPT_E_NO_MATCH`, `ERROR_BAD_FORMAT`, `ERROR_INVALID_PARAMETER`, `ERROR_INSUFFICIENT_BUFFER`, `TRUST_E_SUBJECT_FORM_UNKNOWN`, `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwEncodingTypeVal{};
std::uint32_t pcbSignedDataMsgVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPGetSignedDataMsg(nullptr, &pdwEncodingTypeVal, 0U, &pcbSignedDataMsgVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPLoad`

**Kind:** `Function` | **Ordinal:** `1220` | **RVA:** `0x45E10` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipload)

The SIP_DISPATCH_INFO structure. The exported functions must have been previously registered by calling the CryptSIPAddProvider function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (16 across corpus):** `appidapi!AipCalcHashFromFileHandle`, `codeintegrityaggregator!CalcSipHashFromFileName`, `crypt32!GetEmbeddedPKCS7`, `crypt32!CryptLoadSip`, `cryptui!I_GetSignature`, `mssign32!GetSignedMessageSignerInfoSubj`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPLoad(const GUID* pgSubject, std::uint32_t dwFlags, void* pSipDispatch)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pgSubject` | `const GUID*` | `in` | `8/4B` | A pointer to a GUID returned by calling the CryptSIPRetrieveSubjectGuid function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be set to zero. |
| 2 | `pSipDispatch` | `void*` | `inout` | `8/4B` | A pointer to a SIP_DISPATCH_INFO structure that contains pointers to SIP provider functions that are specific to the subject type. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPLoad(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPPutSignedDataMsg`

**Kind:** `Function` | **Ordinal:** `1221` | **RVA:** `0x10B5F0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipputsigneddatamsg)

The CryptSIPPutSignedDataMsg function stores an Authenticode signature in the target file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPPutSignedDataMsg(void* pSubjectInfo, std::uint32_t dwEncodingType, std::uint32_t* pdwIndex, std::uint32_t cbSignedDataMsg, std::uint8_t* pbSignedDataMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `in` | `8/4B` | Pointer to a SIP_SUBJECTINFO structure that contains information about the message subject. |
| 1 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | The encoding type of the message. This can be a combination of one or more of the following values. |
| 2 | `pdwIndex` | `std::uint32_t*` | `out` | `8/4B` | Pointer to the message index. |
| 3 | `cbSignedDataMsg` | `std::uint32_t` | `in` | `4/4B` | Length, in bytes, of the buffer pointed to by the pbSignedDataMsg parameter. |
| 4 | `pbSignedDataMsg` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the buffer that contains the message. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError . Some possible error codes follow.
- **Possible Error / Status Codes:** `ERROR_BAD_FORMAT`, `ERROR_INVALID_PARAMETER`, `TRUST_E_SUBJECT_FORM_UNKNOWN`, `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pdwIndexVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPPutSignedDataMsg(nullptr, 0U, &pdwIndexVal, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPRemoveProvider`

**Kind:** `Function` | **Ordinal:** `1222` | **RVA:** `0x63570` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipremoveprovider)

The CryptSIPRemoveProvider function removes registry details of a Subject Interface Package (SIP) DLL file added by a previous call to the CryptSIPAddProvider function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!_Guid2Sz`, `crypt32!CryptUnregisterOIDFunction`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `appxsip!sub_180022A98`, `esdsip!DllUnregisterServer`, `pwrshsip!DllUnregisterServer`, `wintrust!mssip32DllRegisterServer`, `wintrust!mssip32DllUnregisterServer`, `wshext!DllUnregisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPRemoveProvider(GUID* pgProv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pgProv` | `GUID*` | `in` | `8/4B` | A pointer to the GUID that identifies the SIP DLL to remove. |

- **Returns:** The return value is TRUE if the function succeeds; FALSE if the function fails. If the function fails, call the GetLastError function to determine the reason for failure.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPRemoveProvider(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPRemoveSignedDataMsg`

**Kind:** `Function` | **Ordinal:** `1223` | **RVA:** `0x10B6E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipremovesigneddatamsg)

The CryptSIPRemoveSignedDataMsg function removes a specified Authenticode signature.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPRemoveSignedDataMsg(void* pSubjectInfo, std::uint32_t dwIndex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `in` | `8/4B` | A pointer to a SIP_SUBJECTINFO structure that contains information about the message subject. |
| 1 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and should be set to zero. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPRemoveSignedDataMsg(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPRetrieveSubjectGuid`

**Kind:** `Function` | **Ordinal:** `1224` | **RVA:** `0x45460` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipretrievesubjectguid)

The CryptSIPRetrieveSubjectGuid function retrieves a GUID based on the header information in a specified file. The GUID is used by the CryptSIPLoad function to load the subject interface package (SIP) implementation for the given file type.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetFileSizeEx`, `crypt32!I_CryptGetMaxHeaderBytesToMapRegValue`, `kernel32!CreateFileMappingA`, `kernelbase!MapViewOfFile`, `crypt32!CertCreateContext`, `ucrtbase!strcmp`, `crypt32!CertFreeCertificateContext`, `kernelbase!UnmapViewOfFile`, `kernelbase!CloseHandle`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Callers (6 across corpus):** `crypt32!GetEmbeddedPKCS7`, `cryptui!I_GetSignature`, `cryptuiwizard!sub_180009E54`, `mssign32!SignGetFileType`, `wintrust!_SetSubjectInfo`, `wintrust!GetAuthenticodeSha256Hash`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPRetrieveSubjectGuid(const wchar_t* fileName, HANDLE hFileIn, GUID* pgSubject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 1 | `hFileIn` | `HANDLE` | `in, opt` | `8/4B` | A handle to the file to check. |
| 2 | `pgSubject` | `GUID*` | `out` | `8/4B` | A GUID that identifies the subject. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `ERROR_USER_APC`, `ERROR_INVALID_PARAMETER`, `ERROR_FILE_HANDLE_REVOKED`, `ERROR_ALREADY_EXISTS`, `ERROR_DISK_FULL`, `ERROR_NEEDS_REMEDIATION`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPRetrieveSubjectGuid(L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPRetrieveSubjectGuidForCatalogFile`

**Kind:** `Function` | **Ordinal:** `1225` | **RVA:** `0x43FF0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipretrievesubjectguidforcatalogfile)

The CryptSIPRetrieveSubjectGuidForCatalogFile function retrieves the subject GUID associated with the specified file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetFileSizeEx`, `kernel32!CreateFileMappingA`, `crypt32!I_CryptGetMaxHeaderBytesToMapRegValue`, `kernelbase!MapViewOfFile`, `crypt32!_DetermineWhichPE`, `kernelbase!UnmapViewOfFile`, `kernelbase!CloseHandle`, `kernelbase!CreateFileW`, `kernelbase!GetLastError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Callers (6 across corpus):** `appidapi!AipCalcHashFromFileHandle`, `crypt32!CryptQueryObject`, `srpapi!AipCalcHashFromFileHandle`, `wintrust!_CatAdminCalcHashFromFileHandle`, `wintrust!I_CryptCATCDFEnumNextMember`, `wintrust!WTLogConfigCiScriptEvent2`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPRetrieveSubjectGuidForCatalogFile(const wchar_t* fileName, HANDLE hFileIn, GUID* pgSubject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the file. If the hFileIn parameter is set, the value in this parameter is ignored. |
| 1 | `hFileIn` | `HANDLE` | `in, opt` | `8/4B` | A handle to the file to check. This parameter must contain a valid handle if the FileName parameter is NULL . |
| 2 | `pgSubject` | `GUID*` | `out` | `8/4B` | A globally unique ID that identifies the subject. |

- **Returns:** The return value is TRUE if the function succeeds; otherwise, FALSE . If this function returns FALSE , additional error information can be obtained by calling the GetLastError function. GetLastError will return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `E_UNEXPECTED`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `ERROR_USER_APC`, `ERROR_FILE_HANDLE_REVOKED`, `ERROR_ALREADY_EXISTS`, `ERROR_DISK_FULL`, `ERROR_NEEDS_REMEDIATION`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSIPVerifyIndirectData`

**Kind:** `Function` | **Ordinal:** `1226` | **RVA:** `0x45AB0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/mssip/nf-mssip-cryptsipverifyindirectdata)

The CryptSIPVerifyIndirectData function validates the indirect hashed data against the supplied subject.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_Guid2Sz`, `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSIPVerifyIndirectData(void* pSubjectInfo, void* pIndirectData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubjectInfo` | `void*` | `in` | `8/4B` | A pointer to a SIP_SUBJECTINFO structure that contains information about the message subject. |
| 1 | `pIndirectData` | `void*` | `in` | `8/4B` | A pointer to a SIP_INDIRECT_DATA structure that contains information about the hashed subject information. |

- **Returns:** The return value is TRUE if the function succeeds; otherwise, FALSE . If this function returns FALSE , additional error information can be obtained by calling the GetLastError function. GetLastError will return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `TRUST_E_SUBJECT_FORM_UNKNOWN`, `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSIPVerifyIndirectData(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSetAsyncParam`

**Kind:** `Function` | **Ordinal:** `1227` | **RVA:** `0xD22A0` | **CC:** `stdcall` | **x86 stack:** `16B`

Build 26340 `CryptoAPI cryptographic` constant-return stub for `set async param` in `crypt32.dll` (accepts `4` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSetAsyncParam(void* hAsync, char* pszParamOid, void* pvParam, void* pfnFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsync` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing async storage. |
| 1 | `pszParamOid` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for param oid. |
| 2 | `pvParam` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv param storage. |
| 3 | `pfnFree` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing free storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char pszParamOidBuf[64]{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSetAsyncParam(nullptr, pszParamOidBuf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSetKeyIdentifierProperty`

**Kind:** `Function` | **Ordinal:** `1228` | **RVA:** `0x49250` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsetkeyidentifierproperty)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs. Microsoft may remove this API in future releases. The CryptSetKeyIdentifierProperty function sets the property of a specified key identifier. This function can set the property on the computer identified in pwszComputerName .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x20`, `dwFlags & 0x10`, `dwFlags & 0x2000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!ILS_ReadKeyIdElement`, `crypt32!DecodeKeyIdElement`, `crypt32!FreeKeyIdElement`, `crypt32!PkiDefaultCryptFree`, `crypt32!I_CryptIsAppContainerToken`, `ntdll!RtlSetLastWin32Error`, `crypt32!SetCallerProperty`, `crypt32!EncodeKeyIdElement`, `crypt32!ILS_WriteKeyIdElement`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `crypt32!SetCryptKeyIdentifierKeyProvInfoProperty`, `enterprisecsps!sub_1800A0AF4`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSetKeyIdentifierProperty(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, const void* pvData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pKeyIdentifier` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_HASH_BLOB containing the key identifier. |
| 1 | `dwPropId` | `std::uint32_t` | `in` | `4/4B` | Identifies the property to be set. The value of dwPropId determines the type and content of the pvData parameter. Any certificate property ID can be used. CERT_KEY_PROV_INFO_PROP_ID is the property of most interest. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The following flags can be set. They can be combined with a bitwise- OR operation. |
| 3 | `pwszComputerName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null -terminated string that contains the name of a remote computer that has the key identifier where the properties are set. |
| 4 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use and must be NULL . |
| 5 | `pvData` | `const void*` | `out` | `8/4B` | If dwPropId is CERT_KEY_PROV_INFO_PROP_ID, pvData points to a CRYPT_KEY_PROV_INFO structure containing the property of the key identifier. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSetKeyIdentifierProperty(nullptr, 0U, 0U, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSetOIDFunctionValue`

**Kind:** `Function` | **Ordinal:** `1229` | **RVA:** `0x611C0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsetoidfunctionvalue)

The CryptSetOIDFunctionValue function sets a value for the specified encoding type, function name, OID, and value name.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!FormatOIDFuncRegName`, `kernelbase!RegCreateKeyExA`, `kernelbase!RegSetValueExW`, `crypt32!PkiDefaultCryptFree`, `kernelbase!RegDeleteValueW`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_CloseRegistryKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (4 across corpus):** `crypt32!CryptRegisterDefaultOIDFunction`, `crypt32!CryptRegisterOIDFunction`, `crypt32!CryptRegisterOIDInfo`, `crypt32!CryptUnregisterDefaultOIDFunction`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSetOIDFunctionValue(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t dwValueType, const std::uint8_t* pbValueData, std::uint32_t cbValueData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function for which the encoding type, OID, and value name is being updated. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | If the high-order word of the object identifier (OID) is nonzero, pszOID is a pointer to either an OID string such as "2.5.29.1" or an ASCII string such as "file". |
| 3 | `pwszValueName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a Unicode string containing the name of the value to set. If a value with this name is not already present, the function creates it. |
| 4 | `dwValueType` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of information to be stored as the value's data. This parameter can be one of the following values. |
| 5 | `pbValueData` | `const std::uint8_t*` | `in` | `8/4B` | Points to a buffer containing the data to be stored for the specified value name. |
| 6 | `cbValueData` | `std::uint32_t` | `in` | `4/4B` | Specifies the size, in bytes, of the information pointed to by the pbValueData parameter. If the data is of type REG_SZ, REG_EXPAND_SZ, or REG_MULTI_SZ, the size must include the terminating NULL wide character. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `STATUS_NO_MEMORY`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptSetOIDFunctionValue(0U, "", "", L"", 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSignAndEncodeCertificate`

**Kind:** `Function` | **Ordinal:** `1230` | **RVA:** `0x199A0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsignandencodecertificate)

The CryptSignAndEncodeCertificate function encodes and signs a certificate, certificate revocation list (CRL), certificate trust list (CTL), or certificate request .

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~80 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `crypt32!CryptEncodeObjectEx`, `crypt32!CryptSignCertificate`, `crypt32!PkiNonzeroAlloc`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (13 across corpus):** `aadcloudap!CryptoHelper::ConstructCSR`, `aadtb!CertificateRequest::GenerateCSR`, `crypt32!_CreatePinRulesDiagCert`, `cryptnet!OcspConvertResponseToCrl`, `deviceregistration!sub_1800121F4`, `dmenrollengine!LegacyCreatePkcs10RequestFromKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSignAndEncodeCertificate(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `std::uintptr_t` | `in` | `8/4B` | A handle of the cryptographic service provider (CSP) to do the signature. This handle is an HCRYPTPROV handle that has been created by using the CryptAcquireContext function or an NCRYPT_KEY_HANDLE handle that has been created by using the NCryptOpenKey... |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | Identifies the private key to use from the provider's container. This must be one of the following values. This parameter is ignored if a CNG key is passed in the hCryptProvOrNCryptKey parameter. |
| 2 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. This can be the following value. |
| 3 | `structType` | `const char*` | `in` | `8/4B` | A pointer to a null-terminated ANSI string that contains the type of data to be encoded and signed. The following predefined lpszStructType constants are used with encode operations. |
| 4 | `pvStructInfo` | `const void*` | `in` | `8/4B` | The address of a structure that contains the data to be signed and encoded. The format of this structure is determined by the lpszStructType parameter. |
| 5 | `pSignatureAlgorithm` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ALGORITHM_IDENTIFIER structure that contains the object identifier (OID) of the signature algorithm and any additional parameters needed. |
| 6 | `pvHashAuxInfo` | `const void*` | `in` | `8/4B` | Reserved. Must be NULL . |
| 7 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the signed and encoded output. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 8 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `NTE_BAD_ALGID`, `CRYPT_E_BAD_ENCODE`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbEncodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSignAndEncodeCertificate(0ULL, 0U, 0U, "", nullptr, nullptr, nullptr, nullptr, &pcbEncodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSignAndEncryptMessage`

**Kind:** `Function` | **Ordinal:** `1231` | **RVA:** `0xD3BE0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsignandencryptmessage)

The CryptSignAndEncryptMessage function creates a hash of the specified content, signs the hash, encrypts the content, hashes the encrypted contents and the signed hash, and then encodes both the encrypted content and the signed hash. The result is the same as if the hash were first signed and then encrypted.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptSignMessage`, `crypt32!PkiAlloc`, `crypt32!CryptEncryptMessage`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSignAndEncryptMessage(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_SIGN_MESSAGE_PARA structure that contains the signature parameters. |
| 1 | `inputBuffer2` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ENCRYPT_MESSAGE_PARA structure containing encryption parameters. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Number of array elements in rgpRecipientCert . |
| 3 | `context` | `void*` | `in` | `8/4B` | Array of pointers to CERT_CONTEXT structures. Each structure is the certificate of an intended recipients of the message. |
| 4 | `inputData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing the content to be signed and encrypted. |
| 5 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbToBeSignedAndEncrypted buffer. |
| 6 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the encrypted and encoded message. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 7 | `pcbSignedAndEncryptedBlob` | `std::uint32_t*` | `inout` | `8/4B` | `std::uint32_t*` argument forwarded by `CryptSignAndEncryptMessage` directly into `CryptEncryptMessage` (slot 6) during CryptoAPI certificate or message processing. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_NO_KEY_PROPERTY`, `STATUS_WORKING_SET_LIMIT_RANGE`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSignAndEncryptMessage(nullptr, nullptr, 0U, nullptr, nullptr, 0U, nullptr, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSignCertificate`

**Kind:** `Function` | **Ordinal:** `1232` | **RVA:** `0x19450` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsigncertificate)

The CryptSignCertificate function signs the "to be signed" information in the encoded signed content.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptFindOIDInfo`, `crypt32!CryptHashCertificate`, `crypt32!PkiAsn1ReverseBytes`, `ncrypt!NCryptIsKeyHandle`, `ncrypt!NCryptTranslateHandle`, `crypt32!I_CryptCNGSignCertificate`, `kernelbase!GetLastError`, `ncrypt!NCryptFreeObject`, `ntdll!RtlSetLastWin32Error`, `cryptsp!CryptDestroyHash`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `certenroll!myCryptSignCertificate`, `crypt32!CertCreateSelfSignCertificate`, `crypt32!CryptSignAndEncodeCertificate`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSignCertificate(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncodedToBeSigned, std::uint32_t cbEncodedToBeSigned, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbSignature, std::uint32_t* pcbSignature)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `std::uintptr_t` | `in` | `8/4B` | Handle of the CSP that does the signature. This handle must be an HCRYPTPROV handle that has been created by using the CryptAcquireContext function or an NCRYPT_KEY_HANDLE handle that has been created by using the NCryptOpenKey function. |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | Identifies the private key to use from the provider's container. It can be AT_KEYEXCHANGE or AT_SIGNATURE. This parameter is ignored if an NCRYPT_KEY_HANDLE is used in the hCryptProvOrNCryptKey parameter. |
| 2 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 3 | `pbEncodedToBeSigned` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded content to be signed. |
| 4 | `cbEncodedToBeSigned` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encoded content, pbEncodedToBeSigned . |
| 5 | `pSignatureAlgorithm` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ALGORITHM_IDENTIFIER structure with a pszObjId member set to one of the following: szOID_RSA_MD5RSA szOID_RSA_SHA1RSA szOID_X957_SHA1DSA szOID_RSA_SSA_PSS szOID_ECDSA_SPECIFIED If the signature algorithm is a hash algorithm, the signature... |
| 6 | `pvHashAuxInfo` | `const void*` | `in` | `8/4B` | Not currently used. Must be NULL . |
| 7 | `pbSignature` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the signed hash of the content. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 8 | `pcbSignature` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbSignature parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `NTE_BAD_ALGID`, `E_INVALIDARG`, `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `STATUS_RXACT_STATE_CREATED`, `STATUS_THREAD_WAS_SUSPENDED`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t pcbSignatureVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSignCertificate(0ULL, 0U, 0U, nullptr, 0U, nullptr, nullptr, nullptr, &pcbSignatureVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSignMessage`

**Kind:** `Function` | **Ordinal:** `1233` | **RVA:** `0xA5C70` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsignmessage)

The CryptSignMessage function creates a hash of the specified content, signs the hash, and then encodes both the original message content and the signed hash.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!InitSignedMsgEncodeInfo`, `crypt32!EncodeMsg`, `crypt32!FreeSignerEncodeInfo`, `crypt32!FreeSignedCertAndCrl`
- **Callers (12 across corpus):** `certcli!myCryptSignMessage`, `certenroll!myCryptSignMessage`, `crypt32!CryptSignAndEncryptMessage`, `crypttpmeksvc!_EncodeKeyCertChain`, `diagtrack!Microsoft::Diagnostics::AadTicket::GetDeviceToken`, `dmcmnutils!DmMdmSign`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSignMessage(const void* pSignPara, std::int32_t fDetachedSignature, std::uint32_t cToBeSigned, const void* rgpbToBeSigned, void* rgcbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSignPara` | `const void*` | `in` | `8/4B` | A pointer to CRYPT_SIGN_MESSAGE_PARA structure containing the signature parameters. |
| 1 | `fDetachedSignature` | `std::int32_t` | `in` | `4/4B` | TRUE if this is to be a detached signature. Otherwise, FALSE . If this parameter is set to TRUE , only the signed hash is encoded in pbSignedBlob . Otherwise, both rgpbToBeSigned and the signed hash are encoded. |
| 2 | `cToBeSigned` | `std::uint32_t` | `in` | `4/4B` | Count of the number of array elements in rgpbToBeSigned and rgcbToBeSigned . This parameter must be set to one unless fDetachedSignature is set to TRUE . |
| 3 | `rgpbToBeSigned` | `const void*` | `in` | `8/4B` | Array of pointers to buffers that contain the contents to be signed. |
| 4 | `rgcbToBeSigned` | `void*` | `in` | `8/4B` | Array of sizes, in bytes, of the content buffers pointed to in rgpbToBeSigned . |
| 5 | `pbSignedBlob` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the encoded signed hash, if fDetachedSignature is TRUE , or to both the encoded content and signed hash if fDetachedSignature is FALSE . |
| 6 | `pcbSignedBlob` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD specifying the size, in bytes, of the pbSignedBlob buffer. When the function returns, this variable contains the size, in bytes, of the signed and encoded message. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_NO_KEY_PROPERTY`
```cpp
std::uint32_t pcbSignedBlobVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSignMessage(nullptr, 0, 0U, nullptr, nullptr, nullptr, &pcbSignedBlobVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptSignMessageWithKey`

**Kind:** `Function` | **Ordinal:** `1234` | **RVA:** `0xD3D40` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsignmessagewithkey)

The CryptSignMessageWithKey function signs a message by using a CSP's private key specified in the parameters. A placeholder SignerId is created and stored in the message.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `crypt32!CryptEncodeObjectEx`, `crypt32!PkiAlloc`, `crypt32!EncodeMsg`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptSignMessageWithKey(const void* pSignPara, const std::uint8_t* pbToBeSigned, std::uint32_t cbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSignPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_KEY_SIGN_MESSAGE_PARA structure that contains the signature parameters. |
| 1 | `pbToBeSigned` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer array that contains the message to be signed. |
| 2 | `cbToBeSigned` | `std::uint32_t` | `in` | `4/4B` | The number of array elements in the pbToBeSigned buffer array. |
| 3 | `pbSignedBlob` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the encoded signed message. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 4 | `pcbSignedBlob` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that indicates the size, in bytes, of the pbSignedBlob buffer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE). For extended error information, call GetLastError . The following lists the error codes most commonly returned by the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_NO_KEY_PROPERTY`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbSignedBlobVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptSignMessageWithKey(nullptr, nullptr, 0U, nullptr, &pcbSignedBlobVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptStringToBinaryA`

**Kind:** `Function` | **Ordinal:** `1235` | **RVA:** `0x472A0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptstringtobinarya)

The CryptStringToBinary function converts a formatted string into an array of bytes.

- **Internal Behavior / Modes:** Dispatches `switch (v14)` across 3 case(s) (incl. `0xD`, `0xC`, `9`); Checks flag/bitmask branch(es): `dwFlags & 0x20000000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `crypt32!_HexDecodeSimple`, `crypt32!Base64DecodeA`, `ntdll!strncmp`, `ntdll!RtlSetLastWin32Error`, `crypt32!_HexDecodeComplex`, `crypt32!SizeBase64Header`, `crypt32!_IsBase64WhiteSpace`, `crypt32!_DigToHex`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (30 across corpus):** `certca!myCryptStringToBinaryA`, `certpkicmdlet!sub_1800027C0`, `crypt32!DecodeBlobA`, `cryptext!CryptExtAddP7RW`, `cryptsvc!_ParsePinSha256Value`, `cryptuiwizard!sub_180016220`
- **Signature:** `std::int32_t CBNT_WINAPI CryptStringToBinaryA(const char* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszString` | `const char*` | `in` | `8/4B` | A pointer to a string that contains the formatted string to be converted. |
| 1 | `cchString` | `std::uint32_t` | `in` | `4/4B` | The number of characters of the formatted string to be converted, not including the terminating NULL character. If this parameter is zero, pszString is considered to be a null-terminated string. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the format of the string to be converted. This can be one of the following values. |
| 3 | `pbBinary` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that receives the returned sequence of bytes. If this parameter is NULL , the function calculates the length of the buffer needed and returns the size, in bytes, of required memory in the DWORD pointed to by pcbBinary . |
| 4 | `pcbBinary` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that, on entry, contains the size, in bytes, of the pbBinary buffer. |
| 5 | `pdwSkip` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD value that receives the number of characters skipped to reach the beginning of the -----BEGIN ...----- header. If no header is present, then the DWORD is set to zero. This parameter is optional and can be NULL if it is not needed. |
| 6 | `pdwFlags` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD value that receives the flags actually used in the conversion. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_DATA`, `ERROR_MORE_DATA`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBinaryVal{};
std::uint32_t pdwSkipVal{};
std::uint32_t pdwFlagsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptStringToBinaryA("", 0U, 0U, nullptr, &pcbBinaryVal, &pdwSkipVal, &pdwFlagsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptStringToBinaryW`

**Kind:** `Function` | **Ordinal:** `1236` | **RVA:** `0x46B10` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptstringtobinaryw)

The CryptStringToBinary function converts a formatted string into an array of bytes.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `kernelbase!LocalAlloc`, `kernelbase!GetACP`, `kernelbase!WideCharToMultiByte`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`, `crypt32!_HexDecodeSimple`, `crypt32!Base64DecodeA`, `crypt32!SizeBase64Header`, `ucrtbase!memmove`, `crypt32!StringCchPrintfA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (137 across corpus):** `aadcloudap!StringUtility::Base64Decode`, `aadcloudap!StringUtility::Base64UrlDecode`, `aadcloudap!StringUtility::IsValidBase64String`, `aadwamextension!StringUtility::Base64UrlDecode`, `apmon!Ncd::NBidi::TSchemaValue::SetResponseData`, `appxpackaging!Appx::Packaging::BlockMap::BlockMapXmlReader::Decode`
- **Signature:** `std::int32_t CBNT_WINAPI CryptStringToBinaryW(const wchar_t* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszString` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that contains the formatted string to be converted. |
| 1 | `cchString` | `std::uint32_t` | `in` | `4/4B` | The number of characters of the formatted string to be converted, not including the terminating NULL character. If this parameter is zero, pszString is considered to be a null-terminated string. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Indicates the format of the string to be converted. This can be one of the following values. |
| 3 | `pbBinary` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that receives the returned sequence of bytes. If this parameter is NULL , the function calculates the length of the buffer needed and returns the size, in bytes, of required memory in the DWORD pointed to by pcbBinary . |
| 4 | `pcbBinary` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that, on entry, contains the size, in bytes, of the pbBinary buffer. |
| 5 | `pdwSkip` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD value that receives the number of characters skipped to reach the beginning of the -----BEGIN ...----- header. If no header is present, then the DWORD is set to zero. This parameter is optional and can be NULL if it is not needed. |
| 6 | `pdwFlags` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a DWORD value that receives the flags actually used in the conversion. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_DATA`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pcbBinaryVal{};
std::uint32_t pdwSkipVal{};
std::uint32_t pdwFlagsVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptStringToBinaryW(L"", 0U, 0U, nullptr, &pcbBinaryVal, &pdwSkipVal, &pdwFlagsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUninstallDefaultContext`

**Kind:** `Function` | **Ordinal:** `1237` | **RVA:** `0xE6860` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptuninstalldefaultcontext)

Important This API is deprecated. New and existing software should start using Cryptography Next Generation APIs.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`, `WaitForSingleObject`.
- **Synchronization / Locks:** `EnterCriticalSection`, `WaitForSingleObject`, `Critical Section`, `Event / Wait`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `crypt32!I_CryptGetTls`, `kernelbase!CreateEventA`, `ntdll!RtlLeaveCriticalSection`, `kernelbase!WaitForSingleObject`, `kernelbase!CloseHandle`, `crypt32!I_CryptSetTls`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `cryptdlg!I_BuildChain`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUninstallDefaultContext(void* hDefaultContext, std::uint32_t dwFlags, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDefaultContext` | `void*` | `in` | `8/4B` | Handle of the context to be released. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. |
| 2 | `pvReserved` | `void*` | `in` | `8/4B` | Reserved for future use. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE) .If the function fails, the return value is zero (FALSE). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_ALREADY_EXISTS`, `ERROR_FILENAME_EXCED_RANGE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUninstallDefaultContext(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUnprotectData`

**Kind:** `Function` | **Ordinal:** `1238` | **RVA:** `0x92470` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dpapi/nf-dpapi-cryptunprotectdata)

The CryptUnprotectData function decrypts and does an integrity check of the data in a DATA_BLOB structure.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `dpapi!CryptUnprotectDataNoUI`, `kernelbase!LocalFree`, `crypt32!_CryptProtectPrompt`, `kernelbase!GetLastError`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlNtStatusToDosError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (191 across corpus):** `aadcloudap!CookieCache::Decrypt`, `aadcloudap!TokenBindingHelper::VerifyBindingKeyCreationInfo`, `aadtb!ProtectDataWin32::Unprotect`, `actioncenter!CCheckInternal::DecryptAndLoadSetting`, `adpsvc!sub_1800337E0`, `cdp!cdp::FromLocalKey`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUnprotectData(void* pDataIn, wchar_t** ppszDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataIn` | `void*` | `in` | `8/4B` | A pointer to a DATA_BLOB structure that holds the encrypted data. The DATA_BLOB structure's cbData member holds the length of the pbData member's byte string that contains the text to be encrypted. |
| 1 | `ppszDataDescr` | `wchar_t**` | `out, opt` | `8/4B` | A pointer to a string-readable description of the encrypted data included with the encrypted data. This parameter can be set to NULL . When you have finished using ppszDataDescr , free it by calling the LocalFree function. |
| 2 | `pOptionalEntropy` | `void*` | `in, opt` | `8/4B` | A pointer to a DATA_BLOB structure that contains a password or other additional entropy used when the data was encrypted. |
| 3 | `pvReserved` | `void*` | `in` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `pPromptStruct` | `void*` | `in, opt` | `8/4B` | A pointer to a CRYPTPROTECT_PROMPTSTRUCT structure that provides information about where and when prompts are to be displayed and what the content of those prompts should be. This parameter can be set to NULL . |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A DWORD value that specifies options for this function. This parameter can be zero, in which case no option is set, or the following flag. |
| 6 | `pDataOut` | `void*` | `out` | `8/4B` | A pointer to a DATA_BLOB structure where the function stores the decrypted data. When you have finished using the DATA_BLOB structure, free its pbData member by calling the LocalFree function. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_INVALID_DATA`, `ERROR_INVALID_PARAMETER`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUnprotectData(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUnprotectMemory`

**Kind:** `Forwarded` | **Ordinal:** `1239` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `DPAPI.CryptUnprotectMemory` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dpapi/nf-dpapi-cryptunprotectmemory)

The CryptUnprotectMemory function decrypts memory that was encrypted using the CryptProtectMemory function. (Forwarded directly from `crypt32!CryptUnprotectMemory` to `DPAPI.CryptUnprotectMemory`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `dpapi!CryptUnprotectMemory`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `dpapi!CryptUnprotectMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUnprotectMemory(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataIn` | `void*` | `inout` | `8/4B` | A pointer to the block of memory to decrypt. The cbData parameter specifies the number of bytes that the function will attempt to decrypt. |
| 1 | `cbDataIn` | `std::uint32_t` | `in` | `4/4B` | Number of bytes of memory pointed to by the pData parameter to decrypt. The number of bytes must be a multiple of the CRYPTPROTECTMEMORY_BLOCK_SIZE constant defined in Wincrypt.h. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following flags. You must specify the same flag when encrypting and decrypting the memory. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error information, call GetLastError .
- **Status and boundary behavior** Reports Win32 error via SetLastError() on failure.
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUnprotectMemory(nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUnregisterDefaultOIDFunction`

**Kind:** `Function` | **Ordinal:** `1240` | **RVA:** `0xDD6A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptunregisterdefaultoidfunction)

The CryptUnregisterDefaultOIDFunction removes the registration of a DLL containing the default function to be called for the specified encoding type and function name.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!GetDefaultDllList`, `crypt32!VerifyStackAvailable`, `crypt32!AdjustDefaultListLength`, `kernelbase!CompareStringW`, `crypt32!CryptSetOIDFunctionValue`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `cryptnet!RPORDllUnregisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUnregisterDefaultOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const wchar_t* pwszDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are being used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function being unregistered. |
| 2 | `pwszDll` | `const wchar_t*` | `in` | `8/4B` | Name of the DLL where the function is located. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUnregisterDefaultOIDFunction(0U, "", L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUnregisterOIDFunction`

**Kind:** `Function` | **Ordinal:** `1241` | **RVA:** `0x63350` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptunregisteroidfunction)

The CryptUnregisterOIDFunction function removes the registration of a DLL that contains the function to be called for the specified encoding type, function name, and OID.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `crypt32!FormatOIDFuncRegName`, `ntdll!RtlCreateUnicodeStringFromAsciiz`, `kernel32!lstrlenWStub`, `kernelbase!RegOpenKeyExW`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlFreeAnsiString`, `crypt32!PkiDefaultCryptFree`, `crypt32!ILS_CloseRegistryKey`, `kernelbase!RegDeleteKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (5 across corpus):** `crypt32!CryptSIPRemoveProvider`, `crypt32!CryptUnregisterOIDInfo`, `cryptdlg!DllUnregisterServer`, `cryptnet!RPORDllUnregisterServer`, `wintrust!ASNUnregisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUnregisterOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. Currently, only X509_ASN_ENCODING and PKCS_7_ASN_ENCODING are used; however, additional encoding types may be added in the future. |
| 1 | `pszFuncName` | `const char*` | `in` | `8/4B` | Name of the function being unregistered. |
| 2 | `pszOID` | `const char*` | `in` | `8/4B` | A pointer to the object identifier (OID) that corresponds to the name of the function being unregistered. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_2`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUnregisterOIDFunction(0U, "", "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUnregisterOIDInfo`

**Kind:** `Function` | **Ordinal:** `1242` | **RVA:** `0xDDD60` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptunregisteroidinfo)

The CryptUnregisterOIDInfo function removes the registration of a specified CRYPT_OID_INFO OID information structure. The structure to be unregistered is identified by the structure's pszOID and dwGroupId members.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!FormatOIDGroupString`, `crypt32!CryptUnregisterOIDFunction`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUnregisterOIDInfo(const void* pInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pInfo` | `const void*` | `in` | `8/4B` | Specifies the object identifier (OID) information for which the registration is to be removed. The group that the registration is removed for is specified by the dwGroupId member in the pInfo . |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_INVALID_PARAMETER_2`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptUnregisterOIDInfo(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptUpdateProtectedState`

**Kind:** `Forwarded` | **Ordinal:** `1243` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `DPAPI.CryptUpdateProtectedState` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dpapi/nf-dpapi-cryptupdateprotectedstate)

The CryptUpdateProtectedState function migrates the current user's master keys after the user's security identifier (SID) has changed. This function can be used to preserve encrypted data after a user has been moved from one domain to another. (Forwarded directly from `crypt32!CryptUpdateProtectedState` to `DPAPI.CryptUpdateProtectedState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `dpapi!CryptUpdateProtectedState`; Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `dpapi!CryptUpdateProtectedState`
- **Signature:** `std::int32_t CBNT_WINAPI CryptUpdateProtectedState(void* pOldSid, const wchar_t* pwszOldPassword, std::uint32_t dwFlags, std::uint32_t* pdwSuccessCount, std::uint32_t* pdwFailureCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pOldSid` | `void*` | `in` | `8/4B` | The address of a SID structure that contains the user's previous SID. This SID is used to locate the old master keys. |
| 1 | `pwszOldPassword` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the user's password before the SID was changed. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Not used. Must be zero. |
| 3 | `pdwSuccessCount` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD variable that receives the number of master keys that were successfully migrated. |
| 4 | `pdwFailureCount` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD variable that receives the number of master keys that could not be decrypted. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . For extended error information, call GetLastError . Some possible error codes include the following.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `ERROR_ENCRYPTION_FAILED`, `STATUS_RING_PREVIOUSLY_EMPTY`, `STATUS_TRANSLATION_COMPLETE`
```cpp
std::uint32_t pdwSuccessCountVal{};
std::uint32_t pdwFailureCountVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptUpdateProtectedState(nullptr, L"", 0U, &pdwSuccessCountVal, &pdwFailureCountVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyCertificateSignature`

**Kind:** `Function` | **Ordinal:** `1244` | **RVA:** `0xA9770` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifycertificatesignature)

The CryptVerifyCertificateSignature function verifies the signature of a certificate, certificate revocation list (CRL), or certificate request by using the public key in a CERT_PUBLIC_KEY_INFO structure. The function does not require access to a private key .

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CryptVerifyCertificateSignatureEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `certenroll!CertEnroll::CX509CertificateEncode::CheckPublicKeySi`, `tssrvlic!LSVerifyDecodeClientLicense`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyCertificateSignature(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, const void* pPublicKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle to the cryptographic service provider (CSP) used to verify the signature.This parameter's data type is HCRYPTPROV . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encrypt the subject. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 2 | `pbEncoded` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to an encoded BLOB of CERT_SIGNED_CONTENT_INFO content on which the signature is to be verified. |
| 3 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the encoded content in pbEncoded . |
| 4 | `pPublicKey` | `const void*` | `in` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure that contains the public key to use when verifying the signature. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `NTE_BAD_ALGID`, `NTE_BAD_SIGNATURE`, `E_INVALIDARG`, `CRYPT_E_ASN1_LARGE`, `CRYPT_E_BAD_ENCODE`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `STATUS_RXACT_STATE_CREATED`, `STATUS_THREAD_WAS_SUSPENDED`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyCertificateSignature(0ULL, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyCertificateSignatureEx`

**Kind:** `Function` | **Ordinal:** `1245` | **RVA:** `0x19B60` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifycertificatesignatureex)

The CryptVerifyCertificateSignatureEx function verifies the signature of a subject certificate, certificate revocation list , certificate request , or keygen request by using the issuer's public key . The function does not require access to a private key .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CryptDecodeObjectEx`, `crypt32!CryptFindOIDInfo`, `crypt32!CertGetCertificateContextProperty`, `crypt32!I_CryptCNGVerifyCertificateSignedContent`, `kernelbase!CompareStringW`, `crypt32!PkiDefaultCryptFree`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!I_CryptSetOrReturnStrongProperties`, `crypt32!I_CryptCAPI1VerifyCertificateSignedContent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (12 across corpus):** `certenroll!CertEnroll::CPkcs10::CheckSignature`, `crypt32!ChainGetSelfSignedStatus`, `crypt32!ChainGetSubjectStatus`, `crypt32!SelectCertFlagDisallowSelfSigned`, `crypt32!VerifyCertificateSignatureWithChainPubKeyParaInherit`, `crypt32!CryptVerifyCertificateSignature`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyCertificateSignatureEx(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, std::uint32_t dwSubjectType, void* pvSubject, std::uint32_t dwIssuerType, void* pvIssuer, std::uint32_t dwFlags, void* pvExtra)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProv` | `std::uintptr_t` | `in` | `8/4B` | This parameter is not used and should be set to NULL . Windows Server 2003 and Windows XP: A handle to the cryptographic service provider used to verify the signature.This parameter's data type is HCRYPTPROV . |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | The certificate encoding type that was used to encrypt the subject. The message encoding type identifier, contained in the high WORD of this value, is ignored by this function. This parameter can be the following currently defined certificate encoding type. |
| 2 | `dwSubjectType` | `std::uint32_t` | `in` | `4/4B` | The subject type. This parameter can be one of the following subject types. |
| 3 | `pvSubject` | `void*` | `in` | `8/4B` | A pointer to a structure of the type indicated by dwSubjectType that contains the signature to be verified. |
| 4 | `dwIssuerType` | `std::uint32_t` | `in` | `4/4B` | The issuer type. This parameter can be one of the following issuer types. Note If dwIssuerType is CRYPT_VERIFY_CERT_SIGN_ISSUER_NULL and the signature algorithm is a hashing algorithm, the signature is expected to contain only unencrypted hash octets. |
| 5 | `pvIssuer` | `void*` | `in` | `8/4B` | A pointer to a structure of the type indicated by the value of dwIssuerType . The structure contains access to the public key needed to verify the signature. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the function behavior. This can be zero or a bitwise OR of the following values. |
| 7 | `pvExtra` | `void*` | `inout, opt` | `8/4B` | Pointer to a CRYPT_VERIFY_CERT_SIGN_STRONG_PROPERTIES_INFO structure if the dwFlags parameter is set to CRYPT_VERIFY_CERT_SIGN_RETURN_STRONG_PROPERTIES_FLAG . You must call CryptMemFree to free the structure. |

- **Returns:** Returns nonzero if successful or zero otherwise. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `NTE_BAD_ALGID`, `NTE_BAD_SIGNATURE`, `E_INVALIDARG`, `CRYPT_E_ASN1_LARGE`, `CRYPT_E_BAD_ENCODE`, `ERROR_MORE_DATA`, `E_OUTOFMEMORY`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `CRYPT_E_NOT_FOUND`, `STATUS_RXACT_STATE_CREATED`, `STATUS_THREAD_WAS_SUSPENDED`, `STATUS_IMAGE_NOT_AT_BASE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyCertificateSignatureEx(0ULL, 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyDetachedMessageHash`

**Kind:** `Function` | **Ordinal:** `1246` | **RVA:** `0xD3FD0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifydetachedmessagehash)

The CryptVerifyDetachedMessageHash function verifies a detached hash .

- **Internal Behavior / Modes:** Straight-line execution (~25 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!DecodeHashMsg`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyDetachedMessageHash(const void* pHashPara, std::uint8_t* pbDetachedHashBlob, std::uint32_t cbDetachedHashBlob, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pHashPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_HASH_MESSAGE_PARA structure containing the hash parameters. |
| 1 | `pbDetachedHashBlob` | `std::uint8_t*` | `in` | `8/4B` | A pointer to the encoded, detached hash. |
| 2 | `cbDetachedHashBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the detached hash. |
| 3 | `cToBeHashed` | `std::uint32_t` | `in` | `4/4B` | Number of elements in the rgpbToBeHashed and rgcbToBeHashed arrays. |
| 4 | `rgpbToBeHashed` | `const void*` | `in` | `8/4B` | Array of pointers to content buffers to be hashed. |
| 5 | `rgcbToBeHashed` | `void*` | `in` | `8/4B` | Array of sizes, in bytes, for the content buffers pointed to by the elements of the rgcbToBeHashed array. |
| 6 | `pbComputedHash` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the computed hash. This parameter can be NULL if the newly created hash is not needed for additional processing, or to set the size of the hash for memory allocation purposes. |
| 7 | `pcbComputedHash` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD specifying the size, in bytes, of the pbComputedHash buffer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `CRYPT_E_UNEXPECTED_MSG_TYPE`, `E_INVALIDARG`, `ERROR_MORE_DATA`
```cpp
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyDetachedMessageHash(nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyDetachedMessageSignature`

**Kind:** `Function` | **Ordinal:** `1247` | **RVA:** `0xD4030` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifydetachedmessagesignature)

The CryptVerifyDetachedMessageSignature function verifies a signed message containing a detached signature or signatures.

- **Internal Behavior / Modes:** Straight-line execution (~31 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!DecodeMsg`
- **Callers (3 across corpus):** `mstscax!CTsRdpCertSignature::VerifySignature`, `tspubwmi!CTsRdpCertSignature::VerifySignature`, `tsworkspace!sub_180083F90`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyDetachedMessageSignature(const void* pVerifyPara, std::uint32_t dwSignerIndex, const std::uint8_t* pbDetachedSignBlob, std::uint32_t cbDetachedSignBlob, std::uint32_t cToBeSigned, void** rgpbToBeSigned, std::uint32_t* rgcbToBeSigned, void* ppSignerCert)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pVerifyPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_VERIFY_MESSAGE_PARA structure containing the verification parameters. |
| 1 | `dwSignerIndex` | `std::uint32_t` | `in` | `4/4B` | Index of the signature to be verified. A message might have several signers and this function can be called repeatedly, changing dwSignerIndex to verify other signatures. |
| 2 | `pbDetachedSignBlob` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a BLOB containing the encoded message signatures. |
| 3 | `cbDetachedSignBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the detached signature. |
| 4 | `cToBeSigned` | `std::uint32_t` | `in` | `4/4B` | Number of array elements in rgpbToBeSigned and rgcbToBeSigned . |
| 5 | `rgpbToBeSigned` | `void**` | `in` | `8/4B` | Array of pointers to buffers containing the contents to be hashed . |
| 6 | `rgcbToBeSigned` | `std::uint32_t*` | `in` | `8/4B` | Array of sizes, in bytes, for the content buffers pointed to in rgpbToBeSigned . |
| 7 | `ppSignerCert` | `void*` | `out, opt` | `8/4B` | A pointer to a pointer to a CERT_CONTEXT structure of a signer certificate. When you have finished using the certificate context, free it by calling the CertFreeCertificateContext function. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CRYPT_E_UNEXPECTED_MSG_TYPE`, `CRYPT_E_NO_SIGNER`, `NTE_BAD_ALGID`, `NTE_BAD_SIGNATURE`
```cpp
void* rgpbToBeSignedOut = nullptr;
std::uint32_t rgcbToBeSignedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyDetachedMessageSignature(nullptr, 0U, nullptr, 0U, 0U, &rgpbToBeSignedOut, &rgcbToBeSignedVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyMessageHash`

**Kind:** `Function` | **Ordinal:** `1248` | **RVA:** `0xD40B0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifymessagehash)

The CryptVerifyMessageHash function verifies the hash of specified content.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!DecodeHashMsg`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyMessageHash(const void* pHashPara, std::uint8_t* pbHashedBlob, std::uint32_t cbHashedBlob, std::uint8_t* pbToBeHashed, std::uint32_t* pcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pHashPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_HASH_MESSAGE_PARA structure containing hash parameters. |
| 1 | `pbHashedBlob` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer containing original content and its hash. |
| 2 | `cbHashedBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the original hash buffer. |
| 3 | `pbToBeHashed` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the original content that was hashed. This parameter can be NULL if the original content is not needed for additional processing, or to set the size of the original content for memory allocation purposes. |
| 4 | `pcbToBeHashed` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD specifying the size, in bytes, of the pbToBeHashed buffer. When the function returns, this variable contains the size, in bytes, of the original content copied to pbToBeHashed . |
| 5 | `pbComputedHash` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer to receive the computed hash. This parameter can be NULL if the created hash is not needed for additional processing, or to set the size of the original content for memory allocation purposes. |
| 6 | `pcbComputedHash` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a DWORD specifying the size, in bytes, of the pbComputedHash buffer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `CRYPT_E_UNEXPECTED_MSG_TYPE`, `E_INVALIDARG`, `ERROR_MORE_DATA`
```cpp
std::uint32_t pcbToBeHashedVal{};
std::uint32_t pcbComputedHashVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyMessageHash(nullptr, nullptr, 0U, nullptr, &pcbToBeHashedVal, nullptr, &pcbComputedHashVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyMessageSignature`

**Kind:** `Function` | **Ordinal:** `1249` | **RVA:** `0xA02E0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifymessagesignature)

The CryptVerifyMessageSignature function verifies a signed message's signature. This function should not be used to verify the signature of a detached message. You should use the CryptVerifyDetachedMessageSignature function to verify the signature of a detached message.

- **Internal Behavior / Modes:** Straight-line execution (~30 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!DecodeMsg`
- **Callers (8 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CCmsA`, `codeintegrityaggregator!VerifySignatureGetDecodedMessageBlob`, `manageci!VerifySignatureGetDecodedMessageBlob`, `tsgqec!sub_180009A4C`, `wintrust!LoadAuthrootCTL`, `wintrust!VerifySignatureGetDecodedMessageBlob`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyMessageSignature(const void* inputBuffer, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_VERIFY_MESSAGE_PARA structure that contains verification parameters. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | The index of the desired signature. There can be more than one signature. CryptVerifyMessageSignature can be called repeatedly, incrementing dwSignerIndex each time. |
| 2 | `inputData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the signed message. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the signed message buffer. |
| 4 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the decoded message. This parameter can be NULL if the decoded message is not needed for additional processing or to set the size of the message for memory allocation purposes. |
| 5 | `outValue` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the pbDecoded buffer. |
| 6 | `context` | `void*` | `out, opt` | `8/4B` | The address of a CERT_CONTEXT structure pointer that receives the certificate of the signer. |

- **Returns:** If the function succeeds, the function returns nonzero. This does not necessarily mean that the signature was verified.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_UNEXPECTED_MSG_TYPE`, `CRYPT_E_NO_SIGNER`, `NTE_BAD_ALGID`, `NTE_BAD_SIGNATURE`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyMessageSignature(nullptr, 0U, nullptr, 0U, nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyMessageSignatureWithKey`

**Kind:** `Function` | **Ordinal:** `1250` | **RVA:** `0xD4100` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifymessagesignaturewithkey)

The CryptVerifyMessageSignatureWithKey function verifies a signed message's signature by using specified public key information.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `crypt32!CryptMsgClose`, `crypt32!CryptMsgOpenToDecode`, `crypt32!CryptMsgUpdate`, `crypt32!CryptMsgGetParam`, `crypt32!AllocAndMsgGetParam`, `crypt32!CryptMsgControl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyMessageSignatureWithKey(const void* pVerifyPara, const void* pPublicKeyInfo, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob, std::uint8_t* pbDecoded, std::uint32_t* pcbDecoded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pVerifyPara` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_KEY_VERIFY_MESSAGE_PARA structure that contains verification parameters. |
| 1 | `pPublicKeyInfo` | `const void*` | `in` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure that contains the public key that is used to verify the signed message. If NULL , the signature is not verified. |
| 2 | `pbSignedBlob` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the signed message. |
| 3 | `cbSignedBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the signed message buffer. |
| 4 | `pbDecoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the decoded message. This parameter can be NULL if the decoded message is not needed for additional processing or to set the size of the message for memory allocation purposes. |
| 5 | `pcbDecoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that specifies the size, in bytes, of the pbDecoded buffer. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. For extended error information, call GetLastError . The following table shows the error codes most commonly returned by the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `E_INVALIDARG`, `CRYPT_E_UNEXPECTED_MSG_TYPE`, `CRYPT_E_NO_SIGNER`, `NTE_BAD_ALGID`, `NTE_BAD_SIGNATURE`, `E_OUTOFMEMORY`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_NOT_DECRYPTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbDecodedVal{};
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyMessageSignatureWithKey(nullptr, nullptr, nullptr, 0U, nullptr, &pcbDecodedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!CryptVerifyTimeStampSignature`

**Kind:** `Function` | **Ordinal:** `1251` | **RVA:** `0xFAF0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptverifytimestampsignature)

The CryptVerifyTimeStampSignature function validates the time stamp signature on a specified array of bytes.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!I_CryptVerifyTimeStampSignature`
- **Callers (1 across corpus):** `certenroll!Windows::Security::Cryptography::Certificates::CCmsS`
- **Signature:** `std::int32_t CBNT_WINAPI CryptVerifyTimeStampSignature(const std::uint8_t* pbTSContentInfo, std::uint32_t cbTSContentInfo, const std::uint8_t* pbData, std::uint32_t cbData, void* hAdditionalStore, void* ppTsContext, void* ppTsSigner, void* phStore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbTSContentInfo` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains time stamp content. |
| 1 | `cbTSContentInfo` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the buffer pointed to by the pbTSContentInfo parameter. |
| 2 | `pbData` | `const std::uint8_t*` | `in, opt` | `8/4B` | A pointer to an array of bytes on which to validate the time stamp signature. |
| 3 | `cbData` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the array pointed to by the pbData parameter. |
| 4 | `hAdditionalStore` | `void*` | `in, opt` | `8/4B` | The handle of an additional store to search for supporting Time Stamping Authority (TSA) signing certificates and certificate trust lists (CTLs). This parameter can be NULL if no additional store is to be searched. |
| 5 | `ppTsContext` | `void*` | `out` | `8/4B` | A pointer to a PCRYPT_TIMESTAMP_CONTEXT structure. When you have finished using the context, you must free it by calling the CryptMemFree function. |
| 6 | `ppTsSigner` | `void*` | `out, opt` | `8/4B` | A pointer to a PCERT_CONTEXT that receives the certificate of the signer. When you have finished using this structure, you must free it by passing this pointer to the CertFreeCertificateContext function. |
| 7 | `phStore` | `void*` | `out, opt` | `8/4B` | A pointer to a handle that receives the certificate store opened on CMS to search for supporting certificates. |

- **Returns:** If the function succeeds, the function returns TRUE . For extended error information, call the GetLastError function.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeCryptVerifyTimeStampSignature(nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CertChainEngineIsDisallowedCertificate`

**Kind:** `Function` | **Ordinal:** `1252` | **RVA:** `0x97070` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CertChainEngineIsDisallowedCertificate` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate chain engine is disallowed certificate; invokes `crypt32!CertGetCertificateContextProperty`, `crypt32!CCertChainEngine::Release`, `ntdll!RtlEnterCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `crypt32!CertGetCertificateContextProperty`, `crypt32!CCertChainEngine::Release`, `ntdll!RtlEnterCriticalSection`, `crypt32!CLruCache::FindEntry`, `ntdll!RtlLeaveCriticalSection`, `crypt32!operator new`, `crypt32!ICM_Free`, `crypt32!CDefaultChainEngineMgr::GetDefaultEngine`, `crypt32!SerialChainEngineIsDisallowedCertificate`, `crypt32!CLruEntry::Release`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `cryptnet!I_GetOcspSignerCert`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CertChainEngineIsDisallowedCertificate(void* context, const void* pCertContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `pCertContext` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying cert context input data. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `CRYPT_E_NOT_FOUND`, `ERROR_MORE_DATA`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertChainEngineIsDisallowedCertificate(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CertDiagControl`

**Kind:** `Function` | **Ordinal:** `1253` | **RVA:** `0x248D0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CertDiagControl` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate diag control; invokes `kernelbase!GetLastError`, `crypt32!I_CryptGetTls`, `crypt32!CertDiagSetTlsStr`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetLastError`, `crypt32!I_CryptGetTls`, `crypt32!CertDiagSetTlsStr`, `crypt32!I_WinVerifyTrustDiagEnd`, `crypt32!CertDiagPushEvent`, `ntdll!RtlSetLastWin32Error`, `crypt32!CertDiagXmlFormatActionElement`, `crypt32!SetProperty`, `crypt32!I_CryptCATAdminDiagEnumCatalogFromHashEnd`, `crypt32!CertDiagCheckEvent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (44 across corpus):** `crypt32!CryptDiagAddAction`, `cryptnet!AiaUrlRedirectCallBack`, `cryptnet!CTVOAgent::CompleteActiveRetrieval`, `cryptnet!CryptRetrieveObjectByUrlWithTimeout`, `cryptnet!CryptRetrieveObjectByUrlWithTimeoutThreadProc`, `cryptnet!GetBaseCrl`
- **Signature:** `void CBNT_WINAPI I_CertDiagControl(std::uint32_t flags, void* context, std::int64_t* outInt64)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `outInt64` | `std::int64_t*` | `out` | `8/4B` | Pointer (`std::int64_t*`) to caller-supplied storage receiving out int64 on output. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
    std::int64_t outInt64Val{};
if (auto res = CbNt::Layers::Crypt32::InvokeI_CertDiagControl(0U, nullptr, &outInt64Val); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CertFinishSslHandshake`

**Kind:** `Function` | **Ordinal:** `1254` | **RVA:** `0x56160` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `I_CertFinishSslHandshake` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate finish SSL handshake; invokes `ntdll!RtlSetLastWin32Error`, `crypt32!_ReleaseCertSslChainEntry`, `ntdll!RtlAcquireSRWLockExclusive`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `AcquireSRWLockExclusive`, `AcquireSRWLockShared`.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `AcquireSRWLockShared`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `crypt32!_ReleaseCertSslChainEntry`, `ntdll!RtlAcquireSRWLockExclusive`, `crypt32!CLruCache::FindEntry`, `crypt32!I_CryptTouchLruEntry`, `crypt32!CLruEntry::Release`, `ntdll!RtlReleaseSRWLockExclusive`, `ntdll!RtlAcquireSRWLockShared`, `ntdll!RtlReleaseSRWLockShared`, `crypt32!_UpdateSslTime`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `schannel!UpdateServerCertificateSerialChainProperty`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CertFinishSslHandshake(const void* inputBuffer, std::uint32_t flags, std::uint32_t flags2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertFinishSslHandshake(nullptr, 0U, 0U, 0);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CertProcessSslHandshake`

**Kind:** `Function` | **Ordinal:** `1255` | **RVA:** `0x56330` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `I_CertProcessSslHandshake` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate process SSL handshake; invokes `kernelbase!GetTickCount64`, `kernelbase!GetSystemTimeAsFileTime`, `kernelbase!InitOnceExecuteOnce`; reaches syscall(s) `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `AcquireSRWLockExclusive`.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `InitOnce`, `Interlocked Atomic`, `SRW Lock`
- **Direct Callees:** `kernelbase!GetTickCount64`, `kernelbase!GetSystemTimeAsFileTime`, `kernelbase!InitOnceExecuteOnce`, `crypt32!CryptHashCertificate2`, `ntdll!RtlAcquireSRWLockExclusive`, `crypt32!CLruCache::LockCache`, `ucrtbase!memcmp`, `crypt32!CLruCache::UnlockCache`, `crypt32!CLruEntry::Release`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (1 across corpus):** `schannel!CreateServerCertificateSerialChainProperty`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CertProcessSslHandshake(std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* outputBytes, std::uint32_t flags, void* context, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbEncoded` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb encoded storage. |
| 1 | `cbEncoded` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of encoded. |
| 2 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 5 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for CryptoAPI certificate routine `I_CertProcessSslHandshake`. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertProcessSslHandshake(nullptr, 0U, nullptr, 0U, nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CertProtectFunction`

**Kind:** `Function` | **Ordinal:** `1256` | **RVA:** `0x5B9D0` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `I_CertProtectFunction` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate protect function; invokes `crypt32!I_CertCltProtectFunction`, `kernelbase!GetProcAddress`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~26 decompiled lines.
- **Direct Callees:** `crypt32!I_CertCltProtectFunction`, `kernelbase!GetProcAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEventEx`
- **Callers (8 across corpus):** `crypt32!CCertChainEngine::GetAuthRootAutoUpdateCtl`, `crypt32!IPR_InitProtectedRootInfo`, `crypt32!IPR_LogCrypt32Event`, `crypt32!CCertChainEngine::RetrieveAuthRootAutoUpdateObjectBy`, `crypt32!RootStoreProvDeleteCert`, `crypt32!RootStoreProvWriteCert`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CertProtectFunction(std::uint32_t flags, std::uint32_t flags2, const wchar_t* wideText, HLOCAL pvData, std::int32_t pcbData, void* context, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 2 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 3 | `pvData` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying pv data. |
| 4 | `pcbData` | `std::int32_t` | `in` | `4/4B` | Count or size value (`std::int32_t`) specifying the extent of data. |
| 5 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 6 | `cryptValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `I_CertProtectFunction` directly into `I_CertCltProtectFunction` (slot 6) during CryptoAPI certificate processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_PROC_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_MOD_NOT_FOUND`, `ERROR_DLL_INIT_FAILED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_DLL_NOT_FOUND`, `STATUS_DLL_INIT_FAILED`, `STATUS_PROCEDURE_NOT_FOUND`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeI_CertProtectFunction(0U, 0U, L"", nullptr, 0, nullptr, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CertSrvProtectFunction`

**Kind:** `Function` | **Ordinal:** `1257` | **RVA:** `0x520B0` | **CC:** `stdcall` | **x86 stack:** `40B`

Routine `I_CertSrvProtectFunction` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate srv protect function; invokes `crypt32!IPR_IsPinRulesAutoUpdateDisabled`, `crypt32!IPR_IsAuthRootAutoUpdateDisabled`, `crypt32!SrvSyncAuthRootStoreWithCtlInCab`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!IPR_IsPinRulesAutoUpdateDisabled`, `crypt32!IPR_IsAuthRootAutoUpdateDisabled`, `crypt32!SrvSyncAuthRootStoreWithCtlInCab`, `rpcrt4!RpcImpersonateClient`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!RegOpenHKCUEx`, `crypt32!GetThreadTokenIntegrityLevel`, `rpcrt4!RpcRevertToSelf`, `crypt32!IPR_IsDisallowedCertAutoUpdateEnabled`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `cryptsvc!IsDisallowedCertAutoUpdateEnabled`, `cryptsvc!IsPinRulesAutoUpdateDisabled`, `cryptsvc!IsPreFetchDisabledForAutoUpdateUrl`, `cryptsvc!ProcessToBeRunTriggerJob`, `cryptsvc!ValidateAutoUpdateCabPreFetchContent`, `cryptsvc!s_SSCertProtectFunction`
- **Signature:** `std::uint32_t CBNT_WINAPI I_CertSrvProtectFunction(void* bindingHandle, std::uint32_t funcId, std::uint32_t flags, const wchar_t* inString, const std::uint8_t* inData, std::size_t inBytes, std::uint8_t** outData, std::uint32_t* outBytes, void* allocCallback, void* freeCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `funcId` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying func id. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `inString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying in string. |
| 4 | `inData` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying in data input data. |
| 5 | `inBytes` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of in bytes. |
| 6 | `outData` | `std::uint8_t**` | `out` | `8/4B` | Address of a pointer variable (`std::uint8_t**`) that receives the returned out data. |
| 7 | `outBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out bytes on output. |
| 8 | `allocCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing alloc callback storage. |
| 9 | `freeCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing free callback storage. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_UNEXPECTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint8_t* outDataOut = nullptr;
std::uint32_t outBytesVal{};
const auto res = CbNt::Layers::Crypt32::InvokeI_CertSrvProtectFunction(nullptr, 0U, 0U, L"", nullptr, 0ULL, &outDataOut, &outBytesVal, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CertSyncStore`

**Kind:** `Function` | **Ordinal:** `1258` | **RVA:** `0x7DDC0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CertSyncStore` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate sync store; invokes `crypt32!I_CertSyncStoreEx`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!I_CertSyncStoreEx`
- **Signature:** `std::int32_t CBNT_WINAPI I_CertSyncStore(void* context, void* hCertStore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `hCertStore` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing cert store storage. |

- **Returns:** Returns `std::int32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertSyncStore(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CertUpdateStore`

**Kind:** `Function` | **Ordinal:** `1259` | **RVA:** `0x9FDD0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `I_CertUpdateStore` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate update store; invokes `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (5 across corpus):** `crypt32!CCertChainEngine::GetAuthRootAutoUpdateCert`, `crypt32!OpenFilenameStoreProvW`, `cryptnet!CLdapStore::FillCacheStore`, `cryptnet!CRLCreateObjectContext`, `cryptnet!CreateObjectContext`
- **Signature:** `std::int32_t CBNT_WINAPI I_CertUpdateStore(void* destStore, void* sourceStore, std::uint32_t flags, void* reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `destStore` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing dest store storage. |
| 1 | `sourceStore` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing source store storage. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved ABI parameter (`void*`); ignored by the retired stub. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertUpdateStore(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CertWnfEnableFlushCache`

**Kind:** `Function` | **Ordinal:** `1260` | **RVA:** `0xE98B0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `I_CertWnfEnableFlushCache` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements certificate WNF enable flush cache; invokes `kernelbase!InitOnceExecuteOnce`; reaches syscall(s) `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `kernelbase!InitOnceExecuteOnce`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (1 across corpus):** `schannel!SchannelInit`
- **Signature:** `std::int32_t CBNT_WINAPI I_CertWnfEnableFlushCache()`

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CertWnfEnableFlushCache();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptAddRefLruEntry`

**Kind:** `Function` | **Ordinal:** `1261` | **RVA:** `0x9FDC0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptAddRefLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt add ref lru entry, taking 1 argument(s) including `outInt`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Signature:** `void CBNT_WINAPI I_CryptAddRefLruEntry(std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    std::int32_t outIntVal{};
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptAddRefLruEntry(&outIntVal); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptAddSmartCardCertToStore`

**Kind:** `Function` | **Ordinal:** `1262` | **RVA:** `0xE98E0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `I_CryptAddSmartCardCertToStore` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt add smart card certificate to store; invokes `crypt32!CertAddEncodedCertificateToStore`, `crypt32!CertSetCertificateContextProperty`, `crypt32!CertAddCertificateContextToStore`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertAddEncodedCertificateToStore`, `crypt32!CertSetCertificateContextProperty`, `crypt32!CertAddCertificateContextToStore`, `crypt32!CertFreeCertificateContext`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptAddSmartCardCertToStore(void* hCertStore, std::uintptr_t contextValue, std::uintptr_t contextValue2, const void* pvData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing cert store storage. |
| 1 | `cryptState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptAddSmartCardCertToStore` to read CryptoAPI certificate fields. |
| 2 | `cryptControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` CryptoAPI certificate argument consumed by `I_CryptAddSmartCardCertToStore` when dispatching through `CertAddEncodedCertificateToStore`. |
| 3 | `pvData` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pv data input data. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `CRYPT_E_EXISTS`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptAddSmartCardCertToStore(nullptr, 0ULL, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptAllocTls`

**Kind:** `Function` | **Ordinal:** `1263` | **RVA:** `0xA0CA0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `I_CryptAllocTls` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt alloc TLS; invokes `crypt32!I_CryptAllocTlsEx`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!I_CryptAllocTlsEx`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `cryptnet!RPORDllMain`
- **Signature:** `std::uint32_t CBNT_WINAPI I_CryptAllocTls()`

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptAllocTls();
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptAllocTlsEx`

**Kind:** `Function` | **Ordinal:** `1264` | **RVA:** `0x67420` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptAllocTlsEx` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt alloc TLS extended; invokes `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!PkiZeroAlloc`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `crypt32!PkiZeroAlloc`, `crypt32!PkiRealloc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (13 across corpus):** `crypt32!CertASNDllMain`, `crypt32!CertChainPolicyDllMain`, `crypt32!CertDiagDllMain`, `crypt32!CertHelperDllMain`, `crypt32!ChainDllMain`, `crypt32!CryptMsgDllMain`
- **Signature:** `std::uint32_t CBNT_WINAPI I_CryptAllocTlsEx(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for CryptoAPI certificate routine `I_CryptAllocTlsEx`. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptAllocTlsEx(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptCreateLruCache`

**Kind:** `Function` | **Ordinal:** `1265` | **RVA:** `0xC790` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptCreateLruCache` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt create lru cache; invokes `crypt32!operator new`, `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!operator new`, `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `crypt32!CLruCache::`scalar deleting destructor'`, `crypt32!Pki_InitializeCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (17 across corpus):** `crypt32!CCertObjectCache::CCertObjectCache`, `crypt32!CSSCtlObjectCache::CSSCtlObjectCache`, `crypt32!CallContextCreateCallObject`, `crypt32!CertDiagPrvCreateTls`, `crypt32!CreateAuthRootAutoUpdateMatchCaches`, `crypt32!CDefaultChainEngineMgr::CreateImpersonationCache`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptCreateLruCache(std::uintptr_t contextValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cryptState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptCreateLruCache` to read CryptoAPI certificate fields. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptCreateLruCache(0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptCreateLruEntry`

**Kind:** `Function` | **Ordinal:** `1266` | **RVA:** `0x5EE30` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `I_CryptCreateLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt create lru entry; invokes `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`, `crypt32!CLruEntry::`scalar deleting destructor'`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`, `crypt32!CLruEntry::`scalar deleting destructor'`, `crypt32!operator new`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (17 across corpus):** `crypt32!CCertObject::CCertObject`, `crypt32!CImpersonationEngine::CImpersonationEngine`, `crypt32!CSSCtlObject::CSSCtlObject`, `crypt32!CCertObjectCache::AddOcspCACert`, `crypt32!CCertObject::CacheEndObject`, `crypt32!I_CertProcessSslHandshake`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptCreateLruEntry(std::uintptr_t contextValue, void** pv, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cryptState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptCreateLruEntry` to read CryptoAPI certificate fields. |
| 1 | `pv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned pv. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* pvOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptCreateLruEntry(0ULL, &pvOut, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptDetachTls`

**Kind:** `Function` | **Ordinal:** `1267` | **RVA:** `0x67530` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptDetachTls` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt detach TLS; invokes `kernel32!TlsGetValue`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernel32!TlsGetValue`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `crypt32!CertChainPolicyDllMain`, `crypt32!CertDiagDllMain`, `crypt32!CertHelperDllMain`, `crypt32!I_CryptCAPI1HelperDllMain`, `crypt32!I_RegStoreDllMain`, `cryptnet!RPORDllMain`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptDetachTls(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptDetachTls(0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptDisableLruOfEntries`

**Kind:** `Function` | **Ordinal:** `1268` | **RVA:** `0xFB8F0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptDisableLruOfEntries` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt disable lru of entries; invokes `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::UnlockCache`.

- **Internal Behavior / Modes:** Straight-line execution (~9 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::UnlockCache`
- **Signature:** `void CBNT_WINAPI I_CryptDisableLruOfEntries(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptDisableLruOfEntries(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptEnableLruOfEntries`

**Kind:** `Function` | **Ordinal:** `1269` | **RVA:** `0xFB920` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptEnableLruOfEntries` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt enable lru of entries; invokes `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::PurgeLeastRecentlyUsed`, `crypt32!CLruCache::UnlockCache`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::PurgeLeastRecentlyUsed`, `crypt32!CLruCache::UnlockCache`
- **Signature:** `void CBNT_WINAPI I_CryptEnableLruOfEntries(void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptEnableLruOfEntries(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptEnumMatchingLruEntries`

**Kind:** `Function` | **Ordinal:** `1270` | **RVA:** `0x64DB0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptEnumMatchingLruEntries` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt enum matching lru entries; invokes `crypt32!CLruCache::NextMatchingEntry`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!CLruCache::NextMatchingEntry`
- **Callers (10 across corpus):** `crypt32!CCertIssuerList::CreateElement`, `crypt32!CryptObjectLocatorFlush`, `crypt32!CChainPathObject::FindAndAddIssuersByMatchType`, `crypt32!CCertChainEngine::FindAuthRootAutoUpdateMatchingCtlE`, `crypt32!CCertObjectCache::NextMatchingIssuerObject`, `crypt32!CChainPathObject::NextPathWithoutDuplicateKeyCheck`
- **Signature:** `void* CBNT_WINAPI I_CryptEnumMatchingLruEntries(void** entry)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `entry` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned entry. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* entryOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptEnumMatchingLruEntries(&entryOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptFindLruEntry`

**Kind:** `Function` | **Ordinal:** `1271` | **RVA:** `0x84960` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptFindLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt find lru entry; invokes `ucrtbase!memcmp`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `ucrtbase!memcmp`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtRaiseException`, `NtSetEventEx`, `NtSetInformationThread`
- **Callers (5 across corpus):** `cryptnet!CTVOCache::FindCacheEntry`, `cryptnet!CTVOAgent::GetTimeValidObject`, `cryptnet!CTVOAgent::GetTimeValidObjectByUrl`, `cryptoss!I_CertProcessVerifySct`, `cryptsvc!EnumUrlCacheEntryCallback`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptFindLruEntry(std::uintptr_t contextValue, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptFindLruEntry` to read CryptoAPI certificate fields. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptFindLruEntry(0ULL, &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptFindLruEntryData`

**Kind:** `Function` | **Ordinal:** `1272` | **RVA:** `0x55B30` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptFindLruEntryData` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt find lru entry data; invokes `crypt32!CLruCache::FindEntry`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CLruCache::FindEntry`
- **Callers (1 across corpus):** `wintrust!CCatalogCache::FindCachedState`
- **Signature:** `void* CBNT_WINAPI I_CryptFindLruEntryData(void* context, void* context2, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptFindLruEntryData(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptFindSmartCardCertInStore`

**Kind:** `Function` | **Ordinal:** `1273` | **RVA:** `0xE9A00` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `I_CryptFindSmartCardCertInStore` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt find smart card certificate in store; invokes `crypt32!CertFindCertificateInStore`, `kernelbase!LocalFree`, `crypt32!CertGetCertificateContextProperty`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CertFindCertificateInStore`, `kernelbase!LocalFree`, `crypt32!CertGetCertificateContextProperty`, `crypt32!PkiAlloc`, `kernelbase!CompareStringW`, `crypt32!PkiDefaultCryptFree`, `kernelbase!LocalAlloc`, `crypt32!CertFreeCertificateContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `const void* CBNT_WINAPI I_CryptFindSmartCardCertInStore(void* hCertStore, const void* pPrevCertContext, std::uintptr_t contextValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCertStore` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing cert store storage. |
| 1 | `pPrevCertContext` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying prev cert context input data. |
| 2 | `cryptState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptFindSmartCardCertInStore` to read CryptoAPI certificate fields. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `const void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `CRYPT_E_NOT_FOUND`, `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptFindSmartCardCertInStore(nullptr, nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptFlushLruCache`

**Kind:** `Function` | **Ordinal:** `1274` | **RVA:** `0x2BBC0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptFlushLruCache` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt flush lru cache; invokes `crypt32!CLruEntry::`scalar deleting destructor'`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `crypt32!CLruEntry::`scalar deleting destructor'`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtRaiseException`, `NtSetEventEx`, `NtSetInformationThread`
- **Callers (9 across corpus):** `crypt32!CCertChainEngine::CreateChainContextFromPathGraph`, `crypt32!CCertObjectCache::FlushObjects`, `crypt32!CCertChainEngine::GetChainContext`, `crypt32!CCertChainEngine::Resync`, `crypt32!_FlushCacheTriggerThreadCallback`
- **Signature:** `void CBNT_WINAPI I_CryptFlushLruCache(std::uintptr_t contextValue, char ch, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptFlushLruCache` to read CryptoAPI certificate fields. |
| 1 | `ch` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying ch. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptFlushLruCache(0ULL, char{}, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptFreeLruCache`

**Kind:** `Function` | **Ordinal:** `1275` | **RVA:** `0xEA00` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptFreeLruCache` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt free lru cache; invokes `crypt32!CLruCache::PurgeAllEntries`, `crypt32!CLruCache::`scalar deleting destructor'`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!CLruCache::PurgeAllEntries`, `crypt32!CLruCache::`scalar deleting destructor'`
- **Callers (10 across corpus):** `crypt32!CertChainPolicyDllMain`, `crypt32!CertSslHandshakeUninitialize`, `crypt32!CryptObjectLocatorRelease`, `crypt32!CDefaultChainEngineMgr::FlushDefaultEngine`, `crypt32!CDefaultChainEngineMgr::Uninitialize`, `crypt32!_ReleaseHpkpRulesContext`
- **Signature:** `void* CBNT_WINAPI I_CryptFreeLruCache(void* hMem, std::int32_t value, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hMem` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing mem storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptFreeLruCache(nullptr, 0, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptFreeTls`

**Kind:** `Function` | **Ordinal:** `1276` | **RVA:** `0x68180` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptFreeTls` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt free TLS; invokes `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiDefaultCryptFree`, `msasn1!ASN1_CloseDecoder`, `msasn1!ASN1_CloseEncoder`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (12 across corpus):** `crypt32!CertASNDllMain`, `crypt32!CertChainPolicyDllMain`, `crypt32!CertDiagDllMain`, `crypt32!CertHelperDllMain`, `crypt32!CryptMsgDllMain`, `crypt32!CryptPFXDllMain`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptFreeTls(std::uint32_t hAsn1Module, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsn1Module` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying asn1 module. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptFreeTls(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptGetAsn1Decoder`

**Kind:** `Function` | **Ordinal:** `1277` | **RVA:** `0xA390` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetAsn1Decoder` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get asn 1 decoder; invokes `kernel32!TlsGetValue`, `crypt32!PkiZeroAlloc`, `ntdll!RtlEnterCriticalSection`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `kernel32!TlsGetValue`, `crypt32!PkiZeroAlloc`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `msasn1!ASN1_CreateDecoder`, `ntdll!RtlSetLastWin32Error`, `crypt32!PkiRealloc`, `crypt32!PkiDefaultCryptFree`, `kernel32!TlsSetValueStub`, `ucrtbase!memset`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (27 across corpus):** `crypt32!ICM_GetCapiOIDInfoFromAlgidBlob`, `crypt32!ICM_GetDecoder`, `crypt32!ICM_GetPkcsSignerInfo`, `crypt32!ICM_GetSignerParam`, `crypt32!ICM_UpdateDecodingSignedData`, `crypt32!PfxGetProtectedPasswordBlobBySafeBag`
- **Signature:** `void* CBNT_WINAPI I_CryptGetAsn1Decoder(std::uint32_t hAsn1Module)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsn1Module` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying asn1 module. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetAsn1Decoder(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptGetAsn1Encoder`

**Kind:** `Function` | **Ordinal:** `1278` | **RVA:** `0xA6A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetAsn1Encoder` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get asn 1 encoder; invokes `crypt32!I_CryptGetAsn1Tls`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!I_CryptGetAsn1Tls`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `msasn1!ASN1_CreateEncoder`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (16 across corpus):** `crypt32!Asn1X509AllocAndEncodeAnyString`, `crypt32!Asn1X509NameInfoEncodeEx`, `crypt32!ICM_GetEncoder`, `crypt32!ICM_UpdateDecodingSignedData`, `crypt32!MakeEncodedContentInfo`, `crypt32!Asn1InfoEncodeEx`
- **Signature:** `void* CBNT_WINAPI I_CryptGetAsn1Encoder(std::uint32_t hAsn1Module)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsn1Module` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying asn1 module. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetAsn1Encoder(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptGetDefaultCryptProv`

**Kind:** `Function` | **Ordinal:** `1279` | **RVA:** `0x39E30` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetDefaultCryptProv` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get default crypt prov; invokes `ntdll!RtlEnterCriticalSection`, `cryptsp!CryptAcquireContextA`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `cryptsp!CryptAcquireContextA`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (13 across corpus):** `crypt32!ICM_CAPI1VerifySignature`, `crypt32!ICM_OpenToEncodeDigestedData`, `crypt32!I_CryptCAPI1VerifyCertificateSignedContent`, `crypt32!CertGetPublicKeyLength`, `crypt32!CryptHashCertificate`, `crypt32!CryptHashToBeSigned`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptGetDefaultCryptProv(std::int32_t dwValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwValue` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetDefaultCryptProv(0);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptGetDefaultCryptProvForEncrypt`

**Kind:** `Function` | **Ordinal:** `1280` | **RVA:** `0xE69E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptGetDefaultCryptProvForEncrypt` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get default crypt prov for encrypt; invokes `crypt32!LoadRSAEncryptAlgInfo`, `ntdll!RtlEnterCriticalSection`, `cryptsp!CryptAcquireContextA`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!LoadRSAEncryptAlgInfo`, `ntdll!RtlEnterCriticalSection`, `cryptsp!CryptAcquireContextA`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `crypt32!ICM_CAPI1DefaultExportKeyAgree`, `crypt32!ICM_CAPI1DefaultExportKeyTrans`, `crypt32!ICM_CAPI1DefaultGenContentEncryptKey`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptGetDefaultCryptProvForEncrypt(std::int32_t value, std::int32_t dwValue, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `dwValue` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetDefaultCryptProvForEncrypt(0, 0, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptGetFileVersion`

**Kind:** `Function` | **Ordinal:** `1281` | **RVA:** `0xC2200` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptGetFileVersion` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get file version; invokes `kernelbase!GetFileVersionInfoSizeExW`, `crypt32!PkiZeroAlloc`, `kernelbase!GetFileVersionInfoExW`; reaches syscall(s) `NtQueryInformationProcess`, `NtSetInformationProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetFileVersionInfoSizeExW`, `crypt32!PkiZeroAlloc`, `kernelbase!GetFileVersionInfoExW`, `kernelbase!VerQueryValueW`, `crypt32!PkiDefaultCryptFree`
- **Syscall Reach:** `NtQueryInformationProcess`, `NtSetInformationProcess`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtManageHotPatch`, `NtQueryDebugFilterState`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptGetFileVersion(const wchar_t* filename, std::uint32_t* outValue, std::uint32_t* outValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `filename` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying filename. |
| 1 | `cryptValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `I_CryptGetFileVersion` with CryptoAPI certificate output data. |
| 2 | `cryptValueOutPrimary` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `I_CryptGetFileVersion` with CryptoAPI certificate output data. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_INVALID_PARAMETER`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetFileVersion(L"", &outValueVal, &outValue2Val);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptGetLruEntryData`

**Kind:** `Function` | **Ordinal:** `1282` | **RVA:** `0x9FCB0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetLruEntryData` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get lru entry data; is called by `cryptnet!CTVOCache::FindCacheEntry`, `cryptnet!CTVOAgent::GetTimeValidObject`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (6 across corpus):** `cryptnet!CTVOCache::FindCacheEntry`, `cryptnet!CTVOAgent::GetTimeValidObject`, `cryptnet!CTVOAgent::GetTimeValidObjectByUrl`, `cryptoss!I_CertProcessVerifySct`, `cryptsvc!EnumUrlCacheEntryCallback`, `cryptsvc!_WalkFreeCacheFileEntryCallback`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptGetLruEntryData(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cryptState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptGetLruEntryData` to read CryptoAPI certificate fields. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetLruEntryData(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptGetLruEntryIdentifier`

**Kind:** `Function` | **Ordinal:** `1283` | **RVA:** `0xFB980` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetLruEntryIdentifier` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get lru entry identifier, taking 1 argument(s) including `cryptTarget`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptGetLruEntryIdentifier(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cryptTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` CryptoAPI certificate argument supplied to `I_CryptGetLruEntryIdentifier` (slot 0). |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetLruEntryIdentifier(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptGetOssGlobal`

**Kind:** `Function` | **Ordinal:** `1284` | **RVA:** `0xE9C30` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `CryptoAPI X.509/ASN.1` constant-return stub for `i crypt get oss global` in `crypt32.dll` (accepts `1` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void* CBNT_WINAPI I_CryptGetOssGlobal(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptGetOssGlobal` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `ERROR_INVALID_FUNCTION`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetOssGlobal(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_CryptGetTls`

**Kind:** `Function` | **Ordinal:** `1285` | **RVA:** `0x31B50` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptGetTls` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt get TLS; invokes `kernel32!TlsGetValue`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `kernel32!TlsGetValue`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`, `crypt32!PkiRealloc`, `crypt32!PkiZeroAlloc`, `crypt32!PkiDefaultCryptFree`, `kernel32!TlsSetValueStub`, `ucrtbase!memset`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (28 across corpus):** `crypt32!DefaultChainEngineMgrOnImpersonationEngineRemoval`, `crypt32!EnumPhysicalStore`, `crypt32!GetCertDiagPinRulesInfo`, `crypt32!CDefaultChainEngineMgr::GetDefaultCurrentImpersonate`, `crypt32!I_CertDiagSetRevocationCertAndIssuer`, `crypt32!I_CertDiagSetSourceUrlProperty`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptGetTls(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptGetTls(0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptInsertLruEntry`

**Kind:** `Function` | **Ordinal:** `1286` | **RVA:** `0x5EC90` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptInsertLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt insert lru entry; invokes `crypt32!CLruCache::PurgeLeastRecentlyUsed`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `crypt32!CLruCache::PurgeLeastRecentlyUsed`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlEnterCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtRaiseException`, `NtSetEventEx`, `NtSetInformationThread`
- **Callers (18 across corpus):** `crypt32!CCertObjectCache::AddIssuerObject`, `crypt32!CCertObjectCache::AddOcspCACert`, `crypt32!CreateAuthRootAutoUpdateMatchCaches`, `crypt32!CCertChainEngine::CreateChainContextFromPathGraph`, `crypt32!CDefaultChainEngineMgr::GetDefaultCurrentImpersonate`, `crypt32!SSCtlPopulateCacheFromCertStore`
- **Signature:** `void CBNT_WINAPI I_CryptInsertLruEntry(std::int32_t* entry, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `entry` | `std::int32_t*` | `inout` | `8/4B` | Pointer (`std::int32_t*`) referencing entry storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
    std::int32_t entryVal{};
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptInsertLruEntry(&entryVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptInstallAsn1Module`

**Kind:** `Function` | **Ordinal:** `1287` | **RVA:** `0x66720` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptInstallAsn1Module` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt install asn 1 module; invokes `crypt32!I_CryptAllocTlsEx`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `crypt32!I_CryptAllocTlsEx`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `wintrust!ASNDllMain`
- **Signature:** `std::uint32_t CBNT_WINAPI I_CryptInstallAsn1Module(void* pMod, std::uint32_t dwFlags, void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMod` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mod storage. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv reserved storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptInstallAsn1Module(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptInstallOssGlobal`

**Kind:** `Function` | **Ordinal:** `1288` | **RVA:** `0xE9C30` | **CC:** `stdcall` | **x86 stack:** `12B`

Build 26340 `CryptoAPI X.509/ASN.1` constant-return stub for `i crypt install oss global` in `crypt32.dll` (accepts `3` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptInstallOssGlobal(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptInstallOssGlobal` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptInstallOssGlobal` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 2 | `reservedAbiFieldSecondary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptInstallOssGlobal` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_FUNCTION`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptInstallOssGlobal(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptReadTrustedPublisherDWORDValueFromRegistry`

**Kind:** `Function` | **Ordinal:** `1289` | **RVA:** `0x4ED90` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptReadTrustedPublisherDWORDValueFromRegistry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt read trusted publisher DWORD value from registry; invokes `kernelbase!RegOpenKeyExW`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_CloseRegistryKey`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `kernelbase!RegOpenKeyExW`, `ntdll!RtlSetLastWin32Error`, `crypt32!ILS_CloseRegistryKey`, `crypt32!RegOpenHKCUEx`, `crypt32!RegCloseHKCU`, `crypt32!ILS_ReadDWORDValueFromRegistry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (2 across corpus):** `crypt32!EnumPhysicalStore`, `wintrust!I_FillProviderData`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_CryptReadTrustedPublisherDWORDValueFromRegistry(const std::uint16_t* inputWords, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 1 | `cryptValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `I_CryptReadTrustedPublisherDWORDValueFromRegistry` with CryptoAPI certificate output data. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(nullptr, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_CryptRegisterSmartCardStore`

**Kind:** `Function` | **Ordinal:** `1290` | **RVA:** `0xD22A0` | **CC:** `stdcall` | **x86 stack:** `20B`

Build 26340 `CryptoAPI X.509/ASN.1` constant-return stub for `i crypt register smart card store` in `crypt32.dll` (accepts `5` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptRegisterSmartCardStore(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptRegisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptRegisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 2 | `reservedAbiFieldSecondary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptRegisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 3 | `reservedAbiFieldTertiary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptRegisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |
| 4 | `reservedAbiFieldQuaternary` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptRegisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptRegisterSmartCardStore(0ULL, 0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptReleaseLruEntry`

**Kind:** `Function` | **Ordinal:** `1291` | **RVA:** `0xAED0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptReleaseLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt release lru entry; invokes `crypt32!CLruEntry::`scalar deleting destructor'`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~8 decompiled lines.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `crypt32!CLruEntry::`scalar deleting destructor'`
- **Callers (43 across corpus):** `crypt32!CCertObject::~CCertObject`, `crypt32!CImpersonationEngine::~CImpersonationEngine`, `crypt32!CSSCtlObject::~CSSCtlObject`, `crypt32!CCertIssuerList::AddIssuer`, `crypt32!CCertObjectCache::AddKnownStoreCert`, `crypt32!CCertObjectCache::AddOcspCACert`
- **Signature:** `void CBNT_WINAPI I_CryptReleaseLruEntry(HLOCAL item)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `item` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying item. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptReleaseLruEntry(nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptRemoveLruEntry`

**Kind:** `Function` | **Ordinal:** `1292` | **RVA:** `0xA1F00` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptRemoveLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt remove lru entry; invokes `crypt32!CLruCache::RemoveEntry`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `crypt32!CLruCache::RemoveEntry`
- **Callers (10 across corpus):** `crypt32!CCertIssuerList::CreateElement`, `crypt32!CImpersonationEngine::Logoff`, `crypt32!CChainPathObject::NextPathWithoutDuplicateKeyCheck`, `crypt32!I_FreeCryptObjectElementAndRemoveFromTable`, `cryptnet!CTVOAgent::GetTimeValidObjectByUrl`, `cryptnet!CTVOCache::RemoveCacheEntry`
- **Signature:** `void CBNT_WINAPI I_CryptRemoveLruEntry(void** outPointer, char ch, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `ch` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying ch. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    void* outPointerOut = nullptr;
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptRemoveLruEntry(&outPointerOut, char{}, nullptr); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptSetTls`

**Kind:** `Function` | **Ordinal:** `1293` | **RVA:** `0x24520` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptSetTls` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt set TLS; invokes `kernel32!TlsGetValue`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `kernel32!TlsGetValue`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlEnterCriticalSection`, `crypt32!PkiRealloc`, `crypt32!PkiZeroAlloc`, `crypt32!PkiDefaultCryptFree`, `kernel32!TlsSetValueStub`, `ucrtbase!memset`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (13 across corpus):** `crypt32!CChainPathObject::CalculateRevocationStatus`, `crypt32!DefaultChainEngineMgrOnImpersonationEngineRemoval`, `crypt32!EnumPhysicalStore`, `crypt32!CDefaultChainEngineMgr::GetDefaultCurrentImpersonate`, `crypt32!I_CertGetCertificateSerialChain`, `crypt32!CertDiagSetFileNameHashTls`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptSetTls(std::int32_t value, HLOCAL started)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `started` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying started. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptSetTls(0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptTouchLruEntry`

**Kind:** `Function` | **Ordinal:** `1294` | **RVA:** `0x56C90` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `I_CryptTouchLruEntry` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt touch lru entry; invokes `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::UnlockCache`.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 1 loop(s) across ~32 decompiled lines.
- **Direct Callees:** `crypt32!CLruCache::LockCache`, `crypt32!CLruCache::UnlockCache`
- **Callers (6 across corpus):** `crypt32!I_CertFinishSslHandshake`, `crypt32!_GetSiteHpkpRulesEntry`, `crypt32!_IsNewTraceLogPinRulesCert`, `crypt32!_IsTraceLogThirdPartyChain`, `cryptnet!CTVOAgent::GetTimeValidObject`, `cryptoss!I_CertProcessVerifySct`
- **Signature:** `void CBNT_WINAPI I_CryptTouchLruEntry(void* entry, char ch)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `entry` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing entry storage. |
| 1 | `ch` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying ch. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::Crypt32::InvokeI_CryptTouchLruEntry(nullptr, char{}); !res.has_value()) { /* handle load error */ }
```

### `crypt32!I_CryptUninstallAsn1Module`

**Kind:** `Function` | **Ordinal:** `1295` | **RVA:** `0xA69A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `I_CryptUninstallAsn1Module` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt uninstall asn 1 module; invokes `crypt32!I_CryptFreeTls`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!I_CryptFreeTls`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `wintrust!ASNDllMain`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptUninstallAsn1Module(std::uint32_t hAsn1Module)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAsn1Module` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying asn1 module. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptUninstallAsn1Module(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptUninstallOssGlobal`

**Kind:** `Function` | **Ordinal:** `1296` | **RVA:** `0xE9C30` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `CryptoAPI X.509/ASN.1` constant-return stub for `i crypt uninstall oss global` in `crypt32.dll` (accepts `1` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptUninstallOssGlobal(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptUninstallOssGlobal` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_FUNCTION`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptUninstallOssGlobal(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptUnregisterSmartCardStore`

**Kind:** `Function` | **Ordinal:** `1297` | **RVA:** `0xD22A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `CryptoAPI X.509/ASN.1` constant-return stub for `i crypt unregister smart card store` in `crypt32.dll` (accepts `1` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `false`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI I_CryptUnregisterSmartCardStore(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `std::uintptr_t` | `in` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `I_CryptUnregisterSmartCardStore` in CryptoAPI certificate; callers should pass zero for calling-convention compatibility. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptUnregisterSmartCardStore(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!I_CryptWalkAllLruCacheEntries`

**Kind:** `Function` | **Ordinal:** `1298` | **RVA:** `0x9B210` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `I_CryptWalkAllLruCacheEntries` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements crypt walk all lru cache entries; is called by `cryptsvc!_FreeCacheFileEntries`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 2 loop(s) across ~25 decompiled lines.
- **Callers (1 across corpus):** `cryptsvc!_FreeCacheFileEntries`
- **Signature:** `void** CBNT_WINAPI I_CryptWalkAllLruCacheEntries(std::uintptr_t contextValue, void* callback2, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `I_CryptWalkAllLruCacheEntries` to read CryptoAPI certificate fields. |
| 1 | `callback2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback2 storage. |
| 2 | `__int64Primary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `I_CryptWalkAllLruCacheEntries` directly into `callback` (slot 0) during CryptoAPI certificate processing. |

- **Returns:** `void**`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_CryptWalkAllLruCacheEntries(0ULL, nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!I_PFXDecrypt`

**Kind:** `Function` | **Ordinal:** `1299` | **RVA:** `0xA2E20` | **CC:** `stdcall` | **x86 stack:** `36B`

Routine `I_PFXDecrypt` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements PFX decrypt; invokes `crypt32!CryptGetOIDFunctionAddress`, `kernelbase!GetLastError`, `ucrtbase!strcmp`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `crypt32!CryptGetOIDFunctionAddress`, `kernelbase!GetLastError`, `ucrtbase!strcmp`, `crypt32!PFX_GetMap`, `crypt32!PFX_DecodeParam`, `crypt32!PFX_InitDecrypt`, `kernelbase!LocalAlloc`, `crypt32!PFX_InitDecryptKey`, `bcrypt!BCryptDecrypt`, `bcrypt!BCryptDestroyKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `crypt32!Decrypt_Private_Key`, `crypt32!PfxImportBlob`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_PFXDecrypt(const char* pszOID, std::uintptr_t contextValue, std::uint32_t flags, std::uint8_t* pbInput, std::size_t uBytes, std::uint8_t* pbOutput, std::uint32_t* pcbResult, const wchar_t* wideCharStr, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszOID` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying oid. |
| 1 | `cryptAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `I_PFXDecrypt` directly into `PFX_DecodeParam` (slot 1) during CryptoAPI certificate processing. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb input storage. |
| 4 | `uBytes` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of bytes. |
| 5 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving pb output on output. |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result on output. |
| 7 | `wideCharStr` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide char str. |
| 8 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::Crypt32::InvokeI_PFXDecrypt("", 0ULL, 0U, nullptr, 0ULL, nullptr, &pcbResultVal, L"", 0);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_PFXHMAC`

**Kind:** `Function` | **Ordinal:** `1300` | **RVA:** `0x73450` | **CC:** `stdcall` | **x86 stack:** `40B`

Routine `I_PFXHMAC` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements PFXHMAC; invokes `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `bcrypt!BCryptHashData`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `crypt32!CryptGetOIDFunctionAddress`, `crypt32!CryptFreeOIDFunctionAddress`, `bcrypt!BCryptHashData`, `kernelbase!LocalAlloc`, `bcrypt!BCryptFinishHash`, `bcrypt!BCryptDestroyHash`, `kernelbase!LocalFree`, `kernelbase!GetLastError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `crypt32!PfxExportBlob`, `crypt32!PfxImportBlob`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_PFXHMAC(const char* pszOID, const wchar_t* wideCharStr, std::int32_t value, HLOCAL item, std::uintptr_t contextValue, std::int32_t value2, std::uint8_t* pbInput, std::size_t cbInput, void** outPointer, std::size_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszOID` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying oid. |
| 1 | `wideCharStr` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide char str. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `item` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying item. |
| 4 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `I_PFXHMAC` directly into `ppvFuncAddr` (slot 6) during CryptoAPI certificate processing. |
| 5 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 6 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb input storage. |
| 7 | `cbInput` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of input. |
| 8 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 9 | `size` | `std::size_t*` | `in` | `8/4B` | Pointer (`std::size_t*`) referencing size storage. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_FILE_NOT_FOUND`, `EINVAL`, `ERANGE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `S_FALSE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* outPointerOut = nullptr;
std::size_t sizeVal{};
const auto res = CbNt::Layers::Crypt32::InvokeI_PFXHMAC("", L"", 0, nullptr, 0ULL, 0, nullptr, 0ULL, &outPointerOut, &sizeVal);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!I_PFXImportCertStoreEx`

**Kind:** `Function` | **Ordinal:** `1019` | **RVA:** `0xAE490` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `I_PFXImportCertStoreEx` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements PFX import certificate store extended; invokes `crypt32!PfxGetFriendlyFlagName`, `crypt32!WPP_SF_DS`, `ntdll!RtlSetLastWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!PfxGetFriendlyFlagName`, `crypt32!WPP_SF_DS`, `ntdll!RtlSetLastWin32Error`, `kernelbase!GetLastError`, `crypt32!CertOpenStore`, `crypt32!PfxGetOnlyNotEncryptedCertificates`, `crypt32!PfxGetProtectedPasswordBlob`, `ntdll!RtlEndStrongEnumerationHashTable`, `crypt32!PfxGetPassword`, `crypt32!PfxImportBlob`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `crypt32!OpenPKCS12StoreProv`, `crypt32!I_CreateCryptPfxElement`, `crypt32!PFXImportCertStore`, `crypt32!PFXVerifyPassword`
- **Signature:** `void* CBNT_WINAPI I_PFXImportCertStoreEx(void* context, void* context2, const std::uint16_t* inputWords, std::uint32_t flags, void* context3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`, `E_UNEXPECTED`, `ERROR_NOT_ENOUGH_MEMORY`, `CRYPT_E_PENDING_CLOSE`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokeI_PFXImportCertStoreEx(nullptr, nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!PFXExportCertStore`

**Kind:** `Function` | **Ordinal:** `1301` | **RVA:** `0x72260` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-pfxexportcertstore)

The PFXExportCertStore function exports the certificates and, if available, the associated private keys from the referenced certificate store. This is an old function kept for compatibility with Internet Explorer 4.0 clients. New applications should use the PfxExportCertStoreEx function that provides enhanced private key security.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `crypt32!_GetIterationCount`, `crypt32!PFXExportCertStoreWithDescriptor`
- **Signature:** `std::int32_t CBNT_WINAPI PFXExportCertStore(void* hStore, void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hStore` | `void*` | `in` | `8/4B` | Handle of the certificate store containing the certificates to be exported. |
| 1 | `pPFX` | `void*` | `inout` | `8/4B` | A pointer to a CRYPT_DATA_BLOB structure to contain the PFX packet with the exported certificates and keys. |
| 2 | `szPassword` | `const wchar_t*` | `in` | `8/4B` | String password used to encrypt and verify the PFX packet. When you have finished using the password, clear the password from memory by calling the SecureZeroMemory function. For more information about protecting passwords, see Handling Passwords . |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flag values can be set to any combination of the following. |

- **Returns:** Returns TRUE (nonzero) if the function succeeds, and FALSE (zero) if the function fails. For extended error information, call GetLastError .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXExportCertStore(nullptr, nullptr, L"", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!PFXExportCertStore2`

**Kind:** `Function` | **Ordinal:** `1302` | **RVA:** `0x100470` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `PFXExportCertStore2` in the CryptoAPI certificate and PKI library (`crypt32.dll`) implements PFX export certificate store 2; invokes `crypt32!PFXExportCertStoreWithDescriptor`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!PFXExportCertStoreWithDescriptor`
- **Signature:** `std::uintptr_t CBNT_WINAPI PFXExportCertStore2(void* context, void* context2, const void* inputBuffer, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXExportCertStore2(nullptr, nullptr, nullptr, 0);
if (res.has_value()) { /* consume *res */ }
```

### `crypt32!PFXExportCertStoreEx`

**Kind:** `Function` | **Ordinal:** `1303` | **RVA:** `0x723C0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-pfxexportcertstoreex)

The PFXExportCertStoreEx function exports the certificates and, if available, their associated private keys from the referenced certificate store. This function replaces the older PfxExportCertStore function. It should be used for its enhanced private key security. The PFX BLOB created by this function is protected by a password.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x20`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlEndStrongEnumerationHashTable`, `crypt32!_GetIterationCount`, `crypt32!PFXExportCertStoreWithDescriptor`, `crypt32!PfxCreateRandomPassword`, `crypt32!GetPbes2AlgParams`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `certenroll!CertEnroll::CX509Enrollment::CreatePFX`, `certpkicmdlet!sub_1800081A8`, `crypt32!SaveAsPKCS12`, `cryptuiwizard!sub_18001138C`, `fvecerts!FveCertWritePfxFromCertContext`, `netprovisionsp!sub_180002648`
- **Signature:** `std::int32_t CBNT_WINAPI PFXExportCertStoreEx(void* hStore, void* pPFX, const wchar_t* szPassword, void* pvPara, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hStore` | `void*` | `in` | `8/4B` | Handle of the certificate store containing the certificates to be exported. |
| 1 | `pPFX` | `void*` | `inout` | `8/4B` | A pointer to a CRYPT_DATA_BLOB structure to contain the PFX packet with the exported certificates and keys. |
| 2 | `szPassword` | `const wchar_t*` | `in` | `8/4B` | String password used to encrypt and verify the PFX packet. When you have finished using the password, clear the password from memory by calling the SecureZeroMemory function. For more information about protecting passwords, see Handling Passwords . |
| 3 | `pvPara` | `void*` | `in` | `8/4B` | This parameter must be NULL if the dwFlags parameter does not contain PKCS12_PROTECT_TO_DOMAIN_SIDS or PKCS12_EXPORT_PBES2_PARAMS . |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flag values can be set to any combination of the following. |

- **Returns:** Returns TRUE (nonzero) if the function succeeds, and FALSE (zero) if the function fails. For extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXExportCertStoreEx(nullptr, nullptr, L"", nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!PFXImportCertStore`

**Kind:** `Function` | **Ordinal:** `1304` | **RVA:** `0xAE460` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-pfximportcertstore)

The PFXImportCertStore function imports a PFX BLOB and returns the handle of a store that contains certificates and any associated private keys.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!I_PFXImportCertStoreEx`
- **Callers (8 across corpus):** `certenroll!myPFXImportCertStore`, `certenroll!EnrollLoadTestRootCertContext`, `certpkicmdlet!ImportPFXCertificate`, `cryptuiwizard!CryptUIWizImportInternal`, `fvecerts!FveCertGetCertContextFromPfx`, `netprovisionsp!sub_180003A04`
- **Signature:** `void* CBNT_WINAPI PFXImportCertStore(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pPFX` | `void*` | `in` | `8/4B` | A pointer to a CRYPT_DATA_BLOB) structure that contains a PFX packet with the exported and encrypted certificates and keys. |
| 1 | `szPassword` | `const wchar_t*` | `in` | `8/4B` | A string password used to decrypt and verify the PFX packet. Whether set to a string of length greater than zero or set to an empty string or to NULL, this value must be exactly the same as the value that was used to encrypt the packet. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The *dwFlags* parameter can be one of the following values: |

- **Returns:** If the function succeeds, the function returns a handle to a certificate store that contains the imported certificates, including available private keys.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXImportCertStore(nullptr, L"", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `crypt32!PFXIsPFXBlob`

**Kind:** `Function` | **Ordinal:** `1305` | **RVA:** `0x44400` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-pfxispfxblob)

The PFXIsPFXBlob function attempts to decode the outer layer of a BLOB as a PFX packet.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `crypt32!IsRealPFXBlob`, `crypt32!IsNetscapePFXBlob`
- **Callers (6 across corpus):** `certenroll!myImportPFX`, `certpkicmdlet!ImportPFXCertificate`, `crypt32!I_CryptQueryObject`, `fvecerts!FveCertGetCertContextFromPfx`, `netprovisionsp!sub_180003A04`, `xboxnetapisvc!CertStore::CreateMemoryStore`
- **Signature:** `std::int32_t CBNT_WINAPI PFXIsPFXBlob(void* pPFX)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pPFX` | `void*` | `in` | `8/4B` | A pointer to a CRYPT_DATA_BLOB structure that the function will attempt to decode as a PFX packet. |

- **Returns:** The function returns TRUE if the BLOB can be decoded as a PFX packet. If the outer layer of the BLOB cannot be decoded as a PFX packet, the function returns FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXIsPFXBlob(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `crypt32!PFXVerifyPassword`

**Kind:** `Function` | **Ordinal:** `1306` | **RVA:** `0x100490` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-pfxverifypassword)

The PFXVerifyPassword function attempts to decode the outer layer of a BLOB as a Personal Information Exchange (PFX) packet and to decrypt it with the given password. No data from the BLOB is imported. The PFX format is also known as the Public-Key Cryptography Standards #12 (PKCS #12) format.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `crypt32!I_PFXImportCertStoreEx`
- **Callers (2 across corpus):** `cryptuiwizard!CryptUIWizImportInternal`, `cryptuiwizard!sub_1800172C0`
- **Signature:** `std::int32_t CBNT_WINAPI PFXVerifyPassword(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pPFX` | `void*` | `in` | `8/4B` | A pointer to a CRYPT_DATA_BLOB structure that the function will attempt to decode as a PFX packet. |
| 1 | `szPassword` | `const wchar_t*` | `in` | `8/4B` | String password to be checked. For this function to succeed, this password must be exactly the same as the password used to encrypt the packet. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. |

- **Returns:** The function return TRUE if the password appears correct; otherwise, it returns FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::Crypt32::InvokePFXVerifyPassword(nullptr, L"", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```
