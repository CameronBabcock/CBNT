# CBNT Tier 3 `sechost.dll` Reference (`SecHostExports.h` — `246` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `sechost.dll` (`CbNt::Layers::SecHost`).

**Total Documented Entries:** `246` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `sechost!Ordinal_1000`

**Kind:** `OrdinalOnly` | **Ordinal:** `1000` | **RVA:** `0x52780` | **CC:** `stdcall` | **x86 stack:** `16B`

Undocumented ordinal-only routine (`Ordinal_1000`) in `sechost.dll`; delegates to `sechost!EtwpLookupTracelogContext`; invoked by `tdh!CRealtimeStream::GetStreamProperties`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!EtwpLookupTracelogContext`
- **Callers (1 across corpus):** `tdh!CRealtimeStream::GetStreamProperties`
- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_1000(std::uint64_t traceHandle, std::uint32_t* eventsLostCount, std::uint32_t* buffersLostCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceHandle` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying trace handle. |
| 1 | `eventsLostCount` | `std::uint32_t*` | `inout, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving events lost count on output. |
| 2 | `buffersLostCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving buffers lost count on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t eventsLostCountVal{};
std::uint32_t buffersLostCountVal{};
const auto res = CbNt::Layers::SecHost::InvokeOrdinal_1000(0ULL, &eventsLostCountVal, &buffersLostCountVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!Ordinal_1001`

**Kind:** `OrdinalOnly` | **Ordinal:** `1001` | **RVA:** `0x53980` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_1001`) in `sechost.dll`.

- **Internal Behavior / Modes:** Dispatches `switch (BYTE2(v4))` across 10 case(s) (incl. `1`, `3`, `4`, `0xA`, `0xB`, `0x14`).
- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_1001(void* context, std::uint32_t flags, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::SecHost::InvokeOrdinal_1001(nullptr, 0U, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!Ordinal_1002`

**Kind:** `OrdinalOnly` | **Ordinal:** `1002` | **RVA:** `0x53990` | **CC:** `stdcall` | **x86 stack:** `20B`

Undocumented ordinal-only routine (`Ordinal_1002`) in `sechost.dll`; delegates to `sechost!EtwpMapEventToEventRecord`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!EtwpMapEventToEventRecord`
- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_1002(void* context, std::uint8_t* outputData, std::int32_t value, void* context2, void* context3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 4 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOrdinal_1002(nullptr, nullptr, 0, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditComputeEffectivePolicyBySid`

**Kind:** `Function` | **Ordinal:** `1005` | **RVA:** `0x5ADF0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditcomputeeffectivepolicybysid)

The AuditComputeEffectivePolicyBySid function computes the effective audit policy for one or more subcategories for the specified security principal. The function computes effective audit policy by combining system audit policy with per-user policy.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsarQueryAuditPolicy`, `ntdll!RtlNtStatusToDosError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `advapi32!AuditComputeEffectivePolicyBySidStub`, `advapi32!AuditComputeEffectivePolicyByToken`, `bfe!WfpAuditPolicyNotifyOnChange`, `ikeext!WfpAuditPolicyNotifyOnChange`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditComputeEffectivePolicyBySid(void* pSid, const void* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSid` | `void*` | `in` | `8/4B` | A pointer to the SID structure associated with the principal for which to compute effective audit policy. Per-user policy for group SIDs is not currently supported. |
| 1 | `pSubCategoryGuids` | `const void*` | `in` | `8/4B` | A pointer to an array of GUID values that specify the subcategories for which to compute effective audit policy. For a list of defined subcategories, see Auditing Constants . |
| 2 | `dwPolicyCount` | `std::uint32_t` | `in` | `4/4B` | The number of elements in each of the pSubCategoryGuids and ppAuditPolicy arrays. |
| 3 | `ppAuditPolicy` | `void*` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to AUDIT_POLICY_INFORMATION structures and the structures themselves. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_FILE_NOT_FOUND`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditComputeEffectivePolicyBySid(nullptr, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditEnumerateCategories`

**Kind:** `Function` | **Ordinal:** `1006` | **RVA:** `0x5AF90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditenumeratecategories)

The AuditEnumerateCategories function enumerates the available audit-policy categories.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`, `ntdll!memmove`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `advapi32!AuditEnumerateCategoriesStub`, `auditpolcore!sub_18000A79C`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditEnumerateCategories(void** ppAuditCategoriesArray, std::uint32_t* pdwCountReturned)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppAuditCategoriesArray` | `void**` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to GUID structures and the structures themselves. |
| 1 | `pdwCountReturned` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the number of elements in the ppAuditCategoriesArray array. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
void* ppAuditCategoriesArrayOut = nullptr;
std::uint32_t pdwCountReturnedVal{};
const auto res = CbNt::Layers::SecHost::InvokeAuditEnumerateCategories(&ppAuditCategoriesArrayOut, &pdwCountReturnedVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditEnumeratePerUserPolicy`

**Kind:** `Function` | **Ordinal:** `1007` | **RVA:** `0x5B0C0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditenumerateperuserpolicy)

The AuditEnumeratePerUserPolicy function enumerates users for whom per-user auditing policy is specified.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `advapi32!AuditEnumeratePerUserPolicyStub`, `auditpolcore!AdtRemoveAllUsers`, `auditpolcore!sub_180003B80`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditEnumeratePerUserPolicy(void* ppAuditSidArray)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppAuditSidArray` | `void*` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to POLICY_AUDIT_SID_ARRAY structures and the structures themselves. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditEnumeratePerUserPolicy(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditEnumerateSubCategories`

**Kind:** `Function` | **Ordinal:** `1008` | **RVA:** `0x5B130` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditenumeratesubcategories)

The AuditEnumerateSubCategories function enumerates the available audit-policy subcategories.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`, `ntdll!memmove`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `advapi32!AuditEnumerateSubCategoriesStub`, `auditpolcore!sub_18000A79C`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditEnumerateSubCategories(const void* pAuditCategoryGuid, std::uint8_t bRetrieveAllSubCategories, void** ppAuditSubCategoriesArray, std::uint32_t* pdwCountReturned)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuditCategoryGuid` | `const void*` | `in` | `8/4B` | The GUID of an audit-policy category for which subcategories are enumerated. If the value of the bRetrieveAllSubCategories parameter is TRUE , this parameter is ignored. |
| 1 | `bRetrieveAllSubCategories` | `std::uint8_t` | `in` | `1/1B` | TRUE to enumerate all audit-policy subcategories; FALSE to enumerate only the subcategories of the audit-policy category specified by the pAuditCategoryGuid parameter. |
| 2 | `ppAuditSubCategoriesArray` | `void**` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to GUID structures and the structures themselves. |
| 3 | `pdwCountReturned` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the number of audit-policy subcategories returned in the ppAuditSubCategoriesArray array. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
void* ppAuditSubCategoriesArrayOut = nullptr;
std::uint32_t pdwCountReturnedVal{};
const auto res = CbNt::Layers::SecHost::InvokeAuditEnumerateSubCategories(nullptr, 0U, &ppAuditSubCategoriesArrayOut, &pdwCountReturnedVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditFree`

**Kind:** `Function` | **Ordinal:** `1009` | **RVA:** `0x265B0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditfree)

The AuditFree function frees the memory allocated by audit functions for the specified buffer.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (111 across corpus):** `advapi32!AuditFreeStub`, `advapi32!AuditLookupCategoryNameA`, `advapi32!AuditLookupSubCategoryNameA`, `advapi32!CredFreeStub`, `advapi32!CredIsMarshaledCredentialA`, `auditpolcore!AdtRemoveAllUsers`
- **Signature:** `void CBNT_WINAPI AuditFree(void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `void*` | `in` | `8/4B` | A pointer to the buffer to free. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::SecHost::InvokeAuditFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `sechost!AuditLookupCategoryNameW`

**Kind:** `Function` | **Ordinal:** `1010` | **RVA:** `0x5B280` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditlookupcategorynamew)

The AuditLookupCategoryName function retrieves the display name of the specified audit-policy category.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalAlloc`, `ntdll!memmove`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `advapi32!AuditLookupCategoryNameA`, `advapi32!AuditLookupCategoryNameWStub`, `auditpolcore!sub_18000A79C`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditLookupCategoryNameW(const void* pAuditCategoryGuid, void* ppszCategoryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuditCategoryGuid` | `const void*` | `in` | `8/4B` | A pointer to a GUID structure that specifies an audit-policy category. |
| 1 | `ppszCategoryName` | `void*` | `out` | `8/4B` | The address of a pointer to a null-terminated string that contains the display name of the audit-policy category specified by the pAuditCategoryGuid function. When you have finished using this string, free it by calling the AuditFree function. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditLookupCategoryNameW(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditLookupSubCategoryNameW`

**Kind:** `Function` | **Ordinal:** `1011` | **RVA:** `0x5B3E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditlookupsubcategorynamew)

The AuditLookupSubCategoryName function retrieves the display name of the specified audit-policy subcategory.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalAlloc`, `ntdll!memmove`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `advapi32!AuditLookupSubCategoryNameA`, `advapi32!AuditLookupSubCategoryNameWStub`, `auditpolcore!sub_18000A79C`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditLookupSubCategoryNameW(const void* pAuditSubCategoryGuid, void* ppszSubCategoryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuditSubCategoryGuid` | `const void*` | `in` | `8/4B` | A pointer to a GUID structure that specifies an audit-policy subcategory. |
| 1 | `ppszSubCategoryName` | `void*` | `out` | `8/4B` | The address of a pointer to a null-terminated string that contains the display name of the audit-policy subcategory specified by the pAuditSubCategoryGuid parameter. When you have finished using this string, free it by calling the AuditFree function. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditLookupSubCategoryNameW(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditQueryGlobalSaclW`

**Kind:** `Function` | **Ordinal:** `1012` | **RVA:** `0x5B540` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditqueryglobalsaclw)

The AuditQueryGlobalSacl function retrieves a global system access control list (SACL) that delegates access to the audit messages. Updating the global SACL requires the SeSecurityPrivilege which protects the global SACL from being updated by any user without administrator privileges.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlInitUnicodeString`, `sechost!AuditpQueryGlobalSacl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `advapi32!AuditQueryGlobalSaclWStub`, `auditpolcore!sub_18000416C`, `auditpolcore!sub_18000AAFC`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditQueryGlobalSaclW(const wchar_t* objectTypeName, void* acl)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectTypeName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string specifying the type of object being accessed. This parameter must be either "File" or "Key", depending on whether the object is a file or registry. This string appears in any audit message that the function generates. |
| 1 | `acl` | `void*` | `out` | `8/4B` | A pointer to an ACL structure that contains the SACL information. This should be freed later by calling the LocalFree function. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditQueryGlobalSaclW(L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditQueryPerUserPolicy`

**Kind:** `Function` | **Ordinal:** `1013` | **RVA:** `0x5B5B0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditqueryperuserpolicy)

The AuditQueryPerUserPolicy function retrieves per-user audit policy in one or more audit-policy subcategories for the specified principal.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsarQueryAuditPolicy`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `advapi32!AuditQueryPerUserPolicyStub`, `auditpolcore!sub_18000BE50`, `auditpolcore!sub_18000BED0`, `wpd_ci!BuildAuditPolicyACL`, `wpdbusenum!sub_1800045B0`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditQueryPerUserPolicy(void* pSid, const void* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSid` | `void*` | `in` | `8/4B` | A pointer to the SID structure associated with the principal for which to query audit policy. Per-user policy for group SIDs is not currently supported. |
| 1 | `pSubCategoryGuids` | `const void*` | `in` | `8/4B` | A pointer to an array of GUID values that specify the subcategories for which to query audit policy. For a list of defined audit-policy subcategories, see Auditing Constants . |
| 2 | `dwPolicyCount` | `std::uint32_t` | `in` | `4/4B` | The number of elements in each of the pSubCategoryGuids and ppAuditPolicy arrays. |
| 3 | `ppAuditPolicy` | `void*` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to AUDIT_POLICY_INFORMATION structures and the structures themselves. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditQueryPerUserPolicy(nullptr, nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditQuerySecurity`

**Kind:** `Function` | **Ordinal:** `1014` | **RVA:** `0x5B620` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditquerysecurity)

The AuditQuerySecurity function retrieves security descriptor that delegates access to audit policy.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!AuditQuerySecurityStub`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditQuerySecurity(std::uint32_t securityInformation, void* ppSecurityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `securityInformation` | `std::uint32_t` | `in` | `4/4B` | A SECURITY_INFORMATION value that specifies which parts of the security descriptor this function sets. |
| 1 | `ppSecurityDescriptor` | `void*` | `out` | `8/4B` | The address of a pointer to a well-formed SECURITY_DESCRIPTOR structure that controls access to the Audit security object . |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditQuerySecurity(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditQuerySystemPolicy`

**Kind:** `Function` | **Ordinal:** `1015` | **RVA:** `0x5B6E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditquerysystempolicy)

The AuditQuerySystemPolicy function retrieves system audit policy for one or more audit-policy subcategories.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!LsarQueryAuditPolicy`, `ntdll!RtlNtStatusToDosError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (10 across corpus):** `advapi32!AuditQuerySystemPolicyStub`, `auditpolcore!sub_18000BE90`, `auditpolcore!sub_18000BED0`, `bfe!WfpAuditPolicyNotifyOnChange`, `ikeext!WfpAuditPolicyNotifyOnChange`, `lsm!AuditEvent`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditQuerySystemPolicy(const void* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubCategoryGuids` | `const void*` | `in` | `8/4B` | A pointer to an array of GUID values that specify the subcategories for which to query audit policy. For a list of defined audit-policy subcategories, see Auditing Constants . |
| 1 | `dwPolicyCount` | `std::uint32_t` | `in` | `4/4B` | The number of elements in each of the pSubCategoryGuids and ppAuditPolicy arrays. |
| 2 | `ppAuditPolicy` | `void*` | `out` | `8/4B` | A pointer to a single buffer that contains both an array of pointers to AUDIT_POLICY_INFORMATION structures and the structures themselves. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditQuerySystemPolicy(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditSetGlobalSaclW`

**Kind:** `Function` | **Ordinal:** `1016` | **RVA:** `0x5B750` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditsetglobalsaclw)

The AuditSetGlobalSacl function sets a global system access control list (SACL) that delegates access to the audit messages. Updating the global SACL requires the SeSecurityPrivilege which protects the global SACL from being updated by any user without administrator privileges.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ntdll!RtlInitUnicodeString`, `sechost!AuditpSetGlobalSacl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `advapi32!AuditSetGlobalSaclWStub`, `auditpolcore!AdtClearPolicy`, `auditpolcore!sub_18000CC04`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditSetGlobalSaclW(const wchar_t* objectTypeName, void* acl)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectTypeName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string specifying the type of object being created or accessed. |
| 1 | `acl` | `void*` | `in, opt` | `8/4B` | A pointer to an ACL structure. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditSetGlobalSaclW(L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditSetPerUserPolicy`

**Kind:** `Function` | **Ordinal:** `1017` | **RVA:** `0x5B7C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditsetperuserpolicy)

The AuditSetPerUserPolicy function sets per-user audit policy in one or more audit subcategories for the specified principal.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!LsarSetAuditPolicy`, `ntdll!RtlNtStatusToDosError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `advapi32!AuditSetPerUserPolicyStub`, `auditpolcore!sub_18000C470`, `auditpolcore!sub_18000CC04`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditSetPerUserPolicy(void* pSid, const void* pAuditPolicy, std::uint32_t dwPolicyCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSid` | `void*` | `in` | `8/4B` | A pointer to the SID structure associated with the principal for which to set audit policy. Per-user policy for group SIDs is not currently supported. |
| 1 | `pAuditPolicy` | `const void*` | `in` | `8/4B` | A pointer to an array of AUDIT_POLICY_INFORMATION structures. Each structure specifies per-user audit policy for one audit subcategory. The AuditCategoryGuid member of these structures is ignored. |
| 2 | `dwPolicyCount` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pAuditPolicy array. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SUCH_USER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditSetPerUserPolicy(nullptr, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditSetSecurity`

**Kind:** `Function` | **Ordinal:** `1018` | **RVA:** `0x5B820` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditsetsecurity)

The AuditSetSecurity function sets a security descriptor that delegates access to audit policy.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlMakeSelfRelativeSD`, `kernelbase!LocalAlloc`, `ntdll!RtlNtStatusToDosError`, `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!AuditSetSecurityStub`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditSetSecurity(std::uint32_t securityInformation, void* pSecurityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `securityInformation` | `std::uint32_t` | `in` | `4/4B` | A SECURITY_INFORMATION value that specifies which parts of the security descriptor this function sets. |
| 1 | `pSecurityDescriptor` | `void*` | `in` | `8/4B` | A pointer to a well-formed SECURITY_DESCRIPTOR structure that controls access to the Audit security object . If this parameter is NULL , the function fails and returns ERROR_INVALID_PARAMETER . |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditSetSecurity(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!AuditSetSystemPolicy`

**Kind:** `Function` | **Ordinal:** `1019` | **RVA:** `0x5B960` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-auditsetsystempolicy)

The AuditSetSystemPolicy function sets system audit policy for one or more audit-policy subcategories.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsarSetAuditPolicy`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `advapi32!AuditSetSystemPolicyStub`, `auditpolcore!sub_18000C4B0`, `auditpolcore!sub_18000CC04`, `policymanagerprecheck!sub_180027DE8`
- **Signature:** `std::uint8_t CBNT_WINAPI AuditSetSystemPolicy(const void* pAuditPolicy, std::uint32_t dwPolicyCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuditPolicy` | `const void*` | `in` | `8/4B` | A pointer to an array of AUDIT_POLICY_INFORMATION structures. Each structure specifies system audit policy for one audit-policy subcategory. The AuditCategoryGuid member of these structures is ignored. |
| 1 | `dwPolicyCount` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pAuditPolicy array. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError . GetLastError may return one of the following error codes defined in WinError.h.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeAuditSetSystemPolicy(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!BuildSecurityDescriptorForSharingAccess`

**Kind:** `Function` | **Ordinal:** `1020` | **RVA:** `0x25A20` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `sechost.dll` around `sechost!BuildSecurityDescriptorForSharingAccessEx` (constructs security descriptor for sharing access ex; delegates to `sechost!GetAppUserSID`, `sechost!GetCurrentProcessAppUserSID`, `ntdll!RtlEqualSid`, `ntdll!NtOpenProcessTokenEx`; reaches syscall(s) `NtOpenProcessTokenEx`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`).

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!BuildSecurityDescriptorForSharingAccessEx`
- **Syscall Reach:** `NtOpenProcessTokenEx`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (9 across corpus):** `coreuicomponents!Microsoft::CoreUI::Navigation::Server::ServerTask::C`, `dmpushroutercore!PushClient::AttachClient`, `execmodelclient!DevPlat::Shared::BuildSecurityDescriptorFromId`, `phoneservice!PhoneSvcImpl_PhoneRpcAdvise`, `semgrsvc!sub_18002FF24`, `semgrsvc!sub_180069710`
- **Signature:** `std::int32_t CBNT_WINAPI BuildSecurityDescriptorForSharingAccess(HANDLE tokenHandle, HANDLE arg2, std::uint32_t accessMask, void* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tokenHandle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target token handle. |
| 1 | `arg2` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target arg2. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_HANDLE_REVOKED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_HANDLE_REVOKED`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeBuildSecurityDescriptorForSharingAccess(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!BuildSecurityDescriptorForSharingAccessEx`

**Kind:** `Function` | **Ordinal:** `1021` | **RVA:** `0x25A40` | **CC:** `stdcall` | **x86 stack:** `20B`

Constructs security descriptor for sharing access ex; delegates to `sechost!GetAppUserSID`, `sechost!GetCurrentProcessAppUserSID`, `ntdll!RtlEqualSid`, `ntdll!NtOpenProcessTokenEx`; reaches syscall(s) `NtOpenProcessTokenEx`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `NtCurrentProcess`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `sechost!GetAppUserSID`, `sechost!GetCurrentProcessAppUserSID`, `ntdll!RtlEqualSid`, `ntdll!NtOpenProcessTokenEx`, `sechost!GetIntegrityLevel`, `ntdll!RtlLengthRequiredSid`, `sechost!AccessHlprAlloc`, `ntdll!RtlInitializeSid`, `ntdll!RtlSubAuthoritySid`, `ntdll!RtlLengthSid`
- **Syscall Reach:** `NtOpenProcessTokenEx`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (1 across corpus):** `sechost!BuildSecurityDescriptorForSharingAccess`
- **Signature:** `std::int32_t CBNT_WINAPI BuildSecurityDescriptorForSharingAccessEx(HANDLE tokenHandle, HANDLE arg2, std::uint32_t accessMask, std::int32_t arg4, void* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tokenHandle` | `HANDLE` | `in, opt` | `8/4B` | Handle (`HANDLE`) identifying the target token handle. |
| 1 | `arg2` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target arg2. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_HANDLE_REVOKED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_ACL`, `ERROR_INVALID_SID`, `ERROR_REVISION_MISMATCH`, `ERROR_ALLOTTED_SPACE_EXCEEDED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeBuildSecurityDescriptorForSharingAccessEx(nullptr, nullptr, 0U, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CapabilityCheck`

**Kind:** `Function` | **Ordinal:** `1022` | **RVA:** `0x1F480` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Capability Check`; delegates to `sechost!IsGetCapabilitySidsExPresent`, `ntdll!RtlCapabilityCheck`, `sechost!IsAppContainer`, `ntdll!RtlCheckTokenCapability`; reaches syscall(s) `NtAccessCheck`, `NtClose`, `NtDuplicateToken`; invoked by `aadtb!CodeSecurity::AuthorizeCallingAppForSSOCookieGet`, `activationmanager!Execution::ActivationManagerShim::_CheckDebugPermiss`, `aepic!CallerIdentity::CheckCapabilityFromImpersonationToke`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!IsGetCapabilitySidsExPresent`, `ntdll!RtlCapabilityCheck`, `sechost!IsAppContainer`, `ntdll!RtlCheckTokenCapability`, `ntdll!RtlCheckTokenMembership`, `sechost!IsTokenUserGrantedCapability`
- **Syscall Reach:** `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenKey`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryInformationToken`, `NtQueryLicenseValue`
- **Callers (235 across corpus):** `aadtb!CodeSecurity::AuthorizeCallingAppForSSOCookieGet`, `activationmanager!Execution::ActivationManagerShim::_CheckDebugPermiss`, `aepic!CallerIdentity::CheckCapabilityFromImpersonationToke`, `appcontracts!ContractBroker::CheckCallerForCapability`, `appextension!AppExtensionUtility::CheckCallerHostPermission`, `appextension!wil::CheckCapabilityForClientOfObject_nothrow`
- **Signature:** `std::int32_t CBNT_WINAPI CapabilityCheck(HANDLE tokenHandle, wchar_t* arg2, std::uint8_t* hasCapability)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tokenHandle` | `HANDLE` | `in, opt` | `8/4B` | Handle (`HANDLE`) identifying the target token handle. |
| 1 | `arg2` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |
| 2 | `hasCapability` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving has capability on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_SUCCESS`, `STATUS_WX86_EXCEPTION_CONTINUE`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
wchar_t arg2Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCapabilityCheck(nullptr, arg2Buf, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CapabilityCheckForSingleSessionSku`

**Kind:** `Function` | **Ordinal:** `1023` | **RVA:** `0x47C70` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `sechost.dll` around `ntdll!RtlCapabilityCheckForSingleSessionSku` (internal/undocumented `ntdll.dll` routine implementing `Rtl Capability Check For Single Session Sku` (NtRtlSecurity subsystem); delegates to `ntdll!RtlIsMultiSessionSku`, `ntdll!RtlCapabilityCheck`; reaches syscall(s) `NtAccessCheck`, `NtClose`, `NtOpenKey`; invoked by `sechost!CapabilityCheckForSingleSessionSku`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlCapabilityCheckForSingleSessionSku`
- **Syscall Reach:** `NtAccessCheck`, `NtClose`, `NtOpenKey`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
- **Signature:** `std::int32_t CBNT_WINAPI CapabilityCheckForSingleSessionSku(HANDLE tokenHandle, wchar_t* arg2, std::uint8_t* hasCapability)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tokenHandle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target token handle. |
| 1 | `arg2` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |
| 2 | `hasCapability` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing has capability storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
wchar_t arg2Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCapabilityCheckForSingleSessionSku(nullptr, arg2Buf, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ChangeServiceConfig2A`

**Kind:** `Function` | **Ordinal:** `1024` | **RVA:** `0x48790` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-changeserviceconfig2a)

Changes the optional configuration parameters of a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!ScAStrArraySize`, `kernelbase!LocalAlloc`, `kernelbase!GetLastError`, `sechost!ScConvertToUnicode`, `sechost!ScAddWStrToWStrArray`, `kernelbase!LocalFree`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `advapi32!ChangeServiceConfig2AStub`, `appxdeploymentextensions.desktop!sub_1800BD520`, `doclient!SetDoSvcStartType`, `domiprov!SetDoSvcStartType`
- **Signature:** `std::int32_t CBNT_WINAPI ChangeServiceConfig2A(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function and must have the SERVICE_CHANGE_CONFIG access right. |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The configuration information to be changed. This parameter can be one of the following values. |
| 2 | `info` | `void*` | `in, opt` | `8/4B` | A pointer to the new value to be set for the configuration information. The format of this data depends on the value of the dwInfoLevel parameter. If this value is NULL , the information remains unchanged. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeChangeServiceConfig2A(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ChangeServiceConfig2W`

**Kind:** `Function` | **Ordinal:** `1025` | **RVA:** `0x48950` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-changeserviceconfig2w)

Changes the optional configuration parameters of a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScWStrArraySize`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (33 across corpus):** `advapi32!ChangeServiceConfig2WStub`, `appxdeploymentextensions.desktop!sub_1800BD520`, `bthavrcpappsvc!sub_180005050`, `catsrvut!CLTApp::OnNTServiceChanged`, `clusapi!ClusNode::ConfigureNode`, `clusapi!SetClusterFailureInformation`
- **Signature:** `std::int32_t CBNT_WINAPI ChangeServiceConfig2W(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenServiceW or CreateServiceW function and must have the SERVICE_CHANGE_CONFIG access right. |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The configuration information to be changed. This parameter can be one of the following values. |
| 2 | `info` | `void*` | `in, opt` | `8/4B` | A pointer to the new value to be set for the configuration information. The format of this data depends on the value of the dwInfoLevel parameter. If this value is NULL , the information remains unchanged. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeChangeServiceConfig2W(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ChangeServiceConfigA`

**Kind:** `Function` | **Ordinal:** `1026` | **RVA:** `0x48A20` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-changeserviceconfiga)

Changes the configuration parameters of a service. To change the optional configuration parameters, use the ChangeServiceConfig2 function.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!ScConvertToUnicode`, `ntdll!RtlSetLastWin32Error`, `sechost!ScEncryptPassword`, `kernelbase!LocalFree`, `sechost!ScAStrArraySize`, `kernelbase!LocalAlloc`, `sechost!ScAddWStrToWStrArray`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `advapi32!ChangeServiceConfigAStub`, `doclient!SetDoSvcStartType`, `domiprov!SetDoSvcStartType`, `rastapi!UpdateRasmanDependency`, `wirednetworkcsp!Dot3Wrapper::ChangeLanServiceConfig`, `ws2_32!WahDisableNonIFSHandleSupport`
- **Signature:** `std::int32_t CBNT_WINAPI ChangeServiceConfigA(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* lpdwTagId, const char* dependencies, const char* serviceStartName, const char* password, const char* displayName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function and must have the SERVICE_CHANGE_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | The type of service. Specify SERVICE_NO_CHANGE if you are not changing the existing service type; otherwise, specify one of the following service types. |
| 2 | `dwStartType` | `std::uint32_t` | `in` | `4/4B` | The service start options. Specify SERVICE_NO_CHANGE if you are not changing the existing start type; otherwise, specify one of the following values. |
| 3 | `dwErrorControl` | `std::uint32_t` | `in` | `4/4B` | The severity of the error, and action taken, if this service fails to start. Specify SERVICE_NO_CHANGE if you are not changing the existing error control; otherwise, specify one of the following values. |
| 4 | `binaryPathName` | `const char*` | `in, opt` | `8/4B` | The fully qualified path to the service binary file. Specify NULL if you are not changing the existing path. |
| 5 | `loadOrderGroup` | `const char*` | `in, opt` | `8/4B` | The name of the load ordering group of which this service is a member. Specify NULL if you are not changing the existing group. |
| 6 | `lpdwTagId` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives a tag value that is unique in the group specified in the lpLoadOrderGroup parameter. |
| 7 | `dependencies` | `const char*` | `in, opt` | `8/4B` | A pointer to a double null-terminated array of null-separated names of services or load ordering groups that the system must start before this service can be started. |
| 8 | `serviceStartName` | `const char*` | `in, opt` | `8/4B` | The name of the account under which the service should run. Specify NULL if you are not changing the existing account name. |
| 9 | `password` | `const char*` | `in, opt` | `8/4B` | The password to the account name specified by the lpServiceStartName parameter. Specify NULL if you are not changing the existing password. |
| 10 | `displayName` | `const char*` | `in, opt` | `8/4B` | The display name to be used by applications to identify the service for its users. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_CIRCULAR_DEPENDENCY`, `ERROR_DUPLICATE_SERVICE_NAME`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_ACCOUNT`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwTagIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeChangeServiceConfigA(nullptr, 0U, 0U, 0U, "", "", &lpdwTagIdVal, "", "", "", "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ChangeServiceConfigW`

**Kind:** `Function` | **Ordinal:** `1027` | **RVA:** `0x48CF0` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-changeserviceconfigw)

Changes the configuration parameters of a service. To change the optional configuration parameters, use the ChangeServiceConfig2 function.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScEncryptPassword`, `ntdll!RtlSetLastWin32Error`, `sechost!ScWStrArraySize`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (107 across corpus):** `adsnt!sub_180033F90`, `adsnt!sub_1800342A0`, `advapi32!ChangeServiceConfigWStub`, `appidsvc!sub_1800029B4`, `applockercsp!<lambda_168cf6d1732a4b23530331db16819cda>::operator(`, `applockercsp!<lambda_86c13f4b8c032109a08ebb4c9813353d>::operator(`
- **Signature:** `std::int32_t CBNT_WINAPI ChangeServiceConfigW(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* lpdwTagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password, const wchar_t* displayName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function and must have the SERVICE_CHANGE_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | The type of service. Specify SERVICE_NO_CHANGE if you are not changing the existing service type; otherwise, specify one of the following service types. |
| 2 | `dwStartType` | `std::uint32_t` | `in` | `4/4B` | The service start options. Specify SERVICE_NO_CHANGE if you are not changing the existing start type; otherwise, specify one of the following values. |
| 3 | `dwErrorControl` | `std::uint32_t` | `in` | `4/4B` | The severity of the error, and action taken, if this service fails to start. Specify SERVICE_NO_CHANGE if you are not changing the existing error control; otherwise, specify one of the following values. |
| 4 | `binaryPathName` | `const wchar_t*` | `in, opt` | `8/4B` | The fully qualified path to the service binary file. Specify NULL if you are not changing the existing path. |
| 5 | `loadOrderGroup` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the load ordering group of which this service is a member. Specify NULL if you are not changing the existing group. |
| 6 | `lpdwTagId` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives a tag value that is unique in the group specified in the lpLoadOrderGroup parameter. |
| 7 | `dependencies` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a double null-terminated array of null-separated names of services or load ordering groups that the system must start before this service can be started. |
| 8 | `serviceStartName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the account under which the service should run. Specify NULL if you are not changing the existing account name. |
| 9 | `password` | `const wchar_t*` | `in, opt` | `8/4B` | The password to the account name specified by the lpServiceStartName parameter. Specify NULL if you are not changing the existing password. |
| 10 | `displayName` | `const wchar_t*` | `in, opt` | `8/4B` | The display name to be used by applications to identify the service for its users. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_CIRCULAR_DEPENDENCY`, `ERROR_DUPLICATE_SERVICE_NAME`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_ACCOUNT`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwTagIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeChangeServiceConfigW(nullptr, 0U, 0U, 0U, L"", L"", &lpdwTagIdVal, L"", L"", L"", L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CloseServiceHandle`

**Kind:** `Function` | **Ordinal:** `1028` | **RVA:** `0x14C30` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-closeservicehandle)

Closes a handle to a service control manager or service object.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScProcessServiceHandleClose`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (866 across corpus):** `acgenral!AicpStartAIS`, `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `acgenral!NS_DeleteFileToStopDriverAndDelete::StopDependentSer`, `acgenral!`NS_DeleteFileToStopDriverAndDelete::StopDependentSe`, `activationmanager!AicpStartAIS`, `activationmanager!IsSystemShuttingDown`
- **Signature:** `std::int32_t CBNT_WINAPI CloseServiceHandle(SC_HANDLE hSCObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCObject` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager object or the service object to close. Handles to service control manager objects are returned by the OpenSCManager function, and handles to service objects are returned by either the OpenService or CreateService... |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCloseServiceHandle(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CloseTrace`

**Kind:** `Function` | **Ordinal:** `1029` | **RVA:** `0x23E30` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-closetrace)

The CloseTrace function closes a trace processing session that was created with OpenTrace.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_CloseTraceData_B848 & 0x10`, `g_CloseTraceData_B850 & 0x10`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTransfer_EtwEventWriteTransfer`, `sechost!<lambda_d3d5d1af523ed0e48087af762421aa57>::<lambda_d3d5d`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `sechost!EtwpFreeTraceHandle`, `sechost!tlx::_UndoSolo<<lambda_45f7e255ad81d037ca0933ccc61ac1be>`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`, `sechost!_tlgWriteActivityAutoStop<16,5>`
- **Callers (79 across corpus):** `advapi32!CloseTraceStub`, `appfootprint!AppFootprintUninitialize`, `appfootprint!FileTracerReset`, `appfootprint!RegistryTracerReset`, `appinfo!sub_180023EB8`, `appinfo!sub_180024408`
- **Signature:** `std::uint32_t CBNT_WINAPI CloseTrace(std::uint64_t traceHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceHandle` | `std::uint64_t` | `in` | `8/8B` | Handle to the trace processing session to close. The OpenTrace function returns this handle. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_BUSY`, `ERROR_CTX_CLOSE_PENDING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCloseTrace(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ControlService`

**Kind:** `Function` | **Ordinal:** `1030` | **RVA:** `0x1EA60` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-controlservice)

Sends a control code to a service. To specify additional information when stopping a service, use the ControlServiceEx function.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (114 across corpus):** `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `acgenral!NS_DeleteFileToStopDriverAndDelete::StopDependentSer`, `adsnt!sub_180034868`, `adsnt!sub_180034DE0`, `advapi32!StartSeclogonService`, `advapi32!ControlServiceStub`
- **Signature:** `std::int32_t CBNT_WINAPI ControlService(SC_HANDLE hService, std::uint32_t dwControl, void* serviceStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function. The access rights required for this handle depend on the dwControl code requested. |
| 1 | `dwControl` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following control codes. This value can also be a user-defined control code, as described in the following table. |
| 2 | `serviceStatus` | `void*` | `out` | `8/4B` | A pointer to a SERVICE_STATUS structure that receives the latest service status information. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DEPENDENT_SERVICES_RUNNING`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_CONTROL`, `ERROR_SERVICE_CANNOT_ACCEPT_CTRL`, `ERROR_SERVICE_NOT_ACTIVE`, `ERROR_SERVICE_REQUEST_TIMEOUT`, `ERROR_SHUTDOWN_IN_PROGRESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeControlService(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ControlServiceExA`

**Kind:** `Function` | **Ordinal:** `1031` | **RVA:** `0x48E90` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-controlserviceexa)

Sends a control code to a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!ControlServiceExAStub`
- **Signature:** `std::int32_t CBNT_WINAPI ControlServiceExA(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function. The access rights required for this handle depend on the dwControl code requested. |
| 1 | `dwControl` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following control codes. This parameter can also be a user-defined control code, as described in the following table. |
| 2 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The information level for the service control parameters. This parameter must be set to SERVICE_CONTROL_STATUS_REASON_INFO (1). |
| 3 | `pControlParams` | `void*` | `inout` | `8/4B` | A pointer to the service control parameters. If dwInfoLevel is SERVICE_CONTROL_STATUS_REASON_INFO, this member is a pointer to a SERVICE_CONTROL_STATUS_REASON_PARAMS structure. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DEPENDENT_SERVICES_RUNNING`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_CONTROL`, `ERROR_SERVICE_CANNOT_ACCEPT_CTRL`, `ERROR_SERVICE_NOT_ACTIVE`, `ERROR_SERVICE_REQUEST_TIMEOUT`, `ERROR_SHUTDOWN_IN_PROGRESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeControlServiceExA(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ControlServiceExW`

**Kind:** `Function` | **Ordinal:** `1032` | **RVA:** `0x23390` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-controlserviceexw)

Sends a control code to a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!ControlServiceExWStub`
- **Signature:** `std::int32_t CBNT_WINAPI ControlServiceExW(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function. The access rights required for this handle depend on the dwControl code requested. |
| 1 | `dwControl` | `std::uint32_t` | `in` | `4/4B` | This parameter can be one of the following control codes. This parameter can also be a user-defined control code, as described in the following table. |
| 2 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The information level for the service control parameters. This parameter must be set to SERVICE_CONTROL_STATUS_REASON_INFO (1). |
| 3 | `pControlParams` | `void*` | `inout` | `8/4B` | A pointer to the service control parameters. If dwInfoLevel is SERVICE_CONTROL_STATUS_REASON_INFO, this member is a pointer to a SERVICE_CONTROL_STATUS_REASON_PARAMS structure. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DEPENDENT_SERVICES_RUNNING`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_CONTROL`, `ERROR_SERVICE_CANNOT_ACCEPT_CTRL`, `ERROR_SERVICE_NOT_ACTIVE`, `ERROR_SERVICE_REQUEST_TIMEOUT`, `ERROR_SHUTDOWN_IN_PROGRESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeControlServiceExW(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ControlTraceA`

**Kind:** `Function` | **Ordinal:** `1033` | **RVA:** `0x111D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-controltracea)

The ControlTrace function flushes, queries, updates, or stops the specified event tracing session.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_ControlTraceAData_B848 & 0x10`, `g_ControlTraceAData_B850 & 0x10`, `LogFileMode & 0x10000`; Converts narrow/ANSI string input to UTF-16 `UNICODE_STRING` before delegating to the wide implementation; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...>,_tlgWrappe`, `sechost!EtwpValidateTraceProperties`, `ntdll!_stricmp`, `sechost!EtwpCheckFlagExtensions`, `sechost!operator new`, `ntdll!RtlInitAnsiString`, `ntdll!RtlAnsiStringToUnicodeString`, `sechost!EtwpIsPathExpandableA`, `kernelbase!GetFullPathNameA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (6 across corpus):** `advapi32!ControlTraceA`, `advapi32!FlushTraceA`, `advapi32!QueryTraceA`, `advapi32!StopTraceA`, `advapi32!UpdateTraceA`, `sechost!EtwpQueryAllTraces`
- **Signature:** `std::uint32_t CBNT_WINAPI ControlTraceA(std::uint64_t traceId, const char* instanceName, void* properties, std::uint32_t controlCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Handle to an event tracing session, or 0. You must specify a non-zero _SessionHandle_ if _SessionName_ is NULL. |
| 1 | `instanceName` | `const char*` | `in` | `8/4B` | Name of an event tracing session, or NULL. You must specify _InstanceName_ if _TraceHandle_ is 0. To specify the NT Kernel Logger session, set _InstanceName_ to KERNEL_LOGGER_NAME. |
| 2 | `properties` | `void*` | `inout` | `8/4B` | Pointer to an initialized EVENT_TRACE_PROPERTIES structure. This structure should be zeroed-out before setting any fields. |
| 3 | `controlCode` | `std::uint32_t` | `in` | `4/4B` | Requested control function. You can specify one of the following values: EVENT_TRACE_CONTROL_FLUSH: Flushes the session's active buffers. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_BAD_PATHNAME`, `ERROR_MORE_DATA`, `ERROR_ACCESS_DENIED`, `ERROR_WMI_INSTANCE_NOT_FOUND`, `ERROR_ACTIVE_CONNECTIONS`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_IO_PENDING`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_NAME`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeControlTraceA(0ULL, "", nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ControlTraceW`

**Kind:** `Function` | **Ordinal:** `1034` | **RVA:** `0x12A30` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-controltracea)

The ControlTrace function flushes, queries, updates, or stops the specified event tracing session.

- **Internal Behavior / Modes:** Dispatches `switch ((UINT32)v27)` across 5 case(s) (incl. `1`, `2`, `3`, `4`, `5`); Checks flag/bitmask branch(es): `g_ControlTraceWData_B848 & 0x10`, `g_ControlTraceWData_B850 & 0x10`, `LogFileMode & 0x10000`, `LogFileMode & 0x1000`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...>,_tlgWrappe`, `sechost!EtwpValidateFilterDescriptors`, `ntdll!_wcsicmp`, `sechost!EtwpCheckFlagExtensions`, `sechost!operator new[]`, `ntdll!memset`, `sechost!StringCchCopyW`, `ntdll!RtlInitUnicodeString`, `sechost!EtwpIsPathExpandableW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
- **Callers (202 across corpus):** `advapi32!ControlTraceW`, `advapi32!ControlTraceWStub`, `advapi32!FlushTraceW`, `advapi32!QueryTraceW`, `advapi32!UpdateTraceW`, `appfootprint!AppFootprintUninitialize`
- **Signature:** `std::uint32_t CBNT_WINAPI ControlTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties, std::uint32_t controlCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Handle to an event tracing session, or 0. You must specify a non-zero _SessionHandle_ if _SessionName_ is NULL. |
| 1 | `instanceName` | `const wchar_t*` | `in` | `8/4B` | Name of an event tracing session, or NULL. You must specify _InstanceName_ if _TraceHandle_ is 0. To specify the NT Kernel Logger session, set _InstanceName_ to KERNEL_LOGGER_NAME. |
| 2 | `properties` | `void*` | `inout` | `8/4B` | Pointer to an initialized EVENT_TRACE_PROPERTIES structure. This structure should be zeroed-out before setting any fields. |
| 3 | `controlCode` | `std::uint32_t` | `in` | `4/4B` | Requested control function. You can specify one of the following values: EVENT_TRACE_CONTROL_FLUSH: Flushes the session's active buffers. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_BAD_PATHNAME`, `ERROR_MORE_DATA`, `ERROR_ACCESS_DENIED`, `ERROR_WMI_INSTANCE_NOT_FOUND`, `ERROR_ACTIVE_CONNECTIONS`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_INVALID_NAME`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_IO_PENDING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeControlTraceW(0ULL, L"", nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ConvertSDToStringSDRootDomainW`

**Kind:** `Function` | **Ordinal:** `1035` | **RVA:** `0x2F020` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Convert SDTo String SDRoot Domain W`; delegates to `sechost!LocalConvertSDToStringSD_Rev1`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LocalConvertSDToStringSD_Rev1`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uintptr_t CBNT_WINAPI ConvertSDToStringSDRootDomainW(void* sid, void* securityDescriptor, std::uintptr_t arg3, std::uint32_t securityInformation, wchar_t** stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 1 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `securityInformation` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying security information. |
| 4 | `stringSecurityDescriptor` | `wchar_t**` | `out, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 5 | `stringSecurityDescriptorLen` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t* stringSecurityDescriptorOut = nullptr;
std::uint32_t stringSecurityDescriptorLenVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertSDToStringSDRootDomainW(nullptr, nullptr, 0ULL, 0U, &stringSecurityDescriptorOut, &stringSecurityDescriptorLenVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ConvertSecurityDescriptorToStringSecurityDescriptorW`

**Kind:** `Function` | **Ordinal:** `1036` | **RVA:** `0x7E10` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/sddl/nf-sddl-convertsecuritydescriptortostringsecuritydescriptorw)

The ConvertSecurityDescriptorToStringSecurityDescriptor function converts a security descriptor to a string format.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!LocalConvertSDToStringSD_Rev1`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalAlloc`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (118 across corpus):** `appidpolicyengineapi!sub_18000B5F0`, `appinfo!sub_180019164`, `appinfo!sub_1800194E4`, `appxalluserstore!DirectoryACLs::GetSharedFileSecurityDescriptor`, `appxdeploymentclient!Common::Deployment::LogSecurityDescriptorInfo`, `appxdeploymentextensions.desktop!sub_1800A4DF4`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertSecurityDescriptorToStringSecurityDescriptorW(void* securityDescriptor, std::uint32_t requestedStringSDRevision, std::uint32_t securityInformation, void* stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `securityDescriptor` | `void*` | `in` | `8/4B` | A pointer to the security descriptor to convert. The security descriptor can be in absolute or self-relative format . |
| 1 | `requestedStringSDRevision` | `std::uint32_t` | `in` | `4/4B` | Specifies the revision level of the output StringSecurityDescriptor string. Currently this value must be SDDL_REVISION_1. |
| 2 | `securityInformation` | `std::uint32_t` | `in` | `4/4B` | Specifies a combination of the SECURITY_INFORMATION bit flags to indicate the components of the security descriptor to include in the output string. |
| 3 | `stringSecurityDescriptor` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a pointer to a null -terminated security descriptor string. For a description of the string format, see Security Descriptor String Format . To free the returned buffer, call the LocalFree function. |
| 4 | `stringSecurityDescriptorLen` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the size, in TCHAR s, of the security descriptor string returned in the StringSecurityDescriptor buffer. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . The GetLastError function may return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_UNKNOWN_REVISION`, `ERROR_NONE_MAPPED`, `ERROR_INVALID_ACL`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t stringSecurityDescriptorLenVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(nullptr, 0U, 0U, nullptr, &stringSecurityDescriptorLenVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ConvertSidToStringSidW`

**Kind:** `Function` | **Ordinal:** `1037` | **RVA:** `0x7B50` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/sddl/nf-sddl-convertsidtostringsidw)

The ConvertSidToStringSid function converts a security identifier (SID) to a string format suitable for display, storage, or transmission. To convert the string-format SID back to a valid, functional SID, call the ConvertStringSidToSid function.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlConvertSidToUnicodeString`, `kernelbase!LocalAlloc`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlFreeAnsiString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtAllocateVirtualMemory`, `NtContinue`
- **Callers (1,477 across corpus):** `aadcloudap!GetCallerPackageSIDAsString`, `aadcloudap!GetCurrentUserSid`, `aadcloudap!StringUtility::SidToString`, `aadtb!CallerIdentity::GetCallingProcessPackageSidString`, `aadtb!Windows::Internal::AAD::Ngc::PinManagerStatics::GetC`, `aarsvc!Windows::ApplicationModel::ConversationalAgent::Inte`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertSidToStringSidW(void* sid, void* stringSid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | A pointer to the SID structure to be converted. |
| 1 | `stringSid` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a pointer to a null-terminated SID string. To free the returned buffer, call the LocalFree function. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . The GetLastError function may return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_SID`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_IO_PENDING`, `ERROR_STACK_BUFFER_OVERRUN`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeConvertSidToStringSidW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ConvertStringSDToSDDomainA`

**Kind:** `Function` | **Ordinal:** `1038` | **RVA:** `0x2F0A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Convert String SDTo SDDomain A`; delegates to `ntdll!RtlValidSid`, `ntdll!RtlInitAnsiString`, `sechost!SddlpAnsiStringToUnicodeString`, `ntdll!RtlNtStatusToDosError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlValidSid`, `ntdll!RtlInitAnsiString`, `sechost!SddlpAnsiStringToUnicodeString`, `ntdll!RtlNtStatusToDosError`, `sechost!ConvertStringSDToSDDomainW`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertStringSDToSDDomainA(void* sid, void* arg2, const char* sourceString, std::int32_t arg4, void* securityDescriptor, std::uint32_t* securityDescriptorSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `sourceString` | `const char*` | `in, opt` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying source string. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 5 | `securityDescriptorSize` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_INVALID_HANDLE`
```cpp
std::uint32_t securityDescriptorSizeVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertStringSDToSDDomainA(nullptr, nullptr, "", 0, nullptr, &securityDescriptorSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ConvertStringSDToSDDomainW`

**Kind:** `Function` | **Ordinal:** `1039` | **RVA:** `0x2F1F0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Convert String SDTo SDDomain W`; delegates to `ntdll!RtlValidSid`, `sechost!LocalConvertStringSDToSD_Rev1`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `sechost!ConvertStringSDToSDDomainA`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlValidSid`, `sechost!LocalConvertStringSDToSD_Rev1`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `sechost!ConvertStringSDToSDDomainA`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertStringSDToSDDomainW(void* sid, void* arg2, wchar_t* stringSecurityDescriptor, std::int32_t arg4, void* securityDescriptor, std::uint32_t* securityDescriptorSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `stringSecurityDescriptor` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 5 | `securityDescriptorSize` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t stringSecurityDescriptorBuf[64]{};
std::uint32_t securityDescriptorSizeVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertStringSDToSDDomainW(nullptr, nullptr, stringSecurityDescriptorBuf, 0, nullptr, &securityDescriptorSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ConvertStringSDToSDRootDomainW`

**Kind:** `Function` | **Ordinal:** `1040` | **RVA:** `0x2F2C0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Convert String SDTo SDRoot Domain W`; delegates to `sechost!LocalConvertStringSDToSD_Rev1`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LocalConvertStringSDToSD_Rev1`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uintptr_t CBNT_WINAPI ConvertStringSDToSDRootDomainW(void* arg1, wchar_t* stringSecurityDescriptor, std::int32_t arg3, void* securityDescriptor, std::uint32_t* securityDescriptorSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `stringSecurityDescriptor` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 4 | `securityDescriptorSize` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t stringSecurityDescriptorBuf[64]{};
std::uint32_t securityDescriptorSizeVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertStringSDToSDRootDomainW(nullptr, stringSecurityDescriptorBuf, 0, nullptr, &securityDescriptorSizeVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ConvertStringSecurityDescriptorToSecurityDescriptorW`

**Kind:** `Function` | **Ordinal:** `1041` | **RVA:** `0x19F80` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/sddl/nf-sddl-convertstringsecuritydescriptortosecuritydescriptorw)

The ConvertStringSecurityDescriptorToSecurityDescriptor function converts a string-format security descriptor into a valid, functional security descriptor. This function retrieves a security descriptor that the ConvertSecurityDescriptorToStringSecurityDescriptor function converted to string format.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!LocalConvertStringSDToSD_Rev1`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (937 across corpus):** `aadtb!RegistryKey::Create`, `aarsvc!Windows::Internal::ServiceModuleBase::InitializeSecu`, `acpbackgroundmanagerpolicy!Execution::BackgroundPolicies::ModernVoipApp::Create`, `activationmanager!Windows::ApplicationModel::Activation::Private::Appl`, `adhsvc!sub_180004890`, `adhsvc!sub_180006A40`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertStringSecurityDescriptorToSecurityDescriptorW(const wchar_t* stringSecurityDescriptor, std::uint32_t stringSDRevision, void* securityDescriptor, std::uint32_t* securityDescriptorSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringSecurityDescriptor` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string containing the string-format security descriptor to convert. |
| 1 | `stringSDRevision` | `std::uint32_t` | `in` | `4/4B` | Specifies the revision level of the StringSecurityDescriptor string. Currently this value must be SDDL_REVISION_1. |
| 2 | `securityDescriptor` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a pointer to the converted security descriptor. |
| 3 | `securityDescriptorSize` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the size, in bytes, of the converted security descriptor. This parameter can be NULL. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . GetLastError may return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_UNKNOWN_REVISION`, `ERROR_NONE_MAPPED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t securityDescriptorSizeVal{};
const auto res = CbNt::Layers::SecHost::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"", 0U, nullptr, &securityDescriptorSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ConvertStringSidToSidW`

**Kind:** `Function` | **Ordinal:** `1042` | **RVA:** `0xC360` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/sddl/nf-sddl-convertstringsidtosidw)

The ConvertStringSidToSid function converts a string-format security identifier (SID) into a valid, functional SID. You can use this function to retrieve a SID that the ConvertSidToStringSid function converted to string format.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!LocalpConvertStringSidToSid`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`, `kernelbase!GetLastError`, `sechost!LookupSidInTable`, `ntdll!RtlLengthSid`, `kernelbase!LocalAlloc`, `ntdll!RtlCopySid`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (940 across corpus):** `aadcloudap!CheckPackageSidForDeviceSSOCookie`, `aadcloudap!CheckPackageSidForSSOCookie`, `aadcloudap!TokenInfoSerializeHelper::DeserializeEnterpriseSTSIn`, `aadcloudap!TokenInfoSerializeHelper::DeserializeUserInfo`, `aadcloudap!OAuthResponse::FillTokenInfo`, `aadcloudap!GenericCallPackageHelper::GenerateBindingClaims`
- **Signature:** `std::int32_t CBNT_WINAPI ConvertStringSidToSidW(const wchar_t* stringSid, void* sid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringSid` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string containing the string-format SID to convert. |
| 1 | `sid` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a pointer to the converted SID. To free the returned buffer, call the LocalFree function. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . The GetLastError function may return one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SID`, `ERROR_SUCCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeConvertStringSidToSidW(L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CreateIsolatedProcess`

**Kind:** `Function` | **Ordinal:** `1043` | **RVA:** `0x689F0` | **CC:** `stdcall` | **x86 stack:** `28B`

Creates isolated process; delegates to `sechost!GetManifestProperties`, `sechost!CreateIsolatedProcessInternal`, `sechost!IsolationApi::TelemetryHelper::LogCreateIsolatedProcessS`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!GetManifestProperties`, `sechost!CreateIsolatedProcessInternal`, `ntdll!RtlSetLastWin32Error`, `sechost!IsolationApi::TelemetryHelper::LogCreateIsolatedProcessS`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `diagtrack!Microsoft::Diagnostics::UtcDecoderHostApiWrapper::In`, `tellib!Microsoft::Diagnostics::UtcDecoderHostApiWrapper::In`
- **Signature:** `std::int32_t CBNT_WINAPI CreateIsolatedProcess(const std::uint16_t* arg1, const std::uint16_t* arg2, const std::uint16_t* arg3, wchar_t* arg4, void* arg5, void* arg6, void* arg7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg1. |
| 1 | `arg2` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg2. |
| 2 | `arg3` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg3. |
| 3 | `arg4` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg4. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `arg6` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg6 storage. |
| 6 | `arg7` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg7 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t arg4Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCreateIsolatedProcess(nullptr, nullptr, nullptr, arg4Buf, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CreateIsolationContainer`

**Kind:** `Function` | **Ordinal:** `1044` | **RVA:** `0x68AA0` | **CC:** `stdcall` | **x86 stack:** `16B`

Creates isolation container; delegates to `sechost!GetManifestProperties`, `sechost!CreateIsolationContainerInternal`, `sechost!IsolationApi::TelemetryHelper::LogCreateIsolationContain`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!GetManifestProperties`, `sechost!CreateIsolationContainerInternal`, `ntdll!RtlSetLastWin32Error`, `sechost!IsolationApi::TelemetryHelper::LogCreateIsolationContain`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CreateIsolationContainer(const std::uint16_t* arg1, const std::uint16_t* arg2, const std::uint16_t* arg3, void* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg1. |
| 1 | `arg2` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg2. |
| 2 | `arg3` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg3. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCreateIsolationContainer(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CreateServiceA`

**Kind:** `Function` | **Ordinal:** `1045` | **RVA:** `0x48FE0` | **CC:** `stdcall` | **x86 stack:** `52B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-createservicea)

Creates a service object and adds it to the specified service control manager database.

- **Internal Behavior / Modes:** Contains WoW64 / 32-bit compatibility path; Checks flag/bitmask branch(es): `dwServiceType & 0x30`; Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!ScConvertToUnicode`, `ntdll!RtlSetLastWin32Error`, `sechost!ScEncryptPassword`, `kernelbase!LocalFree`, `sechost!ScAStrArraySize`, `kernelbase!LocalAlloc`, `sechost!ScAddWStrToWStrArray`, `kernel32!GetCurrentProcess`, `kernelbase!IsWow64Process2`, `sechost!RCreateWowService`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `advapi32!CreateServiceAStub`, `ws2_32!WahEnableNonIFSHandleSupport`, `wsnmp32!SnmpRegister`
- **Signature:** `SC_HANDLE CBNT_WINAPI CreateServiceA(SC_HANDLE hSCManager, const char* serviceName, const char* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* lpdwTagId, const char* dependencies, const char* serviceStartName, const char* password)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database. This handle is returned by the OpenSCManager function and must have the SC_MANAGER_CREATE_SERVICE access right. For more information, see Service Security and Access Rights . |
| 1 | `serviceName` | `const char*` | `in` | `8/4B` | The name of the service to install. The maximum string length is 256 characters. The service control manager database preserves the case of the characters, but service name comparisons are always case insensitive. |
| 2 | `displayName` | `const char*` | `in, opt` | `8/4B` | The display name to be used by user interface programs to identify the service. This string has a maximum length of 256 characters. The name is case-preserved in the service control manager. Display name comparisons are always case-insensitive. |
| 3 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service. Before granting the requested access, the system checks the access token of the calling process. For a list of values, see Service Security and Access Rights . |
| 4 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | The service type. This parameter can be one of the following values. If you specify either SERVICE_WIN32_OWN_PROCESS or SERVICE_WIN32_SHARE_PROCESS , and the service is running in the context of the LocalSystem account , you can also specify the following... |
| 5 | `dwStartType` | `std::uint32_t` | `in` | `4/4B` | The service start options. This parameter can be one of the following values. |
| 6 | `dwErrorControl` | `std::uint32_t` | `in` | `4/4B` | The severity of the error, and action taken, if this service fails to start. This parameter can be one of the following values. |
| 7 | `binaryPathName` | `const char*` | `in, opt` | `8/4B` | The fully qualified path to the service binary file. If the path contains a space, it must be quoted so that it is correctly interpreted. |
| 8 | `loadOrderGroup` | `const char*` | `in, opt` | `8/4B` | The names of the load ordering group of which this service is a member. Specify NULL or an empty string if the service does not belong to a group. |
| 9 | `lpdwTagId` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives a tag value that is unique in the group specified in the lpLoadOrderGroup parameter. |
| 10 | `dependencies` | `const char*` | `in, opt` | `8/4B` | A pointer to a double null-terminated array of null-separated names of services or load ordering groups that the system must start before this service. |
| 11 | `serviceStartName` | `const char*` | `in, opt` | `8/4B` | The name of the account under which the service should run. If the service type is SERVICE_WIN32_OWN_PROCESS, use an account name in the form DomainName &#92; UserName . |
| 12 | `password` | `const char*` | `in, opt` | `8/4B` | The password to the account name specified by the lpServiceStartName parameter. Specify an empty string if the account has no password or if the service runs in the LocalService, NetworkService, or LocalSystem account. |

- **Returns:** If the function succeeds, the return value is a handle to the service. If the function fails, the return value is NULL.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_CIRCULAR_DEPENDENCY`, `ERROR_DUPLICATE_SERVICE_NAME`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_NAME`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_ACCOUNT`, `ERROR_SERVICE_EXISTS`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwTagIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeCreateServiceA(nullptr, "", "", 0U, 0U, 0U, 0U, "", "", &lpdwTagIdVal, "", "", "");
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CreateServiceEx`

**Kind:** `Function` | **Ordinal:** `1046` | **RVA:** `0x496C0` | **CC:** `stdcall` | **x86 stack:** `56B`

Creates service ex; delegates to `sechost!ScEncryptPassword`, `sechost!ScWStrArraySize`, `sechost!RCreateWowService`, `sechost!ScMapRpcError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!ScEncryptPassword`, `ntdll!RtlSetLastWin32Error`, `sechost!ScWStrArraySize`, `sechost!RCreateWowService`, `sechost!ScMapRpcError`, `sechost!RCreateServiceWOW64W`, `sechost!RCreateServiceW`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `advapi32!CreateServiceEx`
- **Signature:** `std::int32_t CBNT_WINAPI CreateServiceEx(void* contextHandle, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* lpdwTagId, wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* hMem, std::uintptr_t arg14)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 1 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying service name. |
| 2 | `displayName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying display name. |
| 3 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | Bitmask of `ACCESS_MASK` rights requested for the operation. |
| 4 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying service type. |
| 5 | `dwStartType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying start type. |
| 6 | `dwErrorControl` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying error control. |
| 7 | `binaryPathName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying binary path name. |
| 8 | `loadOrderGroup` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying load order group. |
| 9 | `lpdwTagId` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing tag id storage. |
| 10 | `dependencies` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dependencies. |
| 11 | `serviceStartName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying service start name. |
| 12 | `hMem` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying mem. |
| 13 | `arg14` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg14. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwTagIdVal{};
wchar_t dependenciesBuf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCreateServiceEx(nullptr, L"", L"", 0U, 0U, 0U, 0U, L"", L"", &lpdwTagIdVal, dependenciesBuf, L"", L"", 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CreateServiceW`

**Kind:** `Function` | **Ordinal:** `1047` | **RVA:** `0x49AA0` | **CC:** `stdcall` | **x86 stack:** `52B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-createservicew)

Creates a service object and adds it to the specified service control manager database.

- **Internal Behavior / Modes:** Contains WoW64 / 32-bit compatibility path; Checks flag/bitmask branch(es): `dwServiceType & 0x30`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScEncryptPassword`, `ntdll!RtlSetLastWin32Error`, `sechost!ScWStrArraySize`, `kernel32!GetCurrentProcess`, `kernelbase!IsWow64Process2`, `sechost!RCreateWowService`, `sechost!ScMapRpcError`, `sechost!RCreateServiceWOW64W`, `sechost!RCreateServiceW`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (13 across corpus):** `adsnt!sub_18003456C`, `advapi32!CreateServiceWStub`, `appxdeploymentextensions.desktop!sub_1800BD520`, `bthavrcpappsvc!sub_180005050`, `catsrv!CCatalogServer::InstallService`, `catsrvut!CLTApp::OnNTServiceChanged`
- **Signature:** `SC_HANDLE CBNT_WINAPI CreateServiceW(SC_HANDLE hSCManager, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* lpdwTagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database. This handle is returned by the OpenSCManager function and must have the SC_MANAGER_CREATE_SERVICE access right. For more information, see Service Security and Access Rights . |
| 1 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | The name of the service to install. The maximum string length is 256 characters. The service control manager database preserves the case of the characters, but service name comparisons are always case insensitive. |
| 2 | `displayName` | `const wchar_t*` | `in, opt` | `8/4B` | The display name to be used by user interface programs to identify the service. This string has a maximum length of 256 characters. The name is case-preserved in the service control manager. Display name comparisons are always case-insensitive. |
| 3 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service. Before granting the requested access, the system checks the access token of the calling process. For a list of values, see Service Security and Access Rights . |
| 4 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | The service type. This parameter can be one of the following values. If you specify either SERVICE_WIN32_OWN_PROCESS or SERVICE_WIN32_SHARE_PROCESS , and the service is running in the context of the LocalSystem account , you can also specify the following... |
| 5 | `dwStartType` | `std::uint32_t` | `in` | `4/4B` | The service start options. This parameter can be one of the following values. |
| 6 | `dwErrorControl` | `std::uint32_t` | `in` | `4/4B` | The severity of the error, and action taken, if this service fails to start. This parameter can be one of the following values. |
| 7 | `binaryPathName` | `const wchar_t*` | `in, opt` | `8/4B` | The fully qualified path to the service binary file. If the path contains a space, it must be quoted so that it is correctly interpreted. |
| 8 | `loadOrderGroup` | `const wchar_t*` | `in, opt` | `8/4B` | The names of the load ordering group of which this service is a member. Specify NULL or an empty string if the service does not belong to a group. |
| 9 | `lpdwTagId` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives a tag value that is unique in the group specified in the lpLoadOrderGroup parameter. |
| 10 | `dependencies` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a double null-terminated array of null-separated names of services or load ordering groups that the system must start before this service. |
| 11 | `serviceStartName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the account under which the service should run. If the service type is SERVICE_WIN32_OWN_PROCESS, use an account name in the form DomainName &#92; UserName . |
| 12 | `password` | `const wchar_t*` | `in, opt` | `8/4B` | The password to the account name specified by the lpServiceStartName parameter. Specify an empty string if the account has no password or if the service runs in the LocalService, NetworkService, or LocalSystem account. |

- **Returns:** If the function succeeds, the return value is a handle to the service. If the function fails, the return value is NULL.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_CIRCULAR_DEPENDENCY`, `ERROR_DUPLICATE_SERVICE_NAME`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_NAME`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVICE_ACCOUNT`, `ERROR_SERVICE_EXISTS`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwTagIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeCreateServiceW(nullptr, L"", L"", 0U, 0U, 0U, 0U, L"", L"", &lpdwTagIdVal, L"", L"", L"");
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredBackupCredentials`

**Kind:** `Function` | **Ordinal:** `1048` | **RVA:** `0x5BBF0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Cred Backup Credentials`; delegates to `sechost!CredpAllocStrFromStr`, `sechost!CredpEncodeSecretEx`, `sechost!CredpNtStatusToWinStatus`, `kernel32!GetCurrentProcessId`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `advapi32!CredBackupCredentialsStub`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredpEncodeSecretEx`, `sechost!CredpNtStatusToWinStatus`, `kernel32!GetCurrentProcessId`, `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!CredBackupCredentialsStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredBackupCredentials(std::uintptr_t arg1, const char* sourceString, HLOCAL hMem, std::size_t size, char arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `sourceString` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying source string. |
| 2 | `hMem` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying mem. |
| 3 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |
| 4 | `arg5` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg5. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredBackupCredentials(0ULL, "", nullptr, 0ULL, char{});
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredDeleteA`

**Kind:** `Function` | **Ordinal:** `1049` | **RVA:** `0x5BD70` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-creddeletea)

The CredDelete function deletes a credential from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrDelete`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `advapi32!CredDeleteAStub`, `rasmans!DeleteCredentialsFromCredMan`, `rasmans!SaveCredentialsInCredMan`
- **Signature:** `std::int32_t CBNT_WINAPI CredDeleteA(const char* targetName, std::uint32_t type, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the credential to delete. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to delete. Must be one of the CRED_TYPE_* defined types. For a list of the defined types, see the Type member of the CREDENTIAL structure. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved and must be zero. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredDeleteA("", 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredDeleteW`

**Kind:** `Function` | **Ordinal:** `1050` | **RVA:** `0x5BE10` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-creddeletew)

The CredDelete function deletes a credential from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrDelete`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (31 across corpus):** `advapi32!CredDeleteWStub`, `eapphost!EapHost::Peer::Host::RemoveSavedCredentials`, `fsnvsdevicesource!sub_180018388`, `keymgr!sub_180002E60`, `keymgr!sub_18000407C`, `ntlanman!DfsNPCancelConnectionHelp`
- **Signature:** `std::int32_t CBNT_WINAPI CredDeleteW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the credential to delete. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to delete. Must be one of the CRED_TYPE_* defined types. For a list of the defined types, see the Type member of the CREDENTIAL structure. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved and must be zero. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredDeleteW(L"", 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredEncryptAndMarshalBinaryBlob`

**Kind:** `Function` | **Ordinal:** `1051` | **RVA:** `0x5CD00` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Cred Encrypt And Marshal Binary Blob`; delegates to `sechost!CredpEncryptAndMarshalBinaryBlobEx`; invoked by `advapi32!CredEncryptAndMarshalBinaryBlobStub`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!CredpEncryptAndMarshalBinaryBlobEx`
- **Callers (1 across corpus):** `advapi32!CredEncryptAndMarshalBinaryBlobStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredEncryptAndMarshalBinaryBlob(wchar_t* src, wchar_t* pszCredentials, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `src` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for src. |
| 1 | `pszCredentials` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for credentials. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t srcBuf[64]{};
wchar_t pszCredentialsBuf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCredEncryptAndMarshalBinaryBlob(srcBuf, pszCredentialsBuf, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredEnumerateA`

**Kind:** `Function` | **Ordinal:** `1052` | **RVA:** `0x5BEB0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credenumeratea)

The CredEnumerate function enumerates the credentials from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrEnumerate`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredentials`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!CredEnumerateAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredEnumerateA(const char* filter, std::uint32_t flags, std::uint32_t* count, void** credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `filter` | `const char*` | `in` | `8/4B` | Pointer to a null -terminated string that contains the filter for the returned credentials. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | The value of this parameter can be zero or more of the following values combined with a bitwise- OR operation. |
| 2 | `count` | `std::uint32_t*` | `out` | `8/4B` | Count of the credentials returned in the Credentials array. |
| 3 | `credential` | `void**` | `out` | `8/4B` | Pointer to an array of pointers to credentials. The returned credential is a single allocated block. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status codes can be returned.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t countVal{};
void* credentialOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeCredEnumerateA("", 0U, &countVal, &credentialOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredEnumerateW`

**Kind:** `Function` | **Ordinal:** `1053` | **RVA:** `0x1AA80` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credenumeratew)

The CredEnumerate function enumerates the credentials from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredentials`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (13 across corpus):** `advapi32!CredEnumerateWStub`, `keymgr!sub_1800039E0`, `schedsvc!CredStore::Upgrade`, `schedsvc!CredStore::WipeoutStore`, `taskcomp!CredStore::Upgrade`, `taskcomp!CredStore::WipeoutStore`
- **Signature:** `std::int32_t CBNT_WINAPI CredEnumerateW(const wchar_t* filter, std::uint32_t flags, std::uint32_t* count, void** credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `filter` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null -terminated string that contains the filter for the returned credentials. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | The value of this parameter can be zero or more of the following values combined with a bitwise- OR operation. |
| 2 | `count` | `std::uint32_t*` | `out` | `8/4B` | Count of the credentials returned in the Credentials array. |
| 3 | `credential` | `void**` | `out` | `8/4B` | Pointer to an array of pointers to credentials. The returned credential is a single allocated block. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status codes can be returned.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t countVal{};
void* credentialOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeCredEnumerateW(L"", 0U, &countVal, &credentialOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredFindBestCredentialA`

**Kind:** `Function` | **Ordinal:** `1054` | **RVA:** `0x5BFC0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credfindbestcredentiala)

The CredFindBestCredential function searches the Credentials Management (CredMan) database for the set of generic credentials that are associated with the current logon session and that best match the specified target resource.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrFindBestCredential`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredential`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredFindBestCredentialAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredFindBestCredentialA(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const char*` | `in` | `8/4B` | A pointer to a null-terminated string that contains the name of the target resource for which to find credentials. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | The type of credentials to search for. Currently, this function supports only CRED_TYPE_GENERIC . |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved. |
| 3 | `credential` | `void*` | `out` | `8/4B` | The address of a pointer to a CREDENTIAL structure that specifies the set of credentials this function finds. When you have finished using this structure, free it by calling the CredFree function. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredFindBestCredentialA("", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredFindBestCredentialW`

**Kind:** `Function` | **Ordinal:** `1055` | **RVA:** `0x5C0C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credfindbestcredentialw)

The CredFindBestCredential function searches the Credentials Management (CredMan) database for the set of generic credentials that are associated with the current logon session and that best match the specified target resource.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrFindBestCredential`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredential`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredFindBestCredentialWStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredFindBestCredentialW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string that contains the name of the target resource for which to find credentials. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | The type of credentials to search for. Currently, this function supports only CRED_TYPE_GENERIC . |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Reserved. |
| 3 | `credential` | `void*` | `out` | `8/4B` | The address of a pointer to a CREDENTIAL structure that specifies the set of credentials this function finds. When you have finished using this structure, free it by calling the CredFree function. |

- **Returns:** If the function succeeds, it returns TRUE . If the function fails, it returns FALSE . To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredFindBestCredentialW(L"", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredFree`

**Kind:** `Function` | **Ordinal:** `1056` | **RVA:** `0x265B0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credfree)

The CredFree function frees a buffer returned by any of the credentials management functions.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (111 across corpus):** `advapi32!AuditFreeStub`, `advapi32!AuditLookupCategoryNameA`, `advapi32!AuditLookupSubCategoryNameA`, `advapi32!CredFreeStub`, `advapi32!CredIsMarshaledCredentialA`, `auditpolcore!AdtRemoveAllUsers`
- **Signature:** `void CBNT_WINAPI CredFree(void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `void*` | `in` | `8/4B` | Pointer to the buffer to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::SecHost::InvokeCredFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `sechost!CredGetSessionTypes`

**Kind:** `Function` | **Ordinal:** `1057` | **RVA:** `0x5C1C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credgetsessiontypes)

The CredGetSessionTypes function returns the maximum persistence supported by the current logon session. A separate maximum persistence is returned for each credential type.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `advapi32!CredGetSessionTypesStub`, `keymgr!sub_180003684`, `vault!CheckCredmanSupportedTypes`, `wincredui!CreduiPasswordDialog::CreduiPasswordDialog`
- **Signature:** `std::int32_t CBNT_WINAPI CredGetSessionTypes(std::uint32_t maximumPersistCount, std::uint32_t* maximumPersist)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `maximumPersistCount` | `std::uint32_t` | `in` | `4/4B` | Number of elements in the MaximumPersist array. Use CRED_TYPE_MAXIMUM to return all of the currently defined credential types. |
| 1 | `maximumPersist` | `std::uint32_t*` | `out` | `8/4B` | Pointer to an array to return the persistence values in. The passed in array should be MaximumPersistCount elements long. |

- **Returns:** This function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_NO_SUCH_LOGON_SESSION`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t maximumPersistVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredGetSessionTypes(0U, &maximumPersistVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredGetTargetInfoA`

**Kind:** `Function` | **Ordinal:** `1058` | **RVA:** `0x5C230` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credgettargetinfoa)

The CredGetTargetInfo function retrieves all known target name information for the named target computer.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrGetTargetInfo`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertTargetInfo`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredGetTargetInfoAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredGetTargetInfoA(const char* targetName, std::uint32_t flags, void* targetInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the target computer for which information is to be retrieved. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags controlling the operation of the function. The following flag can be used: CRED_ALLOW_NAME_RESOLUTION If no target information can be found for TargetName name resolution is done on TargetName to convert it to other forms. |
| 2 | `targetInfo` | `void*` | `out` | `8/4B` | Pointer to a single allocated block buffer to contain the target information. At least one of the returned members of TargetInfo will be non-NULL. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_NOT_FOUND Target information for the named server is not available.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredGetTargetInfoA("", 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredGetTargetInfoW`

**Kind:** `Function` | **Ordinal:** `1059` | **RVA:** `0x5C310` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credgettargetinfow)

The CredGetTargetInfo function retrieves all known target name information for the named target computer.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrGetTargetInfo`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertTargetInfo`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `advapi32!CredGetTargetInfoWStub`, `wincredui!CreduiPasswordDialog::CreduiPasswordDialog`
- **Signature:** `std::int32_t CBNT_WINAPI CredGetTargetInfoW(const wchar_t* targetName, std::uint32_t flags, void* targetInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the target computer for which information is to be retrieved. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags controlling the operation of the function. The following flag can be used: CRED_ALLOW_NAME_RESOLUTION If no target information can be found for TargetName name resolution is done on TargetName to convert it to other forms. |
| 2 | `targetInfo` | `void*` | `out` | `8/4B` | Pointer to a single allocated block buffer to contain the target information. At least one of the returned members of TargetInfo will be non-NULL. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_NOT_FOUND Target information for the named server is not available.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredGetTargetInfoW(L"", 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredIsMarshaledCredentialW`

**Kind:** `Function` | **Ordinal:** `1060` | **RVA:** `0x5CD30` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credismarshaledcredentialw)

The CredIsMarshaledCredential function determines whether a specified user name string is a marshaled credential previously marshaled by CredMarshalCredential .

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~19 decompiled lines.
- **Direct Callees:** `sechost!CredUnmarshalCredentialW`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (29 across corpus):** `advapi32!CredIsMarshaledCredentialWStub`, `biocredprov!NgcUtils::UnpackNegotiateInputSerializationBufferInt`, `credprovs!CPasswordProvider::_SetInputAuthIdentity`, `credui!CredUIParseUserNameWithType`, `devicengccredprov!NgcUtils::UnpackNegotiateInputSerializationBufferInt`, `facecredentialprovider!sub_18006FFB4`
- **Signature:** `std::int32_t CBNT_WINAPI CredIsMarshaledCredentialW(const wchar_t* marshaledCredential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `marshaledCredential` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the marshaled credential. |

- **Returns:** This function returns TRUE if MarshaledCredential is a marshaled credential and FALSE if it is not.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredIsMarshaledCredentialW(L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredIsProtectedA`

**Kind:** `Function` | **Ordinal:** `1061` | **RVA:** `0x5CD80` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credisprotecteda)

The CredIsProtected function specifies whether the specified credentials are encrypted by a previous call to the CredProtect function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredIsProtectedW`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredIsProtectedAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredIsProtectedA(char* pszProtectedCredentials, void* pProtectionType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszProtectedCredentials` | `char*` | `in` | `8/4B` | A pointer to a null-terminated string that specifies the credentials to test. |
| 1 | `pProtectionType` | `void*` | `out` | `8/4B` | A pointer to a value from the CRED_PROTECTION_TYPE enumeration that specifies whether the credentials specified in the pszProtectedCredentials parameter are protected. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszProtectedCredentialsBuf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCredIsProtectedA(pszProtectedCredentialsBuf, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredIsProtectedW`

**Kind:** `Function` | **Ordinal:** `1062` | **RVA:** `0x219C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credisprotectedw)

The CredIsProtected function specifies whether the specified credentials are encrypted by a previous call to the CredProtect function.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredUnmarshalCredentialW`, `ntdll!RtlCompareMemory`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (51 across corpus):** `aadcloudap!CredentialsSerializeHelper::UnprotectCredentialStrin`, `advapi32!CredIsProtectedWStub`, `cflapi!CredProtectAlloc`, `cloudap!_DecodePin`, `credprovs!CredProtectAlloc`, `credprovs!GetPasswordFromAuthIdentity`
- **Signature:** `std::int32_t CBNT_WINAPI CredIsProtectedW(wchar_t* pszProtectedCredentials, void* pProtectionType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszProtectedCredentials` | `wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated string that specifies the credentials to test. |
| 1 | `pProtectionType` | `void*` | `out` | `8/4B` | A pointer to a value from the CRED_PROTECTION_TYPE enumeration that specifies whether the credentials specified in the pszProtectedCredentials parameter are protected. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
wchar_t pszProtectedCredentialsBuf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeCredIsProtectedW(pszProtectedCredentialsBuf, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredMarshalCredentialA`

**Kind:** `Function` | **Ordinal:** `1063` | **RVA:** `0x5CE20` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credmarshalcredentiala)

The CredMarshalCredential function transforms a credential into a text string. Historically, many functions, such as NetUseAdd , take a domain name, user name, and password as credentials.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredMarshalCredentialW`, `sechost!CredpAllocStrFromStr`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredMarshalCredentialAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredMarshalCredentialA(std::uint32_t credType, void* credential, void* marshaledCredential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credType` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to marshal. |
| 1 | `credential` | `void*` | `in` | `8/4B` | Credential to marshal. This is one of the CRED_MARSHAL_TYPE values. If CredType is CertCredential , Credential points to a CERT_CREDENTIAL_INFO structure. |
| 2 | `marshaledCredential` | `void*` | `out` | `8/4B` | Pointer to a null -terminated string that contains the marshaled credential. The caller should free the returned buffer using CredFree . |

- **Returns:** This function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_INVALID_PARAMETER CredType is not valid.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredMarshalCredentialA(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredMarshalCredentialW`

**Kind:** `Function` | **Ordinal:** `1064` | **RVA:** `0x5CE90` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credmarshalcredentialw)

The CredMarshalCredential function transforms a credential into a text string. Historically, many functions, such as NetUseAdd , take a domain name, user name, and password as credentials.

- **Internal Behavior / Modes:** Dispatches `switch (CredType)` across 5 case(s) (incl. `CertCredential`, `UsernameTargetCredential`, `UsernameForPackedCredentials`, `BinaryBlobCredential`, `BinaryBlobForSystem`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!CredpMarshalSize`, `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`, `sechost!CredpMarshalChar`, `sechost!CredpMarshalBytes`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (20 across corpus):** `advapi32!CredMarshalCredentialWStub`, `credui!CredpGetMarshalledCertHashFromCspData`, `efsadu!EfsUIUtilpPromptForPinDialog`, `networkmobilesettings!SystemSettings::DataModel::EapTlsCertPinCredUI::Show`, `networkmobilesettings!SystemSettings::Handlers::VpnConnectionSetting::Show`, `rascustom!LibInterface::SetCredentialUserData`
- **Signature:** `std::int32_t CBNT_WINAPI CredMarshalCredentialW(std::uint32_t credType, void* credential, void* marshaledCredential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credType` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to marshal. |
| 1 | `credential` | `void*` | `in` | `8/4B` | Credential to marshal. This is one of the CRED_MARSHAL_TYPE values. If CredType is CertCredential , Credential points to a CERT_CREDENTIAL_INFO structure. |
| 2 | `marshaledCredential` | `void*` | `out` | `8/4B` | Pointer to a null -terminated string that contains the marshaled credential. The caller should free the returned buffer using CredFree . |

- **Returns:** This function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_INVALID_PARAMETER CredType is not valid.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredMarshalCredentialW(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredParseUserNameWithType`

**Kind:** `Function` | **Ordinal:** `1065` | **RVA:** `0x5E790` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Cred Parse User Name With Type`; delegates to `ntdll!wcsrchr`, `ntdll!wcschr`, `sechost!CredUnmarshalCredentialW`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `credui!SspiHelperProcessEncodedPackedCredentials`, `kerberos!CopyCredManCredentials`, `kerberos!KerbCheckCredMgrForGivenTarget`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!wcsrchr`, `ntdll!wcschr`, `sechost!CredUnmarshalCredentialW`, `kernelbase!LocalFree`, `ntdll!RtlInitUnicodeString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (17 across corpus):** `credui!SspiHelperProcessEncodedPackedCredentials`, `kerberos!CopyCredManCredentials`, `kerberos!KerbCheckCredMgrForGivenTarget`, `kerberos!KerbCheckUserNameForCert`, `kerberos!KerbConvertCertCredential`, `lsasrv!LsapGetPasswordFromCredmanForUsernameTarget`
- **Signature:** `std::int32_t CBNT_WINAPI CredParseUserNameWithType(const wchar_t* sourceString, void* destinationString, void* arg3, std::int32_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying source string. |
| 1 | `destinationString` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing destination string storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg4 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_ACCOUNT_NAME`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::int32_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeCredParseUserNameWithType(L"", nullptr, nullptr, &arg4Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredProfileLoaded`

**Kind:** `Function` | **Ordinal:** `1066` | **RVA:** `0x5C3F0` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `sechost.dll` routine implementing `Cred Profile Loaded`; delegates to `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `advapi32!CredProfileLoadedStub`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `advapi32!CredProfileLoadedStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredProfileLoaded()`

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredProfileLoaded();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredProfileLoadedEx`

**Kind:** `Function` | **Ordinal:** `1067` | **RVA:** `0x1A940` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Cred Profile Loaded Ex`; delegates to `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `advapi32!CredProfileLoadedExStub`, `profsvc!CUserProfile::NotifyCredMan`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!CredProfileLoadedExStub`, `profsvc!CUserProfile::NotifyCredMan`
- **Signature:** `std::uint32_t CBNT_WINAPI CredProfileLoadedEx(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredProfileLoadedEx(0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredProfileUnloaded`

**Kind:** `Function` | **Ordinal:** `1068` | **RVA:** `0x5C460` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `sechost.dll` routine implementing `Cred Profile Unloaded`; delegates to `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `advapi32!CredProfileUnloadedStub`, `profsvc!CUserProfile::NotifyCredMan`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!CredProfileUnloadedStub`, `profsvc!CUserProfile::NotifyCredMan`
- **Signature:** `std::int32_t CBNT_WINAPI CredProfileUnloaded()`

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredProfileUnloaded();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredProtectA`

**Kind:** `Function` | **Ordinal:** `1069` | **RVA:** `0x5D080` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credprotecta)

The CredProtect function encrypts the specified credentials so that only the current security context can decrypt them.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `kernelbase!LocalAlloc`, `sechost!CredProtectEx`, `ntdll!memmove`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredProtectAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredProtectA(std::int32_t fAsSelf, char* pszCredentials, std::uint32_t cchCredentials, char* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fAsSelf` | `std::int32_t` | `in` | `4/4B` | Set to TRUE to specify that the credentials are encrypted in the security context of the current process. Set to FALSE to specify that credentials are encrypted in the security context of the calling thread security context. |
| 1 | `pszCredentials` | `char*` | `in` | `8/4B` | A pointer to a string that specifies the credentials to encrypt. The function encrypts the number of characters provided in the cchCredentials parameter. |
| 2 | `cchCredentials` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the pszCredentials buffer. |
| 3 | `pszProtectedCredentials` | `char*` | `out` | `8/4B` | A pointer to a string that, on output, receives the encrypted credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `inout` | `8/4B` | The size, in characters of the pszProtectedCredentials buffer. On output, if the pszProtectedCredentials is not of sufficient size to receive the encrypted credentials, this parameter specifies the required size, in characters, of the pszProtectedCredentials... |
| 5 | `protectionType` | `void*` | `out` | `8/4B` | A pointer to a CRED_PROTECTION_TYPE enumeration type that, on output, specifies the type of protection provided. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszCredentialsBuf[64]{};
char pszProtectedCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredProtectA(0, pszCredentialsBuf, 0U, pszProtectedCredentialsBuf, &pcchMaxCharsVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredProtectEx`

**Kind:** `Function` | **Ordinal:** `1070` | **RVA:** `0x5D200` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Cred Protect Ex`; delegates to `sechost!CredpEncryptAndMarshalBinaryBlobEx`, `ntdll!memmove`, `ntdll!RtlCompareMemory`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `credprovs!CPasswordCredential::_EncryptAndMarshal`, `credui!CredPackKerbBufferFromStrings`, `sechost!CredProtectA`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpEncryptAndMarshalBinaryBlobEx`, `ntdll!memmove`, `ntdll!RtlCompareMemory`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `credprovs!CPasswordCredential::_EncryptAndMarshal`, `credui!CredPackKerbBufferFromStrings`, `sechost!CredProtectA`, `sechost!CredProtectW`
- **Signature:** `std::int32_t CBNT_WINAPI CredProtectEx(std::uint32_t flags, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `pszCredentials` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for credentials. |
| 2 | `cchCredentials` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of credentials. |
| 3 | `pszProtectedCredentials` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for protected credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving pcch max chars on output. |
| 5 | `protectionType` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving protection type on output. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
wchar_t pszCredentialsBuf[64]{};
wchar_t pszProtectedCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredProtectEx(0U, pszCredentialsBuf, 0U, pszProtectedCredentialsBuf, &pcchMaxCharsVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredProtectW`

**Kind:** `Function` | **Ordinal:** `1071` | **RVA:** `0x5D390` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credprotectw)

The CredProtect function encrypts the specified credentials so that only the current security context can decrypt them.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!CredProtectEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (31 across corpus):** `advapi32!CredProtectWStub`, `cflapi!CredProtectAlloc`, `clouddomainjoindatamodelserver!sub_18003A8E8`, `cloudexperiencehostbroker!sub_180012D84`, `credprovs!CredProtectAlloc`, `credprovslegacy!CredProtectAlloc`
- **Signature:** `std::int32_t CBNT_WINAPI CredProtectW(std::int32_t fAsSelf, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fAsSelf` | `std::int32_t` | `in` | `4/4B` | Set to TRUE to specify that the credentials are encrypted in the security context of the current process. Set to FALSE to specify that credentials are encrypted in the security context of the calling thread security context. |
| 1 | `pszCredentials` | `wchar_t*` | `in` | `8/4B` | A pointer to a string that specifies the credentials to encrypt. The function encrypts the number of characters provided in the cchCredentials parameter. |
| 2 | `cchCredentials` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the pszCredentials buffer. |
| 3 | `pszProtectedCredentials` | `wchar_t*` | `out` | `8/4B` | A pointer to a string that, on output, receives the encrypted credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `inout` | `8/4B` | The size, in characters of the pszProtectedCredentials buffer. On output, if the pszProtectedCredentials is not of sufficient size to receive the encrypted credentials, this parameter specifies the required size, in characters, of the pszProtectedCredentials... |
| 5 | `protectionType` | `void*` | `out` | `8/4B` | A pointer to a CRED_PROTECTION_TYPE enumeration type that, on output, specifies the type of protection provided. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`
```cpp
wchar_t pszCredentialsBuf[64]{};
wchar_t pszProtectedCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredProtectW(0, pszCredentialsBuf, 0U, pszProtectedCredentialsBuf, &pcchMaxCharsVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredReadA`

**Kind:** `Function` | **Ordinal:** `1072` | **RVA:** `0x5C4D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credreada)

The CredRead function reads a credential from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrRead`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredential`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `advapi32!CredReadAStub`, `rasmans!SaveCredentialsInCredMan`
- **Signature:** `std::int32_t CBNT_WINAPI CredReadA(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the credential to read. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to read. Type must be one of the CRED_TYPE_* defined types. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Currently reserved and must be zero. |
| 3 | `credential` | `void*` | `out` | `8/4B` | Pointer to a single allocated block buffer to return the credential. Any pointers contained within the buffer are pointers to locations within this single allocated block. The single returned buffer must be freed by calling CredFree . |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredReadA("", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredReadByTokenHandle`

**Kind:** `Function` | **Ordinal:** `1073` | **RVA:** `0x5C5D0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Cred Read By Token Handle`; delegates to `sechost!CredpAllocStrFromStr`, `kernel32!GetCurrentProcessId`, `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `advapi32!CredReadByTokenHandleStub`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `kernel32!GetCurrentProcessId`, `rpcrt4!NdrClientCall3`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredential`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredReadByTokenHandleStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredReadByTokenHandle(std::uintptr_t arg1, const char* sourceString, std::int32_t arg3, std::int32_t arg4, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `sourceString` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying source string. |
| 2 | `arg3` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `credential` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing credential storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredReadByTokenHandle(0ULL, "", 0, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredReadDomainCredentialsA`

**Kind:** `Function` | **Ordinal:** `1074` | **RVA:** `0x5C710` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credreaddomaincredentialsa)

The CredReadDomainCredentials function reads the domain credentials from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertTargetInfo`, `sechost!CredrReadDomainCredentials`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredentials`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredReadDomainCredentialsAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredReadDomainCredentialsA(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetInfo` | `const void*` | `in` | `8/4B` | Target information that identifies the target server. At least one of the naming members must not be NULL : NetbiosServerName, DnsServerName, NetbiosDomainName, DnsDomainName or DnsTreeName. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags controlling the operation of the function. The following flag is defined: CRED_CACHE_TARGET_INFORMATION Cache the TargetInfo for a subsequent read using CredGetTargetInfo . |
| 2 | `count` | `std::uint32_t*` | `out` | `8/4B` | Count of the credentials returned in the Credentials array. |
| 3 | `credential` | `void**` | `out` | `8/4B` | Pointer to an array of pointers to credentials. The most specific existing credential matching the TargetInfo is returned. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t countVal{};
void* credentialOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeCredReadDomainCredentialsA(nullptr, 0U, &countVal, &credentialOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredReadDomainCredentialsW`

**Kind:** `Function` | **Ordinal:** `1075` | **RVA:** `0x5C820` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credreaddomaincredentialsw)

The CredReadDomainCredentials function reads the domain credentials from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertTargetInfo`, `sechost!CredrReadDomainCredentials`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredentials`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `advapi32!CredReadDomainCredentialsWStub`, `credprovs!CPasswordProvider::_LoadPersistedCredentials`, `smartcardcredentialprovider!CProvider::_LoadPersistedCredentials`, `wincredui!CreduiPasswordDialog::CreduiPasswordDialog`, `wincredui!DemoteOldDefaultSSOCred`, `winhttp!SESSION::GetCachedCreds`
- **Signature:** `std::int32_t CBNT_WINAPI CredReadDomainCredentialsW(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetInfo` | `const void*` | `in` | `8/4B` | Target information that identifies the target server. At least one of the naming members must not be NULL : NetbiosServerName, DnsServerName, NetbiosDomainName, DnsDomainName or DnsTreeName. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags controlling the operation of the function. The following flag is defined: CRED_CACHE_TARGET_INFORMATION Cache the TargetInfo for a subsequent read using CredGetTargetInfo . |
| 2 | `count` | `std::uint32_t*` | `out` | `8/4B` | Count of the credentials returned in the Credentials array. |
| 3 | `credential` | `void**` | `out` | `8/4B` | Pointer to an array of pointers to credentials. The most specific existing credential matching the TargetInfo is returned. |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t countVal{};
void* credentialOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeCredReadDomainCredentialsW(nullptr, 0U, &countVal, &credentialOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredReadW`

**Kind:** `Function` | **Ordinal:** `1076` | **RVA:** `0x1A840` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credreadw)

The CredRead function reads a credential from the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredrRead`, `sechost!CredpNtStatusToWinStatus`, `sechost!CredpConvertCredential`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (25 across corpus):** `advapi32!CredReadWStub`, `credprovs!CGenericProvider::_LoadPersistedCredentials`, `credui!CredUIReadSSOCredA`, `credui!CredUIReadSSOCredW`, `eapphost!EapHost::Peer::Host::CaptureSessionCreds`, `eapprovp!MigrateCredsThread`
- **Signature:** `std::int32_t CBNT_WINAPI CredReadW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the name of the credential to read. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Type of the credential to read. Type must be one of the CRED_TYPE_* defined types. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Currently reserved and must be zero. |
| 3 | `credential` | `void*` | `out` | `8/4B` | Pointer to a single allocated block buffer to return the credential. Any pointers contained within the buffer are pointers to locations within this single allocated block. The single returned buffer must be freed by calling CredFree . |

- **Returns:** The function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredReadW(L"", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredRestoreCredentials`

**Kind:** `Function` | **Ordinal:** `1077` | **RVA:** `0x5C940` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Cred Restore Credentials`; delegates to `sechost!CredpAllocStrFromStr`, `sechost!CredpEncodeSecretEx`, `sechost!CredpNtStatusToWinStatus`, `rpcrt4!NdrClientCall3`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `advapi32!CredRestoreCredentialsStub`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredpEncodeSecretEx`, `sechost!CredpNtStatusToWinStatus`, `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `advapi32!CredRestoreCredentialsStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredRestoreCredentials(const char* sourceString, HLOCAL hMem, std::size_t size, char arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying source string. |
| 1 | `hMem` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying mem. |
| 2 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |
| 3 | `arg4` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg4. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredRestoreCredentials("", nullptr, 0ULL, char{});
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredUnmarshalCredentialA`

**Kind:** `Function` | **Ordinal:** `1078` | **RVA:** `0x5D3B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credunmarshalcredentiala)

The CredUnmarshalCredential function transforms a marshaled credential back into its original form.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `sechost!CredUnmarshalCredentialW`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `advapi32!CredIsMarshaledCredentialA`, `advapi32!CredUnmarshalCredentialAStub`, `basecsp!LocalSetProvParam`
- **Signature:** `std::int32_t CBNT_WINAPI CredUnmarshalCredentialA(const char* marshaledCredential, const void* credType, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `marshaledCredential` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the marshaled credential. |
| 1 | `credType` | `const void*` | `out` | `8/4B` | Type of credential specified by MarshaledCredential . This is one of the CRED_MARSHAL_TYPE values. |
| 2 | `credential` | `void*` | `out` | `8/4B` | Pointer to the unmarshaled credential. If CredType returns CertCredential , the returned pointer is to a CERT_CREDENTIAL_INFO structure. |

- **Returns:** This function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_INVALID_PARAMETER MarshaledCredential is not valid.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredUnmarshalCredentialA("", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredUnmarshalCredentialW`

**Kind:** `Function` | **Ordinal:** `1079` | **RVA:** `0x21AA0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credunmarshalcredentialw)

The CredUnmarshalCredential function transforms a marshaled credential back into its original form.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!CredpUnmarshalChar`, `kernelbase!LocalAlloc`, `sechost!CredpUnmarshalBytes`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (40 across corpus):** `advapi32!CredUnmarshalCredentialWStub`, `biocredprov!NgcUtils::UnpackNegotiateInputSerializationBufferInt`, `certenroll!CCredManager::PromptForUsername`, `credui!CredpCheckUserNameForCert`, `credui!SspiHelperProcessEncodedPackedCredentials`, `devicengccredprov!NgcUtils::UnpackNegotiateInputSerializationBufferInt`
- **Signature:** `std::int32_t CBNT_WINAPI CredUnmarshalCredentialW(const wchar_t* marshaledCredential, const void* credType, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `marshaledCredential` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated string that contains the marshaled credential. |
| 1 | `credType` | `const void*` | `out` | `8/4B` | Type of credential specified by MarshaledCredential . This is one of the CRED_MARSHAL_TYPE values. |
| 2 | `credential` | `void*` | `out` | `8/4B` | Pointer to the unmarshaled credential. If CredType returns CertCredential , the returned pointer is to a CERT_CREDENTIAL_INFO structure. |

- **Returns:** This function returns TRUE on success and FALSE on failure. The GetLastError function can be called to get a more specific status code. The following status code can be returned: ERROR_INVALID_PARAMETER MarshaledCredential is not valid.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredUnmarshalCredentialW(L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredUnprotectA`

**Kind:** `Function` | **Ordinal:** `1080` | **RVA:** `0x5D460` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credunprotecta)

The CredUnprotect function decrypts credentials that were previously encrypted by using the CredProtect function. The credentials must have been encrypted in the same security context in which CredUnprotect is called.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!CredpAllocStrFromStr`, `kernelbase!LocalAlloc`, `sechost!CredUnprotectEx`, `ntdll!memmove`, `kernelbase!GetLastError`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredUnprotectAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredUnprotectA(std::int32_t fAsSelf, char* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, char* pszCredentials, std::uint32_t* pcchMaxChars)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fAsSelf` | `std::int32_t` | `in` | `4/4B` | Set to TRUE to specify that the credentials were encrypted in the security context of the current process. Set to FALSE to specify that credentials were encrypted in the security context of the calling thread security context. |
| 1 | `pszProtectedCredentials` | `char*` | `in` | `8/4B` | A pointer to a string that specifies the encrypted credentials. |
| 2 | `cchProtectedCredentials` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the pszProtectedCredentials buffer. |
| 3 | `pszCredentials` | `char*` | `out` | `8/4B` | A pointer to a string that, on output, receives the decrypted credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `inout` | `8/4B` | The size, in characters of the pszCredentials buffer. On output, if the pszCredentials is not of sufficient size to receive the encrypted credentials, this parameter specifies the required size, in characters, of the pszCredentials buffer. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function. The following table shows common values for the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_NOT_CAPABLE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pszProtectedCredentialsBuf[64]{};
char pszCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredUnprotectA(0, pszProtectedCredentialsBuf, 0U, pszCredentialsBuf, &pcchMaxCharsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredUnprotectEx`

**Kind:** `Function` | **Ordinal:** `1081` | **RVA:** `0x5D600` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Cred Unprotect Ex`; delegates to `sechost!CredpUnmarshalandDecodeStringEx`, `ntdll!memmove`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `cloudap!_DecodePin`, `kerberos!KerbDecodeSecretEx`, `lsasrv!CredpValidateCredential`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpUnmarshalandDecodeStringEx`, `ntdll!memmove`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (9 across corpus):** `cloudap!_DecodePin`, `kerberos!KerbDecodeSecretEx`, `lsasrv!CredpValidateCredential`, `lsasrv!LsapDecodeSecret`, `lsasrv!LsapDecryptPassword`, `lsasrv!NegDecodeSecret`
- **Signature:** `std::int32_t CBNT_WINAPI CredUnprotectEx(std::uint32_t flags, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `pszProtectedCredentials` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for protected credentials. |
| 2 | `cchProtectedCredentials` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of protected credentials. |
| 3 | `pszCredentials` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing pcch max chars storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_HANDLE`
```cpp
wchar_t pszProtectedCredentialsBuf[64]{};
wchar_t pszCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredUnprotectEx(0U, pszProtectedCredentialsBuf, 0U, pszCredentialsBuf, &pcchMaxCharsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredUnprotectW`

**Kind:** `Function` | **Ordinal:** `1082` | **RVA:** `0x5D740` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credunprotectw)

The CredUnprotect function decrypts credentials that were previously encrypted by using the CredProtect function. The credentials must have been encrypted in the same security context in which CredUnprotect is called.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!CredUnprotectEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (30 across corpus):** `aadcloudap!CredentialsSerializeHelper::UnprotectCredentialStrin`, `advapi32!CredUnprotectWStub`, `credprovs!GetPasswordFromAuthIdentity`, `credui!CredUnPackKerbAndGenericAuthBuffer`, `eappcfgui!EapHost::Peer::Config::Internal::GenerateConfigBlobA`, `eapprovp!EapMsChapv2DecryptPassword`
- **Signature:** `std::int32_t CBNT_WINAPI CredUnprotectW(std::int32_t fAsSelf, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fAsSelf` | `std::int32_t` | `in` | `4/4B` | Set to TRUE to specify that the credentials were encrypted in the security context of the current process. Set to FALSE to specify that credentials were encrypted in the security context of the calling thread security context. |
| 1 | `pszProtectedCredentials` | `wchar_t*` | `in` | `8/4B` | A pointer to a string that specifies the encrypted credentials. |
| 2 | `cchProtectedCredentials` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the pszProtectedCredentials buffer. |
| 3 | `pszCredentials` | `wchar_t*` | `out` | `8/4B` | A pointer to a string that, on output, receives the decrypted credentials. |
| 4 | `pcchMaxChars` | `std::uint32_t*` | `inout` | `8/4B` | The size, in characters of the pszCredentials buffer. On output, if the pszCredentials is not of sufficient size to receive the encrypted credentials, this parameter specifies the required size, in characters, of the pszCredentials buffer. |

- **Returns:** TRUE if the function succeeds; otherwise, FALSE . For extended error information, call the GetLastError function. The following table shows common values for the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_NOT_CAPABLE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`
```cpp
wchar_t pszProtectedCredentialsBuf[64]{};
wchar_t pszCredentialsBuf[64]{};
std::uint32_t pcchMaxCharsVal{};
const auto res = CbNt::Layers::SecHost::InvokeCredUnprotectW(0, pszProtectedCredentialsBuf, 0U, pszCredentialsBuf, &pcchMaxCharsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredWriteA`

**Kind:** `Function` | **Ordinal:** `1083` | **RVA:** `0x5CAA0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credwritea)

The CredWrite function creates a new credential or modifies an existing credential in the user's credential set. The new credential is associated with the logon session of the current token. The token must not have the user's security identifier (SID) disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertCredential`, `ntdll!RtlSetLastWin32Error`, `sechost!CredrWrite`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (6 across corpus):** `advapi32!CredWriteAStub`, `eapprovp!SaveCredsThread`, `raschap!SaveCredsThread`, `rasmans!SaveCredentialsInCredMan`, `rastls!SaveCredsThread`, `ttlsauth!SaveCredsThread`
- **Signature:** `std::int32_t CBNT_WINAPI CredWriteA(const void* credential, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credential` | `const void*` | `in` | `8/4B` | A pointer to the CREDENTIAL structure to be written. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags that control the function's operation. The following flag is defined. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . Call the GetLastError function to get a more specific status code. The following status codes can be returned. Other smart card errors can be returned when writing a CRED_TYPE_CERTIFICATE credential.
- **Possible Error / Status Codes:** `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_FLAGS`, `ERROR_BAD_USERNAME`, `ERROR_NOT_FOUND`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredWriteA(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredWriteDomainCredentialsA`

**Kind:** `Function` | **Ordinal:** `1084` | **RVA:** `0x5CB40` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credwritedomaincredentialsa)

The CredWriteDomainCredentials function writes domain credentials to the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertCredential`, `sechost!CredpConvertTargetInfo`, `sechost!CredrWriteDomainCredentials`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!CredWriteDomainCredentialsAStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredWriteDomainCredentialsA(const void* targetInfo, const void* credential, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetInfo` | `const void*` | `in` | `8/4B` | Identifies the target server. At least one of the naming members must be non- NULL and can be NetbiosServerName , DnsServerName , NetbiosDomainName , DnsDomainName , or DnsTreeName . |
| 1 | `credential` | `const void*` | `in` | `8/4B` | Credential to be written. The credential must be one that matches TargetInfo For instance, if the TargetName is a wildcard DNS name, then the TargetName member of the credential must be a postfix of the DnsServerName member from the TargetInfo . |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags to control the operation of the API. The following flag is defined. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . Call the GetLastError function to get a more specific status code. The following status codes can be returned. Other smart card errors can be returned when writing a CRED_TYPE_CERTIFICATE credential.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_BAD_USERNAME`, `ERROR_NOT_FOUND`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredWriteDomainCredentialsA(nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredWriteDomainCredentialsW`

**Kind:** `Function` | **Ordinal:** `1085` | **RVA:** `0x5CC20` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credwritedomaincredentialsw)

The CredWriteDomainCredentials function writes domain credentials to the user's credential set. The credential set used is the one associated with the logon session of the current token. The token must not have the user's SID disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertCredential`, `sechost!CredpConvertTargetInfo`, `sechost!CredrWriteDomainCredentials`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `advapi32!CredWriteDomainCredentialsWStub`, `wincredui!LocalCredWriteDomainCredentialsW`
- **Signature:** `std::int32_t CBNT_WINAPI CredWriteDomainCredentialsW(const void* targetInfo, const void* credential, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetInfo` | `const void*` | `in` | `8/4B` | Identifies the target server. At least one of the naming members must be non- NULL and can be NetbiosServerName , DnsServerName , NetbiosDomainName , DnsDomainName , or DnsTreeName . |
| 1 | `credential` | `const void*` | `in` | `8/4B` | Credential to be written. The credential must be one that matches TargetInfo For instance, if the TargetName is a wildcard DNS name, then the TargetName member of the credential must be a postfix of the DnsServerName member from the TargetInfo . |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags to control the operation of the API. The following flag is defined. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . Call the GetLastError function to get a more specific status code. The following status codes can be returned. Other smart card errors can be returned when writing a CRED_TYPE_CERTIFICATE credential.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_FLAGS`, `ERROR_BAD_USERNAME`, `ERROR_NOT_FOUND`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredWriteDomainCredentialsW(nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredWriteW`

**Kind:** `Function` | **Ordinal:** `1086` | **RVA:** `0x1A9B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincred/nf-wincred-credwritew)

The CredWrite function creates a new credential or modifies an existing credential in the user's credential set. The new credential is associated with the logon session of the current token. The token must not have the user's security identifier (SID) disabled.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertCredential`, `ntdll!RtlSetLastWin32Error`, `sechost!CredrWrite`, `sechost!CredpNtStatusToWinStatus`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (27 across corpus):** `advapi32!CredWriteWStub`, `credprovs!CGenericCredential::_CheckAndPersistCredentials`, `credprovs!CPasswordCredential::_CheckAndPersistCredentials`, `credui!CredUIStoreSSOCredW`, `fsnvsdevicesource!sub_180018804`, `keymgr!sub_180002E60`
- **Signature:** `std::int32_t CBNT_WINAPI CredWriteW(const void* credential, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credential` | `const void*` | `in` | `8/4B` | A pointer to the CREDENTIAL structure to be written. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags that control the function's operation. The following flag is defined. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . Call the GetLastError function to get a more specific status code. The following status codes can be returned. Other smart card errors can be returned when writing a CRED_TYPE_CERTIFICATE credential.
- **Possible Error / Status Codes:** `ERROR_NO_SUCH_LOGON_SESSION`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_FLAGS`, `ERROR_BAD_USERNAME`, `ERROR_NOT_FOUND`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredWriteW(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredpConvertCredential`

**Kind:** `Function` | **Ordinal:** `1087` | **RVA:** `0x1B810` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Credp Convert Credential`; delegates to `sechost!CredpConvertOneCredentialSize`, `kernelbase!LocalAlloc`, `sechost!CredpConvertOneCredential`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `advapi32!CredpConvertCredentialStub`, `sechost!CredFindBestCredentialA`, `sechost!CredFindBestCredentialW`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertOneCredentialSize`, `kernelbase!LocalAlloc`, `sechost!CredpConvertOneCredential`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (11 across corpus):** `advapi32!CredpConvertCredentialStub`, `sechost!CredFindBestCredentialA`, `sechost!CredFindBestCredentialW`, `sechost!CredReadA`, `sechost!CredReadByTokenHandle`, `sechost!CredReadW`
- **Signature:** `std::uint32_t CBNT_WINAPI CredpConvertCredential(std::int32_t arg1, std::int32_t arg2, const void* arg3, void* credential)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg3 input data. |
| 3 | `credential` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving credential on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredpConvertCredential(0, 0, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredpConvertOneCredentialSize`

**Kind:** `Function` | **Ordinal:** `1088` | **RVA:** `0x1AE30` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `sechost.dll` routine implementing `Credp Convert One Credential Size`; delegates to `sechost!CredpConvertStringSize`, `ntdll!RtlInitAnsiString`, `ntdll!RtlxOemStringToUnicodeSize`, `ntdll!RtlInitUnicodeStringEx`; invoked by `advapi32!CredpConvertOneCredentialSizeStub`, `sechost!CredpConvertCredential`, `sechost!CredpConvertCredentials`.

- **Internal Behavior / Modes:** Dispatches `switch (a1)` across 3 case(s) (incl. `1`, `2`, `3`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertStringSize`, `ntdll!RtlInitAnsiString`, `ntdll!RtlxOemStringToUnicodeSize`, `ntdll!RtlInitUnicodeStringEx`, `ntdll!RtlxUnicodeStringToOemSize`
- **Callers (3 across corpus):** `advapi32!CredpConvertOneCredentialSizeStub`, `sechost!CredpConvertCredential`, `sechost!CredpConvertCredentials`
- **Signature:** `std::size_t CBNT_WINAPI CredpConvertOneCredentialSize(std::int32_t arg1, const void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg2 input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_NAME_TOO_LONG`, `STATUS_INVALID_PARAMETER_5`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredpConvertOneCredentialSize(0, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredpConvertTargetInfo`

**Kind:** `Function` | **Ordinal:** `1089` | **RVA:** `0x5D760` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Credp Convert Target Info`; delegates to `sechost!CredpConvertStringSize`, `kernelbase!LocalAlloc`, `ntdll!memmove`, `sechost!CredpConvertString`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `advapi32!CredpConvertTargetInfoStub`, `sechost!CredGetTargetInfoA`, `sechost!CredGetTargetInfoW`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!CredpConvertStringSize`, `kernelbase!LocalAlloc`, `ntdll!memmove`, `sechost!CredpConvertString`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (8 across corpus):** `advapi32!CredpConvertTargetInfoStub`, `sechost!CredGetTargetInfoA`, `sechost!CredGetTargetInfoW`, `sechost!CredReadDomainCredentialsA`, `sechost!CredReadDomainCredentialsW`, `sechost!CredWriteDomainCredentialsA`
- **Signature:** `std::uint32_t CBNT_WINAPI CredpConvertTargetInfo(std::int32_t arg1, const void* arg2, void* targetInfo, std::uint32_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg2 input data. |
| 2 | `targetInfo` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving target info on output. |
| 3 | `arg4` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg4 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeCredpConvertTargetInfo(0, nullptr, nullptr, &arg4Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredpDecodeCredential`

**Kind:** `Function` | **Ordinal:** `1090` | **RVA:** `0x26850` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Credp Decode Credential`; delegates to `cryptbase!SystemFunction041`; invoked by `advapi32!CredpDecodeCredentialStub`, `lsasrv!CredpValidateCredential`, `sechost!CredpConvertOneCredential`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cryptbase!SystemFunction041`
- **Callers (4 across corpus):** `advapi32!CredpDecodeCredentialStub`, `lsasrv!CredpValidateCredential`, `sechost!CredpConvertOneCredential`, `wincredui!ConfirmCred`
- **Signature:** `std::int32_t CBNT_WINAPI CredpDecodeCredential(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredpDecodeCredential(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!CredpEncodeCredential`

**Kind:** `Function` | **Ordinal:** `1091` | **RVA:** `0x5DCD0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Credp Encode Credential`; delegates to `cryptbase!SystemFunction040`; invoked by `advapi32!CredpEncodeCredentialStub`, `lsasrv!CredpCloneCredential`, `sechost!CredpConvertOneCredential`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `cryptbase!SystemFunction040`
- **Callers (3 across corpus):** `advapi32!CredpEncodeCredentialStub`, `lsasrv!CredpCloneCredential`, `sechost!CredpConvertOneCredential`
- **Signature:** `std::uintptr_t CBNT_WINAPI CredpEncodeCredential(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeCredpEncodeCredential(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!CredpEncodeSecret`

**Kind:** `Function` | **Ordinal:** `1092` | **RVA:** `0x5DD60` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Credp Encode Secret`; delegates to `sechost!CredpEncodeSecretEx`; invoked by `advapi32!CredpEncodeSecretStub`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!CredpEncodeSecretEx`
- **Callers (1 across corpus):** `advapi32!CredpEncodeSecretStub`
- **Signature:** `std::int32_t CBNT_WINAPI CredpEncodeSecret(std::int32_t arg1, void* src, std::size_t size, void* arg4, std::uint32_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `src` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing src storage. |
| 2 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |
| 4 | `arg5` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg5 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t arg5Val{};
const auto res = CbNt::Layers::SecHost::InvokeCredpEncodeSecret(0, nullptr, 0ULL, nullptr, &arg5Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!DecodeAttributeName`

**Kind:** `Function` | **Ordinal:** `1093` | **RVA:** `0x2F8D0` | **CC:** `stdcall` | **x86 stack:** `12B`

Decodes attribute name; delegates to `kernelbase!LocalAlloc`, `sechost!GetDigitFromChar2`, `sechost!IsEncodedAttributeChar`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalAlloc`, `sechost!GetDigitFromChar2`, `sechost!IsEncodedAttributeChar`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `aclui!CPropertyPane::DisplayProperties`, `sechost!GetAttributeName`, `sechost!LocalGetRelativeAttributeForString`
- **Signature:** `std::uint32_t CBNT_WINAPI DecodeAttributeName(wchar_t* string1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string1. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
wchar_t string1Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeDecodeAttributeName(string1Buf, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!DeleteIsolationContainer`

**Kind:** `Function` | **Ordinal:** `1094` | **RVA:** `0x68B20` | **CC:** `stdcall` | **x86 stack:** `12B`

Deletes isolation container; delegates to `sechost!GetManifestProperties`, `sechost!GetEmbeddedContainerIsolationPolicy`, `sechost!IsolationApi::TelemetryHelper::LogContainerNotFoundError`, `sechost!RunningInAppContainer`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `hr & 0x1FFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!GetManifestProperties`, `sechost!GetEmbeddedContainerIsolationPolicy`, `sechost!IsolationApi::TelemetryHelper::LogContainerNotFoundError`, `ntdll!RtlSetLastWin32Error`, `sechost!RunningInAppContainer`, `sechost!Microsoft::WRL::Wrappers::HStringReference::CreateRefere`, `sechost!GetActivationFactoryHelper<Microsoft::WRL::ComPtr<...> >`, `sechost!Microsoft::WRL::Wrappers::HStringReference::HStringRefer`, `sechost!Microsoft::WRL::ComPtr<Windows::Foundation::Collections:`, `sechost!WaitForCompletion<...>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `diagtrack!Microsoft::Diagnostics::UtcDecoderHostApiWrapper::Sh`, `tellib!Microsoft::Diagnostics::UtcDecoderHostApiWrapper::Sh`
- **Signature:** `std::int32_t CBNT_WINAPI DeleteIsolationContainer(const std::uint16_t* arg1, const std::uint16_t* arg2, const std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg1. |
| 1 | `arg2` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg2. |
| 2 | `arg3` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg3. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeDeleteIsolationContainer(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!DeleteService`

**Kind:** `Function` | **Ordinal:** `1095` | **RVA:** `0x49E60` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-deleteservice)

Marks the specified service for deletion from the service control manager database.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (19 across corpus):** `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `adsnt!sub_180044ADC`, `advapi32!DeleteServiceStub`, `appxdeploymentextensions.desktop!sub_1800BC2D4`, `appxdeploymentextensions.desktop!sub_1800BCFB4`, `bthavrcpappsvc!sub_180005F34`
- **Signature:** `std::int32_t CBNT_WINAPI DeleteService(SC_HANDLE hService)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the DELETE access right. For more information, see Service Security and Access Rights . |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeDeleteService(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!EnableTraceEx2`

**Kind:** `Function` | **Ordinal:** `1096` | **RVA:** `0x106F0` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-enabletraceex2)

A trace session controller calls EnableTraceEx2 to configure how an ETW event provider logs events to a trace session. This function supersedes the EnableTrace and EnableTraceEx functions.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `g_EnableTraceEx2Data_B848 & 0x10`, `g_EnableTraceEx2Data_B850 & 0x10`, `EnableProperty & 0x20`, `EnableProperty & 0x100`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `sechost!EtwpCacheMaxLogger`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `ntdll!EtwSendNotification`, `sechost!TraceQueryInformation`, `sechost!EtwpSysConfigRundown`, `ntdll!EtwDeliverDataBlock`, `sechost!<lambda_f6d2196102374a5211b685a5c862fc2a>::operator()`, `sechost!EtwpValidateFilterDescriptors`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceControl`
- **Callers (112 across corpus):** `advapi32!EnableTrace`, `advapi32!EnableTraceEx`, `advapi32!EnableTraceEx2`, `advapi32!EnableTraceEx2Stub`, `appfootprint!FileTracerReset`, `appfootprint!FileTracerStart`
- **Signature:** `std::uint32_t CBNT_WINAPI EnableTraceEx2(std::uint64_t traceId, const void* providerId, std::uint32_t controlCode, std::uint8_t level, std::uint64_t matchAnyKeyword, std::uint64_t matchAllKeyword, std::uint32_t timeout, void* enableParameters)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Handle of the event tracing session for which you are configuring the provider. The StartTrace function returns this handle when a new trace is started. |
| 1 | `providerId` | `const void*` | `in` | `8/4B` | The provider ID (control GUID) of the event provider that you want to configure. |
| 2 | `controlCode` | `std::uint32_t` | `in` | `4/4B` | You can specify one of the following control codes: \| Value \| Meaning \| \| --------------------------------------- \| ----------------------------------------------------------------------------------------------------- \| \| EVENT_CONTROL_CODE_DISABLE_PROVIDER \|... |
| 3 | `level` | `std::uint8_t` | `in` | `1/1B` | A value that indicates the maximum level of events that you want the provider to write. |
| 4 | `matchAnyKeyword` | `std::uint64_t` | `in` | `8/8B` | 64-bit bitmask of keywords that determine the categories of events that you want the provider to write. |
| 5 | `matchAllKeyword` | `std::uint64_t` | `in` | `8/8B` | 64-bit bitmask of keywords that restricts the events that you want the provider to write. |
| 6 | `timeout` | `std::uint32_t` | `in` | `4/4B` | If _Timeout_ is 0, this function will start configuring the provider asynchronously and will return immediately (i.e. |
| 7 | `enableParameters` | `void*` | `in, opt` | `8/4B` | The trace parameters used to enable the provider. For details, see ENABLE_TRACE_PARAMETERS. |

- **Returns:** If the function is successful, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_TIMEOUT`, `ERROR_INVALID_FUNCTION`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_USER_BUFFER`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_STACK_BUFFER_OVERRUN`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeEnableTraceEx2(0ULL, nullptr, 0U, 0U, 0ULL, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!EncodeAttributeName`

**Kind:** `Function` | **Ordinal:** `1097` | **RVA:** `0x2FAE0` | **CC:** `stdcall` | **x86 stack:** `12B`

Encodes attribute name; delegates to `kernelbase!LocalAlloc`, `sechost!IsEncodedAttributeChar`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalAlloc`, `sechost!IsEncodedAttributeChar`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `aclui!CCondition::GetConditionString`, `sechost!GetPrintableAttributeName`, `sechost!LocalGetStringForRelativeAttribute`
- **Signature:** `std::uint32_t CBNT_WINAPI EncodeAttributeName(std::uint16_t* arg1, std::size_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg1. |
| 1 | `arg2` | `std::size_t` | `in` | `8/4B` | Value parameter (`std::size_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeEncodeAttributeName(nullptr, 0ULL, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!EnumDependentServicesW`

**Kind:** `Function` | **Ordinal:** `1098` | **RVA:** `0x49ED0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-enumdependentservicesw)

Retrieves the name and status of each service that depends on the specified service; that is, the specified service must be running before the dependent services can run.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!ScConvertOffsets64`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (16 across corpus):** `acgenral!NS_DeleteFileToStopDriverAndDelete::StopDependentSer`, `advapi32!EnumDependentServicesWStub`, `appxdeploymentserver!sub_180094F9C`, `bfe!BfeFwTriggerIsServiceDependOnBfe`, `filemgmt!sub_18002AE20`, `joinutil!NetpStopService`
- **Signature:** `std::int32_t CBNT_WINAPI EnumDependentServicesW(SC_HANDLE hService, std::uint32_t dwServiceState, void* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the SERVICE_ENUMERATE_DEPENDENTS access right. For more information, see Service Security and Access Rights . |
| 1 | `dwServiceState` | `std::uint32_t` | `in` | `4/4B` | The state of the services to be enumerated. This parameter can be one of the following values. |
| 2 | `services` | `void*` | `out, opt` | `8/4B` | A pointer to an array of ENUM_SERVICE_STATUS structures that receives the name and service status information for each dependent service in the database. |
| 3 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpServices parameter, in bytes. |
| 4 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to store the array of service entries. |
| 5 | `servicesReturned` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of service entries returned. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
std::uint32_t servicesReturnedVal{};
const auto res = CbNt::Layers::SecHost::InvokeEnumDependentServicesW(nullptr, 0U, nullptr, 0U, &pcbBytesNeededVal, &servicesReturnedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!EnumServicesStatusExW`

**Kind:** `Function` | **Ordinal:** `1099` | **RVA:** `0x187D0` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-enumservicesstatusexw)

Enumerates services in the specified service control manager database. The name and status of each service are provided, along with additional data based on the specified information level.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!ScConvertOffsets64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (29 across corpus):** `adsnt!sub_180044BF4`, `advapi32!EnumServicesStatusExWStub`, `appsruprov!sub_180008F00`, `appsruprov!sub_18001008C`, `appsruprov!sub_180010198`, `bfe!BfeFwTriggerChangeServicesStartTypeToAuto`
- **Signature:** `std::int32_t CBNT_WINAPI EnumServicesStatusExW(SC_HANDLE hSCManager, std::uint32_t infoLevel, std::uint32_t dwServiceType, std::uint32_t dwServiceState, std::uint8_t* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle, const wchar_t* pszGroupName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database. This handle is returned by the OpenSCManager function, and must have the SC_MANAGER_ENUMERATE_SERVICE access right. For more information, see Service Security and Access Rights . |
| 1 | `infoLevel` | `std::uint32_t` | `in` | `4/4B` | The service attributes that are to be returned. Use SC_ENUM_PROCESS_INFO to retrieve the name and service status information for each service in the database. |
| 2 | `dwServiceType` | `std::uint32_t` | `in` | `4/4B` | The type of services to be enumerated. This parameter can be one or more of the following values. |
| 3 | `dwServiceState` | `std::uint32_t` | `in` | `4/4B` | The state of the services to be enumerated. This parameter can be one of the following values. |
| 4 | `services` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to the buffer that receives the status information. The format of this data depends on the value of the InfoLevel parameter. |
| 5 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpServices parameter, in bytes. |
| 6 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to return the remaining service entries, if the buffer is too small. |
| 7 | `servicesReturned` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of service entries returned. |
| 8 | `resumeHandle` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to a variable that, on input, specifies the starting point of enumeration. |
| 9 | `pszGroupName` | `const wchar_t*` | `in, opt` | `8/4B` | The load-order group name. If this parameter is a string, the only services enumerated are those that belong to the group that has the name specified by the string. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following errors may be returned.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_LEVEL`, `ERROR_SHUTDOWN_IN_PROGRESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
std::uint32_t servicesReturnedVal{};
std::uint32_t resumeHandleVal{};
const auto res = CbNt::Layers::SecHost::InvokeEnumServicesStatusExW(nullptr, 0U, 0U, 0U, nullptr, 0U, &pcbBytesNeededVal, &servicesReturnedVal, &resumeHandleVal, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!EnumerateIdentityProviders`

**Kind:** `Function` | **Ordinal:** `1100` | **RVA:** `0x1E5F0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Enumerate Identity Providers`; delegates to `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`; invoked by `bdesvc!CUserLogonProcessingList::GetFirstConnectedIdentityP`, `credprovhost!CEnumCredentialProviderUsers::s_EnumerateLocalAdmins`, `credprovhost!s_FindConnectedUserBySid`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`
- **Callers (20 across corpus):** `bdesvc!CUserLogonProcessingList::GetFirstConnectedIdentityP`, `credprovhost!CEnumCredentialProviderUsers::s_EnumerateLocalAdmins`, `credprovhost!s_FindConnectedUserBySid`, `credprovhost!CEnumCredentialProviderUsers::s_HasConnectedUser`, `credprovs!s_FindConnectedUserBySid`, `credprovslegacy!CEnumCredentialProviderUsers::s_EnumerateLocalAdmins`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateIdentityProviders(std::uint64_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
std::uint64_t arg1Val{};
const auto res = CbNt::Layers::SecHost::InvokeEnumerateIdentityProviders(&arg1Val, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!EnumerateTraceGuidsEx`

**Kind:** `Function` | **Ordinal:** `1101` | **RVA:** `0x16AD0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-enumeratetraceguidsex)

Retrieves information about event trace providers that are currently running on the computer.

- **Internal Behavior / Modes:** Dispatches `switch ((UINT32)TraceQueryInfoClass)` across 4 case(s) (incl. `0`, `0xC`, `2`, `0xD`); Checks flag/bitmask branch(es): `g_EnumerateTraceGuidsExData_B848 & 0x10`, `g_EnumerateTraceGuidsExData_B850 & 0x10`, `g_operatorData_B848 & 0x10`, `g_operatorData_B850 & 0x10`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!NtTraceControl`, `sechost!<lambda_c27b5e9b4ba8ebb94b4f50b68ce23140>::operator()`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlNtStatusToDosError`, `ntdll!EtwEventActivityIdControl`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `ntdll!EtwEnumerateProcessRegGuids`, `sechost!_tlgWriteActivityAutoStop<16,5>`
- **Syscall Reach:** `NtTraceControl`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (13 across corpus):** `advapi32!EnumerateTraceGuidsExStub`, `appinfo!sub_180023718`, `diagtrack!Microsoft::Diagnostics::Utils::Os::EnumTraceGuidsEx`, `nettrace!NetTrace::CTraceRunningSession::GetTraceProviderInfo`, `nettrace!NetTrace::CTraceRunningSession::RefreshSessionData`, `pla!TraceSession::LoadGuidArray`
- **Signature:** `std::uint32_t CBNT_WINAPI EnumerateTraceGuidsEx(std::uint32_t traceQueryInfoClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceQueryInfoClass` | `std::uint32_t` | `in` | `4/4B` | Determines the type of information to return. For possible values, see the TRACE_QUERY_INFO_CLASS enumeration. |
| 1 | `inBuffer` | `void*` | `in` | `8/4B` | GUID of the provider or provider group whose information you want to retrieve. Specify the GUID only if _TraceQueryInfoClass_ is TraceGuidQueryInfo or TraceGroupQueryInfo. |
| 2 | `inBufferSize` | `std::uint32_t` | `in` | `4/4B` | Size, in bytes, of the data _InBuffer_. |
| 3 | `outBuffer` | `void*` | `out` | `8/4B` | Application-allocated buffer that contains the enumerated information. The format of the information depends on the value of _TraceQueryInfoClass_. |
| 4 | `outBufferSize` | `std::uint32_t` | `in` | `4/4B` | Size, in bytes, of the _OutBuffer_ buffer. If the function succeeds, the _ReturnLength_ parameter receives the size of the buffer used. |
| 5 | `returnLength` | `std::uint32_t*` | `out` | `8/4B` | Actual size of the data in _OutBuffer_, in bytes. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
std::uint32_t returnLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeEnumerateTraceGuidsEx(0U, nullptr, 0U, nullptr, 0U, &returnLengthVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!EventAccessControl`

**Kind:** `Function` | **Ordinal:** `1102` | **RVA:** `0x546B0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntcons/nf-evntcons-eventaccesscontrol)

Adds or modifies the permissions of the specified provider or session.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_EventAccessControlData_B848 & 0x10`, `g_EventAccessControlData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTransfer_EtwEventWriteTransfer`, `sechost!EtwpSetOrAddAce`, `ntdll!RtlSetLastWin32Error`, `sechost!tlx::_UndoSolo<<lambda_8b4f2fdebbe0173eae70a30ec56d44fa>`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!EventAccessControlStub`, `edpauditapi!EdpAuditHarden`
- **Signature:** `std::uint32_t CBNT_WINAPI EventAccessControl(void* guid, std::uint32_t operation, void* sid, std::uint32_t rights, std::uint8_t allowOrDeny)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `guid` | `void*` | `in` | `8/4B` | GUID that uniquely identifies the provider or session whose permissions you want to add or modify. |
| 1 | `operation` | `std::uint32_t` | `in` | `4/4B` | Type of operation to perform, for example, add a DACL to the session's GUID or provider's GUID. For possible values, see the EVENTSECURITYOPERATION enumeration. |
| 2 | `sid` | `void*` | `in` | `8/4B` | The security identifier (SID) of the user or group to whom you want to grant or deny permissions. |
| 3 | `rights` | `std::uint32_t` | `in` | `4/4B` | You can specify one or more of the following permissions: |
| 4 | `allowOrDeny` | `std::uint8_t` | `in` | `1/1B` | If TRUE , grant the user permissions to the session or provider; otherwise, deny permissions. This value is ignored if the value of Operation is EventSecuritySetSACL or EventSecurityAddSACL. |

- **Returns:** Returns ERROR_SUCCESS if successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeEventAccessControl(nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!EventAccessQuery`

**Kind:** `Function` | **Ordinal:** `1103` | **RVA:** `0x548B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntcons/nf-evntcons-eventaccessquery)

Retrieves the permissions for the specified controller or provider.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Checks flag/bitmask branch(es): `g_EventAccessQueryData_B848 & 0x10`, `g_EventAccessQueryData_B850 & 0x10`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByRef<...> >`, `kernelbase!RegOpenKeyExW`, `ntdll!RtlGetPersistedStateLocation`, `sechost!EtwpGuidToString`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlQueryRegistryValueWithFallback`, `kernelbase!RegQueryValueExW`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlValidRelativeSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (3 across corpus):** `advapi32!EventAccessQueryStub`, `pla!PlaiGetEtwSecurity`, `sechost!EtwpSetOrAddAce`
- **Signature:** `std::uint32_t CBNT_WINAPI EventAccessQuery(void* guid, void* buffer, std::uint32_t* bufferSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `guid` | `void*` | `in` | `8/4B` | GUID that uniquely identifies the provider or session. |
| 1 | `buffer` | `void*` | `inout` | `8/4B` | Application-allocated buffer that will contain the security descriptor of the controller or provider. |
| 2 | `bufferSize` | `std::uint32_t*` | `inout` | `8/4B` | Size of the security descriptor buffer, in bytes. If the function succeeds, this parameter receives the size of the buffer used. |

- **Returns:** Returns ERROR_SUCCESS if successful. The function returns the following return code if an error occurs:
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_ARITHMETIC_OVERFLOW`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_WRITE_PROTECT`, `ERROR_STACK_BUFFER_OVERRUN`
```cpp
std::uint32_t bufferSizeVal{};
const auto res = CbNt::Layers::SecHost::InvokeEventAccessQuery(nullptr, nullptr, &bufferSizeVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!EventAccessRemove`

**Kind:** `Function` | **Ordinal:** `1104` | **RVA:** `0x25DE0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntcons/nf-evntcons-eventaccessremove)

Removes the permissions defined in the registry for the specified provider or session.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Checks flag/bitmask branch(es): `g_EventAccessRemoveData_B848 & 0x10`, `g_EventAccessRemoveData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByRef<...> >`, `kernelbase!RegOpenKeyExW`, `ntdll!RtlGetPersistedStateLocation`, `sechost!EtwpGuidToString`, `kernelbase!RegDeleteValueW`, `kernelbase!RegQueryValueExW`, `kernelbase!RegSetValueExW`, `kernelbase!RegCloseKey`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (2 across corpus):** `advapi32!EventAccessRemoveStub`, `pla!PlaiSetEtwSecurity`
- **Signature:** `std::uint32_t CBNT_WINAPI EventAccessRemove(void* guid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `guid` | `void*` | `in` | `8/4B` | GUID that uniquely identifies the provider or session whose permissions you want to remove from the registry. |

- **Returns:** Returns ERROR_SUCCESS if successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeEventAccessRemove(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!FreeContainer`

**Kind:** `Function` | **Ordinal:** `1105` | **RVA:** `0x5F240` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases container; delegates to `ntdll!RtlFreeHeap`, `sechost!IsolationConfig::FreeSidArray`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`).
- **Direct Callees:** `ntdll!RtlFreeHeap`, `sechost!IsolationConfig::FreeSidArray`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `sechost!GetContainerInfo`
- **Signature:** `std::uintptr_t CBNT_WINAPI FreeContainer(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeFreeContainer(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!FreeOperandValue`

**Kind:** `Function` | **Ordinal:** `1106` | **RVA:** `0xE140` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `sechost.dll` around `kernelbase!LocalFree` (frees the specified local memory object and invalidates its handle).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `aclui!OperandLiteral::OperandLiteral`, `aclui!ExpressionRHS::CrackAndValidate`, `aclui!`OperandLiteral::OperandLiteral'::`1'::catch$12`, `sechost!GetOperandValue`, `sechost!LocalGetConditionForString`
- **Signature:** `HLOCAL CBNT_WINAPI FreeOperandValue(HLOCAL hMem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hMem` | `HLOCAL` | `in, opt` | `8/4B` | Value parameter (`HLOCAL`) specifying mem. |

- **Returns:** Returns `HLOCAL`.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeFreeOperandValue(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!FreeTransientObjectSecurityDescriptor`

**Kind:** `Function` | **Ordinal:** `1107` | **RVA:** `0x1F1D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `sechost.dll` around `ntdll!RtlFreeHeap` (the RtlFreeHeap routine frees a memory block that was allocated from a heap by RtlAllocateHeap ).

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (119 across corpus):** `aphostservice!tlx::auto_xxx<...>::_Delete`, `appointmentapis!CreateUdmBindingHandle`, `appointmentapis!tlx::auto_xxx<...>::_Delete`, `appxdeploymentextensions.onecore!tlx::auto_xxx<...>::_Delete`, `callhistoryclient!sub_18001A6A8`, `chatapis!tlx::auto_xxx<...>::_Delete`
- **Signature:** `std::uint32_t CBNT_WINAPI FreeTransientObjectSecurityDescriptor(void* baseAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `baseAddress` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing base address storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeFreeTransientObjectSecurityDescriptor(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetCharFromDigit`

**Kind:** `Function` | **Ordinal:** `1108` | **RVA:** `0x2FC80` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves char from digit.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `aclui!OperandLiteral::OperandLiteral`
- **Signature:** `std::uintptr_t CBNT_WINAPI GetCharFromDigit(std::uint8_t arg1, std::uint16_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetCharFromDigit(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetDefaultIdentityProvider`

**Kind:** `Function` | **Ordinal:** `1109` | **RVA:** `0x2C6C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves default identity provider; delegates to `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`
- **Callers (10 across corpus):** `bdesvc!CUserLogonProcessingList::GetDefaultConnectedIdentit`, `idctrls!SHGetDefaultConnectedIdentityProvider`, `msv1_0!MsvpMapConnectedUserLogon`, `ntshrui!SHGetDefaultConnectedIdentityProvider`, `settingshandlers_user!SHGetDefaultConnectedIdentityProvider`, `stobject!SHGetDefaultConnectedIdentityProvider`
- **Signature:** `std::int32_t CBNT_WINAPI GetDefaultIdentityProvider(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetDefaultIdentityProvider(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!GetDigitFromChar`

**Kind:** `Function` | **Ordinal:** `1110` | **RVA:** `0x2FCA0` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves digit from char.

- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~34 decompiled lines.
- **Callers (3 across corpus):** `aclui!GetAuthzClaimsFromSelection`, `sechost!GetOperandValue`, `sechost!LocalGetRelativeAttributeForString`
- **Signature:** `std::uint8_t CBNT_WINAPI GetDigitFromChar(std::uint16_t arg1, std::uint8_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying arg1. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetDigitFromChar(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetEmbeddedContainerIsolationPolicy`

**Kind:** `Function` | **Ordinal:** `1111` | **RVA:** `0x5F290` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves embedded container isolation policy; delegates to `sechost!IsolationConfig::IsolationConfig`, `sechost!ParseIsolationManifest`, `sechost!IsolationContainer::IsolationContainer`, `sechost!UnicodeStringToWstring`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!IsolationConfig::IsolationConfig`, `sechost!ParseIsolationManifest`, `sechost!IsolationContainer::IsolationContainer`, `sechost!UnicodeStringToWstring`, `sechost!IsolationConfig::GetContainer`, `sechost!std::basic_string<unsigned short,std::char_traits<...>,s`, `sechost!IsolationContainer::~IsolationContainer`, `sechost!IsolationConfig::~IsolationConfig`, `sechost!GetContainerInfo`
- **Callers (3 across corpus):** `sechost!CreateIsolatedProcessInternal`, `sechost!CreateIsolationContainerInternal`, `sechost!DeleteIsolationContainer`
- **Signature:** `std::int32_t CBNT_WINAPI GetEmbeddedContainerIsolationPolicy(void* hstringHeader, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hstringHeader` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing hstring header storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetEmbeddedContainerIsolationPolicy(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!GetEmbeddedImageMitigationPolicy`

**Kind:** `Function` | **Ordinal:** `1112` | **RVA:** `0x21700` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves embedded image mitigation policy; delegates to `sechost!IsolationConfig::IsolationConfig`, `sechost!ParseIsolationManifest`, `sechost!IsolationContainer::IsolationContainer`, `sechost!UnicodeStringToWstring`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!IsolationConfig::IsolationConfig`, `sechost!ParseIsolationManifest`, `sechost!IsolationContainer::IsolationContainer`, `sechost!UnicodeStringToWstring`, `sechost!IsolationConfig::GetContainer`, `sechost!std::basic_string<unsigned short,std::char_traits<...>,s`, `sechost!IsolationContainer::~IsolationContainer`, `sechost!IsolationConfig::~IsolationConfig`, `sechost!IsolationContainer::GetMitigationPolicy`
- **Callers (1 across corpus):** `kernelbase!CreateProcessInternalW`
- **Signature:** `std::int32_t CBNT_WINAPI GetEmbeddedImageMitigationPolicy(void* arg1, void* arg2, void* arg3, std::int32_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg4 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_UNSUCCESSFUL`
```cpp
std::int32_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeGetEmbeddedImageMitigationPolicy(nullptr, nullptr, nullptr, &arg4Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!GetIdentityProviderInfoByGUID`

**Kind:** `Function` | **Ordinal:** `1113` | **RVA:** `0x1E4C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves identity provider info by guid; delegates to `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`, `ntdll!memmove`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!SecpReferenceIdpCache`, `sechost!SecpReleaseIdpCache`, `ntdll!memmove`
- **Callers (15 across corpus):** `bdesvc!CUserLogonProcessingList::GetDefaultConnectedIdentit`, `idctrls!SHGetDefaultConnectedIdentityProvider`, `lsasrv!LsapRegisterIdentityProvider`, `ntshrui!SHGetDefaultConnectedIdentityProvider`, `ntshrui!_GetProviderName`, `samsrv!SamIQueryRealmList`
- **Signature:** `std::uint32_t CBNT_WINAPI GetIdentityProviderInfoByGUID(std::uint64_t* arg1, HLOCAL dst, std::uint32_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg1 storage. |
| 1 | `dst` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying dst. |
| 2 | `arg3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint64_t arg1Val{};
std::uint32_t arg3Val{};
const auto res = CbNt::Layers::SecHost::InvokeGetIdentityProviderInfoByGUID(&arg1Val, nullptr, &arg3Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetIdentityProviderInfoByName`

**Kind:** `Function` | **Ordinal:** `1114` | **RVA:** `0x25090` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves identity provider info by name; delegates to `sechost!SecpReferenceIdpCache`, `ntdll!_wcsicmp`, `sechost!SecpReleaseIdpCache`, `ntdll!memmove`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!SecpReferenceIdpCache`, `ntdll!_wcsicmp`, `sechost!SecpReleaseIdpCache`, `ntdll!memmove`
- **Callers (2 across corpus):** `msv1_0!MsvpMapConnectedUserLogon`, `samsrv!SampRegistryLookupIdByKey`
- **Signature:** `std::uint32_t CBNT_WINAPI GetIdentityProviderInfoByName(wchar_t* string2, HLOCAL dst, std::uint32_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string2` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string2. |
| 1 | `dst` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying dst. |
| 2 | `arg3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t string2Buf[64]{};
std::uint32_t arg3Val{};
const auto res = CbNt::Layers::SecHost::InvokeGetIdentityProviderInfoByName(string2Buf, nullptr, &arg3Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetOperandValue`

**Kind:** `Function` | **Ordinal:** `1115` | **RVA:** `0xD5D0` | **CC:** `stdcall` | **x86 stack:** `36B`

Retrieves operand value; delegates to `kernelbase!LocalAlloc`, `ntdll!_wcsnicmp`, `sechost!GetStringOperandValue`, `sechost!GetNextNoneWhiteSpace`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!_wcsnicmp`, `sechost!GetStringOperandValue`, `sechost!GetNextNoneWhiteSpace`, `sechost!GetOperandValue`, `sechost!IsValueSizeFixed`, `sechost!SddlpReAlloc`, `ntdll!memmove`, `sechost!FreeOperandValue`, `sechost!LocalGetSidForString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `aclui!OperandLiteral::OperandLiteral`, `aclui!ExpressionRHS::CrackAndValidate`, `sechost!GetOperandValue`, `sechost!LocalGetConditionForString`
- **Signature:** `std::uint32_t CBNT_WINAPI GetOperandValue(wchar_t* string1, char arg2, char arg3, void* arg4, std::uint32_t* arg5, void* arg6, void* sid, HLOCAL arg8, char arg9)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `wchar_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string1. |
| 1 | `arg2` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg2. |
| 2 | `arg3` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg3. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |
| 4 | `arg5` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving arg5 on output. |
| 5 | `arg6` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg6 storage. |
| 6 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 7 | `arg8` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying arg8. |
| 8 | `arg9` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg9. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `ERROR_SUCCESS`, `ERROR_NONE_MAPPED`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
wchar_t string1Buf[64]{};
std::uint32_t arg5Val{};
const auto res = CbNt::Layers::SecHost::InvokeGetOperandValue(string1Buf, char{}, char{}, nullptr, &arg5Val, nullptr, nullptr, nullptr, char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetOperatorCodeAtIndex`

**Kind:** `Function` | **Ordinal:** `1116` | **RVA:** `0x2FDB0` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves operator code at index.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `aclui!SDDLExpression::Create`
- **Signature:** `char CBNT_WINAPI GetOperatorCodeAtIndex(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |

- **Returns:** Returns `char`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetOperatorCodeAtIndex(0);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetOperatorIndexByToken`

**Kind:** `Function` | **Ordinal:** `1117` | **RVA:** `0x1CB10` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves operator index by token.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 1 loop(s) across ~19 decompiled lines.
- **Callers (5 across corpus):** `aclui!SDDLExpression::Create`, `aclui!SDDLExpressionElement::GetString`, `aclui!AtomicConditionalExpression::SetOperator`, `sechost!LocalGetConditionForString`, `sechost!LocalpGetStringForCondition`
- **Signature:** `std::uintptr_t CBNT_WINAPI GetOperatorIndexByToken(char arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg1. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetOperatorIndexByToken(char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetOperatorUnaryAtIndex`

**Kind:** `Function` | **Ordinal:** `1118` | **RVA:** `0x2FDD0` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves operator unary at index.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (3 across corpus):** `aclui!SDDLExpression::Create`, `aclui!SDDLExpressionElement::GetString`, `aclui!AtomicConditionalExpression::SetOperator`
- **Signature:** `char CBNT_WINAPI GetOperatorUnaryAtIndex(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |

- **Returns:** Returns `char`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetOperatorUnaryAtIndex(0);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetPrintableOperandValue`

**Kind:** `Function` | **Ordinal:** `1119` | **RVA:** `0x1CC10` | **CC:** `stdcall` | **x86 stack:** `32B`

Retrieves printable operand value; delegates to `ntdll!memmove`, `sechost!LocalGetStringForSid`, `kernelbase!LocalAlloc`, `sechost!RtlStringCchPrintfW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memmove`, `sechost!LocalGetStringForSid`, `kernelbase!LocalAlloc`, `sechost!RtlStringCchPrintfW`, `sechost!GetPrintableOperandValue`, `sechost!ULongAddStringSize`, `sechost!SddlpReAlloc`, `kernelbase!LocalFree`, `sechost!RtlStringCchCopyW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `aclui!SDDLExpression::Create`, `sechost!GetPrintableOperandValue`, `sechost!LocalpGetStringForCondition`
- **Signature:** `std::uint32_t CBNT_WINAPI GetPrintableOperandValue(std::uint8_t* arg1, std::int32_t arg2, void* arg3, std::int32_t* arg4, void* arg5, void* sid, HLOCAL arg7, char arg8)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving arg1 on output. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving arg4 on output. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 6 | `arg7` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying arg7. |
| 7 | `arg8` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg8. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::int32_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeGetPrintableOperandValue(nullptr, 0, nullptr, &arg4Val, nullptr, nullptr, nullptr, char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetServiceDirectory`

**Kind:** `Function` | **Ordinal:** `1120` | **RVA:** `0x4A080` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves service directory; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Callers (6 across corpus):** `fntcache!FontCacheServiceConfiguration::ComputeFontCacheDirec`, `semgrsvc!sub_18001049C`, `wbiosrvc!CDatabaseManager::InitializeServiceDirectory`, `wevtsvc!GetNameForHeartBeatFile`, `windows.management.service!Microsoft::Windows::Autopilot::AutopilotServiceState`, `winhttp!WinHttpAutoProxySvcMain`
- **Signature:** `std::uint32_t CBNT_WINAPI GetServiceDirectory(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t eDirectoryType, void* pathBuffer, std::uint32_t cchPathBufferLength, std::uint32_t* lpcchRequiredBufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServiceStatus` | `SERVICE_STATUS_HANDLE` | `in, opt` | `4/4B` | Value parameter (`SERVICE_STATUS_HANDLE`) specifying service status. |
| 1 | `eDirectoryType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying e directory type. |
| 2 | `pathBuffer` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing path buffer storage. |
| 3 | `cchPathBufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of path buffer length. |
| 4 | `lpcchRequiredBufferLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving lpcch required buffer length on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t lpcchRequiredBufferLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeGetServiceDirectory(SERVICE_STATUS_HANDLE{}, 0U, nullptr, 0U, &lpcchRequiredBufferLengthVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetServiceDisplayNameW`

**Kind:** `Function` | **Ordinal:** `1121` | **RVA:** `0x4A100` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-getservicedisplaynamew)

Retrieves the display name of the specified service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScNotifyNdr`, `ntdll!RtlSetLastWin32Error`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!GetServiceDisplayNameWStub`, `netcenter!HrGetSvcDispNameAndDesc`
- **Signature:** `std::int32_t CBNT_WINAPI GetServiceDisplayNameW(SC_HANDLE hSCManager, const wchar_t* serviceName, wchar_t* displayName, std::uint32_t* lpcchBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database, as returned by the OpenSCManager function. |
| 1 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | The service name. This name is the same as the service's registry key name. It is best to choose a name that is less than 256 characters. |
| 2 | `displayName` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the service's display name. If the function fails, this buffer will contain an empty string. |
| 3 | `lpcchBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a variable that specifies the size of the buffer pointed to by lpDisplayName , in TCHARs . |

- **Returns:** If the functions succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t displayNameBuf[64]{};
std::uint32_t lpcchBufferVal{};
const auto res = CbNt::Layers::SecHost::InvokeGetServiceDisplayNameW(nullptr, L"", displayNameBuf, &lpcchBufferVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!GetServiceKeyNameW`

**Kind:** `Function` | **Ordinal:** `1122` | **RVA:** `0x241F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-getservicekeynamew)

Retrieves the service name of the specified service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScNotifyNdr`, `ntdll!RtlSetLastWin32Error`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!GetServiceKeyNameWStub`, `sppnp!CacheServiceDisplayNames`
- **Signature:** `std::int32_t CBNT_WINAPI GetServiceKeyNameW(SC_HANDLE hSCManager, const wchar_t* displayName, wchar_t* serviceName, std::uint32_t* lpcchBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the computer's service control manager database, as returned by OpenSCManager . |
| 1 | `displayName` | `const wchar_t*` | `in` | `8/4B` | The service display name. This string has a maximum length of 256 characters. |
| 2 | `serviceName` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the service name. If the function fails, this buffer will contain an empty string. |
| 3 | `lpcchBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to variable that specifies the size of the buffer pointed to by the lpServiceName parameter, in TCHARs . |

- **Returns:** If the functions succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t serviceNameBuf[64]{};
std::uint32_t lpcchBufferVal{};
const auto res = CbNt::Layers::SecHost::InvokeGetServiceKeyNameW(nullptr, L"", serviceNameBuf, &lpcchBufferVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!GetServiceProcessToken`

**Kind:** `Function` | **Ordinal:** `1123` | **RVA:** `0x4A1D0` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves service process token; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Callers (2 across corpus):** `qmgr!ServiceUserTokenHelper::CreateServiceToken`, `ubpm!UbpmpTokenGetServiceAccountToken`
- **Signature:** `std::intptr_t CBNT_WINAPI GetServiceProcessToken(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** Returns `std::intptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetServiceProcessToken(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetServiceRegistryStateKey`

**Kind:** `Function` | **Ordinal:** `1124` | **RVA:** `0x257A0` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves service registry state key; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Callers (16 across corpus):** `cloudidsvc!sub_18000E5D0`, `cloudidsvc!sub_18000F058`, `cloudidsvc!sub_18000F99C`, `das!Windows::Devices::Pnp::Internal::PnpObjectStoreManag`, `das!DAS::Dispatcher::InitializeDispatchServices`, `devicesetupmanager!ServiceMain`
- **Signature:** `std::uint32_t CBNT_WINAPI GetServiceRegistryStateKey(SERVICE_STATUS_HANDLE serviceStatusHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceStatusHandle` | `SERVICE_STATUS_HANDLE` | `in, opt` | `4/4B` | Value parameter (`SERVICE_STATUS_HANDLE`) specifying service status handle. |
| 1 | `stateType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying state type. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `serviceStateKey` | `HKEY*` | `inout, opt` | `8/4B` | Pointer (`HKEY*`) referencing service state key storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetServiceRegistryStateKey(SERVICE_STATUS_HANDLE{}, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetSharedServiceDirectory`

**Kind:** `Function` | **Ordinal:** `1125` | **RVA:** `0x4A240` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves shared service directory; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Signature:** `std::uint32_t CBNT_WINAPI GetSharedServiceDirectory(SC_HANDLE serviceHandle, std::uint32_t directoryType, void* pathBuffer, std::uint32_t pathBufferLength, std::uint32_t* requiredBufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceHandle` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service handle. |
| 1 | `directoryType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying directory type. |
| 2 | `pathBuffer` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing path buffer storage. |
| 3 | `pathBufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of path buffer length. |
| 4 | `requiredBufferLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving required buffer length on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t requiredBufferLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeGetSharedServiceDirectory(nullptr, 0U, nullptr, 0U, &requiredBufferLengthVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!GetSharedServiceRegistryStateKey`

**Kind:** `Function` | **Ordinal:** `1126` | **RVA:** `0x4A2C0` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves shared service registry state key; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Signature:** `std::uint32_t CBNT_WINAPI GetSharedServiceRegistryStateKey(SC_HANDLE serviceHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceHandle` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service handle. |
| 1 | `stateType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying state type. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `serviceStateKey` | `HKEY*` | `inout, opt` | `8/4B` | Pointer (`HKEY*`) referencing service state key storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeGetSharedServiceRegistryStateKey(nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_QueryTagInformation`

**Kind:** `Function` | **Ordinal:** `1127` | **RVA:** `0x1D3B0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `I Query Tag Information`; delegates to `sechost!I_ScQueryServiceTagInfo`; invoked by `appxdeploymentclient!Telemetry::GetProcessNameFromPid`, `appxdeploymentserver!sub_1800DF6CC`, `bcrypt!InitializeProcessImageNameUM`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!I_ScQueryServiceTagInfo`
- **Callers (35 across corpus):** `appxdeploymentclient!Telemetry::GetProcessNameFromPid`, `appxdeploymentserver!sub_1800DF6CC`, `bcrypt!InitializeProcessImageNameUM`, `cryptsp!GetServiceTag`, `dnsapi!FastWppCallbackDnsapi`, `efscore!IsAccessAllowedByEnterpriseDataPolicy`
- **Signature:** `std::uint32_t CBNT_WINAPI I_QueryTagInformation(std::uintptr_t arg1, std::uint32_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_QueryTagInformation(0ULL, 0U, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_RegisterSvchostNotificationCallback`

**Kind:** `Function` | **Ordinal:** `1128` | **RVA:** `0x265F0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `I Register Svchost Notification Callback`.

- **Internal Behavior / Modes:** Straight-line execution (~9 decompiled lines, zero internal branches).
- **Signature:** `std::uintptr_t CBNT_WINAPI I_RegisterSvchostNotificationCallback(void* callback1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `callback1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback1 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_RegisterSvchostNotificationCallback(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScBroadcastServiceControlMessage`

**Kind:** `Function` | **Ordinal:** `1129` | **RVA:** `0x4A340` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `I Sc Broadcast Service Control Message`; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`; invoked by `lsm!CSCMNotify::SendEvent`, `usermgr!Windows::System::Internal::Adapters::NtApiAdapter::I`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (2 across corpus):** `lsm!CSCMNotify::SendEvent`, `usermgr!Windows::System::Internal::Adapters::NtApiAdapter::I`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScBroadcastServiceControlMessage(std::uint32_t arg1, std::int32_t arg2, std::int32_t arg3, std::uintptr_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScBroadcastServiceControlMessage(0U, 0, 0, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScIsSecurityProcess`

**Kind:** `Function` | **Ordinal:** `1130` | **RVA:** `0x4B6A0` | **CC:** `stdcall` | **x86 stack:** `0B`

Tests whether security process.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `lsasrv!ServiceDispatcherThread`
- **Signature:** `void CBNT_WINAPI I_ScIsSecurityProcess()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::SecHost::InvokeI_ScIsSecurityProcess(); !res.has_value()) { /* handle load error */ }
```

### `sechost!I_ScPnPGetServiceName`

**Kind:** `Function` | **Ordinal:** `1131` | **RVA:** `0x26100` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `I Sc Pn PGet Service Name`; delegates to `sechost!StringCchCopyW`; invoked by `powrprof!PowerSettingRegisterNotificationEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!StringCchCopyW`
- **Callers (1 across corpus):** `powrprof!PowerSettingRegisterNotificationEx`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_ScPnPGetServiceName(char* arg1, char* arg2, std::uint32_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for arg1. |
| 1 | `arg2` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char arg1Buf[64]{};
char arg2Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeI_ScPnPGetServiceName(arg1Buf, arg2Buf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScQueryServiceConfig`

**Kind:** `Function` | **Ordinal:** `1132` | **RVA:** `0x1DA20` | **CC:** `stdcall` | **x86 stack:** `12B`

Queries service config; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `sechost!ScNotifyServiceStatusChangeLight`, `sechost!SubscribeServiceChangeNotifications`, `sechost!WaitServiceState`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScQueryServiceConfig(SC_HANDLE hService, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScQueryServiceConfig(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScRegisterDeviceNotification`

**Kind:** `Function` | **Ordinal:** `1133` | **RVA:** `0x22520` | **CC:** `stdcall` | **x86 stack:** `12B`

Registers device notification; delegates to `sechost!ResolveCfgmgr32Imports`, `ntdll!RtlAllocateHeap`, `ntdll!RtlRunOnceInitialize`, `kernelbase!CreateThreadpoolWork`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dispatches `switch (*(UINT32 *)(a2 + 4))` across 3 case(s) (incl. `5`, `6`, `7`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!memset`, `sechost!ResolveCfgmgr32Imports`, `ntdll!RtlAllocateHeap`, `ntdll!RtlRunOnceInitialize`, `kernelbase!CreateThreadpoolWork`, `kernelbase!GetLastError`, `sechost!StringCchCopyW`, `sechost!I_ScValidatePnPService`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (15 across corpus):** `iscsiexe!DiscpBuildInitiatorInstance`, `iscsiexe!DiscpServiceStart`, `iscsium!DiscpRegisterDeviceInterfaceNotification`, `rdbui!PfDiContextStart`, `rdbui!PfDiVolumeAdd`, `shsvcs!CRegisterNotificationOnAllInterfaces::Register`
- **Signature:** `std::uint32_t* CBNT_WINAPI I_ScRegisterDeviceNotification(void* arg1, std::uintptr_t arg2, std::int32_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |

- **Returns:** `std::uint32_t*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScRegisterDeviceNotification(nullptr, 0ULL, 0);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `sechost!I_ScRegisterPreshutdownRestart`

**Kind:** `Function` | **Ordinal:** `1134` | **RVA:** `0x4A410` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers preshutdown restart; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (1 across corpus):** `umpnpmgr!PnpServiceRegisterPreshutdownRestart`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScRegisterPreshutdownRestart(std::uintptr_t arg1, std::int32_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScRegisterPreshutdownRestart(0ULL, 0);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScReparseServiceDatabase`

**Kind:** `Function` | **Ordinal:** `1135` | **RVA:** `0x4A4C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `I Sc Reparse Service Database`; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`; invoked by `advapi32!I_ScReparseServiceDatabase`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (1 across corpus):** `advapi32!I_ScReparseServiceDatabase`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScReparseServiceDatabase(std::uint32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScReparseServiceDatabase(0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScRpcBindA`

**Kind:** `Function` | **Ordinal:** `1136` | **RVA:** `0x4C440` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `I Sc Rpc Bind A`; delegates to `sechost!ScClientBindToLocalMachineUsingAlpc`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!ScClientBindToLocalMachineUsingAlpc`
- **Signature:** `void* CBNT_WINAPI I_ScRpcBindA(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScRpcBindA(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `sechost!I_ScRpcBindW`

**Kind:** `Function` | **Ordinal:** `1137` | **RVA:** `0x4C450` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `I Sc Rpc Bind W`; delegates to `sechost!ScClientBindToServerLegacy`; invoked by `advapi32!SVCCTL_HANDLEW_bind`.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!ScClientBindToServerLegacy`
- **Callers (1 across corpus):** `advapi32!SVCCTL_HANDLEW_bind`
- **Signature:** `void* CBNT_WINAPI I_ScRpcBindW(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScRpcBindW(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `sechost!I_ScSendPnPMessage`

**Kind:** `Function` | **Ordinal:** `1138` | **RVA:** `0x14640` | **CC:** `stdcall` | **x86 stack:** `28B`

Sends pn p message; delegates to `sechost!OpenSCManagerA`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!GetLastError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Dispatches `switch (a3)` across 3 case(s) (incl. `11`, `12`, `13`); Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `sechost!OpenSCManagerA`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!GetLastError`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (4 across corpus):** `powrprof!PowerpSettingCallback`, `sechost!HandleDeviceHandleEvents`, `sechost!NotifyEventSubscriber`, `umpo!UmpoNotifyService`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScSendPnPMessage(std::uint64_t serviceContext, const char* serviceName, std::uint32_t control, std::uint32_t eventType, void* eventData, std::uint32_t* resultOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying service context. |
| 1 | `serviceName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying service name. |
| 2 | `control` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying control. |
| 3 | `eventType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying event type. |
| 4 | `eventData` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing event data storage. |
| 5 | `resultOut` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result out on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
std::uint32_t resultOutVal{};
const auto res = CbNt::Layers::SecHost::InvokeI_ScSendPnPMessage(0ULL, "", 0U, 0U, nullptr, &resultOutVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScSendTSMessage`

**Kind:** `Function` | **Ordinal:** `1139` | **RVA:** `0x4A340` | **CC:** `stdcall` | **x86 stack:** `16B`

Sends ts message; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (2 across corpus):** `lsm!CSCMNotify::SendEvent`, `usermgr!Windows::System::Internal::Adapters::NtApiAdapter::I`
- **Signature:** `std::uint32_t CBNT_WINAPI I_ScSendTSMessage(std::uint32_t arg1, std::int32_t arg2, std::int32_t arg3, std::uintptr_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScSendTSMessage(0U, 0, 0, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScSetServiceBitsA`

**Kind:** `Function` | **Ordinal:** `1003` | **RVA:** `0x483D0` | **CC:** `stdcall` | **x86 stack:** `20B`

Updates or configures service bits a; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `0`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `advapi32!I_ScSetServiceBitsAStub`
- **Signature:** `std::int32_t CBNT_WINAPI I_ScSetServiceBitsA(void* arg1, std::uint32_t arg2, std::int32_t arg3, std::int32_t arg4, char* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `arg5` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for arg5. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char arg5Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeI_ScSetServiceBitsA(nullptr, 0U, 0, 0, arg5Buf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!I_ScSetServiceBitsW`

**Kind:** `Function` | **Ordinal:** `1004` | **RVA:** `0x48400` | **CC:** `stdcall` | **x86 stack:** `20B`

Updates or configures service bits w; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `advapi32!I_ScSetServiceBitsWStub`, `advapi32!SetServiceBits`, `netlogon!NlBrowserUpdate`, `srvsvc!ServiceMain`, `wkssvc!WsInitializeWorkstation`, `wkssvc!WsShutdownWorkstation`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_ScSetServiceBitsW(void* arg1, std::uint32_t arg2, std::int32_t arg3, std::int32_t arg4, std::uint16_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |
| 4 | `arg5` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg5. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScSetServiceBitsW(nullptr, 0U, 0, 0, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScUnregisterDeviceNotification`

**Kind:** `Function` | **Ordinal:** `1140` | **RVA:** `0x23B50` | **CC:** `stdcall` | **x86 stack:** `4B`

Unregisters device notification; delegates to `ntdll!RtlDllShutdownInProgress`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `ntdll!TpPostWork`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlDllShutdownInProgress`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `ntdll!TpPostWork`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtClose`, `NtQueryPerformanceCounter`, `NtTraceEvent`, `NtQueryVirtualMemory`
- **Callers (14 across corpus):** `iscsiexe!DiscpCleanupService`, `iscsiexe!DiscpRemoveInitiatorInstance`, `rdbui!PfDiContextCleanup`, `rdbui!PfDiVolumeCleanup`, `shsvcs!CRegisterNotification::_Unregister`, `sysmain!PfDiContextCleanup`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_ScUnregisterDeviceNotification(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeI_ScUnregisterDeviceNotification(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!I_ScValidatePnPService`

**Kind:** `Function` | **Ordinal:** `1141` | **RVA:** `0x22A60` | **CC:** `stdcall` | **x86 stack:** `16B`

Validates pn p service; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!RpcImpersonateClient`, `rpcrt4!NdrClientCall2`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!RpcImpersonateClient`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `rpcrt4!RpcRevertToSelf`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (2 across corpus):** `powrprof!PowerSettingRegisterNotificationEx`, `sechost!I_ScRegisterDeviceNotification`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_ScValidatePnPService(std::uintptr_t arg1, std::uintptr_t arg2, std::int32_t arg3, std::uint64_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg4 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
std::uint64_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeI_ScValidatePnPService(0ULL, 0ULL, 0, &arg4Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!IsArrayType`

**Kind:** `Function` | **Ordinal:** `1142` | **RVA:** `0x2FF30` | **CC:** `stdcall` | **x86 stack:** `4B`

Tests whether array type.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (3 across corpus):** `aclui!ExpressionRHS::CrackAndValidate`, `aclui!DirectUI::CondRHSObject::State::IsValueCompositeInSD`, `sechost!LocalGetConditionForString`
- **Signature:** `std::uint8_t CBNT_WINAPI IsArrayType(std::uint8_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeIsArrayType(0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!IsValueSizeFixed`

**Kind:** `Function` | **Ordinal:** `1143` | **RVA:** `0xE0F0` | **CC:** `stdcall` | **x86 stack:** `4B`

Tests whether value size fixed.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Callers (3 across corpus):** `aclui!ExpressionRHS::CrackAndValidate`, `sechost!GetOperandValue`, `sechost!LocalGetConditionForString`
- **Signature:** `std::uint8_t CBNT_WINAPI IsValueSizeFixed(std::uint8_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeIsValueSizeFixed(0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalGetConditionForString`

**Kind:** `Function` | **Ordinal:** `1144` | **RVA:** `0xCC80` | **CC:** `stdcall` | **x86 stack:** `36B`

Internal/undocumented `sechost.dll` routine implementing `Local Get Condition For String`; delegates to `kernelbase!LocalAlloc`, `ntdll!iswctype`, `sechost!GetOperatorIndexByName`, `ntdll!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `aclui!CExpressionBuilder::GetClaimResult`, `aclui!CExpressionBuilder::InitControls`, `aclui!EditConditionalAceClaims`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!iswctype`, `sechost!GetOperatorIndexByName`, `ntdll!memmove`, `kernelbase!LocalFree`, `sechost!GetOperatorIndexByToken`, `sechost!AppendCondition`, `sechost!IsArrayType`, `sechost!GetOperandValue`, `sechost!IsValueSizeFixed`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (5 across corpus):** `aclui!CExpressionBuilder::GetClaimResult`, `aclui!CExpressionBuilder::InitControls`, `aclui!EditConditionalAceClaims`, `authz!LdapParseCapeAttribute`, `sechost!LocalGetAclForString`
- **Signature:** `std::uint32_t CBNT_WINAPI LocalGetConditionForString(wchar_t* string1, std::uintptr_t arg2, void** arg3, std::size_t* arg4, void* arg5, void* sid, HLOCAL arg7, char arg8, char arg9)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg3. |
| 3 | `arg4` | `std::size_t*` | `in` | `8/4B` | Pointer (`std::size_t*`) referencing arg4 storage. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 6 | `arg7` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying arg7. |
| 7 | `arg8` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg8. |
| 8 | `arg9` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg9. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `ERROR_SUCCESS`, `ERROR_NONE_MAPPED`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
wchar_t string1Buf[64]{};
void* arg3Out = nullptr;
std::size_t arg4Val{};
const auto res = CbNt::Layers::SecHost::InvokeLocalGetConditionForString(string1Buf, 0ULL, &arg3Out, &arg4Val, nullptr, nullptr, nullptr, char{}, char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalGetReferencedTokenTypesForCondition`

**Kind:** `Function` | **Ordinal:** `1145` | **RVA:** `0x30000` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Local Get Referenced Token Types For Condition`; delegates to `sechost!LocalpGetStringForCondition`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `lsasrv!LsapUpdateAttributeUsedByCAPE`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LocalpGetStringForCondition`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `lsasrv!LsapUpdateAttributeUsedByCAPE`
- **Signature:** `std::uint32_t CBNT_WINAPI LocalGetReferencedTokenTypesForCondition(std::uint32_t* arg1, std::uint32_t arg2, std::uint32_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t arg1Val{};
std::uint32_t arg3Val{};
const auto res = CbNt::Layers::SecHost::InvokeLocalGetReferencedTokenTypesForCondition(&arg1Val, 0U, &arg3Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalGetSidForString`

**Kind:** `Function` | **Ordinal:** `1146` | **RVA:** `0xCB20` | **CC:** `stdcall` | **x86 stack:** `32B`

Internal/undocumented `sechost.dll` routine implementing `Local Get Sid For String`; delegates to `sechost!LookupSidInTable`, `sechost!LocalpConvertStringSidToSid`, `ntdll!RtlNtStatusToDosError`, `kernelbase!GetLastError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `aclui!GetAuthzClaimsFromSelection`, `sechost!GetOperandValue`, `sechost!LocalGetRelativeAttributeForString`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LookupSidInTable`, `sechost!LocalpConvertStringSidToSid`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlNtStatusToDosError`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `aclui!GetAuthzClaimsFromSelection`, `sechost!GetOperandValue`, `sechost!LocalGetRelativeAttributeForString`
- **Signature:** `std::uint32_t CBNT_WINAPI LocalGetSidForString(wchar_t* string1, void* arg2, wchar_t** arg3, std::uint8_t* arg4, void* arg5, void* sid, const wchar_t* arg7, char arg8)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string1. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `arg3` | `wchar_t**` | `out` | `8/4B` | Address of a pointer variable (`wchar_t**`) that receives the returned arg3. |
| 3 | `arg4` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg4 storage. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 6 | `arg7` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg7. |
| 7 | `arg8` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg8. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_NONE_MAPPED`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
wchar_t string1Buf[64]{};
wchar_t* arg3Out = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeLocalGetSidForString(string1Buf, nullptr, &arg3Out, nullptr, nullptr, nullptr, L"", char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalGetStringForCondition`

**Kind:** `Function` | **Ordinal:** `1147` | **RVA:** `0x28DB0` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `sechost.dll` routine implementing `Local Get String For Condition`; delegates to `sechost!LocalpGetStringForCondition`; invoked by `aclui!AceListCompareProc2`, `aclui!CAdvancedListPage2::FillListViewRow`, `aclui!IsV4OrConditionalAceType`.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!LocalpGetStringForCondition`
- **Callers (11 across corpus):** `aclui!AceListCompareProc2`, `aclui!CAdvancedListPage2::FillListViewRow`, `aclui!IsV4OrConditionalAceType`, `aclui!CExpressionEditor::SaveData`, `aclui!CAceElement::ShowConditionString`, `aclui!EditConditionalAceClaims`
- **Signature:** `std::uint32_t CBNT_WINAPI LocalGetStringForCondition(std::uint32_t* arg1, std::uint32_t arg2, wchar_t* arg3, void* arg4, void* sid, HLOCAL arg6, char arg7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |
| 4 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 5 | `arg6` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying arg6. |
| 6 | `arg7` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg7. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t arg1Val{};
wchar_t arg3Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeLocalGetStringForCondition(&arg1Val, 0U, arg3Buf, nullptr, nullptr, nullptr, char{});
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalGetStringForRelativeAttribute`

**Kind:** `Function` | **Ordinal:** `1148` | **RVA:** `0x1C1F0` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `sechost.dll` routine implementing `Local Get String For Relative Attribute`; delegates to `ntdll!_ultow`, `sechost!RtlStringCbLengthW`, `sechost!EncodeAttributeName`, `sechost!LocalGetStringForSid`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `aclui!ConvertAttributeSdToObjectAttributes`, `sechost!LocalConvertAclToString`.

- **Internal Behavior / Modes:** Dispatches `switch (v12)` across 6 case(s) (incl. `1`, `2`, `6`, `3`, `5`, `16`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!memset`, `ntdll!_ultow`, `sechost!RtlStringCbLengthW`, `sechost!EncodeAttributeName`, `sechost!LocalGetStringForSid`, `kernelbase!LocalFree`, `ntdll!_ui64tow_s`, `ntdll!_i64tow_s`, `kernelbase!LocalAlloc`, `ntdll!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `aclui!ConvertAttributeSdToObjectAttributes`, `sechost!LocalConvertAclToString`
- **Signature:** `std::uint32_t CBNT_WINAPI LocalGetStringForRelativeAttribute(std::uint32_t* arg1, std::uint32_t arg2, void* arg3, void* sid, HLOCAL arg5, char arg6, std::size_t* arg7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 4 | `arg5` | `HLOCAL` | `in` | `8/4B` | Value parameter (`HLOCAL`) specifying arg5. |
| 5 | `arg6` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg6. |
| 6 | `arg7` | `std::size_t*` | `in` | `8/4B` | Pointer (`std::size_t*`) referencing arg7 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
std::size_t arg7Val{};
const auto res = CbNt::Layers::SecHost::InvokeLocalGetStringForRelativeAttribute(&arg1Val, 0U, nullptr, nullptr, nullptr, char{}, &arg7Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!LocalRpcBindingCreateWithSecurity`

**Kind:** `Function` | **Ordinal:** `1149` | **RVA:** `0x47EC0` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Local Rpc Binding Create With Security`; delegates to `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcBindingCreateW`, `rpcrt4!RpcBindingBind`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcBindingCreateW`, `rpcrt4!RpcBindingBind`, `sechost!FreeTransientObjectSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
- **Signature:** `std::int32_t CBNT_WINAPI LocalRpcBindingCreateWithSecurity(void* arg1, void* options, void* ifSpec, const wchar_t* psz, void* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `options` | `void*` | `in` | `8/4B` | Bitmask or mode selector (`void*`) controlling options behavior. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing if spec storage. |
| 3 | `psz` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying psz. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BAD_DATA`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLocalRpcBindingCreateWithSecurity(nullptr, nullptr, nullptr, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LocalRpcBindingSetAuthInfoEx`

**Kind:** `Function` | **Ordinal:** `1150` | **RVA:** `0x48070` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `sechost.dll` routine implementing `Local Rpc Binding Set Auth Info Ex`; delegates to `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcBindingSetAuthInfoExW`, `sechost!FreeTransientObjectSecurityDescriptor`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcBindingSetAuthInfoExW`, `sechost!FreeTransientObjectSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
- **Signature:** `std::int32_t CBNT_WINAPI LocalRpcBindingSetAuthInfoEx(void* binding, const wchar_t* psz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `psz` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying psz. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BAD_DATA`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLocalRpcBindingSetAuthInfoEx(nullptr, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LookupAccountNameLocalA`

**Kind:** `Function` | **Ordinal:** `1151` | **RVA:** `0x26D70` | **CC:** `stdcall` | **x86 stack:** `24B`

Looks up account name local a; delegates to `ntdll!RtlInitAnsiString`, `ntdll!RtlAnsiStringToUnicodeString`, `kernelbase!LocalAlloc`, `sechost!LookupAccountNameInternal`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Converts narrow/ANSI string input to UTF-16 `UNICODE_STRING` before delegating to the wide implementation; Translates failing `NTSTATUS` into Win32 `GetLastError()` via `BaseSetLastNTError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlInitAnsiString`, `ntdll!RtlAnsiStringToUnicodeString`, `kernelbase!LocalAlloc`, `sechost!LookupAccountNameInternal`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUnicodeStringToAnsiString`, `kernelbase!LocalFree`, `ntdll!RtlFreeAnsiString`, `sechost!BaseSetLastNTError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!LookupAccountNameA`
- **Signature:** `std::int32_t CBNT_WINAPI LookupAccountNameLocalA(const char* accountName, void* sid, std::uint32_t* cbSid, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `accountName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying account name. |
| 1 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 2 | `cbSid` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing sid storage. |
| 3 | `referencedDomainName` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for referenced domain name. |
| 4 | `cchReferencedDomainName` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing referenced domain name storage. |
| 5 | `peUse` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pe use storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_INVALID_HANDLE`
```cpp
std::uint32_t cbSidVal{};
char referencedDomainNameBuf[64]{};
std::uint32_t cchReferencedDomainNameVal{};
const auto res = CbNt::Layers::SecHost::InvokeLookupAccountNameLocalA("", nullptr, &cbSidVal, referencedDomainNameBuf, &cchReferencedDomainNameVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LookupAccountNameLocalW`

**Kind:** `Function` | **Ordinal:** `1152` | **RVA:** `0x171A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Looks up account name local w; delegates to `sechost!LookupAccountNameInternal`.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!LookupAccountNameInternal`
- **Callers (66 across corpus):** `aadauthhelper!FidoSessionHelper::GetUserTokenSid`, `advapi32!LookupAccountNameW`, `biocredprov!NgcUtils::GetUserSid`, `catsrv!CSecurityAdmin2::CanonicalizeUserName`, `catsrv!CSecurityAdmin2::ValidateUser`, `catsrv!CSecurityAdmin2::VerifyUserNameAndSid`
- **Signature:** `std::int32_t CBNT_WINAPI LookupAccountNameLocalW(const wchar_t* accountName, void* sid, std::uint32_t* cbSid, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `accountName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying account name. |
| 1 | `sid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sid storage. |
| 2 | `cbSid` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing sid storage. |
| 3 | `referencedDomainName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for referenced domain name. |
| 4 | `cchReferencedDomainName` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing referenced domain name storage. |
| 5 | `peUse` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pe use storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t cbSidVal{};
wchar_t referencedDomainNameBuf[64]{};
std::uint32_t cchReferencedDomainNameVal{};
const auto res = CbNt::Layers::SecHost::InvokeLookupAccountNameLocalW(L"", nullptr, &cbSidVal, referencedDomainNameBuf, &cchReferencedDomainNameVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LookupAccountSidLocalA`

**Kind:** `Function` | **Ordinal:** `1153` | **RVA:** `0x178F0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-lookupaccountsidlocala)

LookupAccountSidLocalA is defined as a macro that calls LookupAccountSidA with NULL as the first parameter. Retrieves the name of the account for the specified SID on the local machine.

- **Internal Behavior / Modes:** Translates failing `NTSTATUS` into Win32 `GetLastError()` via `BaseSetLastNTError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!LookupAccountSidInternal`, `kernelbase!LocalFree`, `ntdll!RtlInitUnicodeString`, `ntdll!RtlUnicodeStringToAnsiString`, `sechost!BaseSetLastNTError`, `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `advapi32!LookupAccountSidA`, `netprofmsvc!StandbyMonitor::AccountNameFromCurrentThread`
- **Signature:** `std::int32_t CBNT_WINAPI LookupAccountSidLocalA(void* sid, char* name, std::uint32_t* cchName, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | A pointer to the SID to look up. |
| 1 | `name` | `char*` | `out, opt` | `8/4B` | A pointer to a buffer that receives a null -terminated string that contains the account name that corresponds to the Sid parameter. This parameter can be NULL if cchName is zero. |
| 2 | `cchName` | `std::uint32_t*` | `inout` | `8/4B` | On input, specifies the size, in TCHAR s, of the Name buffer. If the function fails because the buffer is too small or if cchName is zero, cchName receives the required buffer size, including the terminating null character. |
| 3 | `referencedDomainName` | `char*` | `out, opt` | `8/4B` | A pointer to a buffer that receives a null -terminated string that contains the name of the domain where the account name was found. |
| 4 | `cchReferencedDomainName` | `std::uint32_t*` | `inout` | `8/4B` | On input, specifies the size, in TCHAR s, of the ReferencedDomainName buffer. If the function fails because the buffer is too small or if cchReferencedDomainName is zero, cchReferencedDomainName receives the required buffer size, including the terminating... |
| 5 | `peUse` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a SID_NAME_USE value that indicates the type of the account. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_HANDLE`
```cpp
char nameBuf[64]{};
std::uint32_t cchNameVal{};
char referencedDomainNameBuf[64]{};
std::uint32_t cchReferencedDomainNameVal{};
const auto res = CbNt::Layers::SecHost::InvokeLookupAccountSidLocalA(nullptr, nameBuf, &cchNameVal, referencedDomainNameBuf, &cchReferencedDomainNameVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LookupAccountSidLocalW`

**Kind:** `Function` | **Ordinal:** `1154` | **RVA:** `0x17B30` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-lookupaccountsidlocalw)

LookupAccountSidLocalW is defined as a macro that calls LookupAccountSidW with NULL as the first parameter. Retrieves the name of the account for the specified SID on the local machine.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!LookupAccountSidInternal`
- **Callers (125 across corpus):** `adhapi!sub_1800030E8`, `advapi32!GetAccountName`, `advapi32!LookupAccountSidW`, `apmon!Ncd::NUtil::GetADUserInfo`, `authz!AuthzpComputeSkipFlagsForWellKnownSid`, `bfe!BfeLookupAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LookupAccountSidLocalW(void* sid, wchar_t* name, std::uint32_t* cchName, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sid` | `void*` | `in` | `8/4B` | A pointer to the SID to look up. |
| 1 | `name` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives a null -terminated string that contains the account name that corresponds to the Sid parameter. This parameter can be NULL if cchName is zero. |
| 2 | `cchName` | `std::uint32_t*` | `inout` | `8/4B` | On input, specifies the size, in TCHAR s, of the Name buffer. If the function fails because the buffer is too small or if cchName is zero, cchName receives the required buffer size, including the terminating null character. |
| 3 | `referencedDomainName` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives a null -terminated string that contains the name of the domain where the account name was found. |
| 4 | `cchReferencedDomainName` | `std::uint32_t*` | `inout` | `8/4B` | On input, specifies the size, in TCHAR s, of the ReferencedDomainName buffer. If the function fails because the buffer is too small or if cchReferencedDomainName is zero, cchReferencedDomainName receives the required buffer size, including the terminating... |
| 5 | `peUse` | `void*` | `out` | `8/4B` | A pointer to a variable that receives a SID_NAME_USE value that indicates the type of the account. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero. To get extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t nameBuf[64]{};
std::uint32_t cchNameVal{};
wchar_t referencedDomainNameBuf[64]{};
std::uint32_t cchReferencedDomainNameVal{};
const auto res = CbNt::Layers::SecHost::InvokeLookupAccountSidLocalW(nullptr, nameBuf, &cchNameVal, referencedDomainNameBuf, &cchReferencedDomainNameVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaAddAccountRights`

**Kind:** `Function` | **Ordinal:** `1155` | **RVA:** `0x58110` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaaddaccountrights)

The LsaAddAccountRights function assigns one or more privileges to an account. If the account does not exist, LsaAddAccountRights creates it.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`
- **Callers (6 across corpus):** `catsrv!SetAccountRights`, `catsrvut!SetAccountRights`, `policymanagerprecheck!sub_18001A474`, `shacct!sub_180010210`, `wpcrefreshtask!`anonymous namespace'::UpdateTimezonePolicy`, `wsmsvc!CreateAndLogonVirtualAccountUserContext`
- **Signature:** `std::int32_t CBNT_WINAPI LsaAddAccountRights(void* policyHandle, void* accountSid, void* userRights, std::uint32_t countOfRights)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_LOOKUP_NAMES access right. |
| 1 | `accountSid` | `void*` | `in` | `8/4B` | Pointer to the SID of the account to which the function assigns privileges . |
| 2 | `userRights` | `void*` | `in` | `8/4B` | Pointer to an array of LSA_UNICODE_STRING structures. Each structure contains the name of a privilege to add to the account. For a list of privilege names, see Privilege Constants . |
| 3 | `countOfRights` | `std::uint32_t` | `in` | `4/4B` | Specifies the number of elements in the UserRights array. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code, which can be the following value or one of the LSA Policy Function Return Values .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NO_SUCH_PRIVILEGE`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaAddAccountRights(nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaClose`

**Kind:** `Function` | **Ordinal:** `1156` | **RVA:** `0x21DB0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaclose)

The LsaClose function closes a handle to a Policy or TrustedDomain object.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsarClose`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapFreePrivateHandle`
- **Callers (225 across corpus):** `aboutsettingshandlers!sub_1800A7B0C`, `activeds!ConvertACLToVariant`, `assignedaccessmanagersvc!sub_18009E99C`, `assignedaccessmanagersvc!sub_18009EBA0`, `authui!CUserSettings::IsInteractiveLogonAllowed`, `bdesvc!FveDomain::GetDomainInfo`
- **Signature:** `std::int32_t CBNT_WINAPI LsaClose(void* objectHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object returned by the LsaOpenPolicy function or to a TrustedDomain object returned by the LsaOpenTrustedDomainByName function. Following the completion of this call, the handle is no longer valid. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code. For more information, see LSA Policy Function Return Values . You can use the LsaNtStatusToWinError function to convert the NTSTATUS code to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaClose(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaCreateSecret`

**Kind:** `Function` | **Ordinal:** `1157` | **RVA:** `0x58E10` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Create Secret`; delegates to `sechost!LsapCreatePrivateSecretHandleFromPrivateHandle`, `sechost!LsapClientEncryptRPCUnicodeStringAes`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`; invoked by `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapCreatePrivateSecretHandleFromPrivateHandle`, `sechost!LsapClientEncryptRPCUnicodeStringAes`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapFreePrivateHandle`, `sechost!LsapFreeAesCipherValue`
- **Callers (2 across corpus):** `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`
- **Signature:** `std::int32_t CBNT_WINAPI LsaCreateSecret(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void* secretHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `secretName` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing secret name storage. |
| 2 | `desiredAccess` | `std::uint32_t` | `in` | `4/4B` | Bitmask of `ACCESS_MASK` rights requested for the operation. |
| 3 | `secretHandle` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving secret handle on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaCreateSecret(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaDelete`

**Kind:** `Function` | **Ordinal:** `1158` | **RVA:** `0x583E0` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Delete`; delegates to `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapFreePrivateHandle`; invoked by `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapFreePrivateHandle`
- **Callers (2 across corpus):** `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`
- **Signature:** `std::int32_t CBNT_WINAPI LsaDelete(void* objectHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing object handle storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaDelete(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaEnumerateAccountRights`

**Kind:** `Function` | **Ordinal:** `1159` | **RVA:** `0x581A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaenumerateaccountrights)

The LsaEnumerateAccountRights function enumerates the privileges assigned to an account.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `authui!CUserSettings::IsInteractiveLogonAllowed`, `catsrv!SetAccountRights`, `catsrvut!SetAccountRights`, `shacct!sub_180012C50`
- **Signature:** `std::int32_t CBNT_WINAPI LsaEnumerateAccountRights(void* policyHandle, void* accountSid, void* userRights, std::uint32_t* countOfRights)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_LOOKUP_NAMES access right. For more information, see Opening a Policy Object Handle . |
| 1 | `accountSid` | `void*` | `in` | `8/4B` | Pointer to the SID of the account for which to enumerate privileges. |
| 2 | `userRights` | `void*` | `out` | `8/4B` | Receives a pointer to an array of LSA_UNICODE_STRING structures. Each structure contains the name of a privilege held by the account. |
| 3 | `countOfRights` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a variable that receives the number of privileges in the UserRights array. |

- **Returns:** If at least one account right is found, the function succeeds and returns STATUS_SUCCESS.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t countOfRightsVal{};
const auto res = CbNt::Layers::SecHost::InvokeLsaEnumerateAccountRights(nullptr, nullptr, nullptr, &countOfRightsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaEnumerateAccountsWithUserRight`

**Kind:** `Function` | **Ordinal:** `1160` | **RVA:** `0x58270` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaenumerateaccountswithuserright)

The LsaEnumerateAccountsWithUserRight function returns the accounts in the database of a Local Security Authority (LSA) Policy object that hold a specified privilege . The accounts returned by this function hold the specified privilege directly through the user account, not as part of membership to a group.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `policymanagerprecheck!sub_180026450`
- **Signature:** `std::int32_t CBNT_WINAPI LsaEnumerateAccountsWithUserRight(void* policyHandle, void* userRight, void* buffer, std::uint32_t* countReturned)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have POLICY_LOOKUP_NAMES and POLICY_VIEW_LOCAL_INFORMATION user rights. For more information, see Opening a Policy Object Handle . |
| 1 | `userRight` | `void*` | `in` | `8/4B` | Pointer to an LSA_UNICODE_STRING structure that specifies the name of a privilege. |
| 2 | `buffer` | `void*` | `out` | `8/4B` | Pointer to a variable that receives a pointer to an array of LSA_ENUMERATION_INFORMATION structures. |
| 3 | `countReturned` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a variable that receives the number of entries returned in the EnumerationBuffer parameter. |

- **Returns:** If the function succeeds, the function returns STATUS_SUCCESS. If the function fails, it returns an NTSTATUS code, which can be one of the following values or one of the LSA Policy Function Return Values .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NO_SUCH_PRIVILEGE`, `STATUS_NO_MORE_ENTRIES`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t countReturnedVal{};
const auto res = CbNt::Layers::SecHost::InvokeLsaEnumerateAccountsWithUserRight(nullptr, nullptr, nullptr, &countReturnedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaFreeMemory`

**Kind:** `Function` | **Ordinal:** `1161` | **RVA:** `0x204B0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsafreememory)

The LsaFreeMemory function frees memory allocated for an output buffer by an LSA function call. LSA functions that return variable-length output buffers always allocate the buffer on behalf of the caller. The caller must free this memory by passing the returned buffer pointer to LsaFreeMemory when the memory is no longer required.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_SUCCESS`.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (268 across corpus):** `aboutsettingshandlers!sub_1800A7B0C`, `activeds!ConvertACLToVariant`, `adsldpc!GetUserDomainFlatName`, `appreadiness!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaFreeMemory(void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `void*` | `in` | `8/4B` | Pointer to memory buffer that was allocated by an LSA function call. If LsaFreeMemory is successful, this buffer is freed. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code, which can be the following value or one of the LSA Policy Function Return Values .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_UNSUCCESSFUL`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaFreeMemory(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaICLookupNames`

**Kind:** `Function` | **Ordinal:** `1162` | **RVA:** `0x1F640` | **CC:** `stdcall` | **x86 stack:** `40B`

Internal/undocumented `sechost.dll` routine implementing `Lsa ICLookup Names`; delegates to `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsarLookupNames2`, `sechost!LsarLookupNames`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `lsasrv!LsapDbLookupNameChainRequestLegacy`, `lsasrv!LsapDbLookupNameChainRequestNew`, `sechost!LsaLookupNames2`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsarLookupNames2`, `sechost!LsarLookupNames`, `kernelbase!LocalAlloc`, `ntdll!memset`, `ntdll!RtlLengthSid`, `ntdll!RtlCopySid`, `ntdll!RtlSubAuthorityCountSid`, `ntdll!RtlSubAuthoritySid`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `lsasrv!LsapDbLookupNameChainRequestLegacy`, `lsasrv!LsapDbLookupNameChainRequestNew`, `sechost!LsaLookupNames2`
- **Signature:** `std::int32_t CBNT_WINAPI LsaICLookupNames(void* policyHandle, std::int32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids, std::int32_t arg7, char arg8, std::uintptr_t arg9, void* destinationSid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `flags` | `std::int32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::int32_t`) controlling flags behavior. |
| 2 | `count` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of count. |
| 3 | `names` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing names storage. |
| 4 | `referencedDomains` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving referenced domains on output. |
| 5 | `sids` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving sids on output. |
| 6 | `arg7` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg7. |
| 7 | `arg8` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg8. |
| 8 | `arg9` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg9. |
| 9 | `destinationSid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing destination sid storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_HANDLE`, `STATUS_TOO_MANY_NAMES`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_NETWORK_RESPONSE`, `STATUS_INTEGER_OVERFLOW`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaICLookupNames(nullptr, 0, 0U, nullptr, nullptr, nullptr, 0, char{}, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaICLookupNamesWithCreds`

**Kind:** `Function` | **Ordinal:** `1163` | **RVA:** `0x58460` | **CC:** `stdcall` | **x86 stack:** `48B`

Internal/undocumented `sechost.dll` routine implementing `Lsa ICLookup Names With Creds`; delegates to `sechost!LsapCreateBindingHandleWithCreds`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `rpcrt4!RpcBindingFree`; invoked by `lsasrv!LsapDbLookupNameChainRequestLegacy`, `lsasrv!LsapDbLookupNameChainRequestNew`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapCreateBindingHandleWithCreds`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `rpcrt4!RpcBindingFree`
- **Callers (2 across corpus):** `lsasrv!LsapDbLookupNameChainRequestLegacy`, `lsasrv!LsapDbLookupNameChainRequestNew`
- **Signature:** `std::int32_t CBNT_WINAPI LsaICLookupNamesWithCreds(const wchar_t* arg1, std::uint16_t* arg2, std::uint32_t arg3, std::uint32_t arg4, void* arg5, std::uint32_t authzSvc, std::int32_t arg7, std::uintptr_t arg8, std::uint64_t* arg9, std::uint64_t* arg10, std::int32_t arg11, std::uint32_t* arg12)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg1. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `arg4` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg4. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying authz svc. |
| 6 | `arg7` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg7. |
| 7 | `arg8` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg8. |
| 8 | `arg9` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg9 storage. |
| 9 | `arg10` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg10 storage. |
| 10 | `arg11` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg11. |
| 11 | `arg12` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg12 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_NETWORK_RESPONSE`
```cpp
std::uint64_t arg9Val{};
std::uint64_t arg10Val{};
std::uint32_t arg12Val{};
const auto res = CbNt::Layers::SecHost::InvokeLsaICLookupNamesWithCreds(L"", nullptr, 0U, 0U, nullptr, 0U, 0, 0ULL, &arg9Val, &arg10Val, 0, &arg12Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaICLookupSids`

**Kind:** `Function` | **Ordinal:** `1164` | **RVA:** `0x26150` | **CC:** `stdcall` | **x86 stack:** `36B`

Internal/undocumented `sechost.dll` routine implementing `Lsa ICLookup Sids`; delegates to `sechost!LsarLookupSids2`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsarLookupSids`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `lsasrv!LsaDbLookupSidChainRequestLegacy`, `lsasrv!LsaDbLookupSidChainRequestNew`, `sechost!LsapLookupSids`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsarLookupSids2`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsarLookupSids`, `kernelbase!LocalAlloc`, `ntdll!memset`, `ntdll!memmove`, `sechost!LsapVerifyReturnedNames`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `lsasrv!LsaDbLookupSidChainRequestLegacy`, `lsasrv!LsaDbLookupSidChainRequestNew`, `sechost!LsapLookupSids`
- **Signature:** `std::int32_t CBNT_WINAPI LsaICLookupSids(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* arg5, std::int32_t arg6, std::int32_t lookupOptions, std::uintptr_t arg8, std::uint32_t* arg9)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `count` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of count. |
| 2 | `sids` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sids storage. |
| 3 | `referencedDomains` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving referenced domains on output. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `arg6` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg6. |
| 6 | `lookupOptions` | `std::int32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::int32_t`) controlling lookup options behavior. |
| 7 | `arg8` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg8. |
| 8 | `arg9` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg9 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_TOO_MANY_SIDS`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t arg9Val{};
const auto res = CbNt::Layers::SecHost::InvokeLsaICLookupSids(nullptr, 0U, nullptr, nullptr, nullptr, 0, 0, 0ULL, &arg9Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaICLookupSidsWithCreds`

**Kind:** `Function` | **Ordinal:** `1165` | **RVA:** `0x58640` | **CC:** `stdcall` | **x86 stack:** `48B`

Internal/undocumented `sechost.dll` routine implementing `Lsa ICLookup Sids With Creds`; delegates to `sechost!LsapCreateBindingHandleWithCreds`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapVerifyReturnedNames`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `lsasrv!LsaDbLookupSidChainRequestLegacy`, `lsasrv!LsaDbLookupSidChainRequestNew`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapCreateBindingHandleWithCreds`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapVerifyReturnedNames`, `kernelbase!LocalFree`, `rpcrt4!RpcBindingFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `lsasrv!LsaDbLookupSidChainRequestLegacy`, `lsasrv!LsaDbLookupSidChainRequestNew`
- **Signature:** `std::int32_t CBNT_WINAPI LsaICLookupSidsWithCreds(const wchar_t* arg1, std::uint16_t* arg2, std::uint32_t arg3, std::uint32_t arg4, void* arg5, std::uint32_t authzSvc, std::int32_t arg7, std::uintptr_t arg8, void* arg9, void* arg10, std::int32_t arg11, std::uint32_t* arg12)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying arg1. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `arg4` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg4. |
| 4 | `arg5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg5 storage. |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying authz svc. |
| 6 | `arg7` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg7. |
| 7 | `arg8` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg8. |
| 8 | `arg9` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg9 storage. |
| 9 | `arg10` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg10 storage. |
| 10 | `arg11` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg11. |
| 11 | `arg12` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg12 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t arg12Val{};
const auto res = CbNt::Layers::SecHost::InvokeLsaICLookupSidsWithCreds(L"", nullptr, 0U, 0U, nullptr, 0U, 0, 0ULL, nullptr, nullptr, 0, &arg12Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaIOpenPolicyWithCreds`

**Kind:** `Function` | **Ordinal:** `1166` | **RVA:** `0x589A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Lsa IOpen Policy With Creds`; delegates to `sechost!LsapCreatePrivateHandleFromString`, `sechost!LsaICOpenPolicyWithCreds`, `sechost!LsapFreePrivateHandle`; invoked by `lsasrv!GetRemoteDCPolicyHandleWithCreds`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapCreatePrivateHandleFromString`, `sechost!LsaICOpenPolicyWithCreds`, `sechost!LsapFreePrivateHandle`
- **Callers (1 across corpus):** `lsasrv!GetRemoteDCPolicyHandleWithCreds`
- **Signature:** `std::int32_t CBNT_WINAPI LsaIOpenPolicyWithCreds(wchar_t** systemName, std::uint16_t* arg2, void* arg3, std::uintptr_t arg4, std::int32_t arg5, void* arg6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `systemName` | `wchar_t**` | `out` | `8/4B` | Address of a pointer variable (`wchar_t**`) that receives the returned system name. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |
| 4 | `arg5` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg5. |
| 5 | `arg6` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg6 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
wchar_t* systemNameOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeLsaIOpenPolicyWithCreds(&systemNameOut, nullptr, nullptr, 0ULL, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupClose`

**Kind:** `Function` | **Ordinal:** `1167` | **RVA:** `0x18110` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Close`; delegates to `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `rpcrt4!RpcSsDestroyClientContext`; invoked by `appreadiness!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentextensions.desktop!sub_180039D5C`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `rpcrt4!RpcSsDestroyClientContext`
- **Callers (46 across corpus):** `appreadiness!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentextensions.desktop!sub_180039D5C`, `appxdeploymentextensions.desktop!sub_18005A430`, `appxdeploymentextensions.onecore!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentextensions.onecore!StateRepository::Security::CreateDefaultAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupClose(void* objectHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing object handle storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupClose(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupFreeMemory`

**Kind:** `Function` | **Ordinal:** `1168` | **RVA:** `0x204B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `sechost.dll` around `kernelbase!LocalFree` (frees the specified local memory object and invalidates its handle).

- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_SUCCESS`.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (268 across corpus):** `aboutsettingshandlers!sub_1800A7B0C`, `activeds!ConvertACLToVariant`, `adsldpc!GetUserDomainFlatName`, `appreadiness!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!wil::details::unique_storage<wil::details::resource_`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupFreeMemory(void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupFreeMemory(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupGetDomainInfo`

**Kind:** `Function` | **Ordinal:** `1169` | **RVA:** `0x170A0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Get Domain Info`; delegates to `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `appreadiness!AppReadiness::User::GetDefaultAccountSid`, `appreadiness!AppReadiness::User::IsDefaultAccountDisabled`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (41 across corpus):** `appreadiness!AppReadiness::User::GetDefaultAccountSid`, `appreadiness!AppReadiness::User::IsDefaultAccountDisabled`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`, `appxdeploymentclient!GetDefaultAccountSid`, `appxdeploymentextensions.desktop!sub_180039D5C`, `appxdeploymentextensions.onecore!StateRepository::Security::CreateDefaultAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupGetDomainInfo(void* policyHandle, std::int32_t domainInfoClass, void** domainInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `domainInfoClass` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying domain info class. |
| 2 | `domainInfo` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned domain info. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* domainInfoOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupGetDomainInfo(nullptr, 0, &domainInfoOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupManageSidNameMapping`

**Kind:** `Function` | **Ordinal:** `1170` | **RVA:** `0x268A0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Manage Sid Name Mapping`; delegates to `kernelbase!LocalAlloc`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapValidateOutput_LsarManageSidNameMapping`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `dwminit!AddSidMappingToLsa`, `dwminit!DwmpTerminateSessionProcess`, `isosessioncore!IsoSessionAddUserMapping`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapValidateOutput_LsarManageSidNameMapping`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `dwminit!AddSidMappingToLsa`, `dwminit!DwmpTerminateSessionProcess`, `isosessioncore!IsoSessionAddUserMapping`, `ubpm!UbpmUpdateConsumerSidCache`, `usermgr!AddSidMappingToLsa`, `usermgr!FreeVirtualAccountUserContext`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupManageSidNameMapping(std::uintptr_t arg1, std::uintptr_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupManageSidNameMapping(0ULL, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupNames2`

**Kind:** `Function` | **Ordinal:** `1171` | **RVA:** `0x58A90` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsalookupnames2)

The LsaLookupNames2 function retrieves the security identifiers (SIDs) for specified account names.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsaICLookupNames`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (24 across corpus):** `aboutsettingshandlers!sub_1800A7B0C`, `authui!LsaLookupSid`, `cflapi!CflApi::GetUserSid_0`, `cflapi!CflApiNew::GetUserSid_0`, `cloudexperiencehostbroker!sub_18003AFB8`, `credprovs!CPasswordCredential::LookUpAADUserSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupNames2(void* policyHandle, std::uint32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_LOOKUP_NAMES access right. For more information, see Opening a Policy Object Handle . |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Values that control the behavior of this function. The following value is currently defined. |
| 2 | `count` | `std::uint32_t` | `in` | `4/4B` | Specifies the number of names in the Names array. This is also the number of entries returned in the Sids array. |
| 3 | `names` | `void*` | `in` | `8/4B` | Pointer to an array of LSA_UNICODE_STRING structures that contain the names to look up. |
| 4 | `referencedDomains` | `void*` | `out` | `8/4B` | Receives a pointer to an LSA_REFERENCED_DOMAIN_LIST structure. The Domains member of this structure is an array that contains an entry for each domain in which a name was found. |
| 5 | `sids` | `void*` | `out` | `8/4B` | Receives a pointer to an array of LSA_TRANSLATED_SID2 structures. Each entry in the Sids array contains the SID information for the corresponding entry in the Names array. |

- **Returns:** If the function succeeds, the function returns one of the following NTSTATUS values. If the function fails, the return value is the following NTSTATUS value or one of the LSA Policy Function Return Values . Use the LsaNtStatusToWinError function to convert the NTSTATUS code to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SOME_NOT_MAPPED`, `STATUS_SUCCESS`, `STATUS_NONE_MAPPED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_TOO_MANY_NAMES`, `STATUS_INVALID_NETWORK_RESPONSE`, `STATUS_INTEGER_OVERFLOW`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupNames2(nullptr, 0U, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupOpenLocalPolicy`

**Kind:** `Function` | **Ordinal:** `1172` | **RVA:** `0x18070` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Open Local Policy`; delegates to `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`; invoked by `appreadiness!AppReadiness::User::GetDefaultAccountSid`, `appreadiness!AppReadiness::User::IsDefaultAccountDisabled`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`
- **Callers (44 across corpus):** `appreadiness!AppReadiness::User::GetDefaultAccountSid`, `appreadiness!AppReadiness::User::IsDefaultAccountDisabled`, `appxdeploymentclient!StateRepository::Security::CreateDefaultAccountSid`, `appxdeploymentclient!GetDefaultAccountSid`, `appxdeploymentextensions.desktop!sub_180039D5C`, `appxdeploymentextensions.onecore!StateRepository::Security::CreateDefaultAccountSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupOpenLocalPolicy(void* objectAttributes, std::uint32_t accessMask, void* policyHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectAttributes` | `void*` | `in` | `8/4B` | Pointer to `OBJECT_ATTRIBUTES` specifying the object name, root directory handle, attributes (`OBJ_*`), and optional security descriptor. |
| 1 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 2 | `policyHandle` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving policy handle on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupOpenLocalPolicy(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupSids`

**Kind:** `Function` | **Ordinal:** `1173` | **RVA:** `0x25830` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsalookupsids)

[ LsaLookupSids is available for use in the operating systems specified in the Requirements section.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!LsapLookupSids`
- **Callers (24 across corpus):** `activeds!ConvertACLToVariant`, `cloudexperiencehostbroker!sub_18003B14C`, `easwrt!sub_180017E8C`, `ntmarta!CMemberCheck::GetSidTypeMultiple`, `ntshrui!CSidResolver::_LookupSids`, `objsel!sub_18000802C`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupSids(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* names)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. This handle must have the POLICY_LOOKUP_NAMES access right. For more information, see Opening a Policy Object Handle . |
| 1 | `count` | `std::uint32_t` | `in` | `4/4B` | Specifies the number of SIDs in the Sids array. This is also the number of entries returned in the Names array. This value must be less than or equal to 20480. |
| 2 | `sids` | `void*` | `in` | `8/4B` | Pointer to an array of SID pointers to look up. The SIDs can be well-known SIDs, user, group, or local group account SIDs, or domain SIDs. |
| 3 | `referencedDomains` | `void*` | `out` | `8/4B` | Receives a pointer to a pointer to a LSA_REFERENCED_DOMAIN_LIST structure. The Domains member of this structure is an array that contains an entry for each domain in which a SID was found. |
| 4 | `names` | `void*` | `out` | `8/4B` | Receives a pointer to an array of LSA_TRANSLATED_NAME structures. Each entry in the Names array contains the name information for the corresponding entry in the Sids array. |

- **Returns:** If the function succeeds, the return value is one of the following NTSTATUS values.
- **Possible Error / Status Codes:** `STATUS_SOME_NOT_MAPPED`, `STATUS_SUCCESS`, `STATUS_NONE_MAPPED`, `STATUS_TOO_MANY_SIDS`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupSids(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupSids2`

**Kind:** `Function` | **Ordinal:** `1174` | **RVA:** `0x58B00` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsalookupsids2)

The LsaLookupSids2 function looks up the names that correspond to an array of security identifiers (SIDs) and supports Internet provider identities. If LsaLookupSids2 cannot find a name that corresponds to a SID, the function returns the SID in character form. You should use this function instead of the LsaLookupSids function.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `LookupOptions & 0xC0000000`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!LsaICLookupSids`, `kernelbase!LocalAlloc`, `ntdll!memset`, `ntdll!memmove`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupSids2(void* policyHandle, std::uint32_t lookupOptions, std::uint32_t count, void* sids, void* referencedDomains, void* names)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. This handle must have the POLICY_LOOKUP_NAMES access right. For more information, see Opening a Policy Object Handle . |
| 1 | `lookupOptions` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the lookup behavior. |
| 2 | `count` | `std::uint32_t` | `in` | `4/4B` | Specifies the number of SIDs in the Sids array. This is also the number of entries returned in the Names array. This value must be less than or equal to 20480. |
| 3 | `sids` | `void*` | `in` | `8/4B` | Pointer to an array of SID pointers to look up. The SIDs can be well-known SIDs, user, group, or local group account SIDs, or domain SIDs. |
| 4 | `referencedDomains` | `void*` | `out` | `8/4B` | Receives a pointer to a pointer to a LSA_REFERENCED_DOMAIN_LIST structure. The Domains member of this structure is an array that contains an entry for each domain in which a SID was found. |
| 5 | `names` | `void*` | `out` | `8/4B` | Receives a pointer to an array of LSA_TRANSLATED_NAME structures. Each entry in the Names array contains the name information for the corresponding entry in the Sids array. |

- **Returns:** If the function succeeds, the return value is one of the following NTSTATUS values.
- **Possible Error / Status Codes:** `STATUS_SOME_NOT_MAPPED`, `STATUS_SUCCESS`, `STATUS_NONE_MAPPED`, `STATUS_TOO_MANY_SIDS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_NOT_SUPPORTED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupSids2(nullptr, 0U, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupTranslateNames`

**Kind:** `Function` | **Ordinal:** `1175` | **RVA:** `0x17140` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Translate Names`; delegates to `sechost!LsaInternalClientLookupNames`; invoked by `sechost!SddlpGetRootDomainSid`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsaInternalClientLookupNames`
- **Callers (1 across corpus):** `sechost!SddlpGetRootDomainSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupTranslateNames(void* policyHandle, std::uint32_t flags, std::uint32_t count, const void* names, void** referencedDomains, void** sids)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `count` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of count. |
| 3 | `names` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying names input data. |
| 4 | `referencedDomains` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned referenced domains. |
| 5 | `sids` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned sids. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
void* referencedDomainsOut = nullptr;
void* sidsOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupTranslateNames(nullptr, 0U, 0U, nullptr, &referencedDomainsOut, &sidsOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupTranslateSids`

**Kind:** `Function` | **Ordinal:** `1176` | **RVA:** `0x17740` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup Translate Sids`; delegates to `sechost!LsaInternalClientLookupSids`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`, `ntdll!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `ubpm!UbpmUtilsGetAccountNamesFromSid`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsaInternalClientLookupSids`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`, `ntdll!memset`, `ntdll!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `ubpm!UbpmUtilsGetAccountNamesFromSid`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupTranslateSids(void* policyHandle, std::uint32_t count, void** sids, void** referencedDomains, void** names)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `count` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of count. |
| 2 | `sids` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned sids. |
| 3 | `referencedDomains` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned referenced domains. |
| 4 | `names` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned names. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* sidsOut = nullptr;
void* referencedDomainsOut = nullptr;
void* namesOut = nullptr;
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupTranslateSids(nullptr, 0U, &sidsOut, &referencedDomainsOut, &namesOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaLookupUserAccountType`

**Kind:** `Function` | **Ordinal:** `1177` | **RVA:** `0x22F60` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Lookup User Account Type`; delegates to `sechost!_GetUserSid`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`; invoked by `appresolver!sub_18007A8FC`, `assignedaccessmanager!sub_18004D888`, `assignedaccessmanagersvc!sub_18006F318`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!_GetUserSid`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`
- **Callers (114 across corpus):** `appresolver!sub_18007A8FC`, `assignedaccessmanager!sub_18004D888`, `assignedaccessmanagersvc!sub_18006F318`, `bdesvc!FveBackupMonitor::GetCountOfAdminsByAcctType`, `bdesvc!FveBackupMonitor::IsMSAOrLocalAdminByToken`, `biocredprov!NgcUtils::GetUserAccountType`
- **Signature:** `std::int32_t CBNT_WINAPI LsaLookupUserAccountType(void* arg1, std::uint32_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg2 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t arg2Val{};
const auto res = CbNt::Layers::SecHost::InvokeLsaLookupUserAccountType(nullptr, &arg2Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaOpenPolicy`

**Kind:** `Function` | **Ordinal:** `1178` | **RVA:** `0x211B0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaopenpolicy)

The LsaOpenPolicy function opens a handle to the Policy object on a local or remote system. You must run the process "As Administrator" so that the call doesn't fail with ERROR_ACCESS_DENIED.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `sechost!LsapCreateNullTerminatedServerName`, `sechost!LsapFreePrivateHandle`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (195 across corpus):** `aboutsettingshandlers!sub_1800A7B0C`, `activeds!GetLsaPolicyHandle`, `assignedaccessmanagersvc!sub_18009EBA0`, `bdesvc!FveDomain::GetDomainInfo`, `biocredprov!NgcUtils::GetUserNameAndDomain`, `biocredprov!IsDomainJoined`
- **Signature:** `std::int32_t CBNT_WINAPI LsaOpenPolicy(void* systemName, void* objectAttributes, std::uint32_t desiredAccess, void* policyHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `systemName` | `void*` | `in` | `8/4B` | A pointer to an LSA_UNICODE_STRING structure that contains the name of the target system. The name can have the form " ComputerName " or "&#92;&#92; ComputerName ". If this parameter is NULL , the function opens the Policy object on the local system. |
| 1 | `objectAttributes` | `void*` | `in` | `8/4B` | A pointer to an LSA_OBJECT_ATTRIBUTES structure that specifies the connection attributes. The structure members are not used; initialize them to NULL or zero. |
| 2 | `desiredAccess` | `std::uint32_t` | `in` | `4/4B` | An ACCESS_MASK that specifies the requested access rights. The function fails if the DACL of the target system does not allow the caller the requested access. |
| 3 | `policyHandle` | `void*` | `inout` | `8/4B` | A pointer to an LSA_HANDLE variable that receives a handle to the Policy object. When you no longer need this handle, pass it to the LsaClose function to close it. |

- **Returns:** If the function succeeds, the function returns STATUS_SUCCESS. If the function fails, it returns an NTSTATUS code. For more information, see LSA Policy Function Return Values . You can use the LsaNtStatusToWinError function to convert the NTSTATUS code to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaOpenPolicy(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaOpenSecret`

**Kind:** `Function` | **Ordinal:** `1179` | **RVA:** `0x58FA0` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Open Secret`; delegates to `sechost!LsapCreatePrivateSecretHandleFromPrivateHandle`, `sechost!LsapClientEncryptRPCUnicodeStringAes`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`; invoked by `dpapisrv!CPreferredKeys::CPreferredKey::ReadGuidAndTimeFromLs`, `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpLsaOpenSecret`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapCreatePrivateSecretHandleFromPrivateHandle`, `sechost!LsapClientEncryptRPCUnicodeStringAes`, `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapFreePrivateHandle`, `sechost!LsapFreeAesCipherValue`
- **Callers (5 across corpus):** `dpapisrv!CPreferredKeys::CPreferredKey::ReadGuidAndTimeFromLs`, `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpLsaOpenSecret`, `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`
- **Signature:** `std::int32_t CBNT_WINAPI LsaOpenSecret(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void* secretHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy handle storage. |
| 1 | `secretName` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing secret name storage. |
| 2 | `desiredAccess` | `std::uint32_t` | `in` | `4/4B` | Bitmask of `ACCESS_MASK` rights requested for the operation. |
| 3 | `secretHandle` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving secret handle on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaOpenSecret(nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaQueryInformationPolicy`

**Kind:** `Function` | **Ordinal:** `1180` | **RVA:** `0x234E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaqueryinformationpolicy)

The LsaQueryInformationPolicy function retrieves information about a Policy object.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `kernelbase!LocalFree`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapNeutralizeNt4Emulation`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (107 across corpus):** `bdesvc!FveDomain::GetDomainInfo`, `biocredprov!IsDomainJoined`, `catsrv!GetAccountDomain`, `catsrvut!GetAccountDomain`, `certca!myGetTargetMachineDomainDnsName`, `cflapi!CflApi::HideTempUserAccountFromLogonUI`
- **Signature:** `std::int32_t CBNT_WINAPI LsaQueryInformationPolicy(void* policyHandle, std::uint32_t informationClass, void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The required access rights for this handle depend on the value of the InformationClass parameter. For more information, see Opening a Policy Object Handle . |
| 1 | `informationClass` | `std::uint32_t` | `in` | `4/4B` | Specifies one of the following values from the POLICY_INFORMATION_CLASS enumeration type. The value indicates the type of information to retrieve. |
| 2 | `buffer` | `void*` | `out` | `8/4B` | Pointer to a variable that receives a pointer to a structure containing the requested information. |

- **Returns:** If the LsaQueryInformationPolicy function succeeds, the return value is STATUS_SUCCESS.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaQueryInformationPolicy(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaQuerySecret`

**Kind:** `Function` | **Ordinal:** `1181` | **RVA:** `0x59130` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Query Secret`; delegates to `sechost!LsapRetrievePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsaQuerySecretAes`, `sechost!LsaQuerySecret_Old`; invoked by `dpapisrv!CPreferredKeys::CPreferredKey::ReadGuidAndTimeFromLs`, `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpManageMachineSecret`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapRetrievePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsaQuerySecretAes`, `sechost!LsaQuerySecret_Old`
- **Callers (5 across corpus):** `dpapisrv!CPreferredKeys::CPreferredKey::ReadGuidAndTimeFromLs`, `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`, `netjoin!NetpReadCurrentSecret`
- **Signature:** `std::int32_t CBNT_WINAPI LsaQuerySecret(void* secretHandle, void* currentValue, void* currentValueSetTime, void* oldValue, void* oldValueSetTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secretHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing secret handle storage. |
| 1 | `currentValue` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing current value storage. |
| 2 | `currentValueSetTime` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing current value set time storage. |
| 3 | `oldValue` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing old value storage. |
| 4 | `oldValueSetTime` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing old value set time storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaQuerySecret(nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaRemoveAccountRights`

**Kind:** `Function` | **Ordinal:** `1182` | **RVA:** `0x58340` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaremoveaccountrights)

The LsaRemoveAccountRights function removes one or more privileges from an account. You can specify the privileges to be removed, or you can set a flag to remove all privileges. When you remove all privileges, the function deletes the account. If you specify privileges not held by the account, the function ignores them.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`
- **Callers (8 across corpus):** `catsrv!RemoveAccountRights`, `catsrvut!RemoveAccountRights`, `policymanagerprecheck!sub_18001A474`, `scecli!ScepDcPromoRemoveTwoRights`, `scecli!ScepDcPromoRemoveUserRights`, `shacct!sub_180010210`
- **Signature:** `std::int32_t CBNT_WINAPI LsaRemoveAccountRights(void* policyHandle, void* accountSid, std::uint8_t allRights, void* userRights, std::uint32_t countOfRights)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_LOOKUP_NAMES access right. For more information, see Opening a Policy Object Handle . |
| 1 | `accountSid` | `void*` | `in` | `8/4B` | Pointer to the security identifier (SID) of the account from which the privileges are removed. |
| 2 | `allRights` | `std::uint8_t` | `in` | `1/1B` | If TRUE , the function removes all privileges and deletes the account. In this case, the function ignores the UserRights parameter. If FALSE , the function removes the privileges specified by the UserRights parameter. |
| 3 | `userRights` | `void*` | `in` | `8/4B` | Pointer to an array of LSA_UNICODE_STRING structures. Each structure contains the name of a privilege to be removed from the account. For a list of privilege names, see Privilege Constants . |
| 4 | `countOfRights` | `std::uint32_t` | `in` | `4/4B` | Specifies the number of elements in the UserRights array. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code, which can be one of the following values or one of the LSA Policy Function Return Values .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NO_SUCH_PRIVILEGE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaRemoveAccountRights(nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaRetrievePrivateData`

**Kind:** `Function` | **Ordinal:** `1183` | **RVA:** `0x59570` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsaretrieveprivatedata)

Do not use the LSA private data functions for generic data encryption and decryption. Instead, use the CryptProtectData and CryptUnprotectData functions. Only use the LSA private data functions when it is necessary to manipulate LSA secrets as documented in Secret Object Data Model

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapDuplicateSecretName`, `sechost!LsapCreateLspPrivateDataBindingHandle`, `sechost!LsapRetrievePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsaRetrievePrivateDataAes`, `sechost!LsaRetrievePrivateData_Old`
- **Callers (13 across corpus):** `catsrv!RetrievePrivateData`, `catsrvut!RetrievePrivateData`, `credprovs!ReadLSASecret`, `dpapisrv!QuerySystemCredentials`, `dpapisrv!ReadBackupKeyFromLsaSecret`, `joinproviderol!NetpJoinProviderOLCaptureSecret`
- **Signature:** `std::int32_t CBNT_WINAPI LsaRetrievePrivateData(void* policyHandle, void* keyName, void* privateData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_GET_PRIVATE_INFORMATION access right. For more information, see Opening a Policy Object Handle . |
| 1 | `keyName` | `void*` | `in` | `8/4B` | Pointer to an LSA_UNICODE_STRING structure that contains the name of the key under which the private data is stored. |
| 2 | `privateData` | `void*` | `out` | `8/4B` | Pointer to a variable that receives a pointer to an LSA_UNICODE_STRING structure that contains the private data. When you no longer need the information, pass the returned pointer to LsaFreeMemory . |

- **Returns:** If the function succeeds, the function returns STATUS_SUCCESS. If the function fails, it returns an NTSTATUS value, which can be the following value or one of the LSA Policy Function Return Values . You can use the LsaNtStatusToWinError function to convert the NTSTATUS value to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_OBJECT_NAME_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaRetrievePrivateData(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaSetInformationPolicy`

**Kind:** `Function` | **Ordinal:** `1184` | **RVA:** `0x58B10` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsasetinformationpolicy)

The LsaSetInformationPolicy function modifies information in a Policy object.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!I_RpcMapWin32Status`, `sechost!LsapNeutralizeNt4Emulation`
- **Callers (6 across corpus):** `joinproviderol!NetpJoinProvider3OLRequestPackagePartInstall`, `joinproviderol!NetpJoinProvider4OLRequestPackagePartInstall`, `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpSetLsaMachineAccountInfo`, `joinutil!NetpSetLsaPrimaryDomain`, `samcli!UaspLSASetServerRole`
- **Signature:** `std::int32_t CBNT_WINAPI LsaSetInformationPolicy(void* policyHandle, std::uint32_t informationClass, void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The required access rights for this handle depend on the value of the InformationClass parameter. For more information, see Opening a Policy Object Handle . |
| 1 | `informationClass` | `std::uint32_t` | `in` | `4/4B` | Specifies one of the following values from the POLICY_INFORMATION_CLASS enumeration type. The value indicates the type of information to set. |
| 2 | `buffer` | `void*` | `in` | `8/4B` | Pointer to a structure containing the information to set. The type of structure depends on the value of the InformationClass parameter. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code. For more information, see LSA Policy Function Return Values . You can use the LsaNtStatusToWinError function to convert the NTSTATUS code to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaSetInformationPolicy(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaSetSecret`

**Kind:** `Function` | **Ordinal:** `1185` | **RVA:** `0x59900` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Lsa Set Secret`; delegates to `sechost!LsapStorePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsapSetSecretAes`, `sechost!LsaSetSecret_Old`; invoked by `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapStorePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsapSetSecretAes`, `sechost!LsaSetSecret_Old`
- **Callers (3 across corpus):** `joinutil!NetpHandleJoinedStateInfo`, `joinutil!NetpManageMachineSecret`, `joinutil!NetpManageMachineSecret2`
- **Signature:** `std::int32_t CBNT_WINAPI LsaSetSecret(void* secretHandle, void* currentValue, void* oldValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secretHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing secret handle storage. |
| 1 | `currentValue` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing current value storage. |
| 2 | `oldValue` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing old value storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaSetSecret(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!LsaStorePrivateData`

**Kind:** `Function` | **Ordinal:** `1186` | **RVA:** `0x59B30` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ntsecapi/nf-ntsecapi-lsastoreprivatedata)

Do not use the LSA private data functions or generic data encryption and decryption. Instead, use the CryptProtectData and CryptUnprotectData functions. Only use the LSA private data functions when it is necessary to manipulate LSA secrets as documented in Secret Object Data Model

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!LsapDuplicateSecretName`, `sechost!LsapCreateLspPrivateDataBindingHandle`, `sechost!LsapStorePrivateData2`, `sechost!LsapFallBackIsAllowed`, `sechost!LsaStorePrivateDataAes`, `sechost!LsaStorePrivateData_Old`
- **Callers (13 across corpus):** `assignedaccessmanagersvc!sub_18009E9C0`, `assignedaccessmanagersvc!sub_18009EC5C`, `catsrv!StorePrivateData`, `catsrvut!StorePrivateData`, `dpapisrv!CPreferredKeys::CPreferredKey::CreateAndSave`, `dpapisrv!CreateSystemCredentials`
- **Signature:** `std::int32_t CBNT_WINAPI LsaStorePrivateData(void* policyHandle, void* keyName, void* privateData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyHandle` | `void*` | `in` | `8/4B` | A handle to a Policy object. The handle must have the POLICY_CREATE_SECRET access right if this is the first time data is being stored under the key specified by the KeyName parameter. For more information, see Opening a Policy Object Handle . |
| 1 | `keyName` | `void*` | `in` | `8/4B` | Pointer to an LSA_UNICODE_STRING structure containing the name of the key under which the private data is stored. |
| 2 | `privateData` | `void*` | `in` | `8/4B` | Pointer to an LSA_UNICODE_STRING structure containing the private data to store. The function encrypts this data before storing it. |

- **Returns:** If the function succeeds, the return value is STATUS_SUCCESS. If the function fails, the return value is an NTSTATUS code. For more information, see LSA Policy Function Return Values . You can use the LsaNtStatusToWinError function to convert the NTSTATUS code to a Windows error code.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeLsaStorePrivateData(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!NotifyServiceStatusChange`

**Kind:** `Function` | **Ordinal:** `1187` | **RVA:** `0x255F0` | **CC:** `stdcall` | **x86 stack:** `12B`

Delivers notification for service status change; delegates to `sechost!ScNotifyServiceStatusChange`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!ScNotifyServiceStatusChange`
- **Callers (55 across corpus):** `adhsvc!StartAddress`, `advapi32!NotifyServiceStatusChangeW`, `advapi32!NotifyServiceStatusChangeWStub`, `aepic!Windows::Compat::Inventory::RpcHelper::StartInventor`, `appxdeploymentclient!Common::ServiceWaitForNotifyStatus`, `appxdeploymentextensions.desktop!sub_1800BCFB4`
- **Signature:** `std::uint32_t CBNT_WINAPI NotifyServiceStatusChange(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service. |
| 1 | `dwNotifyMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying notify mask. |
| 2 | `pNotifyBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing notify buffer storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeNotifyServiceStatusChange(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!NotifyServiceStatusChangeA`

**Kind:** `Function` | **Ordinal:** `1188` | **RVA:** `0x25810` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-notifyservicestatuschangea)

Enables an application to receive notification when the specified service is created or deleted or when its status changes.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!ScNotifyServiceStatusChange`
- **Callers (5 across corpus):** `advapi32!NotifyServiceStatusChangeAStub`, `rasman!RasmanServiceMonitorThread`, `rasmans!ServiceChangeProc`, `rastapi!TapiServiceMonitorThread`, `ssdpapi!WaitForServiceStart`
- **Signature:** `std::uint32_t CBNT_WINAPI NotifyServiceStatusChangeA(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service or the service control manager. Handles to services are returned by the OpenService or CreateService function and must have the SERVICE_QUERY_STATUS access right. |
| 1 | `dwNotifyMask` | `std::uint32_t` | `in` | `4/4B` | The type of status changes that should be reported. This parameter can be one or more of the following values. |
| 2 | `pNotifyBuffer` | `void*` | `in` | `8/4B` | A pointer to a SERVICE_NOTIFY structure that contains notification information, such as a pointer to the callback function. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the service has been marked for deletion, the return value is ERROR_SERVICE_MARKED_FOR_DELETE and the handle to the service must be closed.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_SERVICE_NOTIFY_CLIENT_LAGGING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeNotifyServiceStatusChangeA(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!NotifyServiceStatusChangeW`

**Kind:** `Function` | **Ordinal:** `1189` | **RVA:** `0x255F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-notifyservicestatuschangew)

Enables an application to receive notification when the specified service is created or deleted or when its status changes.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!ScNotifyServiceStatusChange`
- **Callers (55 across corpus):** `adhsvc!StartAddress`, `advapi32!NotifyServiceStatusChangeW`, `advapi32!NotifyServiceStatusChangeWStub`, `aepic!Windows::Compat::Inventory::RpcHelper::StartInventor`, `appxdeploymentclient!Common::ServiceWaitForNotifyStatus`, `appxdeploymentextensions.desktop!sub_1800BCFB4`
- **Signature:** `std::uint32_t CBNT_WINAPI NotifyServiceStatusChangeW(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service or the service control manager. Handles to services are returned by the OpenService or CreateService function and must have the SERVICE_QUERY_STATUS access right. |
| 1 | `dwNotifyMask` | `std::uint32_t` | `in` | `4/4B` | The type of status changes that should be reported. This parameter can be one or more of the following values. |
| 2 | `pNotifyBuffer` | `void*` | `in` | `8/4B` | A pointer to a SERVICE_NOTIFY structure that contains notification information, such as a pointer to the callback function. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the service has been marked for deletion, the return value is ERROR_SERVICE_MARKED_FOR_DELETE and the handle to the service must be closed.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_SERVICE_NOTIFY_CLIENT_LAGGING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeNotifyServiceStatusChangeW(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenSCManagerA`

**Kind:** `Function` | **Ordinal:** `1190` | **RVA:** `0x147A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-openscmanagera)

Establishes a connection to the service control manager on the specified computer and opens the specified service control manager database.

- **Internal Behavior / Modes:** Converts narrow/ANSI string input to UTF-16 `UNICODE_STRING` before delegating to the wide implementation; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!OpenSCManagerW`, `kernelbase!GetLastError`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalAlloc`, `ntdll!RtlInitAnsiString`, `ntdll!RtlAnsiStringToUnicodeString`, `kernelbase!LocalFree`, `sechost!ScConvertToUnicode`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (42 across corpus):** `advapi32!OpenSCManagerAStub`, `d3d9!GPMHelper::GetServiceInfo`, `doclient!SetDoSvcStartType`, `domiprov!SetDoSvcStartType`, `dxgi!GPMHelper::GetServiceInfo`, `msdtcprx!sub_18000B52C`
- **Signature:** `SC_HANDLE CBNT_WINAPI OpenSCManagerA(const char* machineName, const char* databaseName, std::uint32_t dwDesiredAccess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineName` | `const char*` | `in, opt` | `8/4B` | The name of the target computer. If the pointer is NULL or points to an empty string, the function connects to the service control manager on the local computer. |
| 1 | `databaseName` | `const char*` | `in, opt` | `8/4B` | The name of the service control manager database. This parameter should be set to SERVICES_ACTIVE_DATABASE. If it is NULL, the SERVICES_ACTIVE_DATABASE database is opened by default. |
| 2 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service control manager. For a list of access rights, see Service Security and Access Rights . |

- **Returns:** If the function succeeds, the return value is a handle to the specified service control manager database.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenSCManagerA("", "", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenSCManagerW`

**Kind:** `Function` | **Ordinal:** `1191` | **RVA:** `0x15270` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-openscmanagerw)

Establishes a connection to the service control manager on the specified computer and opens the specified service control manager database.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `WaitForSingleObject`.
- **Synchronization / Locks:** `WaitForSingleObject`, `Event / Wait`
- **Direct Callees:** `kernelbase!OpenEventW`, `kernelbase!GetLastError`, `sechost!ScClientBindToLocalMachineUsingAlpc`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `kernelbase!WaitForSingleObject`, `kernelbase!CloseHandle`, `rpcrt4!RpcBindingFree`, `ntdll!RtlSetLastWin32Error`, `sechost!ScCreateStartEventSD`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (666 across corpus):** `acgenral!AicpStartAIS`, `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `activationmanager!AicpStartAIS`, `activationmanager!IsSystemShuttingDown`, `adhsvc!StartAddress`, `adsnt!sub_18003456C`
- **Signature:** `SC_HANDLE CBNT_WINAPI OpenSCManagerW(const wchar_t* machineName, const wchar_t* databaseName, std::uint32_t dwDesiredAccess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the target computer. If the pointer is NULL or points to an empty string, the function connects to the service control manager on the local computer. |
| 1 | `databaseName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the service control manager database. This parameter should be set to SERVICES_ACTIVE_DATABASE. If it is NULL, the SERVICES_ACTIVE_DATABASE database is opened by default. |
| 2 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service control manager. For a list of access rights, see Service Security and Access Rights . |

- **Returns:** If the function succeeds, the return value is a handle to the specified service control manager database.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `ERROR_PATH_NOT_FOUND`, `WAIT_ABANDONED`, `WAIT_OBJECT_0`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenSCManagerW(L"", L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenServiceA`

**Kind:** `Function` | **Ordinal:** `1192` | **RVA:** `0x25010` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-openservicea)

Opens an existing service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (31 across corpus):** `advapi32!OpenServiceAStub`, `d3d9!GPMHelper::GetServiceInfo`, `doclient!SetDoSvcStartType`, `domiprov!SetDoSvcStartType`, `dxgi!GPMHelper::GetServiceInfo`, `mprddm!sub_180085BB0`
- **Signature:** `SC_HANDLE CBNT_WINAPI OpenServiceA(SC_HANDLE hSCManager, const char* serviceName, std::uint32_t dwDesiredAccess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database. The OpenSCManager function returns this handle. For more information, see Service Security and Access Rights . |
| 1 | `serviceName` | `const char*` | `in` | `8/4B` | The name of the service to be opened. This is the name specified by the lpServiceName parameter of the CreateService function when the service object was created, not the service display name that is shown by user interface applications to identify the... |
| 2 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service. For a list of access rights, see Service Security and Access Rights . |

- **Returns:** If the function succeeds, the return value is a handle to the service. If the function fails, the return value is NULL.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_NAME`, `ERROR_SERVICE_DOES_NOT_EXIST`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenServiceA(nullptr, "", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenServiceW`

**Kind:** `Function` | **Ordinal:** `1193` | **RVA:** `0x1DAE0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-openservicew)

Opens an existing service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (659 across corpus):** `acgenral!AicpStartAIS`, `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `acgenral!NS_DeleteFileToStopDriverAndDelete::StopDependentSer`, `activationmanager!AicpStartAIS`, `adhsvc!StartAddress`, `adsnt!sub_180034A38`
- **Signature:** `SC_HANDLE CBNT_WINAPI OpenServiceW(SC_HANDLE hSCManager, const wchar_t* serviceName, std::uint32_t dwDesiredAccess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSCManager` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager database. The OpenSCManager function returns this handle. For more information, see Service Security and Access Rights . |
| 1 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | The name of the service to be opened. This is the name specified by the lpServiceName parameter of the CreateService function when the service object was created, not the service display name that is shown by user interface applications to identify the... |
| 2 | `dwDesiredAccess` | `std::uint32_t` | `in` | `4/4B` | The access to the service. For a list of access rights, see Service Security and Access Rights . |

- **Returns:** If the function succeeds, the return value is a handle to the service. If the function fails, the return value is NULL.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_NAME`, `ERROR_SERVICE_DOES_NOT_EXIST`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenServiceW(nullptr, L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenTraceFromBufferStream`

**Kind:** `Function` | **Ordinal:** `1194` | **RVA:** `0x52800` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to trace from buffer stream; delegates to `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfoFromOptions`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_OpenTraceFromBufferStreamData_B848 & 0x10`, `g_OpenTraceFromBufferStreamData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<...>`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfoFromOptions`, `sechost!operator new[]`, `sechost!ETWP_BUFFER_QUEUE::ETWP_BUFFER_QUEUE`, `sechost!EtwpFreeTraceHandle`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint64_t CBNT_WINAPI OpenTraceFromBufferStream(const void* options, void* bufferCompletionCallback, void* bufferCompletionContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `options` | `const void*` | `in` | `8/4B` | Bitmask or mode selector (`const void*`) controlling options behavior. |
| 1 | `bufferCompletionCallback` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer completion callback storage. |
| 2 | `bufferCompletionContext` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing buffer completion context storage. |

- **Returns:** `std::uint64_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenTraceFromBufferStream(nullptr, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenTraceFromFile`

**Kind:** `Function` | **Ordinal:** `1195` | **RVA:** `0x529C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to trace from file; delegates to `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfoFromOptions`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_OpenTraceFromFileData_B848 & 0x10`, `g_OpenTraceFromFileData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...> >`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfoFromOptions`, `sechost!EtwpProcessLogHeader`, `sechost!EtwpFreeTraceHandle`, `ntdll!RtlSetLastWin32Error`, `sechost!tlx::_UndoSolo<<lambda_d53932aae30f7cb765f4e94fffd7f63f>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint64_t CBNT_WINAPI OpenTraceFromFile(const wchar_t* logFileName, const void* options, void* logFileHeader)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `logFileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying log file name. |
| 1 | `options` | `const void*` | `in` | `8/4B` | Bitmask or mode selector (`const void*`) controlling options behavior. |
| 2 | `logFileHeader` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing log file header storage. |

- **Returns:** `std::uint64_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenTraceFromFile(L"", nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenTraceFromRealTimeLogger`

**Kind:** `Function` | **Ordinal:** `1196` | **RVA:** `0x52BC0` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `sechost.dll` around `sechost!OpenTraceFromRealTimeLoggerWithAllocationOptions` (opens a handle or reference to trace from real time logger with allocation options; delegates to `sechost!_alloca_probe`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpQueryRealTimeTraceProperties`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`).

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!OpenTraceFromRealTimeLoggerWithAllocationOptions`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint64_t CBNT_WINAPI OpenTraceFromRealTimeLogger(const wchar_t* loggerName, const void* options, void* logFileHeader)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `loggerName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying logger name. |
| 1 | `options` | `const void*` | `in` | `8/4B` | Bitmask or mode selector (`const void*`) controlling options behavior. |
| 2 | `logFileHeader` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing log file header storage. |

- **Returns:** Returns `std::uint64_t`.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenTraceFromRealTimeLogger(L"", nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenTraceFromRealTimeLoggerWithAllocationOptions`

**Kind:** `Function` | **Ordinal:** `1197` | **RVA:** `0x52BE0` | **CC:** `stdcall` | **x86 stack:** `20B`

Opens a handle or reference to trace from real time logger with allocation options; delegates to `sechost!_alloca_probe`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpQueryRealTimeTraceProperties`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_OpenTraceFromRealTimeLoggerWData_B848 & 0x10`, `g_OpenTraceFromRealTimeLoggerWData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...>,_tlgWrappe`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpQueryRealTimeTraceProperties`, `sechost!EtwpQueryMaximumProcessors`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfoFromOptions`, `sechost!EtwpGenerateLogHeaderForRealtime`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `sechost!OpenTraceFromRealTimeLogger`
- **Signature:** `std::uint64_t CBNT_WINAPI OpenTraceFromRealTimeLoggerWithAllocationOptions(const wchar_t* loggerName, const void* options, std::uintptr_t allocationSize, HANDLE memoryPartitionHandle, void* logFileHeader)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `loggerName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying logger name. |
| 1 | `options` | `const void*` | `in` | `8/4B` | Bitmask or mode selector (`const void*`) controlling options behavior. |
| 2 | `allocationSize` | `std::uintptr_t` | `in` | `8/4B` | Count or size value (`std::uintptr_t`) specifying the extent of allocation size. |
| 3 | `memoryPartitionHandle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target memory partition handle. |
| 4 | `logFileHeader` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing log file header storage. |

- **Returns:** `std::uint64_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(L"", nullptr, 0ULL, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!OpenTraceW`

**Kind:** `Function` | **Ordinal:** `1198` | **RVA:** `0x24880` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-opentracea)

The OpenTrace function opens an ETW trace processing handle for consuming events from an ETW real-time trace session or an ETW log file.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_OpenTraceWData_B848 & 0x10`, `g_OpenTraceWData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<...>`, `sechost!<lambda_db02232a6d3420840c8be9f15f7be5c5>::<lambda_db022`, `sechost!tlx::make_undo<<lambda_db02232a6d3420840c8be9f15f7be5c5>`, `sechost!EtwpQueryRealTimeTraceProperties`, `sechost!EtwpQueryMaximumProcessors`, `sechost!EtwpAllocateTraceHandle`, `sechost!EtwpCopyLogfileInfo`, `sechost!EtwpGenerateLogHeaderForRealtime`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (58 across corpus):** `advapi32!OpenTraceA`, `advapi32!OpenTraceW`, `advapi32!OpenTraceWStub`, `appfootprint!FileTracerStart`, `appfootprint!RegistryTracerStart`, `appfootprint!TraceProcesses`
- **Signature:** `std::uint64_t CBNT_WINAPI OpenTraceW(void* logfile)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `logfile` | `void*` | `inout` | `8/4B` | Pointer to an EVENT_TRACE_LOGFILE structure. The structure specifies the source from which to consume events (from an ETW log file or a real-time ETW session) and specifies the callbacks the consumer wants to use to receive the events. |

- **Returns:** If the function succeeds, it returns the trace processing handle. The handle should be closed using CloseTrace.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_BAD_PATHNAME`, `ERROR_ACCESS_DENIED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeOpenTraceW(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ProcessTrace`

**Kind:** `Function` | **Ordinal:** `1199` | **RVA:** `0x22000` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-processtrace)

The ProcessTrace function delivers events from one or more ETW trace processing sessions to the consumer.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_ProcessTraceData_B848 & 0x10`, `g_ProcessTraceData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `sechost!TraceLoggingActivity<...>::TraceLoggingActivity<...>`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...> >`, `sechost!<lambda_d3d5d1af523ed0e48087af762421aa57>::<lambda_d3d5d`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `sechost!tlx::_UndoSolo<<lambda_d3d5d1af523ed0e48087af762421aa57>`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`, `sechost!operator new`, `ntdll!RtlAcquireSRWLockExclusive`, `sechost!EtwpLookupTracelogContextLocked`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtCreateEvent`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`
- **Callers (54 across corpus):** `advapi32!ProcessTraceStub`, `appfootprint!FileTracerThreadProc`, `appfootprint!RegistryTracerThreadProc`, `appfootprint!ThreadProc`, `appinfo!StartAddress`, `assignedaccessmanagersvc!sub_1800926D8`
- **Signature:** `std::uint32_t CBNT_WINAPI ProcessTrace(void* handleArray, std::uint32_t handleCount, void* startTime, void* endTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handleArray` | `void*` | `in` | `8/4B` | Pointer to an array of trace processing session handles obtained from earlier calls to the OpenTrace function. |
| 1 | `handleCount` | `std::uint32_t` | `in` | `4/4B` | Number of elements in _HandleArray_. |
| 2 | `startTime` | `void*` | `in, opt` | `8/4B` | Pointer to an optional FILETIME structure that specifies the beginning time period for which you want to receive events. The function does not deliver events with timestamps prior to _StartTime_. |
| 3 | `endTime` | `void*` | `in, opt` | `8/4B` | Pointer to an optional FILETIME structure that specifies the ending time period for which you want to receive events. The function does not deliver events with timestamps after _EndTime_. Windows Server 2003: This value is ignored for real-time event delivery. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_TIME`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_CANCELLED`, `ERROR_WMI_INSTANCE_NOT_FOUND`, `ERROR_ALREADY_EXISTS`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeProcessTrace(nullptr, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ProcessTraceAddBufferToBufferStream`

**Kind:** `Function` | **Ordinal:** `1200` | **RVA:** `0x52EE0` | **CC:** `stdcall` | **x86 stack:** `16B`

Processes trace add buffer to buffer stream; delegates to `sechost!EtwpLookupTracelogContext`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `ntdll!RtlWakeConditionVariable`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `sechost!EtwpLookupTracelogContext`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `ntdll!RtlWakeConditionVariable`, `sechost!utl::vector<_WMI_BUFFER_HEADER const * __ptr64,utl::allo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAlertThreadByThreadId`
- **Signature:** `std::uint32_t CBNT_WINAPI ProcessTraceAddBufferToBufferStream(std::uint64_t traceHandle, const void* buffer, std::uint32_t bufferSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceHandle` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying trace handle. |
| 1 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 2 | `bufferSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer size. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeProcessTraceAddBufferToBufferStream(0ULL, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ProcessTraceBufferDecrementReference`

**Kind:** `Function` | **Ordinal:** `1201` | **RVA:** `0x53010` | **CC:** `stdcall` | **x86 stack:** `4B`

Processes trace buffer decrement reference; delegates to `ntdll!RtlAcquireSRWLockExclusive`, `sechost!utl::_HashTable<ETW_BUFFER_HEADER const * __ptr64,utl::p`, `ntdll!RtlReleaseSRWLockExclusive`, `sechost!EtwpLookupTracelogContext`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `Event / Wait`, `Interlocked Atomic`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAcquireSRWLockExclusive`, `sechost!utl::_HashTable<ETW_BUFFER_HEADER const * __ptr64,utl::p`, `ntdll!RtlReleaseSRWLockExclusive`, `sechost!EtwpLookupTracelogContext`, `sechost!EtwpFreeBuffer`, `kernelbase!SetEvent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtSetEvent`
- **Signature:** `std::uint32_t CBNT_WINAPI ProcessTraceBufferDecrementReference(const void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeProcessTraceBufferDecrementReference(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ProcessTraceBufferIncrementReference`

**Kind:** `Function` | **Ordinal:** `1202` | **RVA:** `0x53120` | **CC:** `stdcall` | **x86 stack:** `12B`

Processes trace buffer increment reference; delegates to `ntdll!RtlAcquireSRWLockExclusive`, `sechost!utl::_HashTable<ETW_BUFFER_HEADER const * __ptr64,utl::p`, `ntdll!RtlReleaseSRWLockExclusive`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAcquireSRWLockExclusive`, `sechost!utl::_HashTable<ETW_BUFFER_HEADER const * __ptr64,utl::p`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Signature:** `std::uint32_t CBNT_WINAPI ProcessTraceBufferIncrementReference(std::uint64_t traceHandle, const void* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceHandle` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying trace handle. |
| 1 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeProcessTraceBufferIncrementReference(0ULL, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryAllTracesA`

**Kind:** `Function` | **Ordinal:** `1203` | **RVA:** `0x54BE0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-queryalltracesa)

The QueryAllTraces function retrieves the properties and statistics for all event tracing sessions for which the caller has permissions to query.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_QueryAllTracesAData_B848 & 0x10`, `g_QueryAllTracesAData_B850 & 0x10`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!EtwpQueryAllTraces`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`
- **Callers (1 across corpus):** `advapi32!QueryAllTracesA`
- **Signature:** `std::uint32_t CBNT_WINAPI QueryAllTracesA(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `propertyArray` | `void*` | `out` | `8/4B` | An array of pointers to EVENT_TRACE_PROPERTIES structures that receive session properties and statistics for the event tracing sessions. |
| 1 | `propertyArrayCount` | `std::uint32_t` | `in` | `4/4B` | Number of structures in the _PropertyArray_ array. This value must be less than or equal to 64, the maximum number of event tracing sessions that ETW supports. |
| 2 | `loggerCount` | `std::uint32_t*` | `out` | `8/4B` | Receives the number of traces for which data is returned. This may differ from the actual number of running event tracing sessions running if the caller does not have permissions to query all sessions. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_OUTOFMEMORY`
```cpp
std::uint32_t loggerCountVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryAllTracesA(nullptr, 0U, &loggerCountVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryAllTracesW`

**Kind:** `Function` | **Ordinal:** `1204` | **RVA:** `0x128A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-queryalltracesa)

The QueryAllTraces function retrieves the properties and statistics for all event tracing sessions for which the caller has permissions to query.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_QueryAllTracesWData_B848 & 0x10`, `g_QueryAllTracesWData_B850 & 0x10`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `sechost!EtwpCacheMaxLogger`, `sechost!ControlTraceW`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
- **Callers (9 across corpus):** `advapi32!QueryAllTracesWStub`, `diagtrack!Microsoft::Diagnostics::Utils::Os::GetAllEtwTraceSes`, `lpasvc!LPA::EnterpriseEsimDownloadLogger::StopOrphanedLogSe`, `mdmdiagnostics!sub_18011DAFC`, `pla!TraceSessionCollection::GetDataCollectorSets`, `tellib!Microsoft::Diagnostics::Utils::Os::GetAllEtwTraceSes`
- **Signature:** `std::uint32_t CBNT_WINAPI QueryAllTracesW(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `propertyArray` | `void*` | `out` | `8/4B` | An array of pointers to EVENT_TRACE_PROPERTIES structures that receive session properties and statistics for the event tracing sessions. |
| 1 | `propertyArrayCount` | `std::uint32_t` | `in` | `4/4B` | Number of structures in the _PropertyArray_ array. This value must be less than or equal to 64, the maximum number of event tracing sessions that ETW supports. |
| 2 | `loggerCount` | `std::uint32_t*` | `out` | `8/4B` | Receives the number of traces for which data is returned. This may differ from the actual number of running event tracing sessions running if the caller does not have permissions to query all sessions. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_OUTOFMEMORY`, `ERROR_BAD_LENGTH`, `ERROR_BAD_PATHNAME`, `ERROR_ACCESS_DENIED`, `ERROR_WMI_INSTANCE_NOT_FOUND`, `ERROR_ACTIVE_CONNECTIONS`, `STATUS_NAME_TOO_LONG`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`
```cpp
std::uint32_t loggerCountVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryAllTracesW(nullptr, 0U, &loggerCountVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryLocalUserServiceName`

**Kind:** `Function` | **Ordinal:** `1205` | **RVA:** `0x4A560` | **CC:** `stdcall` | **x86 stack:** `12B`

Queries local user service name; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `kernel32!GetCurrentThread`, `kernelbase!OpenThreadToken`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `kernel32!GetCurrentThread`, `kernelbase!OpenThreadToken`, `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetTokenInformation`, `kernelbase!LocalAlloc`, `sechost!ConvertSidToStringSidW`, `sechost!RQueryUserServiceName`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (2 across corpus):** `advapi32!QueryLocalUserServiceName`, `userdataplatformhelperutil!GenerateUserModeServiceName`
- **Signature:** `std::uint32_t CBNT_WINAPI QueryLocalUserServiceName(std::uintptr_t arg1, char* arg2, std::uint32_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for arg2. |
| 2 | `arg3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg3 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `ERROR_CANT_OPEN_ANONYMOUS`, `ERROR_NO_TOKEN`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
char arg2Buf[64]{};
std::uint32_t arg3Val{};
const auto res = CbNt::Layers::SecHost::InvokeQueryLocalUserServiceName(0ULL, arg2Buf, &arg3Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryServiceConfig2A`

**Kind:** `Function` | **Ordinal:** `1206` | **RVA:** `0x4A8A0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfig2a)

Retrieves the optional configuration parameters of the specified service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!ScQueryServiceConfigEx`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!ScConvertOffsets64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `advapi32!QueryServiceConfig2AStub`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceConfig2A(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function and must have the SERVICE_QUERY_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The configuration information to be queried. This parameter can be one of the following values. |
| 2 | `buffer` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to the buffer that receives the service configuration information. The format of this data depends on the value of the dwInfoLevel parameter. |
| 3 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the structure pointed to by the lpBuffer parameter, in bytes. |
| 4 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes required to store the configuration information, if the function fails with ERROR_INSUFFICIENT_BUFFER . |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceConfig2A(nullptr, 0U, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceConfig2W`

**Kind:** `Function` | **Ordinal:** `1207` | **RVA:** `0x18A60` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfig2w)

Retrieves the optional configuration parameters of the specified service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!ScConvertOffsets64`, `ntdll!RtlSetLastWin32Error`, `sechost!ScQueryServiceConfigEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (19 across corpus):** `advapi32!QueryServiceConfig2WStub`, `bfe!BfeFwTriggerBuildDb`, `bfe!BfeFwTriggerChangeServiceStartTypeToAuto`, `d3d12core!CD3DShaderCacheInstaller::RegisterServiceDriverUpdat`, `d3d12core!CD3DShaderCacheInstaller::UnregisterServiceDriverUpd`, `drvstore!SystemContextQueryServiceConfig2`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceConfig2W(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function and must have the SERVICE_QUERY_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | The configuration information to be queried. This parameter can be one of the following values. |
| 2 | `buffer` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to the buffer that receives the service configuration information. The format of this data depends on the value of the dwInfoLevel parameter. |
| 3 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the structure pointed to by the lpBuffer parameter, in bytes. |
| 4 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes required to store the configuration information, if the function fails with ERROR_INSUFFICIENT_BUFFER . |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_DATA`, `ERROR_INVALID_LEVEL`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceConfig2W(nullptr, 0U, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceConfigA`

**Kind:** `Function` | **Ordinal:** `1208` | **RVA:** `0x4AD30` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfiga)

Retrieves the configuration parameters of the specified service. Optional configuration parameters are available using the QueryServiceConfig2 function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `sechost!RQueryServiceConfigA`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (9 across corpus):** `advapi32!QueryServiceConfigAStub`, `d3d9!GPMHelper::GetServiceInfo`, `doclient!_GetServiceStartType`, `domiprov!_GetServiceStartType`, `dxgi!GPMHelper::GetServiceInfo`, `msdtcprx!sub_1800179E0`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceConfigA(SC_HANDLE hService, void* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the SERVICE_QUERY_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `serviceConfig` | `void*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the service configuration information. The format of the data is a QUERY_SERVICE_CONFIG structure. |
| 2 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpServiceConfig parameter, in bytes. |
| 3 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to store all the configuration information, if the function fails with ERROR_INSUFFICIENT_BUFFER. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceConfigA(nullptr, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceConfigW`

**Kind:** `Function` | **Ordinal:** `1209` | **RVA:** `0x1D220` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfigw)

Retrieves the configuration parameters of the specified service. Optional configuration parameters are available using the QueryServiceConfig2 function.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`, `sechost!RQueryServiceConfigW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (148 across corpus):** `adsnt!sub_180033710`, `adsnt!sub_18003395C`, `advapi32!QueryServiceConfigWStub`, `applockercsp!<lambda_168cf6d1732a4b23530331db16819cda>::operator(`, `applockercsp!<lambda_86c13f4b8c032109a08ebb4c9813353d>::operator(`, `appsruprov!sub_180008C84`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceConfigW(SC_HANDLE hService, void* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the SERVICE_QUERY_CONFIG access right. For more information, see Service Security and Access Rights . |
| 1 | `serviceConfig` | `void*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the service configuration information. The format of the data is a QUERY_SERVICE_CONFIG structure. |
| 2 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpServiceConfig parameter, in bytes. |
| 3 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to store all the configuration information, if the function fails with ERROR_INSUFFICIENT_BUFFER. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceConfigW(nullptr, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceDynamicInformation`

**Kind:** `Function` | **Ordinal:** `1210` | **RVA:** `0x4B6B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryservicedynamicinformation)

Retrieves dynamic information related to the current service start.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `kernelbase!LocalAlloc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `advapi32!QueryServiceDynamicInformationStub`, `xboxgipsvc!sub_1800070DC`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceDynamicInformation(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t dwInfoLevel, void* ppDynamicInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServiceStatus` | `SERVICE_STATUS_HANDLE` | `in` | `4/4B` | A service status handle provided by RegisterServiceCtrlHandlerEx |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | Indicates the information level. |
| 2 | `ppDynamicInfo` | `void*` | `in` | `8/4B` | A dynamic information buffer. If this parameter is valid, the callback function must free the buffer after use with the LocalFree function. |

- **Returns:** If the function succeeds, the return value is TRUE. If the function fails, the return value is FALSE. When this happens the GetLastError function should be called to retrieve the error code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceDynamicInformation(SERVICE_STATUS_HANDLE{}, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceObjectSecurity`

**Kind:** `Function` | **Ordinal:** `1211` | **RVA:** `0x4AE50` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceobjectsecurity)

The QueryServiceObjectSecurity function retrieves a copy of the security descriptor associated with a service object. You can also use the GetNamedSecurityInfo function to retrieve a security descriptor.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`, `kernelbase!IsValidSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `advapi32!QueryServiceObjectSecurityStub`, `ntmarta!CServiceContext::GetServiceRights`, `ntmarta!ReadServiceRights`, `scecli!ScepQueryAndAddService`, `scesrv!ScepQueryAndAddService`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceObjectSecurity(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service control manager or the service. Handles to the service control manager are returned by the OpenSCManager function, and handles to a service are returned by either the OpenService or CreateService function. |
| 1 | `dwSecurityInformation` | `std::uint32_t` | `in` | `4/4B` | A set of bit flags that indicate the type of security information to retrieve. This parameter can be a combination of the SECURITY_INFORMATION bit flags, with the exception that this function does not support the LABEL_SECURITY_INFORMATION value. |
| 2 | `securityDescriptor` | `void*` | `out, opt` | `8/4B` | A pointer to a buffer that receives a copy of the security descriptor of the specified service object. |
| 3 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpSecurityDescriptor parameter, in bytes. The largest size allowed is 8 kilobytes. |
| 4 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to return the requested security descriptor information, if the function fails. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SECURITY_DESCR`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceObjectSecurity(nullptr, 0U, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceStatus`

**Kind:** `Function` | **Ordinal:** `1212` | **RVA:** `0x202D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryservicestatus)

Retrieves the current status of the specified service. This function has been superseded by the QueryServiceStatusEx function. QueryServiceStatusEx returns the same information QueryServiceStatus returns, with the addition of the process identifier and additional information for the service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (313 across corpus):** `acgenral!AicpStartAIS`, `activationmanager!AicpStartAIS`, `adsnt!sub_180033710`, `advapi32!Bind`, `advapi32!StartSeclogonService`, `advapi32!QueryServiceStatusStub`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceStatus(SC_HANDLE hService, void* serviceStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or the CreateService function, and it must have the SERVICE_QUERY_STATUS access right. For more information, see Service Security and Access Rights . |
| 1 | `serviceStatus` | `void*` | `out` | `8/4B` | A pointer to a SERVICE_STATUS structure that receives the status information. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceStatus(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryServiceStatusEx`

**Kind:** `Function` | **Ordinal:** `1213` | **RVA:** `0x1DE20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryservicestatusex)

Retrieves the current status of the specified service based on the specified information level.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (107 across corpus):** `acgenral!NS_DeleteFileToStopDriverAndDelete::AttemptStopDelet`, `acgenral!NS_DeleteFileToStopDriverAndDelete::StopDependentSer`, `advapi32!WctIsRpcssPid`, `advapi32!QueryServiceStatusExStub`, `aphostclient!sub_180006054`, `appxdeploymentclient!Common::StartServiceW`
- **Signature:** `std::int32_t CBNT_WINAPI QueryServiceStatusEx(SC_HANDLE hService, std::uint32_t infoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the CreateService or OpenService function, and it must have the SERVICE_QUERY_STATUS access right. For more information, see Service Security and Access Rights . |
| 1 | `infoLevel` | `std::uint32_t` | `in` | `4/4B` | The service attributes to be returned. Use SC_STATUS_PROCESS_INFO to retrieve the service status information. The lpBuffer parameter is a pointer to a SERVICE_STATUS_PROCESS structure. Currently, no other information levels are defined. |
| 2 | `buffer` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to the buffer that receives the status information. The format of this data depends on the value of the InfoLevel parameter. |
| 3 | `cbBufSize` | `std::uint32_t` | `in` | `4/4B` | The size of the buffer pointed to by the lpBuffer parameter, in bytes. |
| 4 | `pcbBytesNeeded` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of bytes needed to store all status information, if the function fails with ERROR_INSUFFICIENT_BUFFER. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following errors can be returned.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_LEVEL`, `ERROR_SHUTDOWN_IN_PROGRESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbBytesNeededVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryServiceStatusEx(nullptr, 0U, nullptr, 0U, &pcbBytesNeededVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryTraceProcessingHandle`

**Kind:** `Function` | **Ordinal:** `1214` | **RVA:** `0x531D0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-querytraceprocessinghandle)

Retrieves information about an ETW trace processing session opened by OpenTrace.

- **Internal Behavior / Modes:** Dispatches `switch (InformationClass)` across 2 case(s) (incl. `EtwQueryPartitionInformation`, `EtwQueryProcessHandleInfoMax`); Checks flag/bitmask branch(es): `g_QueryTraceProcessingHandleData_B848 & 0x10`, `g_QueryTraceProcessingHandleData_B850 & 0x10`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `sechost!<lambda_d3d5d1af523ed0e48087af762421aa57>::<lambda_d3d5d`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `ntdll!RtlAcquireSRWLockExclusive`, `sechost!EtwpLookupTracelogContextLocked`, `ntdll!memmove`, `sechost!tlx::string_to_guid<unsigned short * __ptr64>`, `ntdll!RtlReleaseSRWLockExclusive`, `sechost!tlx::_UndoSolo<<lambda_c490ef011bee6ce31dd4b70b28274571>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!QueryTraceProcessingHandleStub`
- **Signature:** `std::uint32_t CBNT_WINAPI QueryTraceProcessingHandle(std::uint64_t processingHandle, std::uint32_t informationClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `processingHandle` | `std::uint64_t` | `in` | `8/8B` | A valid handle created with OpenTrace that the data should be queried from. |
| 1 | `informationClass` | `std::uint32_t` | `in` | `4/4B` | An ETW_PROCESS_HANDLE_INFO_TYPE value that specifies what kind of operation will be done on the handle. |
| 2 | `inBuffer` | `void*` | `in, opt` | `8/4B` | Reserved for future use. May be null. |
| 3 | `inBufferSize` | `std::uint32_t` | `in` | `4/4B` | Size in bytes of the _InBuffer_. |
| 4 | `outBuffer` | `void*` | `out, opt` | `8/4B` | Buffer provided by the caller to receive output data. |
| 5 | `outBufferSize` | `std::uint32_t` | `in` | `4/4B` | Size in bytes of _OutBuffer._ |
| 6 | `returnLength` | `std::uint32_t*` | `out` | `8/4B` | The size in bytes of the data that the API wrote into _OutBuffer_. Used for variable length returns. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t returnLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryTraceProcessingHandle(0ULL, 0U, nullptr, 0U, nullptr, 0U, &returnLengthVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryTransientObjectSecurityDescriptor`

**Kind:** `Function` | **Ordinal:** `1215` | **RVA:** `0x1EAD0` | **CC:** `stdcall` | **x86 stack:** `12B`

Queries transient object security descriptor; delegates to `sechost!GetNormalizedObjectPath`, `sechost!QuerySecurityDescriptorValue`, `sechost!AccessHlprAlloc`, `ntdll!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!GetNormalizedObjectPath`, `sechost!QuerySecurityDescriptorValue`, `sechost!AccessHlprAlloc`, `ntdll!memmove`, `ntdll!wcsstr`, `sechost!CreateSystemCapabilitySecurityDescriptor`, `sechost!CreatePerUserSecurityDescriptor`, `ntdll!RtlCopySecurityDescriptor`, `kernelbase!LocalFree`, `sechost!FreeTransientObjectSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
- **Callers (78 across corpus):** `aphostservice!GetDefaultRpcSecurityDescriptor`, `appointmentapis!CreateUdmBindingHandle`, `appxdeploymentextensions.onecore!CreateUdmBindingHandle`, `callhistoryclient!sub_1800195D0`, `chatapis!CreateUdmBindingHandle`, `contactapis!CreateUdmBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI QueryTransientObjectSecurityDescriptor(std::int32_t arg1, const wchar_t* psz, void* outputSecurityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `psz` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying psz. |
| 2 | `outputSecurityDescriptor` | `void*` | `out, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BAD_DATA`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeQueryTransientObjectSecurityDescriptor(0, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!QueryUserServiceName`

**Kind:** `Function` | **Ordinal:** `1216` | **RVA:** `0x15830` | **CC:** `stdcall` | **x86 stack:** `20B`

Queries user service name; delegates to `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!StringCchCopyW`, `kernelbase!LocalFree`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (3 across corpus):** `advapi32!QueryUserServiceName`, `bthavrcp!AppBridgeServiceExecutionScope::GetAppBridgeServiceN`, `rpcss!GetUserServiceNameIfAvailable`
- **Signature:** `std::uint32_t CBNT_WINAPI QueryUserServiceName(std::uintptr_t arg1, std::uintptr_t arg2, std::int32_t arg3, char* arg4, std::uint32_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `arg4` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for arg4. |
| 4 | `arg5` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg5 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
char arg4Buf[64]{};
std::uint32_t arg5Val{};
const auto res = CbNt::Layers::SecHost::InvokeQueryUserServiceName(0ULL, 0ULL, 0, arg4Buf, &arg5Val);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!QueryUserServiceNameForContext`

**Kind:** `Function` | **Ordinal:** `1217` | **RVA:** `0x4AF10` | **CC:** `stdcall` | **x86 stack:** `20B`

Queries user service name for context; delegates to `sechost!StringCchPrintfW`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!StringCchPrintfW`
- **Callers (2 across corpus):** `advapi32!QueryUserServiceNameForContext`, `userdataplatformhelperutil!GenerateUserModeServiceName`
- **Signature:** `std::int32_t CBNT_WINAPI QueryUserServiceNameForContext(const wchar_t* serviceName, std::uint64_t userContext, wchar_t* buffer, std::uint32_t* bufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying service name. |
| 1 | `userContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying user context. |
| 2 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 3 | `bufferLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing buffer length storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
wchar_t bufferBuf[64]{};
std::uint32_t bufferLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeQueryUserServiceNameForContext(L"", 0ULL, bufferBuf, &bufferLengthVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!RegisterServiceCtrlHandlerA`

**Kind:** `Function` | **Ordinal:** `1218` | **RVA:** `0x4B750` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-registerservicectrlhandlera)

Registers a function to handle service control requests. This function has been superseded by the RegisterServiceCtrlHandlerEx function. A service can use either function, but the new function supports user-defined context data, and the new handler function supports additional extended control codes.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScConvertToUnicode`, `ntdll!RtlSetLastWin32Error`, `sechost!RegisterServiceCtrlHandlerHelp`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `advapi32!RegisterServiceCtrlHandlerAStub`, `windows.internal.management!ServiceMain`
- **Signature:** `SERVICE_STATUS_HANDLE CBNT_WINAPI RegisterServiceCtrlHandlerA(const char* serviceName, void* handlerProc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceName` | `const char*` | `in` | `8/4B` | The name of the service run by the calling thread. This is the service name that the service control program specified in the CreateService function when creating the service. |
| 1 | `handlerProc` | `void*` | `in` | `8/4B` | A pointer to the handler function to be registered. For more information, see Handler . |

- **Returns:** If the function succeeds, the return value is a service status handle. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following error codes can be set by the service control manager.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SERVICE_NOT_IN_EXE`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeRegisterServiceCtrlHandlerA("", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!RegisterServiceCtrlHandlerExA`

**Kind:** `Function` | **Ordinal:** `1219` | **RVA:** `0x4B7C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-registerservicectrlhandlerexa)

Registers a function to handle extended service control requests.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `sechost!ScConvertToUnicode`, `ntdll!RtlSetLastWin32Error`, `sechost!RegisterServiceCtrlHandlerHelp`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `advapi32!RegisterServiceCtrlHandlerExAStub`, `qwave!ServiceMain`, `rasmans!ServiceMain`, `ssdpsrv!ServiceMain`
- **Signature:** `SERVICE_STATUS_HANDLE CBNT_WINAPI RegisterServiceCtrlHandlerExA(const char* serviceName, void* handlerProc, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceName` | `const char*` | `in` | `8/4B` | The name of the service run by the calling thread. This is the service name that the service control program specified in the CreateService function when creating the service. |
| 1 | `handlerProc` | `void*` | `in` | `8/4B` | A pointer to the handler function to be registered. For more information, see HandlerEx . |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Any user-defined data. This parameter, which is passed to the handler function, can help identify the service when multiple services share a process. |

- **Returns:** If the function succeeds, the return value is a service status handle. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following error codes can be set by the service control manager.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SERVICE_NOT_IN_EXE`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeRegisterServiceCtrlHandlerExA("", nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!RegisterServiceCtrlHandlerExW`

**Kind:** `Function` | **Ordinal:** `1220` | **RVA:** `0x272D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-registerservicectrlhandlerexw)

Registers a function to handle extended service control requests.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!RegisterServiceCtrlHandlerHelp`
- **Callers (205 across corpus):** `aarsvc!<...>::operator()`, `adpsvc!sub_180011624`, `advapi32!RegisterServiceCtrlHandlerExWStub`, `aphostservice!ServiceMain`, `appidsvc!ServiceMain`, `appinfo!ServiceMain`
- **Signature:** `SERVICE_STATUS_HANDLE CBNT_WINAPI RegisterServiceCtrlHandlerExW(const wchar_t* serviceName, void* handlerProc, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | The name of the service run by the calling thread. This is the service name that the service control program specified in the CreateService function when creating the service. |
| 1 | `handlerProc` | `void*` | `in` | `8/4B` | A pointer to the handler function to be registered. For more information, see HandlerEx . |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Any user-defined data. This parameter, which is passed to the handler function, can help identify the service when multiple services share a process. |

- **Returns:** If the function succeeds, the return value is a service status handle. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following error codes can be set by the service control manager.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SERVICE_NOT_IN_EXE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeRegisterServiceCtrlHandlerExW(L"", nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!RegisterServiceCtrlHandlerW`

**Kind:** `Function` | **Ordinal:** `1221` | **RVA:** `0x4B840` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-registerservicectrlhandlerw)

Registers a function to handle service control requests. This function has been superseded by the RegisterServiceCtrlHandlerEx function. A service can use either function, but the new function supports user-defined context data, and the new handler function supports additional extended control codes.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `sechost!RegisterServiceCtrlHandlerHelp`
- **Callers (21 across corpus):** `advapi32!RegisterServiceCtrlHandlerWStub`, `appmgmts!ServiceMain`, `apxsvc!ServiceMain`, `clipsvc!ServiceMain`, `combase!CSurrogateProcessActivator::NTServiceMain`, `es!ServiceMain`
- **Signature:** `SERVICE_STATUS_HANDLE CBNT_WINAPI RegisterServiceCtrlHandlerW(const wchar_t* serviceName, void* handlerProc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceName` | `const wchar_t*` | `in` | `8/4B` | The name of the service run by the calling thread. This is the service name that the service control program specified in the CreateService function when creating the service. |
| 1 | `handlerProc` | `void*` | `in` | `8/4B` | A pointer to the handler function to be registered. For more information, see Handler . |

- **Returns:** If the function succeeds, the return value is a service status handle. If the function fails, the return value is zero. To get extended error information, call GetLastError . The following error codes can be set by the service control manager.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SERVICE_NOT_IN_EXE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeRegisterServiceCtrlHandlerW(L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!RegisterTraceGuidsA`

**Kind:** `Forwarded` | **Ordinal:** `1222` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `NTDLL.EtwRegisterTraceGuidsA` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-registertraceguidsa)

PE export forwarder to `NTDLL.EtwRegisterTraceGuidsA`. The RegisterTraceGuids function registers a Classic (Windows 2000-style) ETW event trace provider and the event trace classes that it uses to generate events.

- **Internal Behavior / Modes:** PE export forwarder resolving to `ntdll!EtwRegisterTraceGuidsA`; Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `ntdll!EtwRegisterTraceGuidsA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceControl`, `NtTraceEvent`
- **Signature:** `std::uint32_t CBNT_WINAPI RegisterTraceGuidsA(void* requestAddress, void* requestContext, const void* controlGuid, std::uint32_t guidCount, void* traceGuidReg, const char* mofImagePath, const char* mofResourceName, std::uint64_t* registrationHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `requestAddress` | `void*` | `in` | `8/4B` | Pointer to a ControlCallback function that receives notification when the provider is enabled or disabled by an event tracing session. The EnableTrace function triggers this callback. |
| 1 | `requestContext` | `void*` | `in, opt` | `8/4B` | Pointer to an optional provider-defined context that ETW passes to the function specified by _RequestAddress_. |
| 2 | `controlGuid` | `const void*` | `in` | `8/4B` | Control GUID (Provider ID) of the registering provider. |
| 3 | `guidCount` | `std::uint32_t` | `in` | `4/4B` | Number of elements in the _TraceGuidReg_ array. If _TraceGuidReg_ is NULL, set this parameter to 0. |
| 4 | `traceGuidReg` | `void*` | `inout` | `8/4B` | Pointer to an array of TRACE_GUID_REGISTRATION structures. Each element identifies a category of events that the provider provides. |
| 5 | `mofImagePath` | `const char*` | `in, opt` | `8/4B` | This parameter is not supported. Set to NULL. You should use Mofcomp.exe to register the MOF resource during the setup of your application. |
| 6 | `mofResourceName` | `const char*` | `in, opt` | `8/4B` | This parameter is not supported. Set to NULL. You should use Mofcomp.exe to register the MOF resource during the setup of your application. |
| 7 | `registrationHandle` | `std::uint64_t*` | `out` | `8/4B` | Receives the provider's registration handle. Use the returned handle when you call the UnregisterTraceGuids function. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint64_t registrationHandleVal{};
const auto res = CbNt::Layers::SecHost::InvokeRegisterTraceGuidsA(nullptr, nullptr, nullptr, 0U, nullptr, "", "", &registrationHandleVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ReleaseIdentityProviderEnumContext`

**Kind:** `Function` | **Ordinal:** `1223` | **RVA:** `0x23030` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases identity provider enum context; delegates to `sechost!SecpReleaseIdpCache`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!SecpReleaseIdpCache`
- **Callers (20 across corpus):** `bdesvc!CUserLogonProcessingList::GetFirstConnectedIdentityP`, `credprovhost!CEnumCredentialProviderUsers::s_EnumerateLocalAdmins`, `credprovhost!s_FindConnectedUserBySid`, `credprovhost!CEnumCredentialProviderUsers::s_HasConnectedUser`, `credprovs!s_FindConnectedUserBySid`, `credprovslegacy!CEnumCredentialProviderUsers::s_EnumerateLocalAdmins`
- **Signature:** `void CBNT_WINAPI ReleaseIdentityProviderEnumContext(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::SecHost::InvokeReleaseIdentityProviderEnumContext(0ULL); !res.has_value()) { /* handle load error */ }
```

### `sechost!RemoveTraceCallback`

**Kind:** `Function` | **Ordinal:** `1224` | **RVA:** `0x53570` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-removetracecallback)

[!Important] Do not use this function. It may be unavailable in subsequent versions. The RemoveTraceCallback function stops an EventCallback function from receiving events for an event trace class.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_RemoveTraceCallbackData_B848 & 0x10`, `g_RemoveTraceCallbackData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByRef<...> >`, `sechost!<lambda_d3d5d1af523ed0e48087af762421aa57>::<lambda_d3d5d`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `sechost!operator delete`, `ntdll!RtlSetLastWin32Error`, `sechost!tlx::_UndoSolo<<lambda_bce4c172d12c2d8c6ac6cd75bf2736e2>`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `mpssvc!FwpCleanupTraceThreadResources`
- **Signature:** `std::uint32_t CBNT_WINAPI RemoveTraceCallback(const void* pGuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pGuid` | `const void*` | `in` | `8/4B` | Pointer to the class GUID of the event trace class for which the callback receives events. Use the same class GUID that you passed to the SetTraceCallback to begin receiving the events. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_WMI_GUID_NOT_FOUND`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeRemoveTraceCallback(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!ReparseServiceConfig`

**Kind:** `Function` | **Ordinal:** `1225` | **RVA:** `0x4AFB0` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Reparse Service Config`; delegates to `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Signature:** `std::intptr_t CBNT_WINAPI ReparseServiceConfig(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** Returns `std::intptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeReparseServiceConfig(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!RpcClientCapabilityCheck`

**Kind:** `Function` | **Ordinal:** `1226` | **RVA:** `0x26610` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `sechost.dll` routine implementing `Rpc Client Capability Check`; delegates to `rpcrt4!RpcImpersonateClient`, `kernel32!GetCurrentThread`, `kernelbase!OpenThreadToken`, `kernelbase!GetLastError`; reaches syscall(s) `NtOpenThreadToken`, `NtAccessCheck`, `NtClose`; invoked by `cdp!cdp::CheckCallerCapability`, `cdprt!cdp::HasRemoteSystemsCapabilityAndPolicyAccess`, `cdpsvc!cdp::HasRemoteSystemsCapabilityAndPolicyAccess`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `rpcrt4!RpcImpersonateClient`, `kernel32!GetCurrentThread`, `kernelbase!OpenThreadToken`, `kernelbase!GetLastError`, `rpcrt4!RpcRevertToSelfEx`, `sechost!CapabilityCheck`, `ntdll!RtlNtStatusToDosError`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtOpenThreadToken`, `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenKey`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryInformationToken`
- **Callers (36 across corpus):** `cdp!cdp::CheckCallerCapability`, `cdprt!cdp::HasRemoteSystemsCapabilityAndPolicyAccess`, `cdpsvc!cdp::HasRemoteSystemsCapabilityAndPolicyAccess`, `cdpusersvc!cdp::CheckCallerCapability`, `cdpusersvc!CDPComActivityStoreManagementControl::GetActivityPer`, `clipboardserver!sub_180017694`
- **Signature:** `std::int32_t CBNT_WINAPI RpcClientCapabilityCheck(wchar_t* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg1. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_ACCESSDENIED`, `ERROR_NO_TOKEN`, `ERROR_CANT_OPEN_ANONYMOUS`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_GEN_FAILURE`, `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_WX86_WARNING`, `ERROR_NOACCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_MORE_DATA`, `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`
```cpp
wchar_t arg1Buf[64]{};
const auto res = CbNt::Layers::SecHost::InvokeRpcClientCapabilityCheck(arg1Buf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!ScSendSynchronousPowerMessage`

**Kind:** `Function` | **Ordinal:** `1227` | **RVA:** `0x4B020` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `sechost.dll` routine implementing `Sc Send Synchronous Power Message`; delegates to `sechost!OpenSCManagerW`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!CloseServiceHandle`; reaches syscall(s) `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`; invoked by `umpo!UmpoNotifyService`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!OpenSCManagerW`, `kernelbase!GetLastError`, `rpcrt4!NdrClientCall2`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtOpenEvent`, `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (1 across corpus):** `umpo!UmpoNotifyService`
- **Signature:** `std::uint32_t CBNT_WINAPI ScSendSynchronousPowerMessage(std::uint64_t serviceContext, std::uint32_t eventType, const void* eventData, void* resultOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying service context. |
| 1 | `eventType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying event type. |
| 2 | `eventData` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying event data input data. |
| 3 | `resultOut` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving result out on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_SECURITY_DESCR`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_OBJECT_PATH_SYNTAX_BAD`, `STATUS_OBJECT_PATH_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeScSendSynchronousPowerMessage(0ULL, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!SetLocalRpcServerInterfaceSecurity`

**Kind:** `Function` | **Ordinal:** `1228` | **RVA:** `0x48180` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `sechost.dll` routine implementing `Set Local Rpc Server Interface Security`; delegates to `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcServerRegisterIf3`, `sechost!FreeTransientObjectSecurityDescriptor`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!StringEndsWith`, `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcServerRegisterIf3`, `sechost!FreeTransientObjectSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
- **Signature:** `std::int32_t CBNT_WINAPI SetLocalRpcServerInterfaceSecurity(void* ifSpec, const wchar_t* psz, void* ifCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing if spec storage. |
| 1 | `psz` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying psz. |
| 2 | `ifCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing if callback storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BAD_DATA`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSetLocalRpcServerInterfaceSecurity(nullptr, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!SetLocalRpcServerProtseqSecurity`

**Kind:** `Function` | **Ordinal:** `1229` | **RVA:** `0x48260` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `sechost.dll` routine implementing `Set Local Rpc Server Protseq Security`; delegates to `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcServerUseProtseqW`, `sechost!FreeTransientObjectSecurityDescriptor`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `sechost!QueryTransientObjectSecurityDescriptor`, `rpcrt4!RpcServerUseProtseqW`, `sechost!FreeTransientObjectSecurityDescriptor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
- **Signature:** `std::uintptr_t CBNT_WINAPI SetLocalRpcServerProtseqSecurity()`

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BAD_DATA`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSetLocalRpcServerProtseqSecurity();
if (res.has_value()) { /* consume *res */ }
```

### `sechost!SetServiceObjectSecurity`

**Kind:** `Function` | **Ordinal:** `1230` | **RVA:** `0x4B100` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-setserviceobjectsecurity)

[ SetServiceObjectSecurity is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions. Instead, use the SetNamedSecurityInfo function.] The SetServiceObjectSecurity function sets the security descriptor of a service object.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlMakeSelfRelativeSD`, `ntdll!RtlSetLastWin32Error`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`, `ntdll!RtlNtStatusToDosError`, `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (8 across corpus):** `advapi32!SetServiceObjectSecurityStub`, `appxdeploymentextensions.desktop!sub_1800BD520`, `drvstore!SystemContextSetServiceObjectSecurity`, `ntmarta!MartaSetServiceRights`, `ntmarta!NtProvSetAccessRightsWorkerThread`, `scesrv!ScepConfigureGeneralServices`
- **Signature:** `std::int32_t CBNT_WINAPI SetServiceObjectSecurity(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function. The access required for this handle depends on the security information specified in the dwSecurityInformation parameter. |
| 1 | `dwSecurityInformation` | `std::uint32_t` | `in` | `4/4B` | Specifies the components of the security descriptor to set. This parameter can be a combination of the following values. Note that flags not handled by SetServiceObjectSecurity will be silently ignored. |
| 2 | `securityDescriptor` | `void*` | `in` | `8/4B` | A pointer to a SECURITY_DESCRIPTOR structure that contains the new security information. |

- **Returns:** If the function succeeds, the function returns nonzero. If the function fails, it returns zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_IO_PENDING`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSetServiceObjectSecurity(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!SetServiceStatus`

**Kind:** `Function` | **Ordinal:** `1231` | **RVA:** `0x167B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-setservicestatus)

Updates the service control manager's status information for the calling service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `sechost!ScAdjustSidState`, `ntdll!RtlSetLastWin32Error`, `kernelbase!CloseHandle`, `sechost!ScAdjustServiceMainThreadPriority`, `sechost!CloseServiceHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (457 across corpus):** `aarsvc!<...>::operator()`, `aarsvc!Windows::Internal::Service<...>::HandlerExStatic`, `aarsvc!Windows::Internal::Service<...>::ServiceMainSharedPr`, `aarsvc!AgentActivationRuntimeUserService::ServiceStarted`, `adpsvc!sub_180011C8C`, `advapi32!SetServiceStatusStub`
- **Signature:** `std::int32_t CBNT_WINAPI SetServiceStatus(SERVICE_STATUS_HANDLE hServiceStatus, void* serviceStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hServiceStatus` | `SERVICE_STATUS_HANDLE` | `in` | `4/4B` | A handle to the status information structure for the current service. This handle is returned by the RegisterServiceCtrlHandlerEx function. |
| 1 | `serviceStatus` | `void*` | `in` | `8/4B` | A handle to the status information structure for the current service. This handle is returned by the RegisterServiceCtrlHandlerEx function. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_INVALID_DATA`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSetServiceStatus(SERVICE_STATUS_HANDLE{}, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!SetTraceCallback`

**Kind:** `Function` | **Ordinal:** `1232` | **RVA:** `0x53740` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-settracecallback)

[!Important] Do not use this function; it may be unavailable in subsequent versions. Instead, filter for the event trace class in your EventRecordCallback function. The SetTraceCallback function specifies an EventCallback function to process events for the specified event trace class.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_SetTraceCallbackData_B848 & 0x10`, `g_SetTraceCallbackData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByRef<...> >`, `sechost!<lambda_d3d5d1af523ed0e48087af762421aa57>::<lambda_d3d5d`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `ntdll!RtlAcquireSRWLockExclusive`, `sechost!operator new`, `ntdll!RtlReleaseSRWLockExclusive`, `sechost!tlx::_UndoSolo<<lambda_a422bd67452a0bdc917a4317bf35bf84>`, `sechost!TraceLoggingActivity<...>::~TraceLoggingActivity<...>`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint32_t CBNT_WINAPI SetTraceCallback(const void* pGuid, void* eventCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pGuid` | `const void*` | `in` | `8/4B` | Pointer to the class GUID of an event trace class for which you want to receive events. For a list of kernel provider class GUIDs, see NT Kernel Logger Constants. |
| 1 | `eventCallback` | `void*` | `in` | `8/4B` | Pointer to an EventCallback function used to process events belonging to the event trace class. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes. The following are some common errors and their causes. ERROR_INVALID_PARAMETER One of the following is true: _pGuid_ is NULL. _EventCallback_ is NULL.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSetTraceCallback(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!StartServiceA`

**Kind:** `Function` | **Ordinal:** `1233` | **RVA:** `0x4B250` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-startservicea)

Starts a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (16 across corpus):** `advapi32!StartServiceAStub`, `msdtcprx!sub_180005930`, `msdtcprx!sub_180069D28`, `mtxclu!sub_180019638`, `ngcctnrsvc!StartFveEnableService`, `qwave!sub_180020F28`
- **Signature:** `std::int32_t CBNT_WINAPI StartServiceA(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, void* serviceArgVectors)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the SERVICE_START access right. For more information, see Service Security and Access Rights . |
| 1 | `dwNumServiceArgs` | `std::uint32_t` | `in` | `4/4B` | The number of strings in the lpServiceArgVectors array. If lpServiceArgVectors is NULL, this parameter can be zero. |
| 2 | `serviceArgVectors` | `void*` | `in, opt` | `8/4B` | The null-terminated strings to be passed to the ServiceMain function for the service as arguments. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_PATH_NOT_FOUND`, `ERROR_SERVICE_ALREADY_RUNNING`, `ERROR_SERVICE_DATABASE_LOCKED`, `ERROR_SERVICE_DEPENDENCY_DELETED`, `ERROR_SERVICE_DEPENDENCY_FAIL`, `ERROR_SERVICE_DISABLED`, `ERROR_SERVICE_LOGON_FAILED`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_SERVICE_NO_THREAD`, `ERROR_SERVICE_REQUEST_TIMEOUT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeStartServiceA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!StartServiceCtrlDispatcherA`

**Kind:** `Function` | **Ordinal:** `1234` | **RVA:** `0x4B860` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-startservicectrldispatchera)

Connects the main thread of a service process to the service control manager, which causes the thread to be the service control dispatcher thread for the calling process.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!ScCreateDispatchTableA`, `sechost!ScCheckServiceSids`, `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `sechost!ScOpenServiceChannelHandle`, `sechost!ScDispatcherLoop`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `advapi32!StartServiceCtrlDispatcherAStub`
- **Signature:** `std::int32_t CBNT_WINAPI StartServiceCtrlDispatcherA(const void* serviceStartTable)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceStartTable` | `const void*` | `in` | `8/4B` | A pointer to an array of SERVICE_TABLE_ENTRY structures containing one entry for each service that can execute in the calling process. The members of the last entry in the table must have NULL values to designate the end of the table. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_FAILED_SERVICE_CONTROLLER_CONNECT`, `ERROR_INVALID_DATA`, `ERROR_SERVICE_ALREADY_RUNNING`, `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeStartServiceCtrlDispatcherA(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!StartServiceCtrlDispatcherW`

**Kind:** `Function` | **Ordinal:** `1235` | **RVA:** `0x13E70` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-startservicectrldispatcherw)

Connects the main thread of a service process to the service control manager, which causes the thread to be the service control dispatcher thread for the calling process.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `sechost!ScCreateDispatchTableW`, `sechost!ScCheckServiceSids`, `sechost!OpenSCManagerA`, `kernelbase!GetLastError`, `sechost!ScOpenServiceChannelHandle`, `kernelbase!LocalFree`, `sechost!ScDispatcherLoop`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `advapi32!StartServiceCtrlDispatcherWStub`, `combase!CSurrogateProcessActivator::StartNTService`, `lsasrv!ServiceDispatcherThread`, `msdtctm!CDtcService::Start`
- **Signature:** `std::int32_t CBNT_WINAPI StartServiceCtrlDispatcherW(const void* serviceStartTable)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serviceStartTable` | `const void*` | `in` | `8/4B` | A pointer to an array of SERVICE_TABLE_ENTRY structures containing one entry for each service that can execute in the calling process. The members of the last entry in the table must have NULL values to designate the end of the table. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_FAILED_SERVICE_CONTROLLER_CONNECT`, `ERROR_INVALID_DATA`, `ERROR_SERVICE_ALREADY_RUNNING`, `ERROR_ACCESS_DENIED`, `ERROR_DATABASE_DOES_NOT_EXIST`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeStartServiceCtrlDispatcherW(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!StartServiceW`

**Kind:** `Function` | **Ordinal:** `1236` | **RVA:** `0x21D40` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-startservicew)

Starts a service.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `rpcrt4!NdrClientCall2`, `sechost!ScMapRpcError`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (179 across corpus):** `acgenral!AicpStartAIS`, `activationmanager!AicpStartAIS`, `adhsvc!StartAddress`, `adsnt!sub_180034868`, `advapi32!Bind`, `advapi32!StartSeclogonService`
- **Signature:** `std::int32_t CBNT_WINAPI StartServiceW(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, void* serviceArgVectors)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | A handle to the service. This handle is returned by the OpenService or CreateService function, and it must have the SERVICE_START access right. For more information, see Service Security and Access Rights . |
| 1 | `dwNumServiceArgs` | `std::uint32_t` | `in` | `4/4B` | The number of strings in the lpServiceArgVectors array. If lpServiceArgVectors is NULL, this parameter can be zero. |
| 2 | `serviceArgVectors` | `void*` | `in, opt` | `8/4B` | The null-terminated strings to be passed to the ServiceMain function for the service as arguments. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_PATH_NOT_FOUND`, `ERROR_SERVICE_ALREADY_RUNNING`, `ERROR_SERVICE_DATABASE_LOCKED`, `ERROR_SERVICE_DEPENDENCY_DELETED`, `ERROR_SERVICE_DEPENDENCY_FAIL`, `ERROR_SERVICE_DISABLED`, `ERROR_SERVICE_LOGON_FAILED`, `ERROR_SERVICE_MARKED_FOR_DELETE`, `ERROR_SERVICE_NO_THREAD`, `ERROR_SERVICE_REQUEST_TIMEOUT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeStartServiceW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `sechost!StartTraceA`

**Kind:** `Function` | **Ordinal:** `1237` | **RVA:** `0x54C80` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-starttracea)

The StartTrace function registers and starts an event tracing session. [!Important] Cross-process event tracing sessions are a limited system resource.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_StartTraceAData_B848 & 0x10`, `g_StartTraceAData_B850 & 0x10`; Converts narrow/ANSI string input to UTF-16 `UNICODE_STRING` before delegating to the wide implementation; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTransfer_EtwEventWriteTransfer`, `sechost!EtwpValidateTraceProperties`, `ntdll!_stricmp`, `sechost!EtwpIsPathExpandableA`, `sechost!operator new`, `kernelbase!GetFullPathNameA`, `sechost!operator delete`, `ntdll!RtlSetLastWin32Error`, `sechost!tlx::_UndoSolo<<lambda_2b29f7573f494d7ec67cb75ee897d296>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `advapi32!StartTraceA`
- **Signature:** `std::uint32_t CBNT_WINAPI StartTraceA(std::uint64_t* traceId, const char* instanceName, void* properties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t*` | `out` | `8/4B` | Receives the handle to the event tracing session for subsequent use with APIs such as ControlTrace. Do not use this handle if the function fails. Do not compare the session handle to INVALID_HANDLE_VALUE. The session handle is 0 if the handle is not valid. |
| 1 | `instanceName` | `const char*` | `in` | `8/4B` | Null-terminated string that contains the name of the event tracing session. The session name is limited to 1,024 characters, is case-insensitive, and must be unique. |
| 2 | `properties` | `void*` | `inout` | `8/4B` | Pointer to an EVENT_TRACE_PROPERTIES structure that specifies the behavior of the session. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_ALREADY_EXISTS`, `ERROR_BAD_PATHNAME`, `ERROR_DISK_FULL`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_MORE_DATA`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_NAME`
```cpp
std::uint64_t traceIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeStartTraceA(&traceIdVal, "", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!StartTraceW`

**Kind:** `Function` | **Ordinal:** `1238` | **RVA:** `0x11980` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-starttracea)

The StartTrace function registers and starts an event tracing session. [!Important] Cross-process event tracing sessions are a limited system resource.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_StartTraceWData_B848 & 0x10`, `g_StartTraceWData_B850 & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...> >`, `sechost!EtwpValidateFilterDescriptors`, `ntdll!_wcsicmp`, `sechost!EtwpIsPathExpandableW`, `sechost!operator new`, `kernelbase!GetFullPathNameW`, `sechost!operator delete`, `sechost!EtwpValidateLogFileMode`, `ntdll!wcschr`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
- **Callers (97 across corpus):** `advapi32!StartTraceWStub`, `appfootprint!FileTracerStart`, `appfootprint!RegistryTracerStart`, `appfootprint!TraceProcesses`, `appinfo!sub_180024114`, `appinfo!sub_180028A5C`
- **Signature:** `std::uint32_t CBNT_WINAPI StartTraceW(std::uint64_t* traceId, const wchar_t* instanceName, void* properties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t*` | `out` | `8/4B` | Receives the handle to the event tracing session for subsequent use with APIs such as ControlTrace. Do not use this handle if the function fails. Do not compare the session handle to INVALID_HANDLE_VALUE. The session handle is 0 if the handle is not valid. |
| 1 | `instanceName` | `const wchar_t*` | `in` | `8/4B` | Null-terminated string that contains the name of the event tracing session. The session name is limited to 1,024 characters, is case-insensitive, and must be unique. |
| 2 | `properties` | `void*` | `inout` | `8/4B` | Pointer to an EVENT_TRACE_PROPERTIES structure that specifies the behavior of the session. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_ALREADY_EXISTS`, `ERROR_BAD_PATHNAME`, `ERROR_DISK_FULL`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_INVALID_NAME`, `STATUS_NAME_TOO_LONG`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`
```cpp
std::uint64_t traceIdVal{};
const auto res = CbNt::Layers::SecHost::InvokeStartTraceW(&traceIdVal, L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!StopTraceW`

**Kind:** `Function` | **Ordinal:** `1239` | **RVA:** `0x55360` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-stoptracea)

The StopTrace function stops the specified event tracing session. This function is obsolete. The ControlTrace function supersedes this function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `sechost!ControlTraceW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
- **Callers (27 across corpus):** `advapi32!StopTraceWStub`, `appinfo!sub_180024524`, `appreadiness!AppReadiness::Logging::DisableLogging`, `appreadiness!AppReadiness::Logging::EnableLogging`, `bootux!CWppUtil::_StopTracing`, `diagtrack!Microsoft::Diagnostics::OsEvents::PropagateAISSettin`
- **Signature:** `std::uint32_t CBNT_WINAPI StopTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `inout` | `8/8B` | Handle to the event tracing session to be stopped, or 0. You must specify a non-zero _TraceHandle_ if _InstanceName_ is NULL. This parameter will be used only if _InstanceName_ is NULL. The handle is returned by the StartTrace. |
| 1 | `instanceName` | `const wchar_t*` | `in` | `8/4B` | Name of the event tracing session to be stopped, or NULL. You must specify _InstanceName_ if _TraceHandle_ is 0. To specify the NT Kernel Logger session, set _InstanceName_ to KERNEL_LOGGER_NAME. |
| 2 | `properties` | `void*` | `out` | `8/4B` | Pointer to an EVENT_TRACE_PROPERTIES structure that receives the final properties and statistics for the session. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the system error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_BAD_PATHNAME`, `ERROR_MORE_DATA`, `ERROR_WMI_INSTANCE_NOT_FOUND`, `ERROR_ACTIVE_CONNECTIONS`, `STATUS_NAME_TOO_LONG`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeStopTraceW(0ULL, L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!SubscribeServiceChangeNotifications`

**Kind:** `Function` | **Ordinal:** `1240` | **RVA:** `0x1D8E0` | **CC:** `stdcall` | **x86 stack:** `20B`

Subscribes to service change notifications; delegates to `sechost!I_ScQueryServiceConfig`, `kernelbase!LocalFree`, `kernelbase!LocalAlloc`, `ntdll!RtlSubscribeWnfStateChangeNotification`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dispatches `switch (eEventType)` across 3 case(s) (incl. `SC_EVENT_DATABASE_CHANGE`, `SC_EVENT_PROPERTY_CHANGE`, `SC_EVENT_STATUS_CHANGE`); Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `sechost!I_ScQueryServiceConfig`, `kernelbase!LocalFree`, `kernelbase!LocalAlloc`, `ntdll!RtlSubscribeWnfStateChangeNotification`, `ntdll!RtlNtStatusToDosError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (54 across corpus):** `audioses!CAudioSrvMonitor::Start`, `dusmsvc!ServiceTracking::Init`, `dusmsvc!DusmNla::RegisterServiceNotification`, `dusmsvc!DusmWlan::RegisterServiceNotifications`, `dusmsvc!DusmWwan::RegisterServiceNotifications`, `ethernetmediamanager!sub_18001B038`
- **Signature:** `std::uint32_t CBNT_WINAPI SubscribeServiceChangeNotifications(SC_HANDLE hService, std::uint32_t eEventType, void* pCallback, void* pCallbackContext, void* pSubscription)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service. |
| 1 | `eEventType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying e event type. |
| 2 | `pCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 3 | `pCallbackContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing callback context storage. |
| 4 | `pSubscription` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving subscription on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeSubscribeServiceChangeNotifications(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!TraceConfigureLastBranchRecord`

**Kind:** `Function` | **Ordinal:** `1241` | **RVA:** `0x55380` | **CC:** `stdcall` | **x86 stack:** `20B`

Records trace telemetry for configure last branch record; delegates to `ntdll!NtSetSystemInformation`, `ntdll!RtlNtStatusToDosError`, `sechost!EtwpGuidToGroup`; reaches syscall(s) `NtSetSystemInformation`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!NtSetSystemInformation`, `ntdll!RtlNtStatusToDosError`, `sechost!EtwpGuidToGroup`
- **Syscall Reach:** `NtSetSystemInformation`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::uint32_t CBNT_WINAPI TraceConfigureLastBranchRecord(std::uint64_t traceId, std::uint32_t lbrConfiguration, const void* events, std::uint32_t eventCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying trace id. |
| 1 | `lbrConfiguration` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying lbr configuration. |
| 2 | `events` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying events input data. |
| 3 | `eventCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of event count. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_IMPLEMENTATION_LIMIT`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_SUPPORTED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeTraceConfigureLastBranchRecord(0ULL, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!TraceQueryInformation`

**Kind:** `Function` | **Ordinal:** `1242` | **RVA:** `0xFAF0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-tracequeryinformation)

The TraceQueryInformation function provides information about an event tracing session.

- **Internal Behavior / Modes:** Dispatches `switch (InformationClass)` across 5 case(s) (incl. `22`, `23`, `25`, `27`, `MaxTraceSetInfoClass`); Checks flag/bitmask branch(es): `g_TraceQueryInformationData_B848 & 0x10`, `g_TraceQueryInformationData_B850 & 0x10`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!TraceLoggingActivity<...>::TraceLoggingActivity<...>`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `ntdll!NtTraceControl`, `ntdll!RtlNtStatusToDosError`, `sechost!operator new[]`, `ntdll!NtQuerySystemInformation`, `ntdll!memmove`, `sechost!operator delete`
- **Syscall Reach:** `NtTraceControl`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (6 across corpus):** `sechost!EtwpQueryGroupMaskForRundown`, `sechost!EtwpQueryRealTimeTraceProperties`, `sechost!EnableTraceEx2`, `windowsperformancerecordercontrol!WindowsPerformanceRecorder::CHardwareCounterElement:`, `windowsperformancerecordercontrol!WindowsPerformanceRecorder::CControlManager::VerifyS`
- **Signature:** `std::uint32_t CBNT_WINAPI TraceQueryInformation(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength, std::uint32_t* returnLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Handle of the event tracing session for which you are collecting information. The StartTrace function returns this handle when a new trace is started. |
| 1 | `informationClass` | `std::uint32_t` | `in` | `4/4B` | The information class to query. The information that the class captures is included in the extended data section of the event. For a list of information classes that you can query, see the TRACE_QUERY_INFO_CLASS enumeration. |
| 2 | `traceInformation` | `void*` | `out` | `8/4B` | A pointer to a buffer to receive the returned information class specific data. The information class determines the contents of this parameter. |
| 3 | `informationLength` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the data returned in the _TraceInformation_ buffer. If the function fails, this value indicates the required size of the _TraceInformation_ buffer that is needed. |
| 4 | `returnLength` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer a value that receives the size, in bytes, of the specific data returned in the _TraceInformation_ buffer. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NO_SYSTEM_RESOURCES`
```cpp
std::uint32_t returnLengthVal{};
const auto res = CbNt::Layers::SecHost::InvokeTraceQueryInformation(0ULL, 0U, nullptr, 0U, &returnLengthVal);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!TraceSetInformation`

**Kind:** `Function` | **Ordinal:** `1243` | **RVA:** `0x55520` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-tracesetinformation)

The TraceSetInformation function configures event tracing session settings.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dispatches `switch (InformationClass)` across 15 case(s) (incl. `3`, `8`, `4`, `5`, `6`, `9`); Checks flag/bitmask branch(es): `g_TraceSetInformationData_B848 & 0x10`, `g_TraceSetInformationData_B850 & 0x10`, `InformationLength & 0xF`, `size & 0xF`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `sechost!TraceLoggingActivity<...>::TraceLoggingActivity<...>`, `sechost!_TlgActivityBase<TraceLoggingActivity<...>,16,5>::zInter`, `sechost!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `sechost!tlx::make_undo<<lambda_fecc74ac59a942a665e6d8ac6a25ab36>`, `ntdll!RtlAllocateHeap`, `ntdll!memmove`, `ntdll!NtTraceControl`, `ntdll!RtlNtStatusToDosError`, `ntdll!RtlFreeHeap`, `ntdll!NtSetSystemInformation`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (9 across corpus):** `advapi32!TraceSetInformationStub`, `diagtrack!Microsoft::Diagnostics::EtwSession::EnableBinaryTrac`, `diagtrack!Microsoft::Diagnostics::EtwSession::SetDisallowList`, `energy!Tracer::TraceToFiles`, `tellib!Microsoft::Diagnostics::EtwSession::EnableBinaryTrac`, `tellib!Microsoft::Diagnostics::EtwSession::SetDisallowList`
- **Signature:** `std::uint32_t CBNT_WINAPI TraceSetInformation(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `traceId` | `std::uint64_t` | `in` | `8/8B` | Handle of the event tracing session to be configured. The StartTrace function returns this handle when a new trace is started. |
| 1 | `informationClass` | `std::uint32_t` | `in` | `4/4B` | The information class to enable or disable. The information that the class captures is included in the extended data section of the event. For a list of information classes that you can enable, see the TRACE_QUERY_INFO_CLASS enumeration. |
| 2 | `traceInformation` | `void*` | `in` | `8/4B` | A pointer to information class specific data. The information class determines the contents of this parameter. |
| 3 | `informationLength` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the data in the _TraceInformation_ buffer. |

- **Returns:** If the function succeeds, the return value is ERROR_SUCCESS. If the function fails, the return value is one of the following error codes.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_SUPPORTED`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeTraceSetInformation(0ULL, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `sechost!UnsubscribeServiceChangeNotifications`

**Kind:** `Function` | **Ordinal:** `1244` | **RVA:** `0x20470` | **CC:** `stdcall` | **x86 stack:** `4B`

Unsubscribes from service change notifications; delegates to `ntdll!RtlUnsubscribeWnfNotificationWaitForCompletion`, `kernelbase!LocalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`.

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Direct Callees:** `ntdll!RtlUnsubscribeWnfNotificationWaitForCompletion`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
- **Callers (68 across corpus):** `audioses!CAudioSrvMonitor::Stop`, `dusmsvc!wil::details::unique_storage<wil::details::resource_`, `dusmsvc!DusmNla::Uninitialize`, `dusmsvc!DusmWlan::Uninitialize`, `dusmsvc!DusmWwan::Uninitialize`
- **Signature:** `void CBNT_WINAPI UnsubscribeServiceChangeNotifications(void* pSubscription)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSubscription` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing subscription storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_UNSUCCESSFUL`, `STATUS_TOO_LATE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`
```cpp
if (auto res = CbNt::Layers::SecHost::InvokeUnsubscribeServiceChangeNotifications(nullptr); !res.has_value()) { /* handle load error */ }
```

### `sechost!WaitServiceState`

**Kind:** `Function` | **Ordinal:** `1245` | **RVA:** `0x1D680` | **CC:** `stdcall` | **x86 stack:** `16B`

Waits on service state; delegates to `sechost!I_ScQueryServiceConfig`, `ntdll!RtlQueryWnfStateData`, `ntdll!RtlNtStatusToDosError`, `kernelbase!CreateEventW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `sechost!I_ScQueryServiceConfig`, `ntdll!RtlQueryWnfStateData`, `ntdll!RtlNtStatusToDosError`, `kernelbase!CreateEventW`, `kernelbase!GetLastError`, `ntdll!RtlSubscribeWnfStateChangeNotification`, `kernelbase!WaitForMultipleObjectsEx`, `ntdll!RtlUnsubscribeWnfNotificationWaitForCompletion`, `kernelbase!CloseHandle`, `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (33 across corpus):** `advapi32!WaitServiceStateStub`, `bi!sub_1800036C0`, `biwinrt!BipWaitForService`, `bthavrcp!wil::details::functor_wrapper_void<<lambda_ca24607b8`, `bthavrcp!wil::details::functor_wrapper_void<<lambda_fafed9cbb`, `certcli!WaitForCryptService`
- **Signature:** `std::uint32_t CBNT_WINAPI WaitServiceState(SC_HANDLE hService, std::uint32_t dwNotify, std::uint32_t dwTimeout, HANDLE hCancelEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hService` | `SC_HANDLE` | `in` | `8/4B` | Handle (`SC_HANDLE`) identifying the target service. |
| 1 | `dwNotify` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying notify. |
| 2 | `dwTimeout` | `std::uint32_t` | `in, opt` | `4/4B` | Optional pointer/value specifying the timeout interval (NT relative timeouts use negative 100-nanosecond units; null waits indefinitely). |
| 3 | `hCancelEvent` | `HANDLE` | `in, opt` | `8/4B` | Handle (`HANDLE`) identifying the target cancel event. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_INVALID_HANDLE`, `ERROR_ALREADY_EXISTS`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `WAIT_OBJECT_0`
```cpp
const auto res = CbNt::Layers::SecHost::InvokeWaitServiceState(nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```
