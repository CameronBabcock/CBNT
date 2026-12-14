# CBNT Tier 3 `dnsapi.dll` Reference (`DnsApiExports.h` — `353` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `dnsapi.dll` (`CbNt::Layers::DnsApi`).

**Total Documented Entries:** `353` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `dnsapi!AdaptiveTimeout_ClearInterfaceSpecificConfiguration`

**Kind:** `Function` | **Ordinal:** `11` | **RVA:** `0xAB170` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `AdaptiveTimeout_ClearInterfaceSpecificConfiguration` in the Windows DNS client library (`dnsapi.dll`) implements adaptive timeout clear interface specific configuration; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (1 across corpus):** `dnsrslvr!NotifyThread`
- **Signature:** `void CBNT_WINAPI AdaptiveTimeout_ClearInterfaceSpecificConfiguration()`

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeAdaptiveTimeout_ClearInterfaceSpecificConfiguration(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!AdaptiveTimeout_ResetAdaptiveTimeout`

**Kind:** `Function` | **Ordinal:** `12` | **RVA:** `0xAB2E0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `AdaptiveTimeout_ResetAdaptiveTimeout` in the Windows DNS client library (`dnsapi.dll`) implements adaptive timeout reset adaptive timeout; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `dnsrslvr!Cache_Flush`
- **Signature:** `void CBNT_WINAPI AdaptiveTimeout_ResetAdaptiveTimeout()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeAdaptiveTimeout_ResetAdaptiveTimeout(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!AddRefQueryBlobEx`

**Kind:** `Function` | **Ordinal:** `13` | **RVA:** `0x2E8F0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `AddRefQueryBlobEx` in the Windows DNS client library (`dnsapi.dll`) adds ref query blob extended; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_lsdqd`
- **Callers (25 across corpus):** `dnsapi!DnsNbt_ResolveAddr`, `dnsapi!DnsNbt_ResolveName`, `dnsapi!NetworkQuery_BuildNetworkQueryBlob`, `dnsapi!NetworkQuery_QueueParallelQuery`, `dnsapi!Query_AllocateQueryBlob`, `dnsapi!Query_BroadcastStart`
- **Signature:** `void CBNT_WINAPI AddRefQueryBlobEx(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing mem storage. |
| 1 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 2 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for DNS client routine `AddRefQueryBlobEx`. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    std::int32_t memVal{};
if (auto res = CbNt::Layers::DnsApi::InvokeAddRefQueryBlobEx(&memVal, "", 0ULL, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!BreakRecordsIntoBlob`

**Kind:** `RetiredStub` | **Ordinal:** `14` | **RVA:** `0x89A40` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not split a DNS record list into a packed result. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI BreakRecordsIntoBlob(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveBreakRecordsIntoBlob();
```

### `dnsapi!Coalesce_UpdateNetVersion`

**Kind:** `Function` | **Ordinal:** `15` | **RVA:** `0xAB000` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Coalesce_UpdateNetVersion` in the Windows DNS client library (`dnsapi.dll`) implements coalesce update net version; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (2 across corpus):** `dnsapi!Ip_NotifyAddressChange`, `dnsrslvr!NS_Process`
- **Signature:** `void CBNT_WINAPI Coalesce_UpdateNetVersion()`

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeCoalesce_UpdateNetVersion(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!CombineRecordsInBlob`

**Kind:** `RetiredStub` | **Ordinal:** `16` | **RVA:** `0x89B90` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not merge DNS records in a packed result. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI CombineRecordsInBlob(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveCombineRecordsInBlob();
```

### `dnsapi!CreateSendBlob`

**Kind:** `RetiredStub` | **Ordinal:** `17` | **RVA:** `0x89CE0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not build the state for transmitting a DNS message. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI CreateSendBlob(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveCreateSendBlob();
```

### `dnsapi!DeRefQueryBlobEx`

**Kind:** `Function` | **Ordinal:** `18` | **RVA:** `0x2EAB0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DeRefQueryBlobEx` in the Windows DNS client library (`dnsapi.dll`) implements de ref query blob extended; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_lsdqd`, `dnsapi!DnsApiFree`, `kernelbase!CloseHandle`, `dnsapi!Query_RemoveFromGlobalList`, `dnsapi!Dns_RecordListFree_New`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (36 across corpus):** `dnsapi!DeRefMDNSContext`, `dnsapi!DnsNbt_Cancel`, `dnsapi!DnsNbt_Close`, `dnsapi!DnsNbt_IoCompletionCallback`, `dnsapi!InProc_ProcessQueryCallback`, `dnsapi!NetworkQuery_ProcessComplete`
- **Signature:** `void CBNT_WINAPI DeRefQueryBlobEx(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing mem storage. |
| 1 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS client argument consumed by `DeRefQueryBlobEx` when dispatching through `Dns_IsCallerDns`. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_BAD_EXE_FORMAT`, `ERROR_MOD_NOT_FOUND`, `ERROR_RETRY`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::int32_t memVal{};
if (auto res = CbNt::Layers::DnsApi::InvokeDeRefQueryBlobEx(&memVal, "", 0ULL, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DelaySortDAServerlist`

**Kind:** `Function` | **Ordinal:** `19` | **RVA:** `0x6FF20` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DelaySortDAServerlist` in the Windows DNS client library (`dnsapi.dll`) implements delay sort DA serverlist; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (3 across corpus):** `dnsrslvr!HandleConfigChange`, `dnsrslvr!HandleInterfaceChangeNotification`, `dnsrslvr!HandleRouteChangeNotification`
- **Signature:** `void CBNT_WINAPI DelaySortDAServerlist()`

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDelaySortDAServerlist(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsAcquireContextHandle_A`

**Kind:** `Function` | **Ordinal:** `20` | **RVA:** `0x85CC0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsacquirecontexthandle_a)

Copies the supplied ANSI identity for a later DNS operation. Acquisition does not send a DNS update.

- **Internal Behavior / Modes:** Acquire a context with synthetic identity text; Reject a missing output address.
- **Direct Callees:** `dnsapi!Dns_CreateAPIContext`, `dnsapi!WPP_SF_Dqq`, `sspicli!SspiEncodeAuthIdentityAsStrings`, `sspicli!SspiEncodeStringsAsAuthIdentity`, `sspicli!SspiLocalFree`, `dnsapi!WPP_SF_d`
- **Signature:** `LONG CBNT_WINAPI DnsAcquireContextHandle_A(DWORD credentialFlags, PVOID credentials, PHANDLE pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credentialFlags` | `DWORD` | `in` | `4/4B` | Use TRUE for Unicode credentials and FALSE for ANSI credentials. |
| 1 | `credentials` | `PVOID` | `in, opt` | `8/4B` | Optional authentication identity in the selected encoding. |
| 2 | `pContext` | `PHANDLE` | `out` | `8/4B` | Receives the context to release with DnsReleaseContextHandle. |

- **Returns:** Returns ERROR_SUCCESS for a valid local copy or ERROR_INVALID_PARAMETER if the output address is missing.
- **Status and boundary behavior** ERROR_INVALID_PARAMETER (87).
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAcquireContextHandle_A();
```

### `dnsapi!DnsAcquireContextHandle_W`

**Kind:** `Function` | **Ordinal:** `21` | **RVA:** `0x85E40` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsacquirecontexthandle_w)

Copies the supplied Unicode identity for a later DNS operation. Acquisition does not send a DNS update.

- **Internal Behavior / Modes:** Acquire a context with synthetic identity text; Reject a missing output address.
- **Direct Callees:** `dnsapi!Dns_CreateAPIContext`, `dnsapi!WPP_SF_Dqq`, `sspicli!SspiCopyAuthIdentity`, `dnsapi!WPP_SF_d`
- **Callers (1 across corpus):** `dnsapi!DnsDhcpSrvRegisterInitEx`
- **Signature:** `LONG CBNT_WINAPI DnsAcquireContextHandle_W(DWORD credentialFlags, PVOID credentials, PHANDLE pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `credentialFlags` | `DWORD` | `in` | `4/4B` | Use TRUE for Unicode credentials and FALSE for ANSI credentials. |
| 1 | `credentials` | `PVOID` | `in, opt` | `8/4B` | Optional authentication identity in the selected encoding. |
| 2 | `pContext` | `PHANDLE` | `out` | `8/4B` | Receives the context to release with DnsReleaseContextHandle. |

- **Returns:** Returns ERROR_SUCCESS for a valid local copy or ERROR_INVALID_PARAMETER if the output address is missing.
- **Status and boundary behavior** ERROR_INVALID_PARAMETER (87).
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAcquireContextHandle_W();
```

### `dnsapi!DnsAddrArrayAddAddr`

**Kind:** `RetiredStub` | **Ordinal:** `22` | **RVA:** `0x89E30` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not append a DNS address to a caller-supplied array. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAddrArrayAddAddr(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAddrArrayAddAddr();
```

### `dnsapi!DnsAddrArrayAddIp4`

**Kind:** `RetiredStub` | **Ordinal:** `23` | **RVA:** `0x89F80` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not append an IPv4 address to a DNS address array. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAddrArrayAddIp4(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAddrArrayAddIp4();
```

### `dnsapi!DnsAddrArrayCreate`

**Kind:** `RetiredStub` | **Ordinal:** `24` | **RVA:** `0x8A0D0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not allocate an array for DNS addresses. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAddrArrayCreate(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAddrArrayCreate();
```

### `dnsapi!DnsAddrBuildFromDnsRecord`

**Kind:** `RetiredStub` | **Ordinal:** `25` | **RVA:** `0x8A220` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not extract an address from a DNS resource record. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAddrBuildFromDnsRecord(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAddrBuildFromDnsRecord();
```

### `dnsapi!DnsAllocateRecord`

**Kind:** `RetiredStub` | **Ordinal:** `26` | **RVA:** `0x8A370` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not allocate a DNS resource record. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAllocateRecord(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAllocateRecord();
```

### `dnsapi!DnsApiAlloc`

**Kind:** `Function` | **Ordinal:** `27` | **RVA:** `0x409C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsApiAlloc` in the Windows DNS client library (`dnsapi.dll`) implements API alloc; invokes `ntdll!RtlAllocateHeap`, `dnsapi!WPP_SF_i`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `dnsapi!WPP_SF_i`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (10 across corpus):** `mswsock!CopyServEntry`, `mswsock!GetAnsiNameRnR`, `mswsock!GetServerAndProtocolsFromString`, `mswsock!RnrCtx_Create`, `mswsock!Rnr_DoDnsLookup`, `mswsock!SaBlob_Create`
- **Signature:** `void* CBNT_WINAPI DnsApiAlloc(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsApiAlloc(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsApiAllocZero`

**Kind:** `Function` | **Ordinal:** `28` | **RVA:** `0x409C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsApiAllocZero` in the Windows DNS client library (`dnsapi.dll`) implements API alloc zero; invokes `ntdll!RtlAllocateHeap`, `dnsapi!WPP_SF_i`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `dnsapi!WPP_SF_i`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (10 across corpus):** `mswsock!CopyServEntry`, `mswsock!GetAnsiNameRnR`, `mswsock!GetServerAndProtocolsFromString`, `mswsock!RnrCtx_Create`, `mswsock!Rnr_DoDnsLookup`, `mswsock!SaBlob_Create`
- **Signature:** `void* CBNT_WINAPI DnsApiAllocZero(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsApiAllocZero(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsApiFree`

**Kind:** `Function` | **Ordinal:** `29` | **RVA:** `0x283D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsApiFree` in the Windows DNS client library (`dnsapi.dll`) implements API free; invokes `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (319 across corpus):** `dnsapi!CallbackContext::~CallbackContext`, `dnsapi!WnfParams::~WnfParams`, `dnsapi!DdrServerNode::CreateInstance`, `dnsapi!DnsGetDdrInfoCallbackV1`, `dnsapi!DnsGetDdrInfoCallbackV2`
- **Signature:** `void CBNT_WINAPI DnsApiFree(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsApiFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsApiHeapReset`

**Kind:** `RetiredStub` | **Ordinal:** `30` | **RVA:** `0x8A4C0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not reset the DNS API's allocation heap. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsApiHeapReset(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsApiHeapReset();
```

### `dnsapi!DnsApiOnNetworkChange`

**Kind:** `Function` | **Ordinal:** `31` | **RVA:** `0x6F160` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsApiOnNetworkChange` in the Windows DNS client library (`dnsapi.dll`) implements API on network change; invokes `dnsapi!WPP_SF_i`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Type & 0xF`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!WPP_SF_i`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsCleanupUdpSocketsCache`, `dnsapi!DnsCleanupTcpConnectionsEx`, `dnsapi!DotCacheCleanupIdleConnections`, `dnsapi!DnsCleanupDdrAsync`
- **Callers (7 across corpus):** `dnsrslvr!DnsFlushResolverCacheInternal`, `dnsrslvr!HandleInterfaceChangeNotification`, `dnsrslvr!HandleRADnsConfigChangeNotification`, `dnsrslvr!HandleRouteChangeNotification`, `dnsrslvr!Ip_NotifyThread`, `dnsrslvr!NotifyThread`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsApiOnNetworkChange(std::uint64_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsApiOnNetworkChange(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsApiRealloc`

**Kind:** `Function` | **Ordinal:** `32` | **RVA:** `0x83FC0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsApiRealloc` in the Windows DNS client library (`dnsapi.dll`) implements API realloc; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `kernelbase!GetProcessHeap`, `ntdll!RtlReAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `void* CBNT_WINAPI DnsApiRealloc(void* mem, std::size_t dwBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |
| 1 | `dwBytes` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of bytes. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsApiRealloc(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsApiSetDebugGlobals`

**Kind:** `RetiredStub` | **Ordinal:** `33` | **RVA:** `0x8A610` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not change DNS diagnostic settings. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsApiSetDebugGlobals(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsApiSetDebugGlobals();
```

### `dnsapi!DnsAsyncRegisterHostAddrs`

**Kind:** `RetiredStub` | **Ordinal:** `34` | **RVA:** `0x8A760` | **CC:** `stdcall` | **x86 stack:** `40B`

On Build 26340, this entry does not queue asynchronous registration of host addresses. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 40 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAsyncRegisterHostAddrs(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 7 | `unused8` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 8 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 8 | `unused9` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 9 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 9 | `unused10` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 10 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAsyncRegisterHostAddrs();
```

### `dnsapi!DnsAsyncRegisterInit`

**Kind:** `RetiredStub` | **Ordinal:** `35` | **RVA:** `0x8A8B0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not initialize asynchronous DNS registration. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsAsyncRegisterInit(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsAsyncRegisterInit();
```

### `dnsapi!DnsAsyncRegisterTerm`

**Kind:** `Function` | **Ordinal:** `36` | **RVA:** `0x8AA00` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsAsyncRegisterTerm` in the Windows DNS client library (`dnsapi.dll`) implements async register term; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsAsyncRegisterTerm()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsAsyncRegisterTerm();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsBuildDotHost`

**Kind:** `RetiredStub` | **Ordinal:** `37` | **RVA:** `0x8AB50` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not combine a host label and suffix into a dotted name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsBuildDotHost(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsBuildDotHost();
```

### `dnsapi!DnsCancelQuery`

**Kind:** `Function` | **Ordinal:** `38` | **RVA:** `0x84300` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnscancelquery)

The DnsCancelQuery function can be used to cancel a pending query to the DNS namespace.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `dnsapi!ResolverAddRefQueryBlob`, `ntdll!RtlLeaveCriticalSection`, `dnsapi!McTemplateU0z_EtwEventWriteTransfer`, `dnsapi!ResolverQueryCancel`, `dnsapi!ResolverDeRefQueryBlob`, `dnsapi!AddRefRpcAsyncContext`, `rpcrt4!RpcAsyncCancelCall`, `dnsapi!Rpc_QueryComplete`, `dnsapi!DeRefRpcAsyncContext`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (13 across corpus):** `dnsapi!BrowseContext::CancelQuery`, `dnsapi!ResolveContext::CancelQuery`, `dnsapi!DnsCancelQueryRaw`, `dnsapi!DnsGetDdrInfoCancel`, `dnsrslvr!ZtProbeNode::CancelProbe`, `dnsrslvr!ZtProbeNode::SendProbe`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCancelQuery(void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCancelHandle` | `void*` | `in` | `8/4B` | A pointer to a DNS_QUERY_CANCEL structure used to cancel an asynchronous DNS query. The structure must have been returned in the pCancelHandle parameter of a previous call to DnsQueryEx . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, it returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsCancelQuery(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsCancelQueryRaw`

**Kind:** `Function` | **Ordinal:** `39` | **RVA:** `0xC0CA0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsCancelQueryRaw` in the Windows DNS client library (`dnsapi.dll`) cancels query raw; invokes `dnsapi!WPP_SF_q`, `dnsapi!DnsCancelQuery`, `dnsapi!WPP_SF_d`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!DnsCancelQuery`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `dnsrslvr!DnsFwCleanup`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCancelQueryRaw(void* cancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cancelHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing cancel handle storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsCancelQueryRaw(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsCheckNrptRuleIntegrity`

**Kind:** `RetiredStub` | **Ordinal:** `40` | **RVA:** `0x8ACA0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not validate the integrity of a name-resolution policy rule. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCheckNrptRuleIntegrity(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCheckNrptRuleIntegrity();
```

### `dnsapi!DnsCheckNrptRules`

**Kind:** `RetiredStub` | **Ordinal:** `41` | **RVA:** `0x8ADF0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not evaluate the configured name-resolution policy rules. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCheckNrptRules(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCheckNrptRules();
```

### `dnsapi!DnsCleanupTcpConnections`

**Kind:** `RetiredStub` | **Ordinal:** `42` | **RVA:** `0x8AF40` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not release cached DNS TCP connections. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsCleanupTcpConnections(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCleanupTcpConnections();
```

### `dnsapi!DnsConnectionDeletePolicyEntries`

**Kind:** `Function` | **Ordinal:** `43` | **RVA:** `0xB6C60` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionDeletePolicyEntries` in the Windows DNS client library (`dnsapi.dll`) implements connection delete policy entries; invokes `dnsapi!WPP_SF_d`, `dnsapi!DnsConnectionDeletePolicyEntriesCommon`, `dnsapi!ReleaseDnsRpcBindingHandle`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_d`, `dnsapi!DnsConnectionDeletePolicyEntriesCommon`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!Dns_ConnectionDeletePolicyEntriesPrivate`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `dnsapi!R_DnsDeleteConnectionPolicyInfo`, `dnsapi!TraceRpcException`
- **Callers (1 across corpus):** `winhttp!ConnectionDeletePolicyEntries`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionDeletePolicyEntries(std::uint32_t policyEntryTag)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyEntryTag` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying policy entry tag. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionDeletePolicyEntries(0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionDeletePolicyEntriesByAppSid`

**Kind:** `Function` | **Ordinal:** `44` | **RVA:** `0xB6DE0` | **CC:** `stdcall` | **Min Build:** `26340`

Routine `DnsConnectionDeletePolicyEntriesByAppSid` in the Windows DNS client library (`dnsapi.dll`) implements connection delete policy entries by app SID; invokes `dnsapi!WPP_SF_dq`, `dnsapi!WxIsSidBufferParamsValid`, `dnsapi!DnsConnectionDeletePolicyEntriesCommon`; reports status codes such as `ERROR_CALL_NOT_IMPLEMENTED`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_dq`, `dnsapi!WxIsSidBufferParamsValid`, `dnsapi!DnsConnectionDeletePolicyEntriesCommon`, `dnsapi!WPP_SF_d`, `dnsapi!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `winhttp!ConnectionDeletePolicyEntries`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionDeletePolicyEntriesByAppSid(std::uint32_t flags, std::uint8_t* outputData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionDeletePolicyEntriesByAppSid(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionDeletePolicyEntriesPrivate`

**Kind:** `Function` | **Ordinal:** `45` | **RVA:** `0xB6EC0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsConnectionDeletePolicyEntriesPrivate` in the Windows DNS client library (`dnsapi.dll`) implements connection delete policy entries private; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `dnsapi!Dns_ConnectionDeletePolicyEntriesPrivate`
- **Callers (1 across corpus):** `dnsrslvr!R_DnsDeleteConnectionPolicyInfo`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionDeletePolicyEntriesPrivate(std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionDeletePolicyEntriesPrivate(0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionDeleteProxyInfo`

**Kind:** `Function` | **Ordinal:** `46` | **RVA:** `0xB7020` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsConnectionDeleteProxyInfo` in the Windows DNS client library (`dnsapi.dll`) implements connection delete proxy info; invokes `dnsapi!WPP_SF_Sd`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Sd`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`, `dnsapi!WxOpenRegistryKey`, `dnsapi!CWxString::Format`, `kernelbase!RegDeleteKeyExW`, `kernelbase!RegQueryInfoKeyA`, `dnsapi!WPP_SF_S`, `kernelbase!RegCloseKey`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionDeleteProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionDeleteProxyInfo(L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionFreeNameList`

**Kind:** `Function` | **Ordinal:** `47` | **RVA:** `0xB7030` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionFreeNameList` in the Windows DNS client library (`dnsapi.dll`) implements connection free name list; invokes `dnsapi!WPP_SF_q`, `dnsapi!WxFreeHeapEx`, `dnsapi!WPP_SF_`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!WxFreeHeapEx`, `dnsapi!WPP_SF_`
- **Callers (1 across corpus):** `winhttp!WinHttpConnectionFreeNameList`
- **Signature:** `void CBNT_WINAPI DnsConnectionFreeNameList(void* pNameList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNameList` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving name list on output. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionFreeNameList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsConnectionFreeProxyInfo`

**Kind:** `Function` | **Ordinal:** `48` | **RVA:** `0x666B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionFreeProxyInfo` in the Windows DNS client library (`dnsapi.dll`) implements connection free proxy info; invokes `dnsapi!_FreeProxyInfo`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!_FreeProxyInfo`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`
- **Signature:** `void CBNT_WINAPI DnsConnectionFreeProxyInfo(void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionFreeProxyInfo(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsConnectionFreeProxyInfoEx`

**Kind:** `Function` | **Ordinal:** `49` | **RVA:** `0x52F60` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionFreeProxyInfoEx` in the Windows DNS client library (`dnsapi.dll`) implements connection free proxy info extended; invokes `dnsapi!WxConnectionFreeProxyInfo`, `dnsapi!WxHeapFree<unsigned short>`, `kernelbase!CloseHandle`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WxConnectionFreeProxyInfo`, `dnsapi!WxHeapFree<unsigned short>`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (1 across corpus):** `winhttp!ConnectionManagerResolver::GetProxyForUrl`
- **Signature:** `void CBNT_WINAPI DnsConnectionFreeProxyInfoEx(void* pProxyInfoEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfoEx` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing proxy info ex storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionFreeProxyInfoEx(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsConnectionFreeProxyList`

**Kind:** `Function` | **Ordinal:** `50` | **RVA:** `0xB70B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionFreeProxyList` in the Windows DNS client library (`dnsapi.dll`) implements connection free proxy list; invokes `dnsapi!WPP_SF_q`, `dnsapi!_FreeProxyInfo`, `dnsapi!WxFreeHeapEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!_FreeProxyInfo`, `dnsapi!WxFreeHeapEx`, `dnsapi!WPP_SF_`
- **Signature:** `void CBNT_WINAPI DnsConnectionFreeProxyList(void* pProxyList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy list storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionFreeProxyList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsConnectionGetHandleForHostUrlPrivate`

**Kind:** `Function` | **Ordinal:** `51` | **RVA:** `0x50F60` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsConnectionGetHandleForHostUrlPrivate` in the Windows DNS client library (`dnsapi.dll`) implements connection get handle for host URL private; invokes `dnsapi!WPP_SF_SS`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reports status codes such as `S_OK`, `ERROR_CALL_NOT_IMPLEMENTED`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_SS`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `dnsapi!DnsConnectionManager::InitializeOnce`, `dnsapi!DnsConnectionManager::GetConnectionHandleForUrl`, `dnsapi!WPP_SF_d`, `dnsapi!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `dnsapi!FixNetworkInfoForConnectionPolicy`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetHandleForHostUrlPrivate(const wchar_t* wideText, const wchar_t* stringCopy_W, void* context, std::uint32_t flags, std::uint32_t* outValue, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 1 | `stringCopy_W` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying string copy w. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `DnsConnectionGetHandleForHostUrlPrivate` directly into `GetConnectionHandleForUrl` (slot 4) during DNS query or adapter configuration processing. |
| 5 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_CALL_NOT_IMPLEMENTED`
```cpp
std::uint32_t outValueVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetHandleForHostUrlPrivate(L"", L"", nullptr, 0U, &outValueVal, &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionGetNameList`

**Kind:** `Function` | **Ordinal:** `52` | **RVA:** `0xB70C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionGetNameList` in the Windows DNS client library (`dnsapi.dll`) implements connection get name list; invokes `dnsapi!WPP_SF_q`, `dnsapi!_OpenProxyRegistryKey`, `kernelbase!RegQueryInfoKeyA`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!_OpenProxyRegistryKey`, `kernelbase!RegQueryInfoKeyA`, `dnsapi!WxAllocZero<unsigned char,WxHeapAllocator>`, `kernelbase!RegEnumKeyExW`, `dnsapi!WPP_SF_d`, `dnsapi!WX_WIN32_FROM_HR`, `dnsapi!WxFreeHeapEx`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetNameList(void* pNameList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNameList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing name list storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NO_MORE_ITEMS`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetNameList(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionGetProxyInfo`

**Kind:** `Function` | **Ordinal:** `53` | **RVA:** `0x64D00` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsConnectionGetProxyInfo` in the Windows DNS client library (`dnsapi.dll`) implements connection get proxy info; invokes `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`, `dnsapi!CWxString::Format`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`, `dnsapi!CWxString::Format`, `kernelbase!RegOpenKeyExW`, `kernelbase!RegCloseKey`, `dnsapi!WX_WIN32_FROM_HR`, `dnsapi!CWxString::_Release`, `dnsapi!WPP_SF_d`, `dnsapi!WPP_SF_Sdq`, `dnsapi!WPP_SF_qSDlq`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 2 | `pProxyInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetProxyInfo(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionGetProxyInfoForHostUrl`

**Kind:** `Function` | **Ordinal:** `54` | **RVA:** `0xB70D0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsConnectionGetProxyInfoForHostUrl` in the Windows DNS client library (`dnsapi.dll`) implements connection get proxy info for host URL; invokes `dnsapi!DnsConnectionGetProxyInfoForHostUrlEx`, `dnsapi!WX_WIN32_FROM_HR`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~23 decompiled lines.
- **Direct Callees:** `dnsapi!DnsConnectionGetProxyInfoForHostUrlEx`, `dnsapi!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetProxyInfoForHostUrl(const wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, void* pProxyInfoEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszHostUrl` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz host url. |
| 1 | `pSelectionContext` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing selection context storage. |
| 2 | `dwSelectionContextLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of selection context length. |
| 3 | `dwExplicitInterfaceIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying explicit interface index. |
| 4 | `pProxyInfoEx` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info ex storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetProxyInfoForHostUrl(L"", nullptr, 0U, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionGetProxyInfoForHostUrlEx`

**Kind:** `Function` | **Ordinal:** `55` | **RVA:** `0x41A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsConnectionGetProxyInfoForHostUrlEx` in the Windows DNS client library (`dnsapi.dll`) implements connection get proxy info for host URL extended; invokes `dnsapi!DnsConnectionManager::InitializeOnce`, `dnsapi!DnsConnectionManager::GetConnectionConfigForUrl`, `dnsapi!WX_WIN32_FROM_HR`; reports status codes such as `S_OK`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~33 decompiled lines.
- **Direct Callees:** `dnsapi!DnsConnectionManager::InitializeOnce`, `dnsapi!DnsConnectionManager::GetConnectionConfigForUrl`, `dnsapi!WX_WIN32_FROM_HR`
- **Callers (2 across corpus):** `dnsapi!DnsConnectionGetProxyInfoForHostUrl`, `winhttp!ConnectionManagerResolver::GetProxyForUrl`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetProxyInfoForHostUrlEx(wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, std::uint16_t* outputWords, void* pProxyInfoEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszHostUrl` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for pwsz host url. |
| 1 | `pSelectionContext` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing selection context storage. |
| 2 | `dwSelectionContextLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of selection context length. |
| 3 | `dwExplicitInterfaceIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying explicit interface index. |
| 4 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 5 | `pProxyInfoEx` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info ex storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
wchar_t pwszHostUrlBuf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetProxyInfoForHostUrlEx(pwszHostUrlBuf, nullptr, 0U, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionGetProxyList`

**Kind:** `Function` | **Ordinal:** `56` | **RVA:** `0xB7120` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsConnectionGetProxyList` in the Windows DNS client library (`dnsapi.dll`) implements connection get proxy list; invokes `dnsapi!WPP_SF_Sq`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Sq`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`, `dnsapi!WxOpenRegistryKey`, `kernelbase!RegQueryInfoKeyA`, `dnsapi!WxAllocZero<unsigned char,WxHeapAllocator>`, `kernelbase!RegEnumKeyExW`, `dnsapi!WxGetRegistryDword`, `dnsapi!WxGetRegistryString`, `dnsapi!CWxString::ExtendBuffer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionGetProxyList(const wchar_t* pwszConnectionName, void* pProxyList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `pProxyList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy list storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NO_MORE_ITEMS`, `EINVAL`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionGetProxyList(L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionSetPolicyEntries`

**Kind:** `Function` | **Ordinal:** `57` | **RVA:** `0xB7130` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsConnectionSetPolicyEntries` in the Windows DNS client library (`dnsapi.dll`) implements connection set policy entries; invokes `dnsapi!DnsConnectionSetPolicyEntriesCommon`, `dnsapi!WPP_SF_dq`, `dnsapi!WPP_SF_`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsConnectionSetPolicyEntriesCommon`, `dnsapi!WPP_SF_dq`, `dnsapi!WPP_SF_`, `dnsapi!WxIsSidBufferParamsValid`, `dnsapi!WPP_SF_d`, `dnsapi!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `winhttp!ConnectionSetPolicyEntries`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionSetPolicyEntries(std::uint32_t policyEntryTag, void* pPolicyEntryList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `policyEntryTag` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying policy entry tag. |
| 1 | `pPolicyEntryList` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy entry list storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionSetPolicyEntries(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionSetPolicyEntriesPrivate`

**Kind:** `Function` | **Ordinal:** `58` | **RVA:** `0xB7280` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsConnectionSetPolicyEntriesPrivate` in the Windows DNS client library (`dnsapi.dll`) implements connection set policy entries private; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `dnsapi!Dns_ConnectionSetPolicyEntriesPrivate`
- **Callers (1 across corpus):** `dnsrslvr!R_DnsSetConnectionPolicyInfo`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionSetPolicyEntriesPrivate(std::uint32_t flags, void* context, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionSetPolicyEntriesPrivate(0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionSetProxyInfo`

**Kind:** `Function` | **Ordinal:** `59` | **RVA:** `0xB73E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsConnectionSetProxyInfo` in the Windows DNS client library (`dnsapi.dll`) implements connection set proxy info; invokes `dnsapi!WPP_SF_Sdq`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Sdq`, `dnsapi!_OpenProxyRegistryKey`, `dnsapi!_NormalizeConnectionName`, `dnsapi!_CheckForDuplicateFriendlyName`, `dnsapi!WxOpenRegistryKey`, `dnsapi!CWxString::Format`, `kernelbase!RegDeleteKeyExW`, `kernelbase!RegSetValueExW`, `dnsapi!WxSetRegistryString`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionSetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 2 | `pProxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionSetProxyInfo(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsConnectionUpdateIfIndexTable`

**Kind:** `Function` | **Ordinal:** `60` | **RVA:** `0x47F0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsConnectionUpdateIfIndexTable` in the Windows DNS client library (`dnsapi.dll`) implements connection update if index table; invokes `dnsapi!DnsConnectionManager::InitializeOnce`, `dnsapi!DnsConnectionManager::ConnectionUpdateIfIndexTable`, `dnsapi!WX_WIN32_FROM_HR`; reports status codes such as `S_OK`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~20 decompiled lines.
- **Direct Callees:** `dnsapi!DnsConnectionManager::InitializeOnce`, `dnsapi!DnsConnectionManager::ConnectionUpdateIfIndexTable`, `dnsapi!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `winhttp!ConnectionUpdateIfIndexTable`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsConnectionUpdateIfIndexTable(void* pConnectionIfIndexEntries)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pConnectionIfIndexEntries` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection if index entries storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsConnectionUpdateIfIndexTable(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsCopyStringEx`

**Kind:** `RetiredStub` | **Ordinal:** `61` | **RVA:** `0x8B090` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not copy or convert a DNS string into the destination. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCopyStringEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCopyStringEx();
```

### `dnsapi!DnsCreateReverseNameStringForIpAddress`

**Kind:** `RetiredStub` | **Ordinal:** `62` | **RVA:** `0x8B1E0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not construct a reverse lookup name for an IP address. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCreateReverseNameStringForIpAddress(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCreateReverseNameStringForIpAddress();
```

### `dnsapi!DnsCreateStandardDnsNameCopy`

**Kind:** `RetiredStub` | **Ordinal:** `63` | **RVA:** `0x8B330` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not allocate a normalized copy of a DNS name. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCreateStandardDnsNameCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCreateStandardDnsNameCopy();
```

### `dnsapi!DnsCreateStringCopy`

**Kind:** `RetiredStub` | **Ordinal:** `64` | **RVA:** `0x8B480` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not allocate a copy of the input text. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsCreateStringCopy(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsCreateStringCopy();
```

### `dnsapi!DnsDeRegisterLocal`

**Kind:** `RetiredStub` | **Ordinal:** `65` | **RVA:** `0x8B5D0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not remove a local DNS registration. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDeRegisterLocal(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDeRegisterLocal();
```

### `dnsapi!DnsDeleteSettings`

**Kind:** `Function` | **Ordinal:** `66` | **RVA:** `0x82590` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsDeleteSettings` in the Windows DNS client library (`dnsapi.dll`) deletes settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `nshdnsclient!NshDnsDeleteGlobal`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsDeleteSettings(std::uint64_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDeleteSettings(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDeleteWellKnownServerProperty`

**Kind:** `Function` | **Ordinal:** `67` | **RVA:** `0x826D0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsDeleteWellKnownServerProperty` in the Windows DNS client library (`dnsapi.dll`) deletes well known server property; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `nshdnsclient!NshDnsDeleteEncryption`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsDeleteWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsDeleteWellKnownServerProperty` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDeleteWellKnownServerProperty(0ULL, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpRegisterAddrs`

**Kind:** `Function` | **Ordinal:** `68` | **RVA:** `0x41DF0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsDhcpRegisterAddrs` in the Windows DNS client library (`dnsapi.dll`) implements dhcp register addrs; invokes `dnsapi!DnsDhcpTriggerAdapterRegistration`, `kernelbase!SetEvent`, `dnsapi!WPP_SF_qSSqD`; reaches syscall(s) `NtSetEvent`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `dnsapi!DnsDhcpTriggerAdapterRegistration`, `kernelbase!SetEvent`, `dnsapi!WPP_SF_qSSqD`
- **Syscall Reach:** `NtSetEvent`
- **Callers (4 across corpus):** `dhcpcore!DhcpDynDnsDeregisterAdapter`, `dhcpcore!DhcpDynDnsRegisterAdapter`, `dhcpcore6!Dhcpv6DynDnsDeregisterAdapter`, `dhcpcore6!Dhcpv6DynDnsRegisterAdapter`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsDhcpRegisterAddrs(std::uintptr_t param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in` | `8/4B` | `std::uintptr_t` DNS query or adapter configuration argument consumed by `DnsDhcpRegisterAddrs` when dispatching through `DnsDhcpTriggerAdapterRegistration`. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpRegisterAddrs(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpRegisterHostAddrs`

**Kind:** `RetiredStub` | **Ordinal:** `69` | **RVA:** `0x8B720` | **CC:** `stdcall` | **x86 stack:** `40B`

On Build 26340, this entry does not register host addresses on behalf of a DHCP client. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 40 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpRegisterHostAddrs(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 7 | `unused8` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 8 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 8 | `unused9` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 9 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 9 | `unused10` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 10 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDhcpRegisterHostAddrs();
```

### `dnsapi!DnsDhcpRegisterInit`

**Kind:** `Function` | **Ordinal:** `70` | **RVA:** `0x7FC80` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsDhcpRegisterInit` in the Windows DNS client library (`dnsapi.dll`) implements dhcp register init; invokes `dnsapi!DnsQueryConfigDword`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!DnsQueryConfigDword`
- **Callers (1 across corpus):** `dhcpcore!SystemInitialize`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsDhcpRegisterInit()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpRegisterInit();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpRegisterTerm`

**Kind:** `Function` | **Ordinal:** `71` | **RVA:** `0x7FCB0` | **CC:** `stdcall` | **x86 stack:** `0B`

Build 26340 `DNS client resolver` constant-return stub for `dhcp register term` in `dnsapi.dll`: returns `0` (`ERROR_SUCCESS` / `S_OK` / `FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `0`.
- **Callers (1 across corpus):** `dhcpcore!DhcpCleanup`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsDhcpRegisterTerm()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpRegisterTerm();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpRemoveRegistrations`

**Kind:** `Function` | **Ordinal:** `72` | **RVA:** `0x7FCC0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsDhcpRemoveRegistrations` in the Windows DNS client library (`dnsapi.dll`) implements dhcp remove registrations; invokes `dnsapi!WPP_SF_`, `dnsapi!DnsResolverOp`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!DnsResolverOp`, `dnsapi!WPP_SF_d`
- **Callers (1 across corpus):** `dhcpcore!RpcSrvRemoveDnsRegistrations`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsDhcpRemoveRegistrations()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpRemoveRegistrations();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpSrvRegisterHostAddr`

**Kind:** `RetiredStub` | **Ordinal:** `73` | **RVA:** `0x8B870` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not submit a DHCP server's host-address registration. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpSrvRegisterHostAddr(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDhcpSrvRegisterHostAddr();
```

### `dnsapi!DnsDhcpSrvRegisterHostAddrEx`

**Kind:** `Function` | **Ordinal:** `74` | **RVA:** `0x808C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsDhcpSrvRegisterHostAddrEx` in the Windows DNS client library (`dnsapi.dll`) implements dhcp srv register host addr extended; invokes `dnsapi!DhcpSrv_RegisterHostAddr`; reports status codes such as `ERROR_INVALID_PARAMETER`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `dnsapi!DhcpSrv_RegisterHostAddr`
- **Callers (1 across corpus):** `dnsapi!DnsDhcpSrvRegisterHostNameEx`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsDhcpSrvRegisterHostAddrEx(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsDhcpSrvRegisterHostAddrEx` to read DNS query or adapter configuration fields. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpSrvRegisterHostAddrEx(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpSrvRegisterHostName`

**Kind:** `RetiredStub` | **Ordinal:** `75` | **RVA:** `0x8B9C0` | **CC:** `stdcall` | **x86 stack:** `48B`

On Build 26340, this entry does not submit a DHCP server's host-name registration. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 48 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpSrvRegisterHostName(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10, std::uintptr_t unused11, std::uintptr_t unused12)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 7 | `unused8` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 8 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 8 | `unused9` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 9 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 9 | `unused10` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 10 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 10 | `unused11` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 11 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 11 | `unused12` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 12 of 12, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDhcpSrvRegisterHostName();
```

### `dnsapi!DnsDhcpSrvRegisterHostNameEx`

**Kind:** `Function` | **Ordinal:** `76` | **RVA:** `0x80930` | **CC:** `stdcall` | **x86 stack:** `60B`

Routine `DnsDhcpSrvRegisterHostNameEx` in the Windows DNS client library (`dnsapi.dll`) implements dhcp srv register host name extended; invokes `ucrtbase!memset`, `dnsapi!Dns_CreateIpArray`, `ucrtbase!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_CreateIpArray`, `ucrtbase!memmove`, `dnsapi!DnsAddrArray_CreateFromIp4Array`, `dnsapi!DnsAddr_BuildFromIp4`, `dnsapi!DnsDhcpSrvRegisterHostAddrEx`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `mprddm!sub_1800582B0`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsDhcpSrvRegisterHostNameEx(HostAddrEntry20 hostAddress, const wchar_t* hostName, std::uint32_t leaseTime, std::uint32_t flags, void* callback, void* callbackParam, const wchar_t* dnsServerName, std::uint32_t serverCount, std::int32_t doForward, std::int32_t doReverse, void* credentials)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hostAddress` | `HostAddrEntry20` | `in` | `20/20B` | By-value 20-byte DNS host-address entry (`HostAddrEntry20`) specifying host address. |
| 1 | `hostName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying host name. |
| 2 | `leaseTime` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying lease time. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 5 | `callbackParam` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback param storage. |
| 6 | `dnsServerName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying dns server name. |
| 7 | `serverCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of server count. |
| 8 | `doForward` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying do forward. |
| 9 | `doReverse` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying do reverse. |
| 10 | `credentials` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing credentials storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpSrvRegisterHostNameEx(CbNt::Layers::HostAddrEntry20{}, L"", 0U, 0U, nullptr, nullptr, L"", 0U, 0, 0, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDhcpSrvRegisterInit`

**Kind:** `RetiredStub` | **Ordinal:** `77` | **RVA:** `0x8BB10` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not initialize registration on behalf of a DHCP server. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpSrvRegisterInit(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDhcpSrvRegisterInit();
```

### `dnsapi!DnsDhcpSrvRegisterInitEx`

**Kind:** `Function` | **Ordinal:** `78` | **RVA:** `0x80AA0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsDhcpSrvRegisterInitEx` in the Windows DNS client library (`dnsapi.dll`) implements dhcp srv register init extended; invokes `ntdll!RtlEnterCriticalSection`, `kernelbase!CreateEventW`, `kernelbase!GetLastError`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `kernelbase!CreateEventW`, `kernelbase!GetLastError`, `kernelbase!CreateSemaphoreExW`, `ntdll!RtlInitializeCriticalSection`, `dnsapi!DhcpSrv_InitializeQueues`, `dnsapi!DnsAcquireContextHandle_W`, `dnsapi!Dns_AllocateCredentials`, `dnsapi!Dns_RefreshSSpiCredentialsHandle`, `kernel32!CreateThreadStub`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `mprddm!sub_1800561F4`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpSrvRegisterInitEx(void* objectContext, std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ALREADY_EXISTS`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_INVALID_NAME`, `ERROR_BAD_PATHNAME`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_REPARSE_OBJECT`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpSrvRegisterInitEx(nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsDhcpSrvRegisterInitialize`

**Kind:** `RetiredStub` | **Ordinal:** `79` | **RVA:** `0x8BC60` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not prepare the DHCP server's DNS update state. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDhcpSrvRegisterInitialize(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDhcpSrvRegisterInitialize();
```

### `dnsapi!DnsDhcpSrvRegisterTerm`

**Kind:** `Function` | **Ordinal:** `80` | **RVA:** `0x80DE0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsDhcpSrvRegisterTerm` in the Windows DNS client library (`dnsapi.dll`) implements dhcp srv register term; invokes `dnsapi!WPP_SF_`, `ntdll!RtlEnterCriticalSection`, `kernelbase!SetEvent`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`, `WaitForSingleObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `WaitForSingleObject`, `Critical Section`, `Event / Wait`
- **Direct Callees:** `dnsapi!WPP_SF_`, `ntdll!RtlEnterCriticalSection`, `kernelbase!SetEvent`, `kernelbase!WaitForSingleObject`, `kernelbase!CloseHandle`, `dnsapi!DhcpSrv_PrivateCleanup`, `dnsapi!Dns_TimeoutSecurityContextList`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `mprddm!sub_1800593C4`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsDhcpSrvRegisterTerm()`

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `WAIT_ABANDONED`, `WAIT_OBJECT_0`, `WAIT_TIMEOUT`, `WAIT_FAILED`, `WAIT_IO_COMPLETION`, `ERROR_ALERTED`, `ERROR_SXS_CORRUPT_ACTIVATION_STACK`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDhcpSrvRegisterTerm();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsDisableIdnEncoding`

**Kind:** `Function` | **Ordinal:** `81` | **RVA:** `0x88E70` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsDisableIdnEncoding` in the Windows DNS client library (`dnsapi.dll`) disables idn encoding; invokes `dnsapi!DnsValidateName_W`, `dnsapi!StringCbCopyW`, `dnsapi!StringCbLengthW`; reaches syscall(s) `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsValidateName_W`, `dnsapi!StringCbCopyW`, `dnsapi!StringCbLengthW`, `dnsapi!DnsGetPolicyTableInfo`, `dnsapi!wcsicmp_ThatWorks`, `rpcrt4!UuidCreate`, `dnsapi!Dns_GuidToString`, `dnsapi!CreatePersistedRegistryKeyHelper`, `kernelbase!RegCreateKeyExW`, `kernelbase!RegSetValueExW`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (2 across corpus):** `netjoin!NetpDisableIDNEncoding`, `netjoin!NetpJoinDomainOnDs`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDisableIdnEncoding(std::int32_t value, const wchar_t* text)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `text` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying text. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `DNS_ERROR_NUMERIC_NAME`, `DNS_ERROR_NON_RFC_NAME`, `DNS_ERROR_INVALID_NAME_CHAR`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_BADKEY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsDisableIdnEncoding(0, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsDowncaseDnsNameLabel`

**Kind:** `RetiredStub` | **Ordinal:** `82` | **RVA:** `0x8BDB0` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not convert a DNS name label to lowercase. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsDowncaseDnsNameLabel(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsDowncaseDnsNameLabel();
```

### `dnsapi!DnsExtractRecordsFromMessage_UTF8`

**Kind:** `Function` | **Ordinal:** `83` | **RVA:** `0x68720` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsextractrecordsfrommessage_utf8)

The DnsExtractRecordsFromMessage function type extracts resource records (RR) from a DNS message, and stores those records in a DNS_RECORD structure.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Dns_ExtractRecordsFromBuffer`
- **Signature:** `std::int32_t CBNT_WINAPI DnsExtractRecordsFromMessage_UTF8(void* pDnsBuffer, std::uint16_t wMessageLength, void* ppRecord)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDnsBuffer` | `void*` | `in` | `8/4B` | A pointer to a DNS_MESSAGE_BUFFER structure that contains the DNS response message. |
| 1 | `wMessageLength` | `std::uint16_t` | `in` | `2/2B` | The size, in bytes, of the message in pDnsBuffer . |
| 2 | `ppRecord` | `void*` | `out` | `8/4B` | A pointer to a DNS_RECORD structure that contains the list of extracted RRs. To free these records, use the DnsRecordListFree function. |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsExtractRecordsFromMessage_UTF8(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsExtractRecordsFromMessage_W`

**Kind:** `Function` | **Ordinal:** `84` | **RVA:** `0x837A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsextractrecordsfrommessage_w)

The DnsExtractRecordsFromMessage function type extracts resource records (RR) from a DNS message, and stores those records in a DNS_RECORD structure.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Dns_ExtractRecordsFromBuffer`
- **Signature:** `std::int32_t CBNT_WINAPI DnsExtractRecordsFromMessage_W(void* pDnsBuffer, std::uint16_t wMessageLength, void* ppRecord)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDnsBuffer` | `void*` | `in` | `8/4B` | A pointer to a DNS_MESSAGE_BUFFER structure that contains the DNS response message. |
| 1 | `wMessageLength` | `std::uint16_t` | `in` | `2/2B` | The size, in bytes, of the message in pDnsBuffer . |
| 2 | `ppRecord` | `void*` | `out` | `8/4B` | A pointer to a DNS_RECORD structure that contains the list of extracted RRs. To free these records, use the DnsRecordListFree function. |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsExtractRecordsFromMessage_W(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsFindAuthoritativeZone`

**Kind:** `RetiredStub` | **Ordinal:** `85` | **RVA:** `0x8BF00` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not look up the authoritative zone for a DNS name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsFindAuthoritativeZone(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsFindAuthoritativeZone();
```

### `dnsapi!DnsFlushResolverCache`

**Kind:** `Function` | **Ordinal:** `86` | **RVA:** `0x7A590` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsFlushResolverCache` in the Windows DNS client library (`dnsapi.dll`) flushes resolver cache; invokes `dnsapi!WPP_SF_`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!TraceRpcException`, `dnsapi!WPP_SF_d`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (3 across corpus):** `dnsapi!BuildSearchList`, `netprofmsvc!HttpsProbes::ProcessCallbackResult`, `netprofmsvc!std::_Func_impl_no_alloc<``NetworkListManager::Trigg`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsFlushResolverCache()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsFlushResolverCache();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsFlushResolverCacheEntry_A`

**Kind:** `Function` | **Ordinal:** `87` | **RVA:** `0x68690` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFlushResolverCacheEntry_A` in the Windows DNS client library (`dnsapi.dll`) flushes resolver cache entry (ANSI); invokes `dnsapi!FlushResolverCacheEntryNarrow`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!FlushResolverCacheEntryNarrow`
- **Callers (2 across corpus):** `doclient!CCdnAddrPool::_ResolveHost`, `domiprov!CCdnAddrPool::_ResolveHost`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsFlushResolverCacheEntry_A(const char* text)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsFlushResolverCacheEntry_A("");
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsFlushResolverCacheEntry_UTF8`

**Kind:** `Function` | **Ordinal:** `88` | **RVA:** `0x857E0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFlushResolverCacheEntry_UTF8` in the Windows DNS client library (`dnsapi.dll`) flushes resolver cache entry 8; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!FlushResolverCacheEntryNarrow`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsFlushResolverCacheEntry_UTF8(const char* pszDest)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszDest` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying dest. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsFlushResolverCacheEntry_UTF8("");
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsFlushResolverCacheEntry_W`

**Kind:** `Function` | **Ordinal:** `89` | **RVA:** `0x652C0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFlushResolverCacheEntry_W` in the Windows DNS client library (`dnsapi.dll`) flushes resolver cache entry (UTF-16); invokes `dnsapi!WPP_SF_S`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `kSimd_DnsFlushResolverCacheEntry_W_BF60 & 0x40`; Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `dnsapi!WPP_SF_S`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (4 across corpus):** `dnsapi!FlushResolverCacheEntryNarrow`, `dnsapi!Update_FazSendFlush`, `wsp_fs!cxl::Pinger::Pinger`, `wsp_fs!cxl::Pinger::findEndpoints`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsFlushResolverCacheEntry_W(const wchar_t* wideText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsFlushResolverCacheEntry_W(L"");
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsFree`

**Kind:** `Function` | **Ordinal:** `90` | **RVA:** `0x104F0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsfree)

The DnsFree function frees memory allocated for DNS records that was obtained using the DnsQuery function.

- **Internal Behavior / Modes:** Dispatches `switch (FreeType)` across 4 case(s) (incl. `1`, `2`, `65539`, `65860`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_FreeNetinfoProperties`, `dnsapi!Config_FreeSearchList`, `dnsapi!Dns_FreeParsedMessageFields`, `dnsapi!Dns_RecordListFree_New`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (92 across corpus):** `activesyncprovider!sub_1800CA378`, `dafdnssd!CDnsSdQuery::BrowseBeforeResolveCallback`, `dafdnssd!CDnsSdQuery::BrowseQueryCallback`, `dnsapi!ResolveContext::~ResolveContext`, `dnsapi!DnsGetDdrInfoCallbackV1`, `dnsapi!DnsGetDdrInfoCallbackV2`
- **Signature:** `void CBNT_WINAPI DnsFree(void* pData, std::uint32_t freeType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pData` | `void*` | `inout` | `8/4B` | A pointer to the DNS data to be freed. |
| 1 | `freeType` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the type of DNS data in pData . For more information and a list of values, see the DNS_FREE_TYPE enumeration. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFree(nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeAdaptersInfo`

**Kind:** `Function` | **Ordinal:** `91` | **RVA:** `0x4B6F0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeAdaptersInfo` in the Windows DNS client library (`dnsapi.dll`) frees adapters info; invokes `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `dnsrslvr!R_DnsGetAdaptersInfo`, `iphlpapi!AddDnsConfiguration`
- **Signature:** `void CBNT_WINAPI DnsFreeAdaptersInfo(std::uint32_t flags, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    void* outPointerOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeAdaptersInfo(0U, &outPointerOut); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeConfigStructure`

**Kind:** `RetiredStub` | **Ordinal:** `92` | **RVA:** `0x8C050` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not release a DNS configuration structure. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsFreeConfigStructure(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsFreeConfigStructure();
```

### `dnsapi!DnsFreeCustomServers`

**Kind:** `Function` | **Ordinal:** `93` | **RVA:** `0x52840` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeCustomServers` in the Windows DNS client library (`dnsapi.dll`) frees custom servers; invokes `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`, `dnsapi!DnsApiFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlFreeHeap`, `kernelbase!GetProcessHeap`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (10 across corpus):** `dnsapi!ConvertAddrArrayToCustomServers`, `dnsapi!ConvertZtTrustedServersToCustomServers`, `dnsapi!CopyCustomServers`, `dnsapi!DeRefRpcAsyncContext`, `dnsapi!DnsQueryRaw`, `dnsapi!DnsSetApplicationSettings`
- **Signature:** `std::int32_t CBNT_WINAPI DnsFreeCustomServers(std::uint32_t* outValue, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `DnsFreeCustomServers` with DNS query or adapter configuration output data. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t outValueVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsFreeCustomServers(&outValueVal, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsFreeNetworkServers`

**Kind:** `Function` | **Ordinal:** `94` | **RVA:** `0x82830` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeNetworkServers` in the Windows DNS client library (`dnsapi.dll`) frees network servers; invokes `dnsapi!DnsApiFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI DnsFreeNetworkServers(std::uint32_t* outValue, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `DnsFreeNetworkServers` directly into `DnsFreeNetworkServersInternal` (slot 0) during DNS query or adapter configuration processing. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t outValueVal{};
    void* outPointerOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeNetworkServers(&outValueVal, &outPointerOut); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeNrptRule`

**Kind:** `Function` | **Ordinal:** `95` | **RVA:** `0x5CE0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeNrptRule` in the Windows DNS client library (`dnsapi.dll`) frees nrpt rule; invokes `dnsapi!DnsApiFree`, `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_q`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`, `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_q`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `dnsapi!DnsGetNrptRule`, `dnsapi!DnsSetNrptRules`, `dnsapi!Dns_ReadNrptRuleFromRegistry`, `dnsapi!GetDnsRulePolicyConfig`, `dnsrslvr!R_DnsSetNrptRules`
- **Signature:** `void CBNT_WINAPI DnsFreeNrptRule(std::uintptr_t mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeNrptRule(0ULL); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeNrptRuleNamesList`

**Kind:** `Function` | **Ordinal:** `96` | **RVA:** `0x6A640` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeNrptRuleNamesList` in the Windows DNS client library (`dnsapi.dll`) frees nrpt rule names list; invokes `dnsapi!DnsApiFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `dnsapi!DnsGetNrptRuleNamesList`, `firewallapi!RasRemoveNrptRules`, `mpssvc!RasRemoveNrptRules`, `rascustom!RasRemoveNrptRules`, `rasmans!RasRemoveNrptRules`
- **Signature:** `void CBNT_WINAPI DnsFreeNrptRuleNamesList(void* targetObject, std::uint32_t cSubKeys)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing target object storage. |
| 1 | `cSubKeys` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying c sub keys. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeNrptRuleNamesList(nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreePolicyConfig`

**Kind:** `Function` | **Ordinal:** `97` | **RVA:** `0x60FE0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreePolicyConfig` in the Windows DNS client library (`dnsapi.dll`) frees policy config; invokes `dnsapi!DnsApiFree`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (9 across corpus):** `dnsapi!CreateDnsPolicyConfigFromConfigNode`, `dnsapi!DnsDisableIdnEncoding`, `dnsapi!GetPolicyTableInfo`, `dnsrslvr!isDirectAccessConfigured`, `gpsvc!CGroupPolicySession::IsDAEnabled`, `ncasvc!sub_1800143D4`
- **Signature:** `void CBNT_WINAPI DnsFreePolicyConfig(std::uintptr_t mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreePolicyConfig(0ULL); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeProxyName`

**Kind:** `Function` | **Ordinal:** `98` | **RVA:** `0x7D360` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsfreeproxyname)

Releases a proxy name allocated by the DNS service library. The inspected implementation ignores null.

- **Internal Behavior / Modes:** Release strings from ordinary and zero-initialized DNS allocations; A null pointer has no effect.
- **Direct Callees:** `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `dnsapi!DnsGetProxyInformationEx`, `mpssvc!FwMoneisDiagOperationGetEnterpriseId`, `winethc!sub_180003014`, `winethc!sub_18000D7A0`, `winethc!sub_18000E660`, `winhttp!DaAsyncContext::~DaAsyncContext`
- **Signature:** `void CBNT_WINAPI DnsFreeProxyName(PWSTR proxyName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `proxyName` | `PWSTR` | `in, opt` | `8/4B` | DNS-allocated wide string to release. Do not supply a pointer to string literal storage. |

- **Returns:** No return value. A non-null string must no longer be accessed after this call.
- **Status and boundary behavior** No error code is returned. Pass only a proxy name allocated by the DNS API.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsFreeProxyName();
```

### `dnsapi!DnsFreeWellKnownServerProperty`

**Kind:** `Function` | **Ordinal:** `99` | **RVA:** `0x3FA60` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeWellKnownServerProperty` in the Windows DNS client library (`dnsapi.dll`) frees well known server property; invokes `dnsapi!DnsFreeServerPropertyDoh`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsFreeServerPropertyDoh`, `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`
- **Callers (13 across corpus):** `ethernetmediamanager!sub_180040108`, `ethernetmediamanager!sub_1800402B4`, `mbmediamanager!GetWellKnownDnsServerTemplate`, `mbmediamanager!wil::details::lambda_call<<lambda_8243f15871760dde88`, `networkmobilesettings!GetFormattedDnsString`, `networkmobilesettings!GetWellKnownDnsServerTemplate`
- **Signature:** `void CBNT_WINAPI DnsFreeWellKnownServerProperty(void** mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned mem. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    void* memOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeWellKnownServerProperty(&memOut); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeWellKnownServerPropertyEx`

**Kind:** `Function` | **Ordinal:** `100` | **RVA:** `0x82840` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeWellKnownServerPropertyEx` in the Windows DNS client library (`dnsapi.dll`) frees well known server property extended; invokes `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`, `dnsapi!DnsFreeServerPropertyDoh`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!WPP_SF_`, `dnsapi!DnsFreeServerPropertyDoh`
- **Callers (4 across corpus):** `dnsapi!DnrGetServerPropertiesFromInstance`, `dnsapi!DnsFreeWellKnownServers`, `dnsrslvr!DnrGetServerPropertiesFromInstance`, `nshdnsclient!NshDnsShowEncryption`
- **Signature:** `void CBNT_WINAPI DnsFreeWellKnownServerPropertyEx(void** mem, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned mem. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    void* memOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeWellKnownServerPropertyEx(&memOut, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeWellKnownServers`

**Kind:** `Function` | **Ordinal:** `101` | **RVA:** `0x828F0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeWellKnownServers` in the Windows DNS client library (`dnsapi.dll`) frees well known servers; invokes `dnsapi!DnsApiFree`, `dnsapi!DnsFreeWellKnownServerPropertyEx`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`, `dnsapi!DnsFreeWellKnownServerPropertyEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `dnsrslvr!DnsGetAllDnsWellKnownServers`, `nshdnsclient!DisplayAllDnsServers`
- **Signature:** `void CBNT_WINAPI DnsFreeWellKnownServers(std::uint32_t flags, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    void* outPointerOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeWellKnownServers(0U, &outPointerOut); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtClientCertConfig`

**Kind:** `Function` | **Ordinal:** `102` | **RVA:** `0x943A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeZtClientCertConfig` in the Windows DNS client library (`dnsapi.dll`) frees zt client certificate config; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsFreeZtClientCertConfigMembers`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (24 across corpus):** `dnsapi!DnsFreeZtSettings`, `dnsclientcsp!ZtDnsCSP::ApplyCertConfigChanges`, `dnsclientcsp!ZtDnsCSP::GetZtdnsCertConfigField`, `dnsrslvr!ZtCertUpdateAclIfNeeded`, `dnsrslvr!ZtCleanupClientCerts`, `dnsrslvr!ZtCopyClientCertConfig`
- **Signature:** `void CBNT_WINAPI DnsFreeZtClientCertConfig(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtClientCertConfig(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtConfig`

**Kind:** `Function` | **Ordinal:** `103` | **RVA:** `0x94520` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeZtConfig` in the Windows DNS client library (`dnsapi.dll`) frees zt config; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (8 across corpus):** `dnsapi!DnsFreeZtSettings`, `dnsapi!DnsGetZtConfig`, `dnsapi!DnsIsZtEnabled`, `dnsclientcsp!ZtDnsCSP::GetZtdnsConfigOption`, `dnsrslvr!ZtApplySettings`, `nshdnsclient!DisplayZtStagingPendingPromotion`
- **Signature:** `void CBNT_WINAPI DnsFreeZtConfig(void* targetObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing target object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtConfig(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtRules`

**Kind:** `Function` | **Ordinal:** `104` | **RVA:** `0x94680` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeZtRules` in the Windows DNS client library (`dnsapi.dll`) frees zt rules; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsFreeZtRuleMembers`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (19 across corpus):** `dnsapi!DnsFreeZtSettings`, `dnsclientcsp!ZtDnsCSP::ApplyExceptionListChanges`, `dnsclientcsp!ExceptionListChangeMap::BuildExceptionList`, `dnsclientcsp!CheckExceptionNodeValidity`, `dnsclientcsp!ZtDnsCSP::ClearMembers`, `dnsclientcsp!GetExceptionListNames`
- **Signature:** `void CBNT_WINAPI DnsFreeZtRules(std::uint32_t flags, char* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    char bufferBuf[64]{};
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtRules(0U, bufferBuf); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtSettings`

**Kind:** `Function` | **Ordinal:** `105` | **RVA:** `0x94810` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeZtSettings` in the Windows DNS client library (`dnsapi.dll`) frees zt settings; invokes `dnsapi!ZtFreeTrustedServers`, `dnsapi!DnsFreeZtRuleMembers`, `dnsapi!DnsApiFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!ZtFreeTrustedServers`, `dnsapi!DnsFreeZtRuleMembers`, `dnsapi!DnsApiFree`, `dnsapi!DnsFreeZtClientCertConfigMembers`, `dnsapi!DnsFreeZtTrustedServers`, `dnsapi!DnsFreeZtRules`, `dnsapi!DnsFreeZtTrustedCa`, `dnsapi!DnsFreeZtClientCertConfig`, `dnsapi!DnsFreeZtConfig`, `dnsapi!ZtFreeProbeConfig`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (39 across corpus):** `dnsapi!DnsIsZtEnabled`, `dnsclientcsp!ZtDnsCSP::ApplyCertConfigChanges`, `dnsclientcsp!ZtDnsCSP::ApplyExceptionListChanges`, `dnsclientcsp!ZtDnsCSP::ApplyTrustedServerChanges`, `dnsclientcsp!ZtDnsCSP::BuildZtSettings`, `dnsclientcsp!CheckExceptionNodeValidity`
- **Signature:** `void CBNT_WINAPI DnsFreeZtSettings(std::uint32_t* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t memVal{};
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtSettings(&memVal); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtTrustedCa`

**Kind:** `Function` | **Ordinal:** `106` | **RVA:** `0x94960` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsFreeZtTrustedCa` in the Windows DNS client library (`dnsapi.dll`) frees zt trusted ca; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (21 across corpus):** `dnsapi!DnsFreeZtSettings`, `dnsclientcsp!ZtDnsCSP::GetZtdnsTrustedCAs`, `dnsrslvr!CleanupZtdns`, `dnsrslvr!ZtCopyTrustedCa`, `dnsrslvr!ZtInitTrustedCa`, `dnsrslvr!ZtNotifySettingsChange`
- **Signature:** `void CBNT_WINAPI DnsFreeZtTrustedCa(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtTrustedCa(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsFreeZtTrustedServers`

**Kind:** `Function` | **Ordinal:** `107` | **RVA:** `0x94AF0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsFreeZtTrustedServers` in the Windows DNS client library (`dnsapi.dll`) frees zt trusted servers; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsFreeZtTrustedServerMembers`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (37 across corpus):** `dnsapi!DnsFreeZtSettings`, `dnsapi!IpHelp_GetZtdnsAddrsAndProperties`, `dnsapi!NetInfo_CreateFromZtTrustedServers`, `dnsapi!ResolverZtGetTrustedServers`, `dnsclientcsp!ZtDnsCSP::ApplyTrustedServerChanges`, `dnsclientcsp!TrustedServerChangeMap::BuildTrustedServersList`
- **Signature:** `void CBNT_WINAPI DnsFreeZtTrustedServers(std::uint32_t flags, char* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    char bufferBuf[64]{};
if (auto res = CbNt::Layers::DnsApi::InvokeDnsFreeZtTrustedServers(0U, bufferBuf); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsGetAdaptersInfo`

**Kind:** `Function` | **Ordinal:** `108` | **RVA:** `0x42B10` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsGetAdaptersInfo` in the Windows DNS client library (`dnsapi.dll`) retrieves adapters info; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!WPP_SF_DID`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (1 across corpus):** `iphlpapi!AddDnsConfiguration`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetAdaptersInfo(std::uint32_t family, std::uint64_t flags, std::uint32_t interfaceIndex, void* reserved, void** outAdapters)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `family` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying family. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `interfaceIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying interface index. |
| 3 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved ABI parameter (`void*`); ignored by the retired stub. |
| 4 | `outAdapters` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out adapters. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outAdaptersOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetAdaptersInfo(0U, 0ULL, 0U, nullptr, &outAdaptersOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetApplicationIdentifier`

**Kind:** `RetiredStub` | **Ordinal:** `109` | **RVA:** `0x8C1A0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not return an application identifier for a resolver request. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetApplicationIdentifier(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetApplicationIdentifier();
```

### `dnsapi!DnsGetApplicationSettings`

**Kind:** `Function` | **Ordinal:** `110` | **RVA:** `0x64490` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetApplicationSettings` in the Windows DNS client library (`dnsapi.dll`) retrieves application settings; invokes `dnsapi!WPP_SF_qq`, `dnsapi!WPP_SF_Dd`, `ntdll!RtlAcquireSRWLockShared`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockShared`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `AcquireSRWLockShared`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_qq`, `dnsapi!WPP_SF_Dd`, `ntdll!RtlAcquireSRWLockShared`, `dnsapi!CopyCustomServers`, `dnsapi!WPP_SF_d`, `ntdll!RtlReleaseSRWLockShared`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsGetApplicationSettings(std::uint32_t* outValue, std::uint64_t* outQword, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpMem` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `DnsGetApplicationSettings` directly into `CopyCustomServers` (slot 2) during DNS query or adapter configuration processing. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsGetApplicationSettings` to read DNS query or adapter configuration fields. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t outValueVal{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetApplicationSettings(&outValueVal, &outQwordVal, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetBufferLengthForStringCopy`

**Kind:** `RetiredStub` | **Ordinal:** `111` | **RVA:** `0x8C2F0` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not compute the storage required to copy the DNS string. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetBufferLengthForStringCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetBufferLengthForStringCopy();
```

### `dnsapi!DnsGetCacheDataTable`

**Kind:** `Function` | **Ordinal:** `112` | **RVA:** `0x449D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsGetCacheDataTable` in the Windows DNS client library (`dnsapi.dll`) retrieves cache data table; invokes `dnsapi!DnsGetCacheDataTableEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsGetCacheDataTableEx`
- **Callers (1 across corpus):** `mpecm!Microsoft::Diagnostics::Mpecm::DnsCache::Refresh`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsGetCacheDataTable(std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetCacheDataTable(&outQwordVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetCacheDataTableEx`

**Kind:** `Function` | **Ordinal:** `113` | **RVA:** `0x44A10` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetCacheDataTableEx` in the Windows DNS client library (`dnsapi.dll`) retrieves cache data table extended; invokes `dnsapi!WPP_SF_iq`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_iq`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!WPP_SF_qD`
- **Callers (1 across corpus):** `dnsapi!DnsGetCacheDataTable`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetCacheDataTableEx(std::uint64_t flags, void** outTable)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `outTable` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out table. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outTableOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetCacheDataTableEx(0ULL, &outTableOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetCacheRecords`

**Kind:** `Function` | **Ordinal:** `114` | **RVA:** `0x82960` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetCacheRecords` in the Windows DNS client library (`dnsapi.dll`) retrieves cache records; invokes `dnsapi!WPP_SF_iq`, `dnsapi!Dns_IsCallerIpconfig`, `dnsapi!GetDnsRpcBindingHandleRef`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_iq`, `dnsapi!Dns_IsCallerIpconfig`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!Rpc_ProcessQueryRecords`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetCacheRecords(std::uint64_t flags, void** outRecords)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `outRecords` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out records. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outRecordsOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetCacheRecords(0ULL, &outRecordsOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetDdrInfo`

**Kind:** `Function` | **Ordinal:** `115` | **RVA:** `0xBA500` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetDdrInfo` in the Windows DNS client library (`dnsapi.dll`) retrieves ddr info; invokes `dnsapi!WPP_SF_qqq`, `dnsapi!WPP_SF_Sddd`, `dnsapi!DnsGetDdrInfoPrivate`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_qqq`, `dnsapi!WPP_SF_Sddd`, `dnsapi!DnsGetDdrInfoPrivate`, `dnsapi!WX_WIN32_FROM_HR`, `dnsapi!WPP_SF_Dd`
- **Callers (1 across corpus):** `networkmobilesettings!SystemSettings::DataModel::CIpFamilyConfig::Register`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetDdrInfo(wchar_t* wideBuffer, std::uint32_t* parameter, void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideBuffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for wide buffer. |
| 1 | `dnsDataPtr` | `std::uint32_t*` | `in, opt` | `8/4B` | `std::uint32_t*` argument forwarded by `DnsGetDdrInfo` directly into `WPP_SF_qqq` (slot 4) during DNS query or adapter configuration processing. |
| 2 | `pCancelHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing cancel handle storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
wchar_t wideBufferBuf[64]{};
std::uint32_t parameterVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetDdrInfo(wideBufferBuf, &parameterVal, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetDdrInfoCancel`

**Kind:** `Function` | **Ordinal:** `116` | **RVA:** `0xBA690` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsGetDdrInfoCancel` in the Windows DNS client library (`dnsapi.dll`) retrieves ddr info cancel; invokes `dnsapi!WPP_SF_q`, `dnsapi!DnsCancelQuery`, `dnsapi!WPP_SF_d`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!DnsCancelQuery`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (6 across corpus):** `networkmobilesettings!wil::unique_struct<...>::~unique_struct<...>`, `networkmobilesettings!SystemSettings::DataModel::CIpFamilyConfig::~CIpFami`, `networkmobilesettings!SystemSettings::DataModel::CIpFamilyConfig::Register`, `networkmobilesettings!wil::unique_struct<...>::reset`, `networkmobilesettings!`SystemSettings::DataModel::CIpFamilyConfig::CIpFami`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsGetDdrInfoCancel(void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCancelHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing cancel handle storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetDdrInfoCancel(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetDdrInfoInternal`

**Kind:** `Function` | **Ordinal:** `117` | **RVA:** `0xC45F0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetDdrInfoInternal` in the Windows DNS client library (`dnsapi.dll`) retrieves ddr info internal; invokes `dnsapi!WPP_SF__SOCKADDR_dq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reports status codes such as `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF__SOCKADDR_dq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgWriteTemplate<...>::Write<_tlgWrapperByVal<...>,_tlg`, `dnsapi!WxZeroOut<_DDR_SERVER_INFO_RPC>`, `dnsapi!DnsConvertSockAddrToServerKey`, `dnsapi!DdrServerNode::CreateInstance`, `dnsapi!AutoCritSec::Lock`, `dnsapi!DdrInitOnDemand`
- **Callers (1 across corpus):** `dnsrslvr!R_DnsGetDdrInfo`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetDdrInfoInternal(std::int16_t* outItem, std::int32_t value, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outItem` | `std::int16_t*` | `out` | `8/4B` | Pointer (`std::int16_t*`) to caller-supplied storage receiving out item on output. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_CALL_NOT_IMPLEMENTED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetDdrInfoInternal(nullptr, 0, &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetDnsServerList`

**Kind:** `RetiredStub` | **Ordinal:** `118` | **RVA:** `0x8C440` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not return a list of configured DNS servers. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetDnsServerList(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetDnsServerList();
```

### `dnsapi!DnsGetDomainName`

**Kind:** `RetiredStub` | **Ordinal:** `119` | **RVA:** `0x8C590` | **CC:** `fastcall` | **x86 stack:** `4B`

On Build 26340, this entry does not write a configured domain name to the caller's buffer. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsGetDomainName(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the first register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetDomainName();
```

### `dnsapi!DnsGetInterfaceSettings`

**Kind:** `Function` | **Ordinal:** `120` | **RVA:** `0x41C70` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsGetInterfaceSettings` in the Windows DNS client library (`dnsapi.dll`) retrieves interface settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (1 across corpus):** `iphlpapi!GetInterfaceDnsSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetInterfaceSettings(GUID interfaceGuid, void* settings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceGuid` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `interface guid`, 16 bytes). |
| 1 | `settings` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing settings storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetInterfaceSettings(GUID{}, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetInterfaceSettingsInProc`

**Kind:** `Function` | **Ordinal:** `121` | **RVA:** `0xB710` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsGetInterfaceSettingsInProc` in the Windows DNS client library (`dnsapi.dll`) retrieves interface settings in proc; invokes `ucrtbase!memset`, `dnsapi!WPP_SF__guid_`, `dnsapi!Dns_IsCallerDns`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF__guid_`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_GuidToString`, `dnsapi!WPP_SF_`, `dnsapi!StringCchPrintfExW`, `dnsapi!WPP_SF_d`
- **Callers (8 across corpus):** `dnsapi!AdapterInfo_GetStaticDnsServerConfig`, `dnsapi!CreateIpAdaptersInfoList`, `dnsapi!FillAdapterInfo`, `dnsapi!Reg_ReadAdapterInfo`, `dnsapi!Reg_ReadIpAdapterInfoEx`, `dnsrslvr!DnsFwConfig`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetInterfaceSettingsInProc(GUID interfaceGuid, void* settings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceGuid` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `interface guid`, 16 bytes). |
| 1 | `settings` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing settings storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetInterfaceSettingsInProc(GUID{}, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsGetLastFailedUpdateInfo`

**Kind:** `RetiredStub` | **Ordinal:** `122` | **RVA:** `0x8C6E0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not retrieve details about the most recent failed DNS update. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsGetLastFailedUpdateInfo(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetLastFailedUpdateInfo();
```

### `dnsapi!DnsGetNetworkServers`

**Kind:** `Function` | **Ordinal:** `123` | **RVA:** `0x82D40` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsGetNetworkServers` in the Windows DNS client library (`dnsapi.dll`) retrieves network servers; invokes `dnsapi!WPP_SF__guid_`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF__guid_`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `ipxlatcfg!IPxlatInterface::GetRemotePrefix`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetNetworkServers(GUID interfaceGuid, std::uint32_t* outCount, void** outServers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceGuid` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `interface guid`, 16 bytes). |
| 1 | `outCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out count on output. |
| 2 | `outServers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out servers. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outCountVal{};
void* outServersOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetNetworkServers(GUID{}, &outCountVal, &outServersOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetNrptRule`

**Kind:** `Function` | **Ordinal:** `124` | **RVA:** `0x893E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsGetNrptRule` in the Windows DNS client library (`dnsapi.dll`) retrieves nrpt rule; invokes `ucrtbase!memset`, `dnsapi!WPP_SF_qq`, `dnsapi!CreatePersistedRegistryKeyHelper`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_qq`, `dnsapi!CreatePersistedRegistryKeyHelper`, `kernelbase!RegOpenKeyExW`, `dnsapi!WPP_SF_S`, `dnsapi!Dns_ReadNrptRuleFromRegistry`, `dnsapi!WPP_SF_`, `dnsapi!DnsFreeNrptRule`, `kernelbase!RegCloseKey`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetNrptRule(const wchar_t* subKey, void* dst)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `subKey` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying sub key. |
| 1 | `dst` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving dst on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetNrptRule(L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsGetNrptRuleNamesList`

**Kind:** `Function` | **Ordinal:** `125` | **RVA:** `0x61ED0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsGetNrptRuleNamesList` in the Windows DNS client library (`dnsapi.dll`) retrieves nrpt rule names list; invokes `ucrtbase!memset`, `ntdll!RtlGetPersistedStateLocation`, `dnsapi!StringCbCopyW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlGetPersistedStateLocation`, `dnsapi!StringCbCopyW`, `dnsapi!WX_WIN32_FROM_HR`, `kernelbase!RegCloseKey`, `kernelbase!RegQueryInfoKeyW`, `dnsapi!Dns_Allocate`, `kernelbase!RegEnumKeyExW`, `kernelbase!RegOpenKeyExInternalW`, `dnsapi!DnsFreeNrptRuleNamesList`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryValueKey`
- **Callers (4 across corpus):** `firewallapi!RasRemoveNrptRules`, `mpssvc!RasRemoveNrptRules`, `rascustom!RasRemoveNrptRules`, `rasmans!RasRemoveNrptRules`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetNrptRuleNamesList(std::uint64_t* outQword, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 1 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `DnsGetNrptRuleNamesList` with DNS query or adapter configuration output data. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_GEN_FAILURE`, `ERROR_MORE_DATA`, `ERROR_NOACCESS`, `STATUS_INVALID_PARAMETER_3`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_INTEGER_OVERFLOW`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
std::uint64_t outQwordVal{};
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetNrptRuleNamesList(&outQwordVal, &outValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsGetPolicyTableInfo`

**Kind:** `Function` | **Ordinal:** `126` | **RVA:** `0x82F50` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsGetPolicyTableInfo` in the Windows DNS client library (`dnsapi.dll`) retrieves policy table info; invokes `dnsapi!WPP_SF_SDqq`, `dnsapi!DnsGetPolicyTableInfoRpc`, `dnsapi!WPP_SF_d`; reports status codes such as `ERROR_INVALID_PARAMETER`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_SDqq`, `dnsapi!DnsGetPolicyTableInfoRpc`, `dnsapi!WPP_SF_d`
- **Callers (6 across corpus):** `dnsapi!DnsDisableIdnEncoding`, `gpsvc!CGroupPolicySession::IsDAEnabled`, `ncasvc!sub_1800143D4`, `nshdnsclient!NshDnsShowState`, `nshdnsclient!NshNamespaceShowEffectivepolicy`, `nshdnsclient!NshNamespaceShowPolicy`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetPolicyTableInfo(const wchar_t* src, std::int32_t value, std::uint64_t* outQword, std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `src` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying src. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
std::uint64_t outQwordVal{};
std::int32_t outIntVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetPolicyTableInfo(L"", 0, &outQwordVal, &outIntVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetPolicyTableInfoPrivate`

**Kind:** `Function` | **Ordinal:** `127` | **RVA:** `0xA9240` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsGetPolicyTableInfoPrivate` in the Windows DNS client library (`dnsapi.dll`) retrieves policy table info private; invokes `dnsapi!WPP_SF_SDqq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!WPP_SF_SDqq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!GetPolicyTableInfo`, `dnsapi!WPP_SF_d`
- **Callers (2 across corpus):** `dnsrslvr!R_DnsGetPolicyTableInfo`, `dnsrslvr!isDirectAccessConfigured`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetPolicyTableInfoPrivate(wchar_t* src, char ch, void** outPointer, std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `src` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for src. |
| 1 | `ch` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying ch. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 3 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t srcBuf[64]{};
void* outPointerOut = nullptr;
std::int32_t outIntVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetPolicyTableInfoPrivate(srcBuf, char{}, &outPointerOut, &outIntVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetPrimaryDomainName_A`

**Kind:** `Function` | **Ordinal:** `128` | **RVA:** `0x8C830` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsGetPrimaryDomainName_A` in the Windows DNS client library (`dnsapi.dll`) retrieves primary domain name (ANSI); invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsGetPrimaryDomainName_A()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetPrimaryDomainName_A();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetProxyInfoPrivate`

**Kind:** `Function` | **Ordinal:** `129` | **RVA:** `0xA9480` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsGetProxyInfoPrivate` in the Windows DNS client library (`dnsapi.dll`) retrieves proxy info private; invokes `ucrtbase!memset`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`; reports status codes such as `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_INVALID_PARAMETER`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_StringToDnsAddrEx`, `dnsapi!Dns_AddressToReverseName_W`, `kernelbase!GetLastError`, `dnsapi!FindDnsPolicyConfigInfoPrivate`, `dnsapi!DnsPolicyGetProxyType`
- **Callers (1 across corpus):** `dnsrslvr!R_DnsGetProxyInformation`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetProxyInfoPrivate(wchar_t* addressString, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `addressString` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for address string. |
| 1 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsGetProxyInfoPrivate` to read DNS query or adapter configuration fields. |
| 2 | `dnsStatePrimary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsGetProxyInfoPrivate` to read DNS query or adapter configuration fields. |
| 3 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `DnsGetProxyInfoPrivate` with DNS query or adapter configuration output data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_INVALID_PARAMETER`
```cpp
wchar_t addressStringBuf[64]{};
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetProxyInfoPrivate(addressStringBuf, 0ULL, 0ULL, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetProxyInformation`

**Kind:** `Function` | **Ordinal:** `130` | **RVA:** `0x6AE90` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsgetproxyinformation)

The DnsGetProxyInformation function returns the proxy information for a DNS server's name resolution policy table.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!DnsGetProxyInformationEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `mpssvc!FwMoneisDiagOperationGetEnterpriseId`, `winethc!sub_18000E660`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetProxyInformation(const wchar_t* hostName, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hostName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the name of the DNS server whose proxy information is returned. |
| 1 | `proxyInformation` | `void*` | `inout` | `8/4B` | A pointer to a DNS_PROXY_INFORMATION structure that contains the proxy information for hostName . |
| 2 | `defaultProxyInformation` | `void*` | `inout, opt` | `8/4B` | A pointer to a DNS_PROXY_INFORMATION structure that contains the default proxy information for hostName . This proxy information is for the wildcard DNS policy. |
| 3 | `completionRoutine` | `void*` | `in, opt` | `8/4B` | Reserved. Do not use. |
| 4 | `completionContext` | `void*` | `in, opt` | `8/4B` | Reserved. Do not use. |

- **Returns:** The DnsGetProxyInformation function returns the appropriate DNS-specific error code as defined in Winerror.h. The following are possible return values:
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetProxyInformation(L"", nullptr, nullptr, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetProxyInformationEx`

**Kind:** `Function` | **Ordinal:** `131` | **RVA:** `0x6AEC0` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `DnsGetProxyInformationEx` in the Windows DNS client library (`dnsapi.dll`) retrieves proxy information extended; invokes `kernelbase!GetTickCount64`, `dnsapi!DnsGetProxyInformationRpc`, `dnsapi!WPP_SF_d`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GetTickCount64`, `dnsapi!DnsGetProxyInformationRpc`, `dnsapi!WPP_SF_d`, `dnsapi!WPP_SF_ddS`, `dnsapi!DnsFreeProxyName`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `dnsapi!DnsGetProxyInformation`, `winhttp!DirectAccessResolver::GetProxyForUrl`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetProxyInformationEx(const wchar_t* hostName, std::uint64_t flags, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hostName` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying host name. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `proxyInformation` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy information storage. |
| 3 | `defaultProxyInformation` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving default proxy information on output. |
| 4 | `completionRoutine` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving completion routine on output. |
| 5 | `completionContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing completion context storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetProxyInformationEx(L"", 0ULL, nullptr, nullptr, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetQueryRetryTimeouts`

**Kind:** `RetiredStub` | **Ordinal:** `132` | **RVA:** `0x8C980` | **CC:** `stdcall` | **x86 stack:** `24B`

On Build 26340, this entry does not read the resolver's retry intervals. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 24 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsGetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsGetQueryRetryTimeouts();
```

### `dnsapi!DnsGetSettings`

**Kind:** `Function` | **Ordinal:** `133` | **RVA:** `0x42500` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsGetSettings` in the Windows DNS client library (`dnsapi.dll`) retrieves settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (1 across corpus):** `iphlpapi!GetDnsSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetSettings(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsGetSettings` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetSettings(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetWellKnownServerProperty`

**Kind:** `Function` | **Ordinal:** `134` | **RVA:** `0x44490` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetWellKnownServerProperty` in the Windows DNS client library (`dnsapi.dll`) retrieves well known server property; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (8 across corpus):** `ethernetmediamanager!sub_1800402B4`, `mbmediamanager!GetWellKnownDnsServerTemplate`, `networkmobilesettings!GetFormattedDnsString`, `networkmobilesettings!GetWellKnownDnsServerTemplate`, `networkuxbroker!sub_18003D154`, `nshdnsclient!NshDnsShowEncryption`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value, std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsGetWellKnownServerProperty` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetWellKnownServerProperty(0ULL, 0, &outQwordVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetWellKnownServers`

**Kind:** `Function` | **Ordinal:** `135` | **RVA:** `0x83040` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsGetWellKnownServers` in the Windows DNS client library (`dnsapi.dll`) retrieves well known servers; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `nshdnsclient!DisplayAllDnsServers`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetWellKnownServers(std::uint64_t flags, std::uint32_t* outCount, void** outServers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `outCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out count on output. |
| 2 | `outServers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out servers. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outCountVal{};
void* outServersOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetWellKnownServers(0ULL, &outCountVal, &outServersOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtClientCertConfig`

**Kind:** `Function` | **Ordinal:** `136` | **RVA:** `0x94C80` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsGetZtClientCertConfig` in the Windows DNS client library (`dnsapi.dll`) retrieves zt client certificate config; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (4 across corpus):** `dnsclientcsp!ZtDnsCSP::ApplyCertConfigChanges`, `dnsclientcsp!ZtDnsCSP::GetZtdnsCertConfigField`, `nshdnsclient!GetZtClientCertsJson`, `nshdnsclient!NshZtdnsShowClientCertConfig`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtClientCertConfig(std::int32_t value, std::uint32_t flags, std::uint32_t flags2, std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 3 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtClientCertConfig(0, 0U, 0U, &outQwordVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtConfig`

**Kind:** `Function` | **Ordinal:** `137` | **RVA:** `0x94FB0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsGetZtConfig` in the Windows DNS client library (`dnsapi.dll`) retrieves zt config; invokes `dnsapi!WPP_SF_ddq`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `dnsapi!WPP_SF_ddq`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_Allocate`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `dnsapi!DnsIsZtEnabled`, `dnsclientcsp!ZtDnsCSP::GetZtdnsConfigOption`, `nshdnsclient!DisplayZtStagingPendingPromotion`, `nshdnsclient!GetZtConfigJson`, `nshdnsclient!NshZtdnsShowState`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtConfig(std::int32_t value, std::int32_t value2, std::uint64_t* pAuthData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 2 | `pAuthData` | `std::uint64_t*` | `out, opt` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving auth data on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint64_t pAuthDataVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtConfig(0, 0, &pAuthDataVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtFilterIds`

**Kind:** `Function` | **Ordinal:** `138` | **RVA:** `0x95310` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsGetZtFilterIds` in the Windows DNS client library (`dnsapi.dll`) retrieves zt filter ids; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtFilterIds(std::uintptr_t contextValue, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsGetZtFilterIds` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |
| 1 | `dnsAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsGetZtFilterIds` directly into `NdrClientCall3` (slot 5) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtFilterIds(0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtRules`

**Kind:** `Function` | **Ordinal:** `139` | **RVA:** `0x95470` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsGetZtRules` in the Windows DNS client library (`dnsapi.dll`) retrieves zt rules; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (7 across corpus):** `dnsclientcsp!ZtDnsCSP::ApplyExceptionListChanges`, `dnsclientcsp!CheckExceptionNodeValidity`, `dnsclientcsp!GetExceptionListNames`, `dnsclientcsp!LoadAddresses`, `dnsclientcsp!LoadDescription`, `nshdnsclient!DisplayZtException`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtRules(std::uint32_t version, std::uint64_t flags, std::uint32_t ruleType, std::uint32_t* outCount, void** outRules)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `version` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying version. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `ruleType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying rule type. |
| 3 | `outCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out count on output. |
| 4 | `outRules` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out rules. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outCountVal{};
void* outRulesOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtRules(0U, 0ULL, 0U, &outCountVal, &outRulesOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtSettings`

**Kind:** `Function` | **Ordinal:** `140` | **RVA:** `0x957C0` | **CC:** `stdcall` | **Min Build:** `26340`

Routine `DnsGetZtSettings` in the Windows DNS client library (`dnsapi.dll`) retrieves zt settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (30 across corpus):** `dnsapi!DnsIsZtEnabled`, `dnsclientcsp!ZtDnsCSP::ApplyCertConfigChanges`, `dnsclientcsp!ZtDnsCSP::ApplyExceptionListChanges`, `dnsclientcsp!ZtDnsCSP::ApplyTrustedServerChanges`, `dnsclientcsp!ZtDnsCSP::BuildZtSettings`, `dnsclientcsp!CheckExceptionNodeValidity`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtSettings(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `version` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying version. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `settingType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying setting type. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `outSettings` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving out settings on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtSettings(0U, 0ULL, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtTrustedCa`

**Kind:** `Function` | **Ordinal:** `141` | **RVA:** `0x959B0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsGetZtTrustedCa` in the Windows DNS client library (`dnsapi.dll`) retrieves zt trusted ca; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (3 across corpus):** `dnsclientcsp!ZtDnsCSP::GetZtdnsTrustedCAs`, `nshdnsclient!GetZtTrustedCasJson`, `nshdnsclient!NshZtdnsShowTrustedCa`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtTrustedCa(std::uint32_t version, std::uint64_t flags, std::uint32_t caType, void** outTrustedCa)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `version` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying version. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `caType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying ca type. |
| 3 | `outTrustedCa` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out trusted ca. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outTrustedCaOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtTrustedCa(0U, 0ULL, 0U, &outTrustedCaOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGetZtTrustedServers`

**Kind:** `Function` | **Ordinal:** `142` | **RVA:** `0x95CD0` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsGetZtTrustedServers` in the Windows DNS client library (`dnsapi.dll`) retrieves zt trusted servers; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (8 across corpus):** `dnsclientcsp!ZtDnsCSP::ApplyTrustedServerChanges`, `dnsclientcsp!FindTrustedAddress`, `dnsclientcsp!GetTrustedServerAddresses`, `dnsclientcsp!LoadParameter`, `dnsclientcsp!LoadPort`, `dnsclientcsp!LoadPriority`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsGetZtTrustedServers(std::uint32_t version, std::uint64_t flags, std::uint32_t serverType, std::uint32_t* outCount, void** outServers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `version` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying version. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `serverType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying server type. |
| 3 | `outCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out count on output. |
| 4 | `outServers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out servers. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outCountVal{};
void* outServersOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsGetZtTrustedServers(0U, 0ULL, 0U, &outCountVal, &outServersOut);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsGlobals`

**Kind:** `DataExport` | **Ordinal:** `143` | **RVA:** `0x12B6C0`

Identifies the resolver's process-wide state block. Initialization and configuration changes can update it during the process lifetime.

- **Internal Behavior / Modes:** The first four bytes are compared. No DNS query is made and the runtime owns the storage..

- **Returns:** Resolution yields a borrowed address valid while the exporting module remains loaded. The object has no call result.
- **Status and boundary behavior** ExportNotFound if the symbol cannot be resolved.
```cpp
const auto address = CbNt::Layers::DnsApi::ResolveDnsGlobalsData().value();
```

### `dnsapi!DnsIp6AddressToReverseNameW`

**Kind:** `Function` | **Ordinal:** `144` | **RVA:** `0x837D0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsIp6AddressToReverseNameW` in the Windows DNS client library (`dnsapi.dll`) implements IP 6 address to reverse name (UTF-16 wide-character variant); invokes `dnsapi!Dns_Ip6AddressToReverseName_W`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!Dns_Ip6AddressToReverseName_W`
- **Callers (1 across corpus):** `mswsock!Rnr_GetHostByAddr`
- **Signature:** `wchar_t* CBNT_WINAPI DnsIp6AddressToReverseNameW(wchar_t* buffer, GUID ip6Address)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 1 | `ip6Address` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `ip6 address`, 16 bytes). |

- **Returns:** `wchar_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsIp6AddressToReverseNameW(bufferBuf, GUID{});
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsIp6ReverseNameToAddressW`

**Kind:** `Function` | **Ordinal:** `145` | **RVA:** `0x7BFA0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsIp6ReverseNameToAddressW` in the Windows DNS client library (`dnsapi.dll`) implements IP 6 reverse name to address (UTF-16 wide-character variant); invokes `ucrtbase!memset`, `ucrtbase!_o__wcsnicmp`, `iphlpapi!ParseNetworkString`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!_o__wcsnicmp`, `iphlpapi!ParseNetworkString`, `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsIp6ReverseNameToAddressW(void* terminator, const wchar_t* wideText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `terminator` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving terminator on output. |
| 1 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `EINVAL`, `ERANGE`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsIp6ReverseNameToAddressW(nullptr, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsIpv6AddressToString`

**Kind:** `RetiredStub` | **Ordinal:** `146` | **RVA:** `0x8CAD0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not format an IPv6 address as text. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsIpv6AddressToString(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIpv6AddressToString();
```

### `dnsapi!DnsIpv6StringToAddress`

**Kind:** `RetiredStub` | **Ordinal:** `147` | **RVA:** `0x8CC20` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not parse an IPv6 address from text. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsIpv6StringToAddress(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIpv6StringToAddress();
```

### `dnsapi!DnsIsAMailboxType`

**Kind:** `RetiredStub` | **Ordinal:** `148` | **RVA:** `0x8CD70` | **CC:** `fastcall` | **x86 stack:** `4B`

On Build 26340, this entry does not classify the supplied record type as a mailbox record. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The earlier classifier tests whether the record type falls between 7 and 9..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsIsAMailboxType(std::uint16_t recordType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `recordType` | `std::uint16_t` | `in` | `2/2B` | DNS record type. The 26100 classifier reads the low 16 bits. This build ignores the value. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIsAMailboxType();
```

### `dnsapi!DnsIsFlatRecord`

**Kind:** `Function` | **Ordinal:** `149` | **RVA:** `0x83800` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsIsFlatRecord` in the Windows DNS client library (`dnsapi.dll`) tests whether flat record; invokes `dnsapi!WPP_SF_Dl`, `dnsapi!WPP_SF_Di`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Dl`, `dnsapi!WPP_SF_Di`
- **Callers (2 across corpus):** `dnsrslvr!DnsZtRecordCountIpAddresses`, `dnsrslvr!FillZtAddressesFromSVCBandHTTPSRecord`
- **Signature:** `std::int32_t CBNT_WINAPI DnsIsFlatRecord(void* pRecord, std::uint64_t ullFlags, std::int32_t* pfFlat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecord` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing record storage. |
| 1 | `ullFlags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `pfFlat` | `std::int32_t*` | `out, opt` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving pf flat on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::int32_t pfFlatVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsIsFlatRecord(nullptr, 0ULL, &pfFlatVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsIsNSECType`

**Kind:** `RetiredStub` | **Ordinal:** `150` | **RVA:** `0x8CEC0` | **CC:** `fastcall` | **x86 stack:** `4B`

On Build 26340, this entry does not recognize NSEC or NSEC3 record types. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The earlier classifier checks for NSEC (47) and NSEC3 (50)..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsIsNSECType(std::uint16_t recordType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `recordType` | `std::uint16_t` | `in` | `2/2B` | DNS record type. The 26100 classifier reads the low 16 bits. This build ignores the value. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIsNSECType();
```

### `dnsapi!DnsIsStatusRcode`

**Kind:** `RetiredStub` | **Ordinal:** `151` | **RVA:** `0x8D010` | **CC:** `fastcall` | **x86 stack:** `4B`

On Build 26340, this entry does not classify a DNS status as a response-code status. It can report a diagnostic event without consuming the legacy arguments. Returns FALSE in the low byte. The rest of the return register has no defined meaning.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The earlier routine applies a range test to the status and returns a byte..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint8_t __fastcall DnsIsStatusRcode(std::int32_t status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `status` | `std::int32_t` | `in` | `4/4B` | DNS status to classify. The 26340 implementation always reports a false result. |

- **Returns:** Returns FALSE in the low byte. The rest of the return register has no defined meaning.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIsStatusRcode();
```

### `dnsapi!DnsIsStringCountValidForTextType`

**Kind:** `RetiredStub` | **Ordinal:** `152` | **RVA:** `0x8D160` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not validate the number of strings in a text record. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsIsStringCountValidForTextType(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsIsStringCountValidForTextType();
```

### `dnsapi!DnsIsZtEnabled`

**Kind:** `Function` | **Ordinal:** `10` | **RVA:** `0x831E0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsIsZtEnabled` in the Windows DNS client library (`dnsapi.dll`) tests whether zt enabled; invokes `dnsapi!WPP_SF_`, `dnsapi!DnsGetZtSettings`, `dnsapi!DnsGetZtConfig`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!DnsGetZtSettings`, `dnsapi!DnsGetZtConfig`, `dnsapi!WPP_SF_d`, `dnsapi!DnsFreeZtSettings`, `dnsapi!DnsFreeZtConfig`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI DnsIsZtEnabled()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsIsZtEnabled();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsLogEvent`

**Kind:** `Function` | **Ordinal:** `153` | **RVA:** `0x9D5E0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsLogEvent` in the Windows DNS client library (`dnsapi.dll`) records event; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtQueryInformationToken`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!EtwEventEnabled`, `ntdll!EtwEventWrite`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `dnsrslvr!ResolverInitFailureNoShutdown`, `dnsrslvr!areg_LogRegistration`
- **Signature:** `void CBNT_WINAPI DnsLogEvent(const void* eventDescriptor, std::uint32_t flags, std::int64_t* outInt64, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `eventDescriptor` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying event descriptor input data. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `outInt64` | `std::int64_t*` | `out` | `8/4B` | Pointer (`std::int64_t*`) to caller-supplied storage receiving out int64 on output. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
    std::int64_t outInt64Val{};
if (auto res = CbNt::Layers::DnsApi::InvokeDnsLogEvent(nullptr, 0U, &outInt64Val, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsMapRcodeToStatus`

**Kind:** `RetiredStub` | **Ordinal:** `154` | **RVA:** `0x8D2B0` | **CC:** `fastcall` | **x86 stack:** `4B`

On Build 26340, this entry does not map a DNS response code to a Windows DNS status. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The 26100 path maps response code 3 to DNS_ERROR_RCODE_NAME_ERROR (9003)..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsMapRcodeToStatus(std::uint8_t responseCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `responseCode` | `std::uint8_t` | `in` | `1/1B` | DNS response code. A legacy value of 3 represents a missing name. This build does not translate it. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsMapRcodeToStatus();
```

### `dnsapi!DnsModifyRecordsInSet_A`

**Kind:** `Function` | **Ordinal:** `155` | **RVA:** `0x85F20` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsmodifyrecordsinset_a)

The DnsModifyRecordsInSet function adds, modifies or removes a Resource Record (RR) set that may have been previously registered with DNS servers.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!modifyRecordsInSetPrivate`
- **Signature:** `std::int32_t CBNT_WINAPI DnsModifyRecordsInSet_A(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAddRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be added to the RR set. |
| 1 | `pDeleteRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be deleted from the RR set. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 3 | `hCredentials` | `HANDLE` | `in, opt` | `8/4B` | A handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 4 | `pExtraList` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 5 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, it returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsModifyRecordsInSet_A(nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsModifyRecordsInSet_UTF8`

**Kind:** `Function` | **Ordinal:** `156` | **RVA:** `0x86470` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsmodifyrecordsinset_utf8)

The DnsModifyRecordsInSet function adds, modifies or removes a Resource Record (RR) set that may have been previously registered with DNS servers.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!modifyRecordsInSetPrivate`
- **Callers (2 across corpus):** `netlogon!NlDnsUpdate`, `netlogon!NlDnsUpdateRequestWorker`
- **Signature:** `std::int32_t CBNT_WINAPI DnsModifyRecordsInSet_UTF8(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAddRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be added to the RR set. |
| 1 | `pDeleteRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be deleted from the RR set. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 3 | `hCredentials` | `HANDLE` | `in, opt` | `8/4B` | A handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 4 | `pExtraList` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 5 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, it returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsModifyRecordsInSet_UTF8(nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsModifyRecordsInSet_W`

**Kind:** `Function` | **Ordinal:** `157` | **RVA:** `0x869C0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsmodifyrecordsinset_w)

The DnsModifyRecordsInSet function adds, modifies or removes a Resource Record (RR) set that may have been previously registered with DNS servers.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!modifyRecordsInSetPrivate`
- **Callers (5 across corpus):** `dnsapi!RegisterContext::InvokeCallback`, `dnsapi!DynDnsDeleteEntry`, `dnsrslvr!areg_DoRemoveUpdate`, `dnsrslvr!areg_ModifyAdapterRegistration`, `dnsrslvr!areg_UpdatePtrRecords`
- **Signature:** `std::int32_t CBNT_WINAPI DnsModifyRecordsInSet_W(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAddRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be added to the RR set. |
| 1 | `pDeleteRecords` | `void*` | `in, opt` | `8/4B` | A pointer to the DNS_RECORD structure that contains the RRs to be deleted from the RR set. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 3 | `hCredentials` | `HANDLE` | `in, opt` | `8/4B` | A handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 4 | `pExtraList` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 5 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, it returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsModifyRecordsInSet_W(nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCompareEx_A`

**Kind:** `Function` | **Ordinal:** `158` | **RVA:** `0x83890` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsNameCompareEx_A` in the Windows DNS client library (`dnsapi.dll`) implements name compare extended (ANSI); invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_NameCompareEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCompareEx_A(const char* name1, const char* name2, std::uint32_t reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `name1` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying name1. |
| 1 | `name2` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying name2. |
| 2 | `reserved` | `std::uint32_t` | `in, opt` | `4/4B` | Reserved ABI parameter (`std::uint32_t`); ignored by the retired stub. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompareEx_A("", "", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCompareEx_UTF8`

**Kind:** `Function` | **Ordinal:** `159` | **RVA:** `0x83A10` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsNameCompareEx_UTF8` in the Windows DNS client library (`dnsapi.dll`) implements name compare extended 8; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_NameCompareEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCompareEx_UTF8(const char* name1, const char* name2, std::uint32_t reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `name1` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying name1. |
| 1 | `name2` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying name2. |
| 2 | `reserved` | `std::uint32_t` | `in, opt` | `4/4B` | Reserved ABI parameter (`std::uint32_t`); ignored by the retired stub. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompareEx_UTF8("", "", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCompareEx_W`

**Kind:** `Function` | **Ordinal:** `160` | **RVA:** `0x83B90` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsNameCompareEx_W` in the Windows DNS client library (`dnsapi.dll`) implements name compare extended (UTF-16); invokes `dnsapi!Dns_NameCompareEx`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!Dns_NameCompareEx`
- **Callers (1 across corpus):** `netid!sub_180010C14`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsNameCompareEx_W(const wchar_t* wideCharStr, const wchar_t* string2, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideCharStr` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide char str. |
| 1 | `string2` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying string2. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsNameCompareEx_W` directly into `Dns_NameCompareEx` (slot 2) during DNS query or adapter configuration processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompareEx_W(L"", L"", 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsNameCompare_A`

**Kind:** `Function` | **Ordinal:** `161` | **RVA:** `0x83BB0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsnamecompare_a)

The DnsNameCompare function compares two DNS names. Like many DNS functions, the DnsNameCompare function type is implemented in multiple forms to facilitate different character encoding.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_StringCopy`, `dnsapi!Dns_NameCompare_W`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCompare_A(const char* pName1, const char* pName2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pName1` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the first DNS name of the comparison pair. |
| 1 | `pName2` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the second DNS name of the comparison pair. |

- **Returns:** Returns TRUE if the compared names are equivalent, FALSE if they are not.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompare_A("", "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCompare_UTF8`

**Kind:** `Function` | **Ordinal:** `162` | **RVA:** `0x67490` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsNameCompare_UTF8` in the Windows DNS client library (`dnsapi.dll`) implements name compare 8; invokes `dnsapi!Dns_StringCopy`, `kernelbase!CompareStringW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_StringCopy`, `kernelbase!CompareStringW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCompare_UTF8(const wchar_t* string1, const wchar_t* string2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying string1. |
| 1 | `string2` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying string2. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompare_UTF8(L"", L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCompare_W`

**Kind:** `Function` | **Ordinal:** `163` | **RVA:** `0x3D290` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsnamecompare_w)

The DnsNameCompare function compares two DNS names. Like many DNS functions, the DnsNameCompare function type is implemented in multiple forms to facilitate different character encoding.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!CompareStringW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (34 across corpus):** `dnsrslvr!QTableNode::CacheRecord`, `dnsrslvr!MDnsGetLocalAandAAAARecords`, `dnsrslvr!Cache_IsEntryMatched`, `dnsrslvr!CompareRecords`, `dnsrslvr!GetPreferedEntry`, `dsauth!DhcpDsDelServer`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCompare_W(const wchar_t* pName1, const wchar_t* pName2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pName1` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the first DNS name of the comparison pair. |
| 1 | `pName2` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the second DNS name of the comparison pair. |

- **Returns:** Returns TRUE if the compared names are equivalent, FALSE if they are not.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNameCompare_W(L"", L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNameCopy`

**Kind:** `RetiredStub` | **Ordinal:** `164` | **RVA:** `0x8D400` | **CC:** `stdcall` | **x86 stack:** `24B`

On Build 26340, this entry does not copy a DNS name into caller-owned storage. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 24 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsNameCopy();
```

### `dnsapi!DnsNameCopyAllocate`

**Kind:** `RetiredStub` | **Ordinal:** `165` | **RVA:** `0x8D550` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not allocate and return a copy of a DNS name. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNameCopyAllocate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsNameCopyAllocate();
```

### `dnsapi!DnsNetworkInfo_CreateFromFAZ`

**Kind:** `RetiredStub` | **Ordinal:** `166` | **RVA:** `0x8D6A0` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not build a network description from authoritative-zone results. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNetworkInfo_CreateFromFAZ(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsNetworkInfo_CreateFromFAZ();
```

### `dnsapi!DnsNetworkInformation_CreateFromFAZ`

**Kind:** `RetiredStub` | **Ordinal:** `167` | **RVA:** `0x8D7F0` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not create the network-information object for an authoritative-zone lookup. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNetworkInformation_CreateFromFAZ(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsNetworkInformation_CreateFromFAZ();
```

### `dnsapi!DnsNotifyProxyConfigChangePrivate`

**Kind:** `Function` | **Ordinal:** `168` | **RVA:** `0xA9870` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsNotifyProxyConfigChangePrivate` in the Windows DNS client library (`dnsapi.dll`) dispatches notification for proxy config change private; invokes `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtTraceEvent`, `NtUpdateWnfStateData`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_Dl`, `ntdll!RtlPublishWnfStateData`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtTraceEvent`, `NtUpdateWnfStateData`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Callers (1 across corpus):** `dnsrslvr!HandleConfigChange`
- **Signature:** `std::int32_t CBNT_WINAPI DnsNotifyProxyConfigChangePrivate()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_WAIT_1`, `STATUS_NOT_IMPLEMENTED`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNotifyProxyConfigChangePrivate();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsNotifyResolver`

**Kind:** `Function` | **Ordinal:** `169` | **RVA:** `0x5CA90` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsNotifyResolver` in the Windows DNS client library (`dnsapi.dll`) dispatches notification for resolver; invokes `dnsapi!Dns_SendServiceControl`, `dnsapi!Dns_IsMicrosoftDnsServer`, `kernelbase!GetTickCount`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_SendServiceControl`, `dnsapi!Dns_IsMicrosoftDnsServer`, `kernelbase!GetTickCount`, `dnsapi!WPP_SF_Dqd`, `kernelbase!Sleep`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (10 across corpus):** `dhcpcore!DhcpAddIPv4Address`, `dhcpcore!DhcpDynDnsRegisterDhcpOrRasAdapter`, `dhcpcore!DhcpNotifyDNS`, `dhcpcore!DhcpProcessAdapterOnlyApiCall`, `dhcpcore!DhcpUninitializeInterface`, `dhcpcore!InitializeInterface`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsNotifyResolver(std::int32_t value, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `WAIT_IO_COMPLETION`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_SXS_CORRUPT_ACTIVATION_STACK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNotifyResolver(0, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsNotifyResolverClusterIp`

**Kind:** `RetiredStub` | **Ordinal:** `170` | **RVA:** `0x8D940` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not notify the resolver of a cluster address change. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI DnsNotifyResolverClusterIp(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsNotifyResolverClusterIp();
```

### `dnsapi!DnsNotifyResolverEx`

**Kind:** `Function` | **Ordinal:** `171` | **RVA:** `0x65A20` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsNotifyResolverEx` in the Windows DNS client library (`dnsapi.dll`) dispatches notification for resolver extended; invokes `dnsapi!DnsResolverOp`, `dnsapi!WPP_SF_DDDq`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!DnsResolverOp`, `dnsapi!WPP_SF_DDDq`
- **Callers (3 across corpus):** `dnsapi!DnsSetConfigValue`, `ncsi!DnsPoke`, `netprofmsvc!std::_Func_impl_no_alloc<``NetworkListManager::Trigg`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsNotifyResolverEx(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsNotifyResolverEx` directly into `DnsResolverOp` (slot 0) during DNS query or adapter configuration processing. |
| 1 | `__int64Primary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsNotifyResolverEx` directly into `DnsResolverOp` (slot 1) during DNS query or adapter configuration processing. |
| 2 | `__int64Secondary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64Secondary`) recovered from cross-module export declaration for DNS query or adapter configuration routine `DnsNotifyResolverEx`. |
| 3 | `__int64Tertiary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64Tertiary`) recovered from cross-module export declaration for DNS query or adapter configuration routine `DnsNotifyResolverEx`. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsNotifyResolverEx(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsQueryConfig`

**Kind:** `Function` | **Ordinal:** `172` | **RVA:** `0x6B940` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsqueryconfig)

The DnsQueryConfig function enables application programmers to query for the configuration of the local computer or a specific adapter.

- **Internal Behavior / Modes:** Dispatches `switch (Config)` across 5 case(s) (incl. `DnsConfigAddressRegistrationMaxCount`, `DnsConfigPrimaryDomainName_W`, `DnsConfigPrimaryDomainName_A`, `DnsConfigPrimaryDomainName_UTF8`, `DnsConfigDnsServerList`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `dnsapi!WPP_SF_dDDSq`, `dnsapi!Config_GetDnsServerListIp4`, `kernelbase!GetLastError`, `dnsapi!Reg_GetPrimaryDomainName`, `dnsapi!LookupDwordConfigValue`, `dnsapi!WPP_SF_d`, `dnsapi!Reg_GetFullHostName`, `dnsapi!Reg_GetHostName`, `dnsapi!Config_GetDnsServerList`, `dnsapi!DnsAddrArray_Sizeof`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `dnsapi!DnsQueryConfigAllocEx`, `iphlpapi!AllocateAndGetFixedInfo`, `iphlpapi!AllocateAndGetPerAdapterInfo`, `netid!sub_180013840`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryConfig(std::uint32_t config, std::uint32_t flag, const wchar_t* pwsAdapterName, void* pReserved, void* pBuffer, std::uint32_t* pBufLen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `config` | `std::uint32_t` | `in` | `4/4B` | A DNS_CONFIG_TYPE value that specifies the configuration type of the information to be queried. |
| 1 | `flag` | `std::uint32_t` | `in` | `4/4B` | A value that specifies whether to allocate memory for the configuration information. Set Flag to DNS_CONFIG_FLAG_ALLOC to allocate memory; otherwise, set it to 0. Note Free the allocated memory with LocalFree . |
| 2 | `pwsAdapterName` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a string that represents the adapter name against which the query is run. |
| 3 | `pReserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use. |
| 4 | `pBuffer` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the query response. The following table shows the data type of the buffer for each of the Config parameter values. |
| 5 | `pBufLen` | `std::uint32_t*` | `inout` | `8/4B` | The length of the buffer, in bytes. If the buffer provided is not sufficient, an error is returned and pBufferLength contains the minimum necessary buffer size. Ignored on input if Flag is set to TRUE . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pBufLenVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsQueryConfig(0U, 0U, L"", nullptr, nullptr, &pBufLenVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQueryConfigAllocEx`

**Kind:** `Function` | **Ordinal:** `173` | **RVA:** `0x6BCB0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsQueryConfigAllocEx` in the Windows DNS client library (`dnsapi.dll`) queries config alloc extended; invokes `dnsapi!WPP_SF_dDSd`, `dnsapi!DnsQueryConfig`, `dnsapi!DnsGetConfigRpc`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Dispatches `switch (Config)` across 4 case(s) (incl. `65539`, `65860`, `65861`, `66048`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dnsapi!WPP_SF_dDSd`, `dnsapi!DnsQueryConfig`, `dnsapi!DnsGetConfigRpc`, `dnsapi!Dns_GetNetinfoProperties`, `dnsapi!Config_GetSearchList`, `dnsapi!DnsFreeConfigRpc`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `ipnathlp!DhcpRmBindInterface`, `ipnathlp!V2DhcpRmBindInterface`, `ipnathlp!NatQuerySharedConnectionDomainName`, `mswsock!Dns_NSPStartup`, `mswsock!Rnr_DoHostnameLookup`, `mswsock!SaBlob_Query`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsQueryConfigAllocEx(std::uint32_t config, const wchar_t* pwsAdapterName, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `config` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying config. |
| 1 | `pwsAdapterName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pws adapter name. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS query or adapter configuration argument consumed by `DnsQueryConfigAllocEx` when dispatching through `WPP_SF_dDSd`. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsQueryConfigAllocEx(0U, L"", 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsQueryConfigDword`

**Kind:** `Function` | **Ordinal:** `174` | **RVA:** `0x56E40` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsQueryConfigDword` in the Windows DNS client library (`dnsapi.dll`) queries config dword; invokes `dnsapi!WPP_SF_dS`, `dnsapi!Reg_GetDword`, `dnsapi!WPP_SF_DddS`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_dS`, `dnsapi!Reg_GetDword`, `dnsapi!WPP_SF_DddS`
- **Callers (12 across corpus):** `dhcpcore!DhcpAppendHostNameOption`, `dhcpcore!DhcpDynDnsGetDynDNSOption`, `dhcpcore!DhcpDynDnsRegisterDhcpOrRasAdapter`, `dhcpcore!GetPerAdapterRegConfig`, `dhcpcore6!Dhcpv6AppendParamRequestList`, `dhcpcore6!Dhcpv6DynDnsGetDynDNSOption`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryConfigDword(std::uint32_t flags, const wchar_t* text)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `text` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying text. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsQueryConfigDword(0U, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQueryEx`

**Kind:** `Function` | **Ordinal:** `175` | **RVA:** `0x41300` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsqueryex)

The DnsQueryEx function is the asynchronous generic query interface to the DNS namespace. It provides application developers with a DNS query resolution interface. Like DnsQuery , DnsQueryEx can be used to make synchronous queries to the DNS namespace as well.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlQueryPerformanceCounter`, `dnsapi!ValidateDnsQueryExParameters`, `dnsapi!GetCustomServersFromSettings`, `dnsapi!Query_PrivateExW`, `dnsapi!DnsApiFree`, `dnsapi!Trace_LogQueryDurationFromStart`, `dnsapi!WPP_SF_d`, `dnsapi!DnsAddrArray_CopyAndExpand`, `dnsapi!Dns_Allocate`
- **Syscall Reach:** `NtQueryPerformanceCounter`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`
- **Callers (16 across corpus):** `dnsapi!ResolveContext::StartDnsQueries`, `dnsapi!DnsGetDdrInfoSendQuery`, `dnsapi!DnsServiceBrowse`, `dnsapi!Query_Private`, `dnsrslvr!Hijack_Complete1`, `dnsrslvr!Hijack_Start`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryEx(void* pQueryRequest, void* pQueryResults, void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pQueryRequest` | `void*` | `in` | `8/4B` | A pointer to a DNS_QUERY_REQUEST or DNS_QUERY_REQUEST3 structure that contains the query request information. |
| 1 | `pQueryResults` | `void*` | `inout` | `8/4B` | A pointer to a DNS_QUERY_RESULT structure that contains the results of the query. |
| 2 | `pCancelHandle` | `void*` | `inout, opt` | `8/4B` | A pointer to a DNS_QUERY_CANCEL structure that can be used to cancel a pending asynchronous query. Note An application should not free this structure until the DNS_QUERY_COMPLETION_ROUTINE callback is invoked. |

- **Returns:** The DnsQueryEx function has the following possible return values:
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `DNS_INFO_NO_RECORDS`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_SUCCESS`, `STATUS_WX86_EXCEPTION_CONTINUE`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsQueryEx(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQueryExA`

**Kind:** `RetiredStub` | **Ordinal:** `176` | **RVA:** `0x8DA90` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsqueryex)

On Build 26340, this entry does not start a DNS lookup for an ANSI query name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryExA(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsQueryExA();
```

### `dnsapi!DnsQueryExUTF8`

**Kind:** `RetiredStub` | **Ordinal:** `177` | **RVA:** `0x8DBE0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not start a DNS lookup for a UTF-8 query name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryExUTF8(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsQueryExUTF8();
```

### `dnsapi!DnsQueryExW`

**Kind:** `RetiredStub` | **Ordinal:** `178` | **RVA:** `0x8DD30` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsqueryex)

On Build 26340, this entry does not start a DNS lookup for a UTF-16 query name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryExW(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsQueryExW();
```

### `dnsapi!DnsQueryRaw`

**Kind:** `Function` | **Ordinal:** `179` | **RVA:** `0xC0D10` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsQueryRaw` in the Windows DNS client library (`dnsapi.dll`) queries raw; invokes `ucrtbase!memset`, `dnsapi!WPP_SF_qq`, `ntdll!RtlQueryPerformanceCounter`; reaches syscall(s) `NtQueryPerformanceCounter`, `NtAlertThreadByThreadIdEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_qq`, `ntdll!RtlQueryPerformanceCounter`, `dnsapi!DnsRawValidateDnsQueryRawParameters`, `dnsapi!DnsRawExtractQueryInfo`, `dnsapi!GetCustomServersFromSettings`, `dnsapi!DnsRawCreateQueryResult`, `dnsapi!DnsRawCreatePrivateResult`, `dnsapi!Query_PrivateExW`, `dnsapi!DnsRawStartInlineCompletion`
- **Syscall Reach:** `NtQueryPerformanceCounter`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!DnsFwQuery`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQueryRaw(void* queryRequest, void* cancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `queryRequest` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing query request storage. |
| 1 | `cancelHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing cancel handle storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_NOTHING_TO_TERMINATE`, `STATUS_SUCCESS`, `STATUS_WX86_EXCEPTION_CONTINUE`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsQueryRaw(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQueryRawResultFree`

**Kind:** `Function` | **Ordinal:** `180` | **RVA:** `0xC10F0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsQueryRawResultFree` in the Windows DNS client library (`dnsapi.dll`) queries raw result free; invokes `dnsapi!DnsRawFreeQueryRawResultMembers`, `dnsapi!DnsApiFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsRawFreeQueryRawResultMembers`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `dnsrslvr!DnsFwDerefContext`, `dnsrslvr!DnsFwKeepaliveContext`, `dnsrslvr!DnsFwQueryCommonCompletionRoutine`
- **Signature:** `void CBNT_WINAPI DnsQueryRawResultFree(void* queryResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `queryResults` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving query results on output. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsQueryRawResultFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsQuery_A`

**Kind:** `Function` | **Ordinal:** `181` | **RVA:** `0x426B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsquery_a)

The DnsQuery function type is the generic query interface to the DNS namespace, and provides application developers with a DNS query resolution interface.

- **Internal Behavior / Modes:** Straight-line execution (~27 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Query_Shim`
- **Callers (9 across corpus):** `libsmartscreenn!wp::IpLookupHost`, `libsmartscreenn!wp::NameserverHost`, `libsmartscreenn!DnsQuery_A_0`, `smartscreen!DnsQuery_A`, `smartscreen!sub_1800BD4BC`, `smartscreen!sub_1800BD8DC`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQuery_A(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void* ppQueryResults, void** pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to query. |
| 1 | `wType` | `std::uint16_t` | `in` | `2/2B` | A value that represents the Resource Record (RR) DNS Record Type that is queried. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Query Options to use in the DNS query. Options can be combined and all options override DNS_QUERY_STANDARD . |
| 3 | `pExtra` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `ppQueryResults` | `void*` | `out, opt` | `8/4B` | Optional. A pointer to a pointer that points to the list of RRs that comprise the response. For more information, see the Remarks section. |
| 5 | `pReserved` | `void**` | `out, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* pReservedOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsQuery_A("", 0U, 0U, nullptr, nullptr, &pReservedOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQuery_UTF8`

**Kind:** `Function` | **Ordinal:** `182` | **RVA:** `0x42650` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsquery_utf8)

The DnsQuery function type is the generic query interface to the DNS namespace, and provides application developers with a DNS query resolution interface.

- **Internal Behavior / Modes:** Straight-line execution (~27 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Query_Shim`
- **Callers (7 across corpus):** `kerberos!NetpSrvNext`, `kerberos!NetpSrvOpen`, `logoncli!NetpSrvNext`, `logoncli!NetpSrvOpen`, `netlogon!NetpSrvNext`, `netlogon!NetpSrvOpen`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQuery_UTF8(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void* ppQueryResults, void** pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to query. |
| 1 | `wType` | `std::uint16_t` | `in` | `2/2B` | A value that represents the Resource Record (RR) DNS Record Type that is queried. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Query Options to use in the DNS query. Options can be combined and all options override DNS_QUERY_STANDARD . |
| 3 | `pExtra` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `ppQueryResults` | `void*` | `out, opt` | `8/4B` | Optional. A pointer to a pointer that points to the list of RRs that comprise the response. For more information, see the Remarks section. |
| 5 | `pReserved` | `void**` | `out, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* pReservedOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsQuery_UTF8("", 0U, 0U, nullptr, nullptr, &pReservedOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsQuery_W`

**Kind:** `Function` | **Ordinal:** `183` | **RVA:** `0x434D0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsquery_w)

The DnsQuery function type is the generic query interface to the DNS namespace, and provides application developers with a DNS query resolution interface.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlQueryPerformanceCounter`, `ucrtbase!memset`, `dnsapi!Query_PrivateExW`, `ntdll!RtlFreeHeap`, `dnsapi!Trace_LogQueryDuration`, `kernelbase!GetProcessHeap`, `dnsapi!ExtraInfo_GetServerListUnknownFormat`
- **Syscall Reach:** `NtQueryPerformanceCounter`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`
- **Callers (19 across corpus):** `activesyncprovider!sub_1800CA378`, `dnsrslvr!Mcast_VerifyName`, `fwpuclnt!FwpGetExpandedPeerName`, `ieapfltr!sub_18003ED9C`, `ieapfltr!sub_18003F398`, `ieapfltr!sub_18008F178`
- **Signature:** `std::int32_t CBNT_WINAPI DnsQuery_W(const wchar_t* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void* ppQueryResults, void** pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to query. |
| 1 | `wType` | `std::uint16_t` | `in` | `2/2B` | A value that represents the Resource Record (RR) DNS Record Type that is queried. |
| 2 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Query Options to use in the DNS query. Options can be combined and all options override DNS_QUERY_STANDARD . |
| 3 | `pExtra` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `ppQueryResults` | `void*` | `out, opt` | `8/4B` | Optional. A pointer to a pointer that points to the list of RRs that comprise the response. For more information, see the Remarks section. |
| 5 | `pReserved` | `void**` | `out, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_WX86_EXCEPTION_CONTINUE`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
void* pReservedOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeDnsQuery_W(L"", 0U, 0U, nullptr, nullptr, &pReservedOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsRecordBuild_UTF8`

**Kind:** `RetiredStub` | **Ordinal:** `184` | **RVA:** `0x8DE80` | **CC:** `stdcall` | **x86 stack:** `28B`

On Build 26340, this entry does not construct a record from UTF-8 DNS data. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 28 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRecordBuild_UTF8(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsRecordBuild_UTF8();
```

### `dnsapi!DnsRecordBuild_W`

**Kind:** `Function` | **Ordinal:** `185` | **RVA:** `0x83BC0` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `DnsRecordBuild_W` in the Windows DNS client library (`dnsapi.dll`) implements record build (UTF-16); invokes `dnsapi!WPP_SF_qSdddd`, `dnsapi!Dns_AllocateRecord`, `dnsapi!DnsPrint_Record`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory` and returns object handle.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_qSdddd`, `dnsapi!Dns_AllocateRecord`, `dnsapi!DnsPrint_Record`, `dnsapi!Dns_RecordTableIndexForType`, `kernelbase!GetLastError`, `dnsapi!WPP_SF_Dd`, `ntdll!RtlSetLastWin32Error`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint16_t* CBNT_WINAPI DnsRecordBuild_W(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2, std::int32_t value, std::uint8_t byteValue, std::uint32_t flags, std::uintptr_t contextValue3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsRecordBuild_W` directly into `Dns_RecordBuild_W` (slot 0) during DNS query or adapter configuration processing. |
| 1 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 2 | `__int64Primary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsRecordBuild_W` directly into `Dns_RecordBuild_W` (slot 2) during DNS query or adapter configuration processing. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 4 | `byteValue` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying byte value. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `__int64Secondary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsRecordBuild_W` directly into `Dns_RecordBuild_W` (slot 6) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint16_t*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `DNS_ERROR_INVALID_TYPE`, `ERROR_INVALID_DATA`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordBuild_W(0ULL, L"", 0ULL, 0, 0U, 0U, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsRecordCompare`

**Kind:** `Function` | **Ordinal:** `186` | **RVA:** `0x83BD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordcompare)

The DnsRecordCompare function compares two DNS resource records (RR).

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `DW & 0x18`, `DW & 0x10000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_Dl`, `dnsapi!Dns_NameComparePrivate`, `dnsapi!FlatRecordCompare`, `dnsapi!WPP_SF_d`, `dnsapi!Dns_RecordTableIndexForType`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRecordCompare(void* pRecord1, void* pRecord2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecord1` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the first DNS RR of the comparison pair. |
| 1 | `pRecord2` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the second DNS RR of the comparison pair. |

- **Returns:** Returns TRUE if the compared records are equivalent, FALSE if they are not.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordCompare(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsRecordCopyEx`

**Kind:** `Function` | **Ordinal:** `187` | **RVA:** `0x67BC0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordcopyex)

The DnsRecordCopyEx function creates a copy of a specified resource record (RR). The DnsRecordCopyEx function is also capable of converting the character encoding during the copy operation.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!privateRecordCopy_New`
- **Signature:** `void* CBNT_WINAPI DnsRecordCopyEx(void* pRecord, std::uint32_t charSetIn, std::uint32_t charSetOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecord` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the RR to be copied. |
| 1 | `charSetIn` | `std::uint32_t` | `in` | `4/4B` | A DNS_CHARSET value that specifies the character encoding of the source RR. |
| 2 | `charSetOut` | `std::uint32_t` | `in` | `4/4B` | A DNS_CHARSET value that specifies the character encoding required of the destination record. |

- **Returns:** Successful execution returns a pointer to the (newly created) destination record. Otherwise, returns null.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordCopyEx(nullptr, 0U, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsRecordListFree`

**Kind:** `Function` | **Ordinal:** `188` | **RVA:** `0x673F0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordlistfree)

The DnsRecordListFree function frees memory allocated for DNS records obtained using the DnsQuery function.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Dns_RecordListFreeEx`
- **Signature:** `void CBNT_WINAPI DnsRecordListFree(void* pRecordList, std::uint32_t freeType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecordList` | `void*` | `inout, opt` | `8/4B` | A pointer to a DNS_RECORD structure that contains the list of DNS records to be freed. |
| 1 | `freeType` | `std::uint32_t` | `in` | `4/4B` | A specifier of how the record list should be freed. The only type currently supported is a deep freeing of the entire record list. For more information and a list of values, see the DNS_FREE_TYPE enumeration. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsRecordListFree(nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsRecordListUnmapV4MappedAAAAInPlace`

**Kind:** `Function` | **Ordinal:** `189` | **RVA:** `0x697B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsRecordListUnmapV4MappedAAAAInPlace` in the Windows DNS client library (`dnsapi.dll`) implements record list unmap 4 mapped AAAA in place; invokes `dnsapi!IP6_IS_ADDR_V4MAPPED`, `dnsapi!WPP_SF_q`, `dnsapi!Dns_UnmapV4MappedToARecord`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 1 loop(s) across ~23 decompiled lines.
- **Direct Callees:** `dnsapi!IP6_IS_ADDR_V4MAPPED`, `dnsapi!WPP_SF_q`, `dnsapi!Dns_UnmapV4MappedToARecord`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsRecordListUnmapV4MappedAAAAInPlace(std::uintptr_t param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpMem` | `std::uintptr_t` | `in` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsRecordListUnmapV4MappedAAAAInPlace` directly into `Dns_RecordListUnmapV4MappedAAAAInPlace` (slot 0) during DNS query or adapter configuration processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordListUnmapV4MappedAAAAInPlace(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsRecordSetCompare`

**Kind:** `Function` | **Ordinal:** `190` | **RVA:** `0x83BE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordsetcompare)

The DnsRecordSetCompare function compares two RR sets. In `dnsapi.dll`, it accepts 4 parameter(s) (`pRR1`, `pRR2`, `ppDiff1`, `ppDiff2`); delegates to `dnsapi!Dns_RecordSetCompareEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!Dns_RecordSetCompareEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRecordSetCompare(void* pRR1, void* pRR2, void* ppDiff1, void* ppDiff2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRR1` | `void*` | `inout` | `8/4B` | A pointer to a DNS_RECORD structure that contains the first DNS RR set of the comparison pair. |
| 1 | `pRR2` | `void*` | `inout` | `8/4B` | A pointer to a DNS_RECORD structure that contains the second DNS resource record set of the comparison pair. |
| 2 | `ppDiff1` | `void*` | `out, opt` | `8/4B` | A pointer to a DNS_RECORD pointer that contains the list of resource records built as a result of the arithmetic performed on them: pRRSet1 minus pRRSet2 . |
| 3 | `ppDiff2` | `void*` | `out, opt` | `8/4B` | A pointer to a DNS_RECORD pointer that contains the list of resource records built as a result of the arithmetic performed on them: pRRSet2 minus pRRSet1 . |

- **Returns:** Returns TRUE if the compared record sets are equivalent, FALSE if they are not.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordSetCompare(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsRecordSetCopyEx`

**Kind:** `Function` | **Ordinal:** `191` | **RVA:** `0x83C00` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordsetcopyex)

The DnsRecordSetCopyEx function creates a copy of a specified resource record set. The DnsRecordSetCopyEx function is also capable of converting the character encoding during the copy operation.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Dns_RecordListCopyEx`
- **Callers (1 across corpus):** `windows.networking!StreamSocketTcpConnectorBase::InitializeRemoteAddres`
- **Signature:** `void* CBNT_WINAPI DnsRecordSetCopyEx(void* pRecordSet, std::uint32_t charSetIn, std::uint32_t charSetOut)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecordSet` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the resource record set to be copied. |
| 1 | `charSetIn` | `std::uint32_t` | `in` | `4/4B` | A DNS_CHARSET value that specifies the character encoding of the source resource record set. |
| 2 | `charSetOut` | `std::uint32_t` | `in` | `4/4B` | A DNS_CHARSET value that specifies the character encoding required of the destination record set. |

- **Returns:** Successful execution returns a pointer to the newly created destination record set. Otherwise, it returns null.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordSetCopyEx(nullptr, 0U, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsRecordSetDetach`

**Kind:** `Function` | **Ordinal:** `192` | **RVA:** `0x83C20` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsrecordsetdetach)

The DnsRecordSetDetach function detaches the first record set from a specified list of DNS records.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!CompareStringW`, `dnsapi!Dns_NameCompare_A`, `dnsapi!Dns_NameCompare_UTF8`, `dnsapi!Dns_StringCopyAllocate`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void* CBNT_WINAPI DnsRecordSetDetach(void* pRecordList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecordList` | `void*` | `inout` | `8/4B` | A pointer, on input, to a DNS_RECORD structure that contains the list prior to the detachment of the first DNS record in the list of DNS records. |

- **Returns:** On return, the DnsRecordSetDetach function points to the detached DNS record set.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordSetDetach(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsRecordStringForType`

**Kind:** `Function` | **Ordinal:** `193` | **RVA:** `0x83C30` | **CC:** `stdcall` | **x86 stack:** `4B`

Records string for type within the DNS client resolver; operates directly in `dnsapi.dll` with `1` parameter(s).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `const char* CBNT_WINAPI DnsRecordStringForType(std::uint16_t codeUnit)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `codeUnit` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying code unit. |

- **Returns:** `const char*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRecordStringForType(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsRecordStringForWritableType`

**Kind:** `RetiredStub` | **Ordinal:** `194` | **RVA:** `0x8DFD0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not produce text describing a writable DNS record type. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRecordStringForWritableType(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsRecordStringForWritableType();
```

### `dnsapi!DnsRecordTypeForName`

**Kind:** `RetiredStub` | **Ordinal:** `195` | **RVA:** `0x8E120` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not look up a numeric record type by its text name. It can report a diagnostic event without consuming the legacy arguments. Returns a zero 16-bit value. No lookup or allocation follows.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint16_t CBNT_WINAPI DnsRecordTypeForName(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns a zero 16-bit value. No lookup or allocation follows.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsRecordTypeForName();
```

### `dnsapi!DnsRegisterLocal`

**Kind:** `RetiredStub` | **Ordinal:** `196` | **RVA:** `0x8E270` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not register the local host with the DNS resolver. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRegisterLocal(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsRegisterLocal();
```

### `dnsapi!DnsReleaseContextHandle`

**Kind:** `Function` | **Ordinal:** `197` | **RVA:** `0x86F10` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsreleasecontexthandle)

Disposes of the local identity and associated resources held by a DNS update context.

- **Internal Behavior / Modes:** Release independent contexts acquired through the ANSI and Unicode APIs.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `sspicli!SspiFreeAuthIdentity`, `dnsapi!WPP_SF_`, `dnsapi!Dns_TimeoutSecurityContextList`, `dnsapi!Dns_FreeAuthIdentityCredentials`, `dnsapi!Dns_FreeSecurityContext`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsapi!DhcpSrv_PrivateCleanup`
- **Signature:** `void CBNT_WINAPI DnsReleaseContextHandle(HANDLE hContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hContext` | `HANDLE` | `in` | `8/4B` | Handle returned by either DnsAcquireContextHandle variant. Release it once. |

- **Returns:** No return value. The context is invalid after release.
- **Status and boundary behavior** No error code is returned. The released context cannot be reused.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsReleaseContextHandle();
```

### `dnsapi!DnsRemoveNrptRule`

**Kind:** `Function` | **Ordinal:** `198` | **RVA:** `0x64D10` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsRemoveNrptRule` in the Windows DNS client library (`dnsapi.dll`) removes nrpt rule; invokes `dnsapi!WPP_SF_S`, `ucrtbase!memset`, `dnsapi!WPP_SF_SSSqd`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_S`, `ucrtbase!memset`, `dnsapi!WPP_SF_SSSqd`, `ntdll!RtlGetPersistedStateLocation`, `dnsapi!WPP_SF_SSSd`, `dnsapi!HRESULT_FROM_NTSTATUS`, `dnsapi!StringCbCopyW`, `dnsapi!WPP_SF_d`, `dnsapi!WPP_SF_SSSS`, `dnsapi!WX_WIN32_FROM_HR`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryValueKey`
- **Callers (4 across corpus):** `firewallapi!RasRemoveNrptRules`, `mpssvc!RasRemoveNrptRules`, `rascustom!RasRemoveNrptRules`, `rasmans!RasRemoveNrptRules`
- **Signature:** `std::int32_t CBNT_WINAPI DnsRemoveNrptRule(const wchar_t* subKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `subKey` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying sub key. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_SUCCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER_3`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_INTEGER_OVERFLOW`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRemoveNrptRule(L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsRemoveRegistrations`

**Kind:** `Function` | **Ordinal:** `199` | **RVA:** `0x8E3C0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsRemoveRegistrations` in the Windows DNS client library (`dnsapi.dll`) removes registrations; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsRemoveRegistrations()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsRemoveRegistrations();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsReplaceRecordSetA`

**Kind:** `Function` | **Ordinal:** `200` | **RVA:** `0x86FC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsreplacerecordseta)

The DnsReplaceRecordSet function type replaces an existing resource record (RR) set.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!replaceRecordSetPrivate`
- **Signature:** `std::int32_t CBNT_WINAPI DnsReplaceRecordSetA(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReplaceSet` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the RR set that replaces the existing set. The specified RR set is replaced with the contents of pNewSet . To delete a RR set, specify the set in pNewSet , but set RDATA to NULL . |
| 1 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 2 | `hContext` | `HANDLE` | `in, opt` | `8/4B` | The handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 3 | `pExtraInfo` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsReplaceRecordSetA(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsReplaceRecordSetUTF8`

**Kind:** `Function` | **Ordinal:** `201` | **RVA:** `0x872A0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsreplacerecordsetutf8)

The DnsReplaceRecordSet function type replaces an existing resource record (RR) set.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!replaceRecordSetPrivate`
- **Callers (2 across corpus):** `netlogon!NlDnsUpdate`, `netlogon!NlDnsUpdateRequestWorker`
- **Signature:** `std::int32_t CBNT_WINAPI DnsReplaceRecordSetUTF8(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReplaceSet` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the RR set that replaces the existing set. The specified RR set is replaced with the contents of pNewSet . To delete a RR set, specify the set in pNewSet , but set RDATA to NULL . |
| 1 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 2 | `hContext` | `HANDLE` | `in, opt` | `8/4B` | The handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 3 | `pExtraInfo` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsReplaceRecordSetUTF8(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsReplaceRecordSetW`

**Kind:** `Function` | **Ordinal:** `202` | **RVA:** `0x87580` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsreplacerecordsetw)

The DnsReplaceRecordSet function type replaces an existing resource record (RR) set.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!replaceRecordSetPrivate`
- **Callers (2 across corpus):** `dnsapi!DynDnsAddEntry`, `dnsrslvr!areg_UpdatePtrRecords`
- **Signature:** `std::int32_t CBNT_WINAPI DnsReplaceRecordSetW(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReplaceSet` | `void*` | `in` | `8/4B` | A pointer to a DNS_RECORD structure that contains the RR set that replaces the existing set. The specified RR set is replaced with the contents of pNewSet . To delete a RR set, specify the set in pNewSet , but set RDATA to NULL . |
| 1 | `options` | `std::uint32_t` | `in` | `4/4B` | A value that contains a bitmap of DNS Update Options . Options can be combined and all options override DNS_UPDATE_SECURITY_USE_DEFAULT . |
| 2 | `hContext` | `HANDLE` | `in, opt` | `8/4B` | The handle to the credentials of a specific account. Used when secure dynamic update is required. This parameter is optional. |
| 3 | `pExtraInfo` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 4 | `pReserved` | `void*` | `inout, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |

- **Returns:** Returns success confirmation upon successful completion. Otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsReplaceRecordSetW(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsResetQueryRetryTimeouts`

**Kind:** `RetiredStub` | **Ordinal:** `203` | **RVA:** `0x8E510` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not restore default DNS query retry intervals. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsResetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsResetQueryRetryTimeouts();
```

### `dnsapi!DnsResolverOp`

**Kind:** `Function` | **Ordinal:** `204` | **RVA:** `0x420F0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsResolverOp` in the Windows DNS client library (`dnsapi.dll`) implements resolver op; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!WPP_SF_DDS`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (5 across corpus):** `dnsapi!DnsDhcpRemoveRegistrations`, `dnsapi!DnsDhcpTriggerAdapterRegistration`, `dnsapi!DnsNotifyResolverEx`, `ncsi!DnsUpdateCaptivePortal`, `tcpipcfg!CTcpip6cfg::HrReconfigDns`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsResolverOp(std::uintptr_t contextValue, std::uintptr_t contextValue2, const wchar_t* wideText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS query or adapter configuration argument consumed by `DnsResolverOp` when dispatching through `GetDnsRpcBindingHandleRef`. |
| 1 | `ch` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`ch`) recovered from binary symbol analysis for DNS query or adapter configuration routine `DnsResolverOp`. |
| 2 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsResolverOp(0ULL, 0ULL, L"");
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsResolverQueryHvsi`

**Kind:** `Function` | **Ordinal:** `205` | **RVA:** `0x44DB0` | **CC:** `stdcall` | **x86 stack:** `32B`

Routine `DnsResolverQueryHvsi` in the Windows DNS client library (`dnsapi.dll`) implements resolver query hvsi; invokes `ntdll!RtlQueryPerformanceCounter`, `dnsapi!WPP_SF_SDDDD`, `dnsapi!SyncResolverQueryRpc`; reaches syscall(s) `NtQueryPerformanceCounter`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlQueryPerformanceCounter`, `dnsapi!WPP_SF_SDDDD`, `dnsapi!SyncResolverQueryRpc`, `dnsapi!WPP_SF_Dd`, `dnsapi!WPP_SF_d`, `dnsapi!Dns_FreeMsgBufRpc`, `dnsapi!Trace_LogQueryDuration`
- **Syscall Reach:** `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI DnsResolverQueryHvsi(const wchar_t* wideText, std::uint16_t codeUnit, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 1 | `codeUnit` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying code unit. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 4 | `value3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value3. |
| 5 | `dnsAuxData` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsResolverQueryHvsi` directly into `SyncResolverQueryRpc` (slot 8) during DNS query or adapter configuration processing. |
| 6 | `dnsTag` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsResolverQueryHvsi` directly into `SyncResolverQueryRpc` (slot 9) during DNS query or adapter configuration processing. |
| 7 | `dnsExtra` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsResolverQueryHvsi` directly into `SyncResolverQueryRpc` (slot 10) during DNS query or adapter configuration processing. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_WX86_EXCEPTION_CONTINUE`, `STATUS_DATATYPE_MISALIGNMENT`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsResolverQueryHvsi(L"", 0U, 0, 0, 0, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsScreenLocalAddrsForRegistration`

**Kind:** `RetiredStub` | **Ordinal:** `206` | **RVA:** `0x8E660` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not select local addresses for DNS registration. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsScreenLocalAddrsForRegistration(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsScreenLocalAddrsForRegistration();
```

### `dnsapi!DnsServiceBrowse`

**Kind:** `Function` | **Ordinal:** `207` | **RVA:** `0x3A420` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsservicebrowse)

Used to initiate a DNS-SD discovery for services running on the local network.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!IsServiceNameLocal`, `dnsapi!BrowseContext::CreateInstance`, `dnsapi!DnsStartMulticastQuery`, `dnsapi!CallbackContext::deref`, `dnsapi!WPP_SF_qq`, `dnsapi!WPP_SF_SDD`, `kernelbase!CreateEventW`, `kernelbase!GetLastError`, `dnsapi!DnsQueryEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`
- **Callers (2 across corpus):** `dafdnssd!CDnsSdQuery::StartBrowseQuery`, `doclient!CDnsSearcher::_Start`
- **Signature:** `std::int32_t CBNT_WINAPI DnsServiceBrowse(void* pRequest, void* pCancel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRequest` | `void*` | `in` | `8/4B` | A pointer to a DNS_SERVICE_BROWSE_REQUEST structure that contains the browse request information. |
| 1 | `pCancel` | `void*` | `in` | `8/4B` | A pointer to a DNS_SERVICE_CANCEL structure that can be used to cancel a pending asynchronous browsing operation. This handle must remain valid until the query is canceled. |

- **Returns:** If successful, returns DNS_REQUEST_PENDING; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_GEN_FAILURE`, `ERROR_WRITE_PROTECT`, `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `ERROR_ALREADY_EXISTS`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_UNSUCCESSFUL`, `STATUS_TOO_LATE`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ALERTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceBrowse(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsServiceBrowseCancel`

**Kind:** `Function` | **Ordinal:** `208` | **RVA:** `0x60000` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsservicebrowsecancel)

Used to cancel a running DNS-SD discovery query. In `dnsapi.dll`, it accepts 1 parameter(s) (`pCancelHandle`); delegates to `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`
- **Callers (2 across corpus):** `dafdnssd!CDnsSdQuery::EndQuery`, `doclient!CDnsSearcher::Stop`
- **Signature:** `std::int32_t CBNT_WINAPI DnsServiceBrowseCancel(void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCancelHandle` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_CANCEL structure that was passed to the DnsServiceBrowse call that is to be cancelled. |

- **Returns:** If successful, returns ERROR_SUCCESS; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_CANCELLED`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceBrowseCancel(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsServiceConstructInstance`

**Kind:** `Function` | **Ordinal:** `209` | **RVA:** `0x3C9C0` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsserviceconstructinstance)

Used to build a DNS_SERVICE_INSTANCE structure from data that describes it.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `dnsapi!Dns_CreateStringCopy_W`, `dnsapi!Dns_Allocate`, `dnsapi!WPP_SF_`, `kernelbase!GetProcessHeap`, `dnsapi!WPP_SF_SS_IPV4__IPV6_DDDDD`, `dnsapi!WPP_SF_DSS`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (8 across corpus):** `dafdnssd!CDnsSdQuery::ProcessServiceInstancesFromPTR`, `dnsapi!CallbackContext::buildServiceInstance`, `dnsapi!DnsServiceCopyInstance`, `doclient!CDnsRegistrar::_Register`, `wifidisplay!CMiracastSinkSessionMgr::PublishDnsSdService`, `windows.networking!DnsHelper::CopyDnsServiceInstance`
- **Signature:** `void* CBNT_WINAPI DnsServiceConstructInstance(const wchar_t* pServiceName, const wchar_t* pHostName, void* pIp4, void* pIp6, std::uint16_t wPort, std::uint16_t wPriority, std::uint16_t wWeight, std::uint32_t dwPropertiesCount, const wchar_t** keys, const wchar_t** values)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServiceName` | `const wchar_t*` | `in` | `8/4B` | A string that represents the name of the service. |
| 1 | `pHostName` | `const wchar_t*` | `in` | `8/4B` | A string that represents the name of the host of the service. |
| 2 | `pIp4` | `void*` | `in` | `8/4B` | A pointer to an IP4_ADDRESS structure that represents the service-associated IPv4 address. |
| 3 | `pIp6` | `void*` | `in` | `8/4B` | A pointer to an IP6_ADDRESS structure that represents the service-associated IPv6 address. |
| 4 | `wPort` | `std::uint16_t` | `in` | `2/2B` | A value that represents the port on which the service is running. |
| 5 | `wPriority` | `std::uint16_t` | `in` | `2/2B` | A value that represents the service priority. |
| 6 | `wWeight` | `std::uint16_t` | `in` | `2/2B` | A value that represents the service weight. |
| 7 | `dwPropertiesCount` | `std::uint32_t` | `in` | `4/4B` | The number of properties&mdash;defines the number of elements in the arrays of the keys and values parameters. |
| 8 | `keys` | `const wchar_t**` | `in` | `8/4B` | A pointer to an array of string values that represent the property keys. |
| 9 | `values` | `const wchar_t**` | `in` | `8/4B` | A pointer to an array of string values that represent the corresponding property values. |

- **Returns:** A pointer to a newly allocated DNS_SERVICE_INSTANCE structure, built from the passed-in parameters. Your application is responsible for freeing the associated memory by calling DnsServiceFreeInstance.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceConstructInstance(L"", L"", nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsServiceCopyInstance`

**Kind:** `Function` | **Ordinal:** `210` | **RVA:** `0x3BF10` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsservicecopyinstance)

Used to copy a DNS_SERVICE_INSTANCE structure. In `dnsapi.dll`, it accepts 1 parameter(s) (`pOrig`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `void*`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsServiceConstructInstance`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (5 across corpus):** `dnsapi!McastRegisterContext::Initialize`, `dnsapi!RegisterContext::Initialize`, `dnsapi!McastRegisterContext::InvokeCallback`, `dnsapi!RegisterContext::InvokeCallback`, `ncbservice!SharedSocket::CopyDnsRegistrationData`
- **Signature:** `void* CBNT_WINAPI DnsServiceCopyInstance(void* pOrig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pOrig` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_INSTANCE structure that is to be copied. |

- **Returns:** A pointer to a newly allocated DNS_SERVICE_INSTANCE structure that's a copy of pOrig. Your application is responsible for freeing the associated memory by calling DnsServiceFreeInstance.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceCopyInstance(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsServiceDeRegister`

**Kind:** `Function` | **Ordinal:** `211` | **RVA:** `0x3BBA0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsservicederegister)

Used to remove a registered service. In `dnsapi.dll`, it accepts 2 parameter(s) (`pRequest`, `pCancel`); delegates to `dnsapi!WPP_SF_SSddll`, `dnsapi!WPP_SF_`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_SSddll`, `dnsapi!WPP_SF_`, `dnsapi!svcRegDeregUnicast`, `dnsapi!svcRegDeregMulticast`, `dnsapi!WPP_SF_d`
- **Callers (3 across corpus):** `doclient!CDnsRegistrar::_Deregister`, `wifidisplay!CMiracastSinkSessionMgr::StopInfraCastListener`, `windows.networking!DnsHelper::DeRegisterAndDeAllocateDnsServiceInstance`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsServiceDeRegister(void* pRequest, void* pCancel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRequest` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_REGISTER_REQUEST structure that was used to register the service. |
| 1 | `pCancel` | `void*` | `in` | `8/4B` | Must be nullptr. |

- **Returns:** If successful, returns DNS_REQUEST_PENDING; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceDeRegister(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsServiceFreeInstance`

**Kind:** `Function` | **Ordinal:** `212` | **RVA:** `0x5E6D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsservicefreeinstance)

Used to free the resources associated with a DNS_SERVICE_INSTANCE structure.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (15 across corpus):** `dafdnssd!CDnsSdQuery::ProcessServiceInstancesFromPTR`, `dafdnssd!CDnsSdQuery::ResolveQueryCallback`, `dnsapi!McastRegisterContext::~McastRegisterContext`, `dnsapi!RegisterContext::~RegisterContext`, `doclient!CDnsRegistrar::~CDnsRegistrar`, `doclient!CDnsRegistrar::_OnComplete`
- **Signature:** `void CBNT_WINAPI DnsServiceFreeInstance(void* pInstance)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pInstance` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_INSTANCE structure that is to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsServiceFreeInstance(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsServiceRegister`

**Kind:** `Function` | **Ordinal:** `213` | **RVA:** `0x3B9B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsserviceregister)

Used to register a discoverable service on this device. In `dnsapi.dll`, it accepts 2 parameter(s) (`pRequest`, `pCancel`); delegates to `ucrtbase!memset`, `dnsapi!WPP_SF_S`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_S`, `iphlpapi!GetIfEntry2Ex`, `dnsapi!MDns_IsInterfaceEligible`, `dnsapi!WPP_SF_SSddll`, `dnsapi!WPP_SF_`, `dnsapi!svcRegDeregUnicast`, `dnsapi!IsServiceNameLocal`, `dnsapi!svcRegDeregMulticast`, `dnsapi!WPP_SF_d`
- **Callers (4 across corpus):** `doclient!CDnsRegistrar::_Register`, `ncbservice!SharedSocket::DnsServiceDeregistration`, `wifidisplay!CMiracastSinkSessionMgr::PublishDnsSdService`, `windows.networking.servicediscovery.dnssd!sub_18000D3F0`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsServiceRegister(void* pRequest, void* pCancel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRequest` | `void*` | `in` | `8/4B` | A pointer to a DNS_SERVICE_REGISTER_REQUEST structure that contains information about the service to be registered. |
| 1 | `pCancel` | `void*` | `in, opt` | `8/4B` | An optional (it can be nullptr) pointer to a DNS_SERVICE_CANCEL structure that can be used to cancel a pending asynchronous registration operation. If not nullptr, then this handle must remain valid until the registration is canceled. |

- **Returns:** If successful, returns DNS_REQUEST_PENDING; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceRegister(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsServiceRegisterCancel`

**Kind:** `Function` | **Ordinal:** `214` | **RVA:** `0x685D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsserviceregistercancel)

Used to cancel a pending registration operation. In `dnsapi.dll`, it accepts 1 parameter(s) (`pCancelHandle`); delegates to `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`
- **Callers (1 across corpus):** `windows.networking!DnsHelper::DnsServiceInstanceDeRegistrationCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsServiceRegisterCancel(void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCancelHandle` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_CANCEL structure that was passed to the DnsServiceRegister call that is to be cancelled. |

- **Returns:** If successful, returns ERROR_SUCCESS. Returns ERROR_CANCELLED if the operation was already cancelled, or ERROR_INVALID_PARAMETER if the handle is invalid.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_CANCELLED`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceRegisterCancel(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsServiceResolve`

**Kind:** `Function` | **Ordinal:** `215` | **RVA:** `0x3A190` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsserviceresolve)

Used to obtain more information about a service advertised on the local network.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!IsServiceNameLocal`, `dnsapi!ResolveContext::StartMulticastQueries`, `dnsapi!ResolveContext::StartDnsQueries`, `dnsapi!WPP_SF_S`, `dnsapi!WPP_SF_Dd`, `dnsapi!WPP_SF_d`
- **Callers (2 across corpus):** `dafdnssd!CDnsSdQuery::BrowseBeforeResolveCallback`, `dafdnssd!CDnsSdQuery::ThreadWork`
- **Signature:** `std::int32_t CBNT_WINAPI DnsServiceResolve(void* pRequest, void* pCancel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRequest` | `void*` | `in` | `8/4B` | A pointer to a DNS_SERVICE_RESOLVE_REQUEST structure that contains the resolve request information. |
| 1 | `pCancel` | `void*` | `in` | `8/4B` | A pointer to a DNS_SERVICE_CANCEL structure that can be used to cancel a pending asynchronous resolve operation. This handle must remain valid until the query is canceled. |

- **Returns:** If successful, returns DNS_REQUEST_PENDING; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceResolve(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsServiceResolveCancel`

**Kind:** `Function` | **Ordinal:** `216` | **RVA:** `0x669A0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsserviceresolvecancel)

Used to cancel a running DNS-SD resolve query. In `dnsapi.dll`, it accepts 1 parameter(s) (`pCancelHandle`); delegates to `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_S`
- **Callers (1 across corpus):** `dafdnssd!CDnsSdQuery::EndQuery`
- **Signature:** `std::int32_t CBNT_WINAPI DnsServiceResolveCancel(void* pCancelHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCancelHandle` | `void*` | `in` | `8/4B` | A pointer to the DNS_SERVICE_CANCEL structure that was passed to the DnsServiceResolve call that is to be cancelled. |

- **Returns:** If successful, returns ERROR_SUCCESS; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_CANCELLED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsServiceResolveCancel(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsSetApplicationSettings`

**Kind:** `Function` | **Ordinal:** `217` | **RVA:** `0x84860` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsSetApplicationSettings` in the Windows DNS client library (`dnsapi.dll`) configures application settings; invokes `dnsapi!WPP_SF_dqq`, `dnsapi!TraceCustomServers`, `dnsapi!ValidateCustomServers`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_dqq`, `dnsapi!TraceCustomServers`, `dnsapi!ValidateCustomServers`, `dnsapi!WPP_SF_Di`, `dnsapi!WPP_SF_Dd`, `dnsapi!CopyCustomServers`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `dnsapi!WPP_SF_d`, `dnsapi!DnsFreeCustomServers`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsSetApplicationSettings(std::int32_t value, const wchar_t* mem, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `mem` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying mem. |
| 2 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsSetApplicationSettings` to read DNS query or adapter configuration fields. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetApplicationSettings(0, L"", 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsSetConfigDword`

**Kind:** `Function` | **Ordinal:** `218` | **RVA:** `0x6A720` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsSetConfigDword` in the Windows DNS client library (`dnsapi.dll`) configures config dword; invokes `dnsapi!DnsSetConfigValue`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!DnsSetConfigValue`
- **Callers (9 across corpus):** `mprddm!sub_1800515A4`, `rascustom!NicHelper::ApplyIpv4Settings`, `rascustom!NicHelper::ApplyIpv6Settings`, `rasppp!IpcpProjectionNotification`, `rasppp!Ipv6cpActivateRoute`, `tcpipcfg!CTcpipcfg::HrSaveTcpipRegistry`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSetConfigDword(std::int32_t value, const wchar_t* addressString, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `addressString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying address string. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetConfigDword(0, L"", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsSetConfigValue`

**Kind:** `Function` | **Ordinal:** `219` | **RVA:** `0x7FBC0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsSetConfigValue` in the Windows DNS client library (`dnsapi.dll`) configures config value; invokes `dnsapi!WPP_SF_Sdd`, `dnsapi!GetConfigToRegistryMapping`, `dnsapi!Reg_SetValue`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Sdd`, `dnsapi!GetConfigToRegistryMapping`, `dnsapi!Reg_SetValue`, `dnsapi!DnsNotifyResolverEx`
- **Callers (1 across corpus):** `dnsapi!DnsSetConfigDword`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSetConfigValue(std::int32_t value, const wchar_t* addressString, std::uint32_t dwType, std::uint8_t* data, std::uint32_t cbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `addressString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying address string. |
| 2 | `dwType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 3 | `data` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing data storage. |
| 4 | `cbData` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of data. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetConfigValue(0, L"", 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsSetInterfaceSettings`

**Kind:** `Function` | **Ordinal:** `220` | **RVA:** `0x41740` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `DnsSetInterfaceSettings` in the Windows DNS client library (`dnsapi.dll`) configures interface settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`
- **Callers (1 across corpus):** `iphlpapi!SetInterfaceDnsSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsSetInterfaceSettings(GUID interfaceGuid, const void* settings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaceGuid` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `interface guid`, 16 bytes). |
| 1 | `settings` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying settings input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetInterfaceSettings(GUID{}, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsSetNrptRule`

**Kind:** `RetiredStub` | **Ordinal:** `221` | **RVA:** `0x8E7B0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not apply a name-resolution policy rule. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSetNrptRule(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsSetNrptRule();
```

### `dnsapi!DnsSetNrptRules`

**Kind:** `Function` | **Ordinal:** `222` | **RVA:** `0x89600` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsSetNrptRules` in the Windows DNS client library (`dnsapi.dll`) configures nrpt rules; invokes `dnsapi!WPP_SF_dqql`, `dnsapi!Dns_SetNrptRulesPrivate`, `dnsapi!WPP_SF_d`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_dqql`, `dnsapi!Dns_SetNrptRulesPrivate`, `dnsapi!WPP_SF_d`, `dnsapi!Dns_CheckNrptRuleIntegrity`, `dnsapi!Dns_Allocate`, `dnsapi!CopyNrptRule`, `dnsapi!PrepareNrptRuleForRpc`, `dnsapi!DnsSetNrptRulesRpc`, `dnsapi!DnsFreeNrptRule`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `dnsrslvr!R_DnsSetNrptRules`, `firewallapi!RasAddNrptRulesEx`, `mpssvc!RasAddNrptRulesEx`, `rascustom!RasAddNrptRulesEx`, `rasmans!RasAddNrptRulesEx`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSetNrptRules(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS query or adapter configuration argument consumed by `DnsSetNrptRules` when dispatching through `WPP_SF_dqql`. |
| 1 | `dnsAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsSetNrptRules` directly into `Dns_SetNrptRulesPrivate` (slot 1) during DNS query or adapter configuration processing. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsSetNrptRules` directly into `Dns_SetNrptRulesPrivate` (slot 2) during DNS query or adapter configuration processing. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetNrptRules(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsSetQueryRetryTimeouts`

**Kind:** `RetiredStub` | **Ordinal:** `223` | **RVA:** `0x8E900` | **CC:** `stdcall` | **x86 stack:** `24B`

On Build 26340, this entry does not change the DNS resolver's retry intervals. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 24 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsSetQueryRetryTimeouts();
```

### `dnsapi!DnsSetSettings`

**Kind:** `Function` | **Ordinal:** `224` | **RVA:** `0x83320` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsSetSettings` in the Windows DNS client library (`dnsapi.dll`) configures settings; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `iphlpapi!SetDnsSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsSetSettings(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsSetSettings` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetSettings(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsSetWellKnownServerProperty`

**Kind:** `Function` | **Ordinal:** `225` | **RVA:** `0x83460` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsSetWellKnownServerProperty` in the Windows DNS client library (`dnsapi.dll`) configures well known server property; invokes `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (2 across corpus):** `nshdnsclient!ApplyDohEncryption`, `nshdnsclient!ApplyDotEncryption`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsSetWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsSetWellKnownServerProperty` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsSetWellKnownServerProperty` directly into `NdrClientCall3` (slot 6) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetWellKnownServerProperty(0ULL, 0, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsSetZtSettings`

**Kind:** `Function` | **Ordinal:** `226` | **RVA:** `0x96020` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsSetZtSettings` in the Windows DNS client library (`dnsapi.dll`) configures zt settings; invokes `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseZtHelperRpcBindingHandle`
- **Callers (14 across corpus):** `dnsclientcsp!ZtDnsCSP::ConfigManagerNotification`, `nshdnsclient!DeleteZtExceptionsJson`, `nshdnsclient!NshZtdnsAddException`, `nshdnsclient!NshZtdnsAddTrustedServer`, `nshdnsclient!NshZtdnsDeleteClientCertConfig`, `nshdnsclient!NshZtdnsDeleteException`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsSetZtSettings(std::uint64_t flags, const void* settings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `settings` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying settings input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsSetZtSettings(0ULL, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsSplitDotHost`

**Kind:** `RetiredStub` | **Ordinal:** `227` | **RVA:** `0x8EA50` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not split a dotted host name into a label and suffix. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsSplitDotHost(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsSplitDotHost();
```

### `dnsapi!DnsStartMulticastQuery`

**Kind:** `Function` | **Ordinal:** `228` | **RVA:** `0x3AB70` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsstartmulticastquery)

Used to register a discoverable service on this device. In `dnsapi.dll`, it accepts 2 parameter(s) (`pQueryRequest`, `pHandle`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!CopyMdnsQueryRequestToRpcQueryRequest`, `dnsapi!Dns_Allocate`, `dnsapi!DnsPinModule`, `dnsapi!DnsStartMdnsQuery`, `dnsapi!AddMDnsMQueryEntry`, `dnsapi!CopyMdnsRpcQueryHandleToQueryHandle`, `dnsapi!WPP_SF_Dd`, `dnsapi!operator new`, `dnsapi!WnfParams::Initialize`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`
- **Callers (6 across corpus):** `dnsapi!ResolveContext::StartMulticastAddressQueries`, `dnsapi!ResolveContext::StartMulticastQueries`, `dnsapi!DnsServiceBrowse`, `dnsapi!Dns_RegisterLocal`, `dnsapi!Query_MDNS`, `dnsapi!Query_MDNSStartSerialDual`
- **Signature:** `std::int32_t CBNT_WINAPI DnsStartMulticastQuery(void* pQueryRequest, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pQueryRequest` | `void*` | `in` | `8/4B` | A pointer to an MDNS_QUERY_REQUEST structure that contains information about the query to be performed. |
| 1 | `pHandle` | `void*` | `in` | `8/4B` | A pointer to an MDNS_QUERY_HANDLE structure that will be populated with the necessary data. This structure is to be passed later to DnsStopMulticastQuery to stop the query. |

- **Returns:** If successful, returns ERROR_SUCCESS; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_GEN_FAILURE`, `ERROR_WRITE_PROTECT`, `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `WAIT_TIMEOUT`, `ERROR_KERNEL_APC`, `ERROR_INVALID_PARAMETER`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsStartMulticastQuery(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsStatusString`

**Kind:** `Function` | **Ordinal:** `229` | **RVA:** `0x83C40` | **CC:** `fastcall` | **x86 stack:** `4B`

Routine `DnsStatusString` in the Windows DNS client library (`dnsapi.dll`) implements status string; is called by `netid!sub_180013720`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `netid!sub_180013720`
- **Signature:** `std::uintptr_t CBNT_FASTCALL DnsStatusString(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsStatusString(0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsStopMulticastQuery`

**Kind:** `Function` | **Ordinal:** `230` | **RVA:** `0x3A850` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsstopmulticastquery)

Used to stop a running DnsStartMulticastQuery operation. In `dnsapi.dll`, it accepts 1 parameter(s) (`pHandle`); transitions via `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!RemoveMDnsMQueryEntry`, `dnsapi!CopyMdnsQueryHandleToRpcQueryHandle`, `dnsapi!DnsStopMdnsQuery`, `ntdll!RtlUnsubscribeWnfNotificationWaitForCompletion`, `dnsapi!WnfParams::`scalar deleting destructor'`, `dnsapi!WPP_SF_`, `rpcrt4!RpcSmDestroyClientContext`, `ntdll!RtlNtStatusToDosError`, `dnsapi!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
- **Callers (7 across corpus):** `dnsapi!BrowseContext::CancelQuery`, `dnsapi!ResolveContext::CancelQuery`, `dnsapi!DnsStartMulticastQuery`, `dnsapi!Dns_RegisterLocal`, `dnsapi!Query_MDNSComplete`, `dnsapi!Query_MDNSStartSerialDual`
- **Signature:** `std::int32_t CBNT_WINAPI DnsStopMulticastQuery(void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pHandle` | `void*` | `in` | `8/4B` | A pointer to the MDNS_QUERY_HANDLE structure that was passed to the DnsStartMulticastQuery call that is to be stopped. |

- **Returns:** If successful, returns ERROR_SUCCESS; otherwise, returns the appropriate DNS-specific error code as defined in Winerror.h. For extended error information, call GetLastError.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_GEN_FAILURE`, `ERROR_WRITE_PROTECT`, `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `WAIT_TIMEOUT`, `ERROR_KERNEL_APC`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsStopMulticastQuery(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsStringCopyAllocateEx`

**Kind:** `RetiredStub` | **Ordinal:** `231` | **RVA:** `0x8EBA0` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not allocate a converted copy of a DNS string. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsStringCopyAllocateEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsStringCopyAllocateEx();
```

### `dnsapi!DnsStringToAddress`

**Kind:** `Function` | **Ordinal:** `232` | **RVA:** `0x7CF90` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsStringToAddress` in the Windows DNS client library (`dnsapi.dll`) implements string to address; invokes `ntdll!RtlSetLastWin32Error`, `dnsapi!Dns_Ip4StringToAddress_W`, `dnsapi!Dns_Ip6ReverseNameToAddress_W`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dnsapi!Dns_Ip4StringToAddress_W`, `dnsapi!Dns_Ip6ReverseNameToAddress_W`, `dnsapi!Dns_StringCopy`, `dnsapi!Dns_Ip4StringToAddress_A`, `dnsapi!Dns_Ip6StringToAddress_W`, `dnsapi!Dns_Ip6StringToAddress_A`, `dnsapi!WPP_SF_Ss`, `dnsapi!Dns_Ip4ReverseNameToAddress_W`, `dnsapi!WPP_SF__IPV4_`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsStringToAddress(std::uint32_t* terminator, std::int32_t* outInt, const wchar_t* addressString, std::int32_t* outInt2, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `terminator` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing terminator storage. |
| 1 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 2 | `addressString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying address string. |
| 3 | `outInt2` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int2 on output. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 5 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `std::uintptr_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t terminatorVal{};
std::int32_t outIntVal{};
std::int32_t outInt2Val{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsStringToAddress(&terminatorVal, &outIntVal, L"", &outInt2Val, 0, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsTraceServerConfig`

**Kind:** `Function` | **Ordinal:** `233` | **RVA:** `0x6F350` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsTraceServerConfig` in the Windows DNS client library (`dnsapi.dll`) traces server config; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_qlD`, `dnsapi!NetInfo_Get`, `dnsapi!DNSETW_TRACE_SERVER_CONFIG`, `ntdll!RtlAcquireSRWLockExclusive`, `dnsapi!DnsCheckServerConfig`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (5 across corpus):** `dnsapi!McGenControlCallbackV2`, `dnsrslvr!GrabNetworkInfo`, `dnsrslvr!GrabZtProbeNetworkInfo`, `dnsrslvr!Reg_DoRegisterAdapter`, `dnsrslvr!ResolverInitialize`
- **Signature:** `void CBNT_WINAPI DnsTraceServerConfig(void** outPointer, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
    void* outPointerOut = nullptr;
if (auto res = CbNt::Layers::DnsApi::InvokeDnsTraceServerConfig(&outPointerOut, 0, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsUnicodeToUtf8`

**Kind:** `RetiredStub` | **Ordinal:** `234` | **RVA:** `0x8ECF0` | **CC:** `fastcall` | **x86 stack:** `16B`

On Build 26340, this entry does not encode UTF-16 input into a UTF-8 destination. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The 26100 implementation takes UTF-16 text and a byte capacity for UTF-8 output..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsUnicodeToUtf8(const wchar_t* source, std::int32_t sourceCharacters, char* destination, std::int32_t capacityBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `source` | `const wchar_t*` | `in` | `8/4B` | Source text for the older converter. The 26340 routine reads no text. |
| 1 | `sourceCharacters` | `std::int32_t` | `in` | `4/4B` | Input length in UTF-16 code units on the older path. Ignored on Build 26340. |
| 2 | `destination` | `char*` | `out` | `8/4B` | Buffer for the legacy conversion. The 26340 entry leaves its entire contents unchanged. |
| 3 | `capacityBytes` | `std::int32_t` | `in` | `4/4B` | Size of the UTF-8 destination in bytes. This build does not attempt a conversion. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsUnicodeToUtf8();
```

### `dnsapi!DnsUpdate`

**Kind:** `RetiredStub` | **Ordinal:** `235` | **RVA:** `0x8EE40` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not submit a dynamic DNS update. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsUpdate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsUpdate();
```

### `dnsapi!DnsUpdateCaptivePortalPresence`

**Kind:** `Function` | **Ordinal:** `236` | **RVA:** `0x85950` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `DnsUpdateCaptivePortalPresence` in the Windows DNS client library (`dnsapi.dll`) updates captive portal presence; invokes `dnsapi!WPP_SF_d`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_d`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (1 across corpus):** `dnsrslvr!R_ResolverSimpleOp`
- **Signature:** `void CBNT_WINAPI DnsUpdateCaptivePortalPresence(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDnsUpdateCaptivePortalPresence(0U); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!DnsUpdateMachinePresence`

**Kind:** `Function` | **Ordinal:** `237` | **RVA:** `0x700A0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `DnsUpdateMachinePresence` in the Windows DNS client library (`dnsapi.dll`) updates machine presence; invokes `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `nsi!NsiAllocateAndGetTable`, `dnsapi!WPP_SF_d`, `dnsapi!IsInterfaceConnected`, `dnsapi!IsInterfaceVirtual`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (4 across corpus):** `dnsapi!Query_InProcess`, `dnsrslvr!HandleConfigChange`, `dnsrslvr!HandleInterfaceChangeNotification`, `dnsrslvr!R_ResolverSimpleOp`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsUpdateMachinePresence()`

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsUpdateMachinePresence();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsUpdateTest_A`

**Kind:** `Function` | **Ordinal:** `238` | **RVA:** `0x879E0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsUpdateTest_A` in the Windows DNS client library (`dnsapi.dll`) updates test (ANSI); invokes `dnsapi!WPP_SF_s`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_s`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_StringCopyAllocate_New`, `dnsapi!DnsUpdateTest_W`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsUpdateTest_A(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target handle. |
| 1 | `multiByteStr` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying multi byte str. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `pExtra` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing extra storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_NAME`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pExtraVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsUpdateTest_A(nullptr, "", 0, &pExtraVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsUpdateTest_UTF8`

**Kind:** `Function` | **Ordinal:** `239` | **RVA:** `0x87BB0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsUpdateTest_UTF8` in the Windows DNS client library (`dnsapi.dll`) updates test 8; invokes `dnsapi!WPP_SF_s`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_s`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_StringCopyAllocate_New`, `dnsapi!DnsUpdateTest_W`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsUpdateTest_UTF8(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target handle. |
| 1 | `multiByteStr` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying multi byte str. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `pExtra` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing extra storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_NAME`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pExtraVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsUpdateTest_UTF8(nullptr, "", 0, &pExtraVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsUpdateTest_W`

**Kind:** `Function` | **Ordinal:** `240` | **RVA:** `0x87D80` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `DnsUpdateTest_W` in the Windows DNS client library (`dnsapi.dll`) updates test (UTF-16); invokes `ucrtbase!memset`, `dnsapi!WPP_SF_S`, `dnsapi!Update_Rpc`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_S`, `dnsapi!Update_Rpc`, `dnsapi!Update_Private`, `dnsapi!WPP_SF_d`
- **Callers (2 across corpus):** `dnsapi!DnsUpdateTest_A`, `dnsapi!DnsUpdateTest_UTF8`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsUpdateTest_W(HANDLE handle, const wchar_t* wideText, std::int32_t value, std::uint32_t* pExtra)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target handle. |
| 1 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `pExtra` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing extra storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t pExtraVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsUpdateTest_W(nullptr, L"", 0, &pExtraVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsUtf8ToUnicode`

**Kind:** `RetiredStub` | **Ordinal:** `241` | **RVA:** `0x8EF90` | **CC:** `fastcall` | **x86 stack:** `16B`

On Build 26340, this entry does not decode UTF-8 bytes into a UTF-16 destination. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory.; The 26100 implementation uses the UTF-8 code page and a destination length in wide characters..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall DnsUtf8ToUnicode(const char* source, std::int32_t sourceBytes, wchar_t* destination, std::int32_t capacityCharacters)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `source` | `const char*` | `in` | `8/4B` | Source text for the older converter. The 26340 routine reads no text. |
| 1 | `sourceBytes` | `std::int32_t` | `in` | `4/4B` | Input length in UTF-8 bytes on the older path. Ignored on Build 26340. |
| 2 | `destination` | `wchar_t*` | `out` | `8/4B` | Buffer for the legacy conversion. The 26340 entry leaves its entire contents unchanged. |
| 3 | `capacityCharacters` | `std::int32_t` | `in` | `4/4B` | Size of the UTF-16 destination in code units. Ignored on Build 26340. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsUtf8ToUnicode();
```

### `dnsapi!DnsValidateNameOrIp_TempW`

**Kind:** `RetiredStub` | **Ordinal:** `242` | **RVA:** `0x8F0E0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not validate a wide string as a host name or IP address. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateNameOrIp_TempW(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsValidateNameOrIp_TempW();
```

### `dnsapi!DnsValidateName_A`

**Kind:** `Function` | **Ordinal:** `243` | **RVA:** `0x83C80` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsvalidatename_a)

The DnsValidateName function validates the status of a specified DNS name. Like many DNS functions, the DnsValidateName function type is implemented in multiple forms to facilitate different character encoding.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_StringCopy`, `dnsapi!DnsValidateName_W`, `dnsapi!Dns_ValidateName_UTF8`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (1 across corpus):** `msdtctm!CImpTipConnection::getTmId`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateName_A(const char* pszName, std::uint32_t format)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to be examined. |
| 1 | `format` | `std::uint32_t` | `in` | `4/4B` | A DNS_NAME_FORMAT value that specifies the format of the name to be examined. |

- **Returns:** The DnsValidateName function has the following possible return values:
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `DNS_ERROR_NUMERIC_NAME`, `DNS_ERROR_NON_RFC_NAME`, `DNS_ERROR_INVALID_NAME_CHAR`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateName_A("", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsValidateName_UTF8`

**Kind:** `Function` | **Ordinal:** `244` | **RVA:** `0x697C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsvalidatename_utf8)

The DnsValidateName function validates the status of a specified DNS name. Like many DNS functions, the DnsValidateName function type is implemented in multiple forms to facilitate different character encoding.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_StringCopy`, `dnsapi!DnsValidateName_W`, `dnsapi!Dns_ValidateName_UTF8`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (3 across corpus):** `iphlpapi!ParseNetworkString`, `netlogon!NlDnsInitialize`, `netlogon!NlSetSiteName`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateName_UTF8(const char* pszName, std::uint32_t format)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to be examined. |
| 1 | `format` | `std::uint32_t` | `in` | `4/4B` | A DNS_NAME_FORMAT value that specifies the format of the name to be examined. |

- **Returns:** The DnsValidateName function has the following possible return values:
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `DNS_ERROR_NUMERIC_NAME`, `DNS_ERROR_NON_RFC_NAME`, `DNS_ERROR_INVALID_NAME_CHAR`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateName_UTF8("", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsValidateName_W`

**Kind:** `Function` | **Ordinal:** `245` | **RVA:** `0x2B2A0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsvalidatename_w)

The DnsValidateName function validates the status of a specified DNS name. Like many DNS functions, the DnsValidateName function type is implemented in multiple forms to facilitate different character encoding.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `kernelbase!InitOnceExecuteOnce`, `dnsapi!Reg_GetDword`, `dnsapi!Dns_ValidateName_W`, `dnsapi!Dns_GetTldForNameW`, `dnsapi!ValidateQueryTld`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (55 across corpus):** `bfe!BfeIPsecTunnelEndPointsValidate`, `bfe!BfeIkeExtKerberosAuthenticationValidate`, `clusapi!ClusterADLdap::s_GetDCFlags`, `credui!CredpValidateDnsString`, `dnsapi!BuildServerArrayAndList`, `dnsapi!DnsDisableIdnEncoding`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateName_W(const wchar_t* pszName, std::uint32_t format)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the DNS name to be examined. |
| 1 | `format` | `std::uint32_t` | `in` | `4/4B` | A DNS_NAME_FORMAT value that specifies the format of the name to be examined. |

- **Returns:** The DnsValidateName function has the following possible return values:
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `DNS_ERROR_NUMERIC_NAME`, `DNS_ERROR_NON_RFC_NAME`, `DNS_ERROR_INVALID_NAME_CHAR`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateName_W(L"", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsValidateServerArray_A`

**Kind:** `Function` | **Ordinal:** `246` | **RVA:** `0x88690` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsValidateServerArray_A` in the Windows DNS client library (`dnsapi.dll`) validates server array (ANSI); invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_Allocate`, `dnsapi!Dns_StringCopyU`, `dnsapi!DnsValidateServerArray_W`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsValidateServerArray_A(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsValidateServerArray_A` directly into `DnsValidateServerArray_W` (slot 0) during DNS query or adapter configuration processing. |
| 1 | `wideCharStr` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide char str. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_RESOURCE_REQUIREMENTS_CHANGED`, `STATUS_RESOURCEMANAGER_READ_ONLY`, `STATUS_ALERTED`, `STATUS_REPARSE`, `STATUS_DATA_OVERWRITTEN`, `STATUS_ABANDONED`, `STATUS_INTERRUPT_STILL_CONNECTED`, `STATUS_PROCESS_CLONED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateServerArray_A(0ULL, L"", 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsValidateServerArray_W`

**Kind:** `Function` | **Ordinal:** `247` | **RVA:** `0x88880` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsValidateServerArray_W` in the Windows DNS client library (`dnsapi.dll`) validates server array (UTF-16); invokes `dnsapi!DnsValidateServer_W`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!DnsValidateServer_W`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsapi!DnsValidateServerArray_A`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsValidateServerArray_W(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `DnsValidateServerArray_W` to read DNS query or adapter configuration fields. |
| 1 | `addressString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying address string. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_RESOURCE_REQUIREMENTS_CHANGED`, `STATUS_RESOURCEMANAGER_READ_ONLY`, `STATUS_ALERTED`, `STATUS_REPARSE`, `STATUS_DATA_OVERWRITTEN`, `STATUS_ABANDONED`, `STATUS_INTERRUPT_STILL_CONNECTED`, `STATUS_PROCESS_CLONED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateServerArray_W(0ULL, L"", 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsValidateServerStatus`

**Kind:** `Function` | **Ordinal:** `248` | **RVA:** `0x888F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnsvalidateserverstatus)

The DnsValidateServerStatus function validates an IP address as a suitable DNS server.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!memmove`, `dnsapi!DnsValidateServer_W`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateServerStatus(void* server, const wchar_t* queryName, std::uint32_t* serverStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `server` | `void*` | `in` | `8/4B` | A pointer to a SOCKADDR that contains the DNS server IPv4 or IPv6 address to be examined. |
| 1 | `queryName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a Unicode string that represents the fully qualified domain name (FQDN) of the owner of the record set that is queried. |
| 2 | `serverStatus` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD that represents the query validation status. |

- **Returns:** The DnsValidateServerStatus function has the following possible return values:
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_RESOURCE_REQUIREMENTS_CHANGED`, `STATUS_RESOURCEMANAGER_READ_ONLY`, `STATUS_ALERTED`, `STATUS_REPARSE`, `STATUS_DATA_OVERWRITTEN`, `STATUS_ABANDONED`, `STATUS_INTERRUPT_STILL_CONNECTED`, `STATUS_PROCESS_CLONED`
```cpp
std::uint32_t serverStatusVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateServerStatus(nullptr, L"", &serverStatusVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsValidateServer_A`

**Kind:** `Function` | **Ordinal:** `249` | **RVA:** `0x889A0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsValidateServer_A` in the Windows DNS client library (`dnsapi.dll`) validates server (ANSI); invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_Allocate`, `dnsapi!Dns_StringCopyU`, `dnsapi!DnsValidateServer_W`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsValidateServer_A(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsValidateServer_A` directly into `DnsValidateServer_W` (slot 0) during DNS query or adapter configuration processing. |
| 1 | `wideCharStr` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide char str. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_NAME`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_RESOURCE_REQUIREMENTS_CHANGED`, `STATUS_RESOURCEMANAGER_READ_ONLY`, `STATUS_ALERTED`, `STATUS_REPARSE`, `STATUS_DATA_OVERWRITTEN`, `STATUS_ABANDONED`, `STATUS_INTERRUPT_STILL_CONNECTED`, `STATUS_PROCESS_CLONED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateServer_A(0ULL, L"", 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsValidateServer_W`

**Kind:** `Function` | **Ordinal:** `250` | **RVA:** `0x88B90` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsValidateServer_W` in the Windows DNS client library (`dnsapi.dll`) validates server (UTF-16); invokes `ucrtbase!memset`, `kernelbase!GetTickCount`, `dnsapi!Query_Shim`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `kernelbase!GetTickCount`, `dnsapi!Query_Shim`, `dnsapi!DnsFree`, `dnsapi!McTemplateU0qbr0_EtwEventWriteTransfer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `dnsapi!DnsValidateServerArray_W`, `dnsapi!DnsValidateServerStatus`, `dnsapi!DnsValidateServer_A`, `nshdnsclient!ValidateDnsServer`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsValidateServer_W(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsValidateServer_W` directly into `McTemplateU0qbr0_EtwEventWriteTransfer` (slot 3) during DNS query or adapter configuration processing. |
| 1 | `addressString` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying address string. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_RESOURCE_REQUIREMENTS_CHANGED`, `STATUS_RESOURCEMANAGER_READ_ONLY`, `STATUS_ALERTED`, `STATUS_REPARSE`, `STATUS_DATA_OVERWRITTEN`, `STATUS_ABANDONED`, `STATUS_INTERRUPT_STILL_CONNECTED`, `STATUS_PROCESS_CLONED`, `STATUS_VALID_CATALOG_HASH`, `STATUS_RING_PREVIOUSLY_FULL`, `STATUS_TRANSLATION_COMPLETE`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsValidateServer_W(0ULL, L"", 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsValidateUtf8Byte`

**Kind:** `RetiredStub` | **Ordinal:** `251` | **RVA:** `0x8F230` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not check a byte for UTF-8 validity. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsValidateUtf8Byte(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsValidateUtf8Byte();
```

### `dnsapi!DnsWriteQuestionToBuffer_UTF8`

**Kind:** `Function` | **Ordinal:** `252` | **RVA:** `0x83D70` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnswritequestiontobuffer_utf8)

The DnsWriteQuestionToBuffer function type creates a DNS query message and stores it in a DNS_MESSAGE_BUFFER structure.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Packet_WriteDottedNameToPacket`, `ws2_32!inline_ntohs`
- **Signature:** `std::int32_t CBNT_WINAPI DnsWriteQuestionToBuffer_UTF8(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const char* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDnsBuffer` | `void*` | `inout` | `8/4B` | A pointer to a DNS_MESSAGE_BUFFER structure that contains a DNS query message stored in a buffer. |
| 1 | `pdwBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the buffer allocated to store pDnsBuffer . If the buffer size is insufficient to contain the message, FALSE is returned and pdwBufferSize contains the minimum required buffer size. |
| 2 | `pszName` | `const char*` | `in` | `8/4B` | A pointer to a string that represents the name of the owner of the record set being queried. |
| 3 | `wType` | `std::uint16_t` | `in` | `2/2B` | A value that represents the RR DNS Record Type . wType determines the format of Data . For example, if the value of wType is DNS_TYPE_A , the data type of Data is DNS_A_DATA . |
| 4 | `xid` | `std::uint16_t` | `in` | `2/2B` | A value that specifies the unique DNS query identifier. |
| 5 | `fRecursionDesired` | `std::int32_t` | `in` | `4/4B` | A BOOL that specifies whether recursive name query should be used by the DNS name server. Set to TRUE to request recursive name query, FALSE to request iterative name query. |

- **Returns:** Returns TRUE upon successful execution, otherwise FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t pdwBufferSizeVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsWriteQuestionToBuffer_UTF8(nullptr, &pdwBufferSizeVal, "", 0U, 0U, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsWriteQuestionToBuffer_W`

**Kind:** `Function` | **Ordinal:** `253` | **RVA:** `0x83E50` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/windns/nf-windns-dnswritequestiontobuffer_w)

The DnsWriteQuestionToBuffer function type creates a DNS query message and stores it in a DNS_MESSAGE_BUFFER structure.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Packet_WriteDottedNameToPacket`, `ws2_32!inline_ntohs`
- **Signature:** `std::int32_t CBNT_WINAPI DnsWriteQuestionToBuffer_W(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const wchar_t* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDnsBuffer` | `void*` | `inout` | `8/4B` | A pointer to a DNS_MESSAGE_BUFFER structure that contains a DNS query message stored in a buffer. |
| 1 | `pdwBufferSize` | `std::uint32_t*` | `inout` | `8/4B` | The size, in bytes, of the buffer allocated to store pDnsBuffer . If the buffer size is insufficient to contain the message, FALSE is returned and pdwBufferSize contains the minimum required buffer size. |
| 2 | `pszName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string that represents the name of the owner of the record set being queried. |
| 3 | `wType` | `std::uint16_t` | `in` | `2/2B` | A value that represents the RR DNS Record Type . wType determines the format of Data . For example, if the value of wType is DNS_TYPE_A , the data type of Data is DNS_A_DATA . |
| 4 | `xid` | `std::uint16_t` | `in` | `2/2B` | A value that specifies the unique DNS query identifier. |
| 5 | `fRecursionDesired` | `std::int32_t` | `in` | `4/4B` | A BOOL that specifies whether recursive name query should be used by the DNS name server. Set to TRUE to request recursive name query, FALSE to request iterative name query. |

- **Returns:** Returns TRUE upon successful execution, otherwise FALSE .
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t pdwBufferSizeVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsWriteQuestionToBuffer_W(nullptr, &pdwBufferSizeVal, L"", 0U, 0U, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!DnsWriteReverseNameStringForIpAddress`

**Kind:** `RetiredStub` | **Ordinal:** `254` | **RVA:** `0x8F380` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not write the reverse DNS name for an IP address. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI DnsWriteReverseNameStringForIpAddress(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDnsWriteReverseNameStringForIpAddress();
```

### `dnsapi!DnsWriteReverseNameStringForIpAddressW`

**Kind:** `Function` | **Ordinal:** `255` | **RVA:** `0x83F30` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsWriteReverseNameStringForIpAddressW` in the Windows DNS client library (`dnsapi.dll`) writes reverse name string for IP address (UTF-16 wide-character variant); invokes `dnsapi!Dns_SprintfPointerW`, `dnsapi!WPP_SF_`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `dnsapi!Dns_SprintfPointerW`, `dnsapi!WPP_SF_`
- **Signature:** `wchar_t* CBNT_WINAPI DnsWriteReverseNameStringForIpAddressW(wchar_t* dstBuf, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dstBuf` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dst buf. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `wchar_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t dstBufBuf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsWriteReverseNameStringForIpAddressW(dstBufBuf, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!DnsZtHelperGetSettings`

**Kind:** `Function` | **Ordinal:** `256` | **RVA:** `0x96180` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `DnsZtHelperGetSettings` in the Windows DNS client library (`dnsapi.dll`) implements zt helper get settings; invokes `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseZtHelperRpcBindingHandle`
- **Callers (1 across corpus):** `dnsrslvr!ZtInitZtdnsSettings`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsZtHelperGetSettings(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `version` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying version. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `settingType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying setting type. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `outSettings` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving out settings on output. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsZtHelperGetSettings(0U, 0ULL, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsZtHelperProcessClientCerts`

**Kind:** `Function` | **Ordinal:** `257` | **RVA:** `0x96330` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `DnsZtHelperProcessClientCerts` in the Windows DNS client library (`dnsapi.dll`) implements zt helper process client certs; invokes `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseZtHelperRpcBindingHandle`
- **Callers (1 across corpus):** `dnsrslvr!ZtCertUpdateAclIfNeeded`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsZtHelperProcessClientCerts(std::uint32_t flags, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `dnsAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsZtHelperProcessClientCerts` directly into `NdrClientCall3` (slot 5) during DNS query or adapter configuration processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsZtHelperProcessClientCerts(0U, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsZtHelperPromoteConfig`

**Kind:** `Function` | **Ordinal:** `258` | **RVA:** `0x964A0` | **CC:** `stdcall` | **Min Build:** `26340`

Routine `DnsZtHelperPromoteConfig` in the Windows DNS client library (`dnsapi.dll`) implements zt helper promote config; invokes `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!GetZtHelperRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindZtHelperRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseZtHelperRpcBindingHandle`
- **Callers (3 across corpus):** `dnsrslvr!ZtProbeThread`, `dnsrslvr!ZtNotifySettingsChange`, `dnsrslvr!ZtNotifySettingsChange_Old`
- **Signature:** `std::uintptr_t CBNT_WINAPI DnsZtHelperPromoteConfig(std::uintptr_t param, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsZtHelperPromoteConfig` directly into `NdrClientCall3` (slot 4) during DNS query or adapter configuration processing. |
| 1 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `DnsZtHelperPromoteConfig` directly into `NdrClientCall3` (slot 7) during DNS query or adapter configuration processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDnsZtHelperPromoteConfig(0ULL, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!DnsZtNotifyDnscache`

**Kind:** `Function` | **Ordinal:** `259` | **RVA:** `0x835E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `DnsZtNotifyDnscache` in the Windows DNS client library (`dnsapi.dll`) implements zt notify dnscache; invokes `dnsapi!WPP_SF_dqq`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_dqq`, `dnsapi!GetDnsRpcBindingHandleRef`, `dnsapi!ReleaseAndRebindDnsRpcGlobalBindingHandle`, `rpcrt4!NdrClientCall3`, `dnsapi!WPP_SF_d`, `dnsapi!TraceRpcException`, `dnsapi!ReleaseDnsRpcBindingHandle`
- **Callers (1 across corpus):** `zthelper!ZtNotifyDnscache`
- **Signature:** `std::uint32_t CBNT_WINAPI DnsZtNotifyDnscache(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS query or adapter configuration argument consumed by `DnsZtNotifyDnscache` when dispatching through `WPP_SF_dqq`. |
| 1 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `DnsZtNotifyDnscache` directly into `NdrClientCall3` (slot 6) during DNS query or adapter configuration processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDnsZtNotifyDnscache(0ULL, L"", 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_AddRecordsToMessage`

**Kind:** `RetiredStub` | **Ordinal:** `260` | **RVA:** `0x8F4D0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not append resource records to a DNS message. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_AddRecordsToMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_AddRecordsToMessage();
```

### `dnsapi!Dns_AllocateMsgBuf`

**Kind:** `RetiredStub` | **Ordinal:** `261` | **RVA:** `0x8F620` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not allocate a DNS wire-message buffer. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_AllocateMsgBuf(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_AllocateMsgBuf();
```

### `dnsapi!Dns_BuildPacket`

**Kind:** `Function` | **Ordinal:** `262` | **RVA:** `0x1C620` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `Dns_BuildPacket` in the Windows DNS client library (`dnsapi.dll`) implements DNS build packet; invokes `dnsapi!Dns_BuildPacketInternal`.

- **Internal Behavior / Modes:** Straight-line execution (~17 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!Dns_BuildPacketInternal`
- **Callers (3 across corpus):** `iphlpsvc!Dns64TcpTransportRequestComplete`, `iphlpsvc!Dns64UdpTransportRequestComplete`, `ipnathlp!DnsProcessQueryMessage`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_BuildPacket(const wchar_t* src, std::int32_t value, char* pszName, std::uint16_t hostshort, void* mem, std::uint32_t flags, std::uint32_t flags2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `src` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying src. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `pszName` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for name. |
| 3 | `hostshort` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying hostshort. |
| 4 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
char pszNameBuf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeDns_BuildPacket(L"", 0, pszNameBuf, 0U, nullptr, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_CacheServiceCleanup`

**Kind:** `Function` | **Ordinal:** `263` | **RVA:** `0x9C4D0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Dns_CacheServiceCleanup` in the Windows DNS client library (`dnsapi.dll`) implements DNS cache service cleanup; invokes `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsCleanupDdr`, `dnsapi!UdpSocketsMap::Release`, `dnsapi!DnsDestroySocketClosingWork`, `dnsapi!DnsCleanupDnsWinhttpSessionsMap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtRaiseException`, `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtTerminateProcess`, `NtTraceEvent`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!ResolverShutdown`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_CacheServiceCleanup()`

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `WSAEINPROGRESS`, `WSA_OPERATION_ABORTED`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_CacheServiceCleanup();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_CacheServiceInit`

**Kind:** `Function` | **Ordinal:** `264` | **RVA:** `0x8F770` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Dns_CacheServiceInit` in the Windows DNS client library (`dnsapi.dll`) implements DNS cache service init; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_CacheServiceInit()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_CacheServiceInit();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_CacheServiceInitEx`

**Kind:** `Function` | **Ordinal:** `265` | **RVA:** `0x9C750` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `Dns_CacheServiceInitEx` in the Windows DNS client library (`dnsapi.dll`) implements DNS cache service init extended; invokes `ucrtbase!memset`, `dnsapi!WPP_SF_dqd`, `dnsapi!Dns_IsCallerDns`; reaches syscall(s) `NtOpenProcessToken`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_dqd`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `kernelbase!CreateSemaphoreW`, `dnsapi!DnsCreateSocketClosingWork`, `ws2_32!WSAStartup`, `dnsapi!DnsInitDdr`
- **Syscall Reach:** `NtOpenProcessToken`, `NtClose`, `NtOpenThreadToken`, `NtSetInformationThread`, `NtCreateSemaphore`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtTerminateProcess`
- **Callers (1 across corpus):** `dnsrslvr!InitDnsApi`
- **Signature:** `std::uint32_t CBNT_WINAPI Dns_CacheServiceInitEx(std::int32_t value, void* ptrTypeRecord, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `ptrTypeRecord` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing ptr type record storage. |
| 2 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ALREADY_EXISTS`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_HANDLE`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_ENOUGH_QUOTA`, `ERROR_GEN_FAILURE`, `WSASYSNOTREADY`, `WSAVERNOTSUPPORTED`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_QUOTA_EXCEEDED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_CacheServiceInitEx(0, nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_CacheServiceStopIssued`

**Kind:** `Function` | **Ordinal:** `266` | **RVA:** `0x9CCC0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Dns_CacheServiceStopIssued` in the Windows DNS client library (`dnsapi.dll`) implements DNS cache service stop issued; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (1 across corpus):** `dnsrslvr!ResolverShutdown`
- **Signature:** `void CBNT_WINAPI Dns_CacheServiceStopIssued()`

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeDns_CacheServiceStopIssued(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Dns_CleanupWinsock`

**Kind:** `Function` | **Ordinal:** `267` | **RVA:** `0x8F8C0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Dns_CleanupWinsock` in the Windows DNS client library (`dnsapi.dll`) implements DNS cleanup winsock; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint32_t CBNT_WINAPI Dns_CleanupWinsock()`

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_CleanupWinsock();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_CloseConnection`

**Kind:** `RetiredStub` | **Ordinal:** `268` | **RVA:** `0x8FA10` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not close a DNS connection. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_CloseConnection(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_CloseConnection();
```

### `dnsapi!Dns_CloseSocket`

**Kind:** `RetiredStub` | **Ordinal:** `269` | **RVA:** `0x8FB60` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not close the supplied DNS socket. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_CloseSocket(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_CloseSocket();
```

### `dnsapi!Dns_CreateMulticastSocket`

**Kind:** `RetiredStub` | **Ordinal:** `270` | **RVA:** `0x8FCB0` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not allocate a socket for multicast DNS. It can report a diagnostic event without consuming the legacy arguments. Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_CreateMulticastSocket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
- **Status and boundary behavior** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_CreateMulticastSocket();
```

### `dnsapi!Dns_CreateSocket`

**Kind:** `RetiredStub` | **Ordinal:** `271` | **RVA:** `0x8FE00` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not create a socket for a DNS exchange. It can report a diagnostic event without consuming the legacy arguments. Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_CreateSocket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
- **Status and boundary behavior** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_CreateSocket();
```

### `dnsapi!Dns_CreateSocketEx`

**Kind:** `RetiredStub` | **Ordinal:** `272` | **RVA:** `0x8FF50` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not open a socket with the requested DNS transport options. It can report a diagnostic event without consuming the legacy arguments. Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_CreateSocketEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
- **Status and boundary behavior** Returns INVALID_SOCKET, with every bit of the pointer-sized socket value set.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_CreateSocketEx();
```

### `dnsapi!Dns_ExtractRecordsFromMessage`

**Kind:** `RetiredStub` | **Ordinal:** `273` | **RVA:** `0x900A0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not decode resource records from a DNS message. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_ExtractRecordsFromMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ExtractRecordsFromMessage();
```

### `dnsapi!Dns_FindAuthoritativeZoneLib`

**Kind:** `RetiredStub` | **Ordinal:** `274` | **RVA:** `0x901F0` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not identify the authoritative zone for a requested name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_FindAuthoritativeZoneLib(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_FindAuthoritativeZoneLib();
```

### `dnsapi!Dns_FreeMsgBuf`

**Kind:** `Function` | **Ordinal:** `275` | **RVA:** `0x83FA0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Dns_FreeMsgBuf` in the Windows DNS client library (`dnsapi.dll`) implements DNS free msg buf; invokes `dnsapi!WPP_SF_q`, `dnsapi!Dns_FreeMsgBufKeepHead`, `ntdll!RtlDeleteCriticalSection`; reaches syscall(s) `NtClose`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!Dns_FreeMsgBufKeepHead`, `ntdll!RtlDeleteCriticalSection`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtClose`, `NtSetInformationThread`, `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`
- **Signature:** `void CBNT_WINAPI Dns_FreeMsgBuf(char* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for mem. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
    char memBuf[64]{};
if (auto res = CbNt::Layers::DnsApi::InvokeDns_FreeMsgBuf(memBuf); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Dns_GetRandomXid`

**Kind:** `RetiredStub` | **Ordinal:** `276` | **RVA:** `0x90340` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not generate a DNS transaction identifier. It can report a diagnostic event without consuming the legacy arguments. Returns a zero 16-bit value. No lookup or allocation follows.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint16_t CBNT_WINAPI Dns_GetRandomXid(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns a zero 16-bit value. No lookup or allocation follows.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_GetRandomXid();
```

### `dnsapi!Dns_InitializeMsgBuf`

**Kind:** `RetiredStub` | **Ordinal:** `277` | **RVA:** `0x90490` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not initialize a DNS message buffer. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_InitializeMsgBuf(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_InitializeMsgBuf();
```

### `dnsapi!Dns_InitializeMsgRemoteSockaddr`

**Kind:** `RetiredStub` | **Ordinal:** `278` | **RVA:** `0x905E0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not write the remote socket address into a DNS message. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_InitializeMsgRemoteSockaddr(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_InitializeMsgRemoteSockaddr();
```

### `dnsapi!Dns_InitializeWinsock`

**Kind:** `Function` | **Ordinal:** `279` | **RVA:** `0x90730` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Dns_InitializeWinsock` in the Windows DNS client library (`dnsapi.dll`) implements DNS initialize winsock; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Dns_InitializeWinsock()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_InitializeWinsock();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_OpenTcpConnectionAndSend`

**Kind:** `RetiredStub` | **Ordinal:** `280` | **RVA:** `0x90880` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not open a TCP connection and submit a DNS request. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_OpenTcpConnectionAndSend(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_OpenTcpConnectionAndSend();
```

### `dnsapi!Dns_ParseMessage`

**Kind:** `Function` | **Ordinal:** `281` | **RVA:** `0x83FB0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Dns_ParseMessage` in the Windows DNS client library (`dnsapi.dll`) implements DNS parse message; invokes `ucrtbase!memset`, `dnsapi!WPP_SF_qD`, `dnsapi!Dns_MapRcodeToStatus`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `kSimd_Packet_ParseMessage_BF60 & 0x20`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!WPP_SF_qD`, `dnsapi!Dns_MapRcodeToStatus`, `dnsapi!WPP_SF_d`, `dnsapi!DnsPrint_PacketName`, `dnsapi!Dns_ReadPacketNameImpl_New`, `dnsapi!WPP_SF_sddd`, `dnsapi!Dns_StringCopyAllocate_New`, `dnsapi!Packet_ReadRecordStructureFromPacket`, `dnsapi!IsDnsRecordTypeSupported_New`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI Dns_ParseMessage(std::int64_t* dst, std::uintptr_t mem, std::int32_t value, std::uint32_t flags, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dst` | `std::int64_t*` | `inout` | `8/4B` | Pointer (`std::int64_t*`) referencing dst storage. |
| 1 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::int64_t dstVal{};
const auto res = CbNt::Layers::DnsApi::InvokeDns_ParseMessage(&dstVal, 0ULL, 0, 0U, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_ParsePacketRecord`

**Kind:** `RetiredStub` | **Ordinal:** `282` | **RVA:** `0x909D0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not parse a single DNS wire record. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_ParsePacketRecord(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ParsePacketRecord();
```

### `dnsapi!Dns_PingAdapterServers`

**Kind:** `RetiredStub` | **Ordinal:** `283` | **RVA:** `0x90B20` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not query the DNS servers assigned to an adapter. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_PingAdapterServers(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_PingAdapterServers();
```

### `dnsapi!Dns_ReadPacketName`

**Kind:** `RetiredStub` | **Ordinal:** `284` | **RVA:** `0x90C70` | **CC:** `fastcall` | **x86 stack:** `28B`

On Build 26340, this entry does not decode a name from a DNS packet into caller storage. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall Dns_ReadPacketName(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 7, passed in the first register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 7, passed in the second register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ReadPacketName();
```

### `dnsapi!Dns_ReadPacketNameAllocate`

**Kind:** `RetiredStub` | **Ordinal:** `285` | **RVA:** `0x90DC0` | **CC:** `fastcall` | **x86 stack:** `28B`

On Build 26340, this entry does not allocate a decoded name from a DNS packet. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall Dns_ReadPacketNameAllocate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 7, passed in the first register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 7, passed in the second register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ReadPacketNameAllocate();
```

### `dnsapi!Dns_ReadRecordStructureFromPacket`

**Kind:** `RetiredStub` | **Ordinal:** `286` | **RVA:** `0x90F10` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not materialize a DNS record from packet bytes. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_ReadRecordStructureFromPacket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ReadRecordStructureFromPacket();
```

### `dnsapi!Dns_RecvTcp`

**Kind:** `Function` | **Ordinal:** `287` | **RVA:** `0x9EE60` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Dns_RecvTcp` in the Windows DNS client library (`dnsapi.dll`) implements DNS recv TCP; invokes `ucrtbase!memset`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_qPddd`, `ws2_32!select`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_d`, `dnsapi!Trace_LogRecvEvent`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dnsapi!Recv_ProcessTcpMessage`, `dnsapi!Send_AndRecvTcp`, `dnsrslvr!Mcast_Recv`
- **Signature:** `std::uint32_t CBNT_WINAPI Dns_RecvTcp(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_INVALID_PARAMETER`, `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAEFAULT`, `WSAENETDOWN`, `WSAEINVAL`, `WSAEINTR`, `WSAEINPROGRESS`, `WSAENOTSOCK`, `WSA_IO_PENDING`, `WSAECONNABORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeDns_RecvTcp(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Dns_ResetNetworkInfo`

**Kind:** `RetiredStub` | **Ordinal:** `288` | **RVA:** `0x91060` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not reset cached resolver network information. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_ResetNetworkInfo(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_ResetNetworkInfo();
```

### `dnsapi!Dns_SendAndRecvUdp`

**Kind:** `RetiredStub` | **Ordinal:** `289` | **RVA:** `0x911B0` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not exchange a DNS message over UDP. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_SendAndRecvUdp(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SendAndRecvUdp();
```

### `dnsapi!Dns_SendEx`

**Kind:** `RetiredStub` | **Ordinal:** `290` | **RVA:** `0x91300` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not send a message using DNS transport options. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_SendEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SendEx();
```

### `dnsapi!Dns_SetRecordDatalength`

**Kind:** `RetiredStub` | **Ordinal:** `291` | **RVA:** `0x91450` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not change the data length in a DNS record. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_SetRecordDatalength(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SetRecordDatalength();
```

### `dnsapi!Dns_SetRecordsScopeId`

**Kind:** `RetiredStub` | **Ordinal:** `292` | **RVA:** `0x915A0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not assign a scope identifier to addresses in a record list. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_SetRecordsScopeId(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SetRecordsScopeId();
```

### `dnsapi!Dns_SetRecordsSection`

**Kind:** `RetiredStub` | **Ordinal:** `293` | **RVA:** `0x916F0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not change the message section of a record list. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_SetRecordsSection(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SetRecordsSection();
```

### `dnsapi!Dns_SetRecordsTtl`

**Kind:** `RetiredStub` | **Ordinal:** `294` | **RVA:** `0x91840` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not update the time-to-live field of DNS records. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Dns_SetRecordsTtl(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SetRecordsTtl();
```

### `dnsapi!Dns_SkipPacketName`

**Kind:** `RetiredStub` | **Ordinal:** `295` | **RVA:** `0x91990` | **CC:** `fastcall` | **x86 stack:** `8B`

On Build 26340, this entry does not advance a packet cursor past an encoded name. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 0 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall Dns_SkipPacketName(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the first register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the second register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SkipPacketName();
```

### `dnsapi!Dns_SkipToRecord`

**Kind:** `RetiredStub` | **Ordinal:** `296` | **RVA:** `0x91AE0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not locate a resource record in a DNS packet. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_SkipToRecord(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_SkipToRecord();
```

### `dnsapi!Dns_UpdateLib`

**Kind:** `RetiredStub` | **Ordinal:** `297` | **RVA:** `0x91C30` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not apply a DNS update through the resolver library. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_UpdateLib(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_UpdateLib();
```

### `dnsapi!Dns_UpdateLibEx`

**Kind:** `RetiredStub` | **Ordinal:** `298` | **RVA:** `0x91D80` | **CC:** `stdcall` | **x86 stack:** `28B`

On Build 26340, this entry does not apply a DNS update with extra resolver options. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 28 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_UpdateLibEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_UpdateLibEx();
```

### `dnsapi!Dns_WriteDottedNameToPacket`

**Kind:** `RetiredStub` | **Ordinal:** `299` | **RVA:** `0x91ED0` | **CC:** `fastcall` | **x86 stack:** `16B`

On Build 26340, this entry does not encode a dotted name in a DNS packet. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t __fastcall Dns_WriteDottedNameToPacket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 6, passed in the first register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 6, passed in the second register on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 6, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_WriteDottedNameToPacket();
```

### `dnsapi!Dns_WriteQuestionToMessage`

**Kind:** `RetiredStub` | **Ordinal:** `300` | **RVA:** `0x92020` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not append a question to a DNS message. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_WriteQuestionToMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_WriteQuestionToMessage();
```

### `dnsapi!Dns_WriteRecordStructureToPacketEx`

**Kind:** `RetiredStub` | **Ordinal:** `301` | **RVA:** `0x92170` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not serialize a DNS resource record into packet storage. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Dns_WriteRecordStructureToPacketEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveDns_WriteRecordStructureToPacketEx();
```

### `dnsapi!ExtraInfo_Init`

**Kind:** `RetiredStub` | **Ordinal:** `302` | **RVA:** `0x922C0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not initialize supplementary DNS request information. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI ExtraInfo_Init(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveExtraInfo_Init();
```

### `dnsapi!Faz_AreServerListsInSameNameSpace`

**Kind:** `Function` | **Ordinal:** `303` | **RVA:** `0x96640` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `Faz_AreServerListsInSameNameSpace` in the Windows DNS client library (`dnsapi.dll`) implements faz are server lists in same name space; invokes `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsAddrArray_IsIntersection`, `dnsapi!Faz_PrivateEx`, `dnsapi!Faz_CompareTwoAdaptersForSameNameSpace`, `dnsapi!NetInfo_Free`
- **Callers (1 across corpus):** `dnsrslvr!areg_GetPreviousRegistrationInfo`
- **Signature:** `std::int32_t CBNT_WINAPI Faz_AreServerListsInSameNameSpace(wchar_t* string2, void* serverListUnknownFormat, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string2` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string2. |
| 1 | `serverListUnknownFormat` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing server list unknown format storage. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t string2Buf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeFaz_AreServerListsInSameNameSpace(string2Buf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!FlushDnsPolicyUnreachableStatus`

**Kind:** `Function` | **Ordinal:** `304` | **RVA:** `0xA9B20` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `FlushDnsPolicyUnreachableStatus` in the Windows DNS client library (`dnsapi.dll`) flushes DNS policy unreachable status; invokes `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `AcquireSRWLockExclusive`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlAcquireSRWLockExclusive`, `dnsapi!FlushDnsPolicyUnreachableStatusUnlocked`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (2 across corpus):** `dnsrslvr!HandleConfigChange`, `dnsrslvr!Reg_DoRegisterAdapter`
- **Signature:** `void CBNT_WINAPI FlushDnsPolicyUnreachableStatus()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeFlushDnsPolicyUnreachableStatus(); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!GetCurrentTimeInSeconds`

**Kind:** `Function` | **Ordinal:** `305` | **RVA:** `0x92410` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `GetCurrentTimeInSeconds` in the Windows DNS client library (`dnsapi.dll`) retrieves current time in seconds; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI GetCurrentTimeInSeconds()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeGetCurrentTimeInSeconds();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!HostsFile_Close`

**Kind:** `RetiredStub` | **Ordinal:** `306` | **RVA:** `0x92560` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not release a hosts-file context. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI HostsFile_Close(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveHostsFile_Close();
```

### `dnsapi!HostsFile_Open`

**Kind:** `RetiredStub` | **Ordinal:** `307` | **RVA:** `0x926B0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not open the system hosts file. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI HostsFile_Open(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveHostsFile_Open();
```

### `dnsapi!HostsFile_ReadLine`

**Kind:** `RetiredStub` | **Ordinal:** `308` | **RVA:** `0x92800` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not read the next hosts-file entry. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI HostsFile_ReadLine(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveHostsFile_ReadLine();
```

### `dnsapi!IpHelp_IsAddrOnLink`

**Kind:** `RetiredStub` | **Ordinal:** `309` | **RVA:** `0x92950` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not determine whether an address is on a local link. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI IpHelp_IsAddrOnLink(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveIpHelp_IsAddrOnLink();
```

### `dnsapi!Local_GetRecordsForLocalName`

**Kind:** `RetiredStub` | **Ordinal:** `310` | **RVA:** `0x92AA0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not return records for a locally known name. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Local_GetRecordsForLocalName(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveLocal_GetRecordsForLocalName();
```

### `dnsapi!Local_GetRecordsForLocalNameEx`

**Kind:** `Function` | **Ordinal:** `311` | **RVA:** `0x6C7F0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Local_GetRecordsForLocalNameEx` in the Windows DNS client library (`dnsapi.dll`) implements local get records for local name extended; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!local_GetLocalPtrRecord`, `dnsapi!local_GetLocalAddressRecord`
- **Callers (2 across corpus):** `dnsapi!Query_SingleNamePrivate`, `dnsrslvr!Mcast_Query`
- **Signature:** `std::uintptr_t CBNT_WINAPI Local_GetRecordsForLocalNameEx(std::int32_t* mem, wchar_t string2, const wchar_t* wideText, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing mem storage. |
| 1 | `string2` | `wchar_t` | `in` | `2/2B` | Value parameter (`wchar_t`) specifying string2. |
| 2 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 3 | `dnsExtent` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `Local_GetRecordsForLocalNameEx` directly into `local_GetLocalAddressRecord` (slot 3) during DNS client processing. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::int32_t memVal{};
const auto res = CbNt::Layers::DnsApi::InvokeLocal_GetRecordsForLocalNameEx(&memVal, wchar_t{}, L"", 0ULL, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_Build`

**Kind:** `RetiredStub` | **Ordinal:** `312` | **RVA:** `0x92BF0` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not collect a resolver network configuration snapshot. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_Build(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveNetInfo_Build();
```

### `dnsapi!NetInfo_BuildEx`

**Kind:** `Function` | **Ordinal:** `313` | **RVA:** `0x6C9E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `NetInfo_BuildEx` in the Windows DNS client library (`dnsapi.dll`) implements net info build extended; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_NetInfo_BuildExState_B72C & 0x10000000`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!NetInfo_BuildEx2`, `dnsapi!WPP_SF_d`, `dnsapi!Reg_OpenSession`, `dnsapi!WPP_SF_`, `dnsapi!Reg_ReadGlobalInfo`
- **Callers (2 across corpus):** `dnsapi!NetInfo_Get`, `dnsrslvr!GrabNetworkInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_BuildEx(std::uint32_t flags, std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `NetInfo_BuildEx` directly into `NetInfo_BuildEx2` (slot 2) during DNS query or adapter configuration processing. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_BuildEx(0U, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!NetInfo_Clean`

**Kind:** `Function` | **Ordinal:** `314` | **RVA:** `0x2FF00` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_Clean` in the Windows DNS client library (`dnsapi.dll`) implements net info clean; invokes `dnsapi!WPP_SF_qD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_qD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_`
- **Callers (6 across corpus):** `dnsapi!Query_NextName`, `dnsapi!Query_ProcessQuery`, `dnsapi!Query_SendDualAddressQuery`, `dnsapi!Query_Start`, `dnsapi!sendUdpToNextDnsServers`, `dnsrslvr!UpdateNetworkInfo`
- **Signature:** `void CBNT_WINAPI NetInfo_Clean(void** outPointer, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `void` (no return value).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_Clean(&outPointerOut, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_Copy`

**Kind:** `Function` | **Ordinal:** `315` | **RVA:** `0x6CFD0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `NetInfo_Copy` in the Windows DNS client library (`dnsapi.dll`) implements net info copy; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!NetInfo_CopyInternal`
- **Callers (3 across corpus):** `dnsapi!NetInfo_Get`, `dnsrslvr!CreateServerMapView`, `dnsrslvr!GrabNetworkInfo`
- **Signature:** `void** CBNT_WINAPI NetInfo_Copy(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `void**`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_Copy(&outPointerOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!NetInfo_CopyNetworkIndex`

**Kind:** `Function` | **Ordinal:** `316` | **RVA:** `0x98B40` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_CopyNetworkIndex` in the Windows DNS client library (`dnsapi.dll`) implements net info copy network index; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!NetInfo_CopyNode`
- **Callers (2 across corpus):** `dnsapi!Query_InProcess`, `dnsrslvr!ResolverGrabNetworkInfo`
- **Signature:** `void** CBNT_WINAPI NetInfo_CopyNetworkIndex(void** outPointer, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `void**`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_CopyNetworkIndex(&outPointerOut, 0);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dnsapi!NetInfo_CreatePerNetworkNetinfo`

**Kind:** `Function` | **Ordinal:** `317` | **RVA:** `0x6D160` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_CreatePerNetworkNetinfo` in the Windows DNS client library (`dnsapi.dll`) implements net info create per network netinfo; invokes `dnsapi!WPP_SF_qq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_qq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!AdapterInfo_GetNetworkAdapterList`, `dnsapi!NetInfo_CopyNonAdapterInfo`, `dnsapi!AdapterInfo_IsDnsIgnored`, `dnsapi!AdapterInfo_Copy`
- **Callers (6 across corpus):** `dnsapi!NetInfo_Get`, `dnsapi!UpdateDnsConfig`, `dnsrslvr!GrabNetworkInfo`, `dnsrslvr!GrabZtProbeNetworkInfo`, `dnsrslvr!UpdateNetworkProperties`, `dnsrslvr!mDns_HandleNetworkChange`
- **Signature:** `std::uint32_t CBNT_WINAPI NetInfo_CreatePerNetworkNetinfo(void** outPointer, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_CreatePerNetworkNetinfo(&outPointerOut, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_Free`

**Kind:** `Function` | **Ordinal:** `318` | **RVA:** `0x27890` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `NetInfo_Free` in the Windows DNS client library (`dnsapi.dll`) implements net info free; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!NetInfo_FreeNode`
- **Callers (66 across corpus):** `dnsapi!DdrSendAndRecv`, `dnsapi!CreateCustomNetInfo`, `dnsapi!DeRefSendBlob`, `dnsapi!DnsSendSecureUpdate`, `dnsapi!DnsTraceServerConfig`, `dnsapi!Faz_AreServerListsInSameNameSpace`
- **Signature:** `void CBNT_WINAPI NetInfo_Free(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeNetInfo_Free(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!NetInfo_GetAdapterByAddress`

**Kind:** `Function` | **Ordinal:** `319` | **RVA:** `0x99530` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `NetInfo_GetAdapterByAddress` in the Windows DNS client library (`dnsapi.dll`) implements net info get adapter by address; invokes `dnsapi!WPP_SF_qqD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `dnsapi!WPP_SF_qqD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsAddrArray_ContainsAddr`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dnsrslvr!Mcast_SetConflict`, `dnsrslvr!Mcast_Tcp`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_GetAdapterByAddress(std::uintptr_t mem, void* buf1, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |
| 1 | `buf1` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buf1 storage. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_GetAdapterByAddress(0ULL, nullptr, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!NetInfo_GetAdapterByInterfaceIndex`

**Kind:** `Function` | **Ordinal:** `320` | **RVA:** `0x4D690` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `NetInfo_GetAdapterByInterfaceIndex` in the Windows DNS client library (`dnsapi.dll`) implements net info get adapter by interface index; invokes `dnsapi!WPP_SF_qDD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `dnsapi!WPP_SF_qDD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (15 across corpus):** `dnsapi!CreateCustomNetInfo`, `dnsapi!DnsEtwTraceSecureQuery`, `dnsapi!NRPTLookupDdrServerProperty`, `dnsapi!NetInfo_FindPropertyOnBestAdapter`, `dnsapi!Packet_SetRecordsScopeId`, `dnsapi!Send_FallbackToDotRequired`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_GetAdapterByInterfaceIndex(void* mem, std::uint32_t pdwBestIfIndex, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |
| 1 | `pdwBestIfIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying best if index. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_GetAdapterByInterfaceIndex(nullptr, 0U, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!NetInfo_GetAdapterByName`

**Kind:** `Function` | **Ordinal:** `321` | **RVA:** `0x6D610` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_GetAdapterByName` in the Windows DNS client library (`dnsapi.dll`) implements net info get adapter by name; invokes `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!wcsicmp_ThatWorks`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `dnsapi!NetInfo_CreateLocalAddrArray`, `dnsapi!local_GetLocalAddressRecord`, `dnsapi!local_GetLocalPtrRecord`, `dnsrslvr!Reg_DoRegisterAdapter`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_GetAdapterByName(void** mem, const wchar_t* wideText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned mem. |
| 1 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with thread last-error set (`GetLastError()`).
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* memOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_GetAdapterByName(&memOut, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!NetInfo_IsAddrConfig`

**Kind:** `Function` | **Ordinal:** `322` | **RVA:** `0x1FAD0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_IsAddrConfig` in the Windows DNS client library (`dnsapi.dll`) implements net info is addr config; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (5 across corpus):** `dnsapi!HostsFile_Query`, `dnsapi!Query_IsAddrConfigAllowedToSendQuery`, `dnsapi!Query_ProcessDualAddressResults`, `dnsapi!readHostIpAddressFromRecordListFAZ`, `dnsrslvr!Cache_Query`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_IsAddrConfig(void** outPointer, std::int16_t shortValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `shortValue` | `std::int16_t` | `in` | `2/2B` | Value parameter (`std::int16_t`) specifying short value. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_IsAddrConfig(&outPointerOut, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!NetInfo_IsForUpdate`

**Kind:** `RetiredStub` | **Ordinal:** `323` | **RVA:** `0x92D40` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not determine whether network information describes a DNS update. It can report a diagnostic event without consuming the legacy arguments. Returns zero. No caller-owned output is populated.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI NetInfo_IsForUpdate(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns zero. No caller-owned output is populated.
- **Status and boundary behavior** Changing the arguments cannot produce an alternate error or success result on this build.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveNetInfo_IsForUpdate();
```

### `dnsapi!NetInfo_IsTcpipConfigChange`

**Kind:** `Function` | **Ordinal:** `324` | **RVA:** `0x99730` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `NetInfo_IsTcpipConfigChange` in the Windows DNS client library (`dnsapi.dll`) implements net info is tcpip config change; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!AdapterInfo_GetStaticDnsServerConfig`, `dnsapi!wcsicmp_ThatWorks`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!NotifyThread`
- **Signature:** `std::uintptr_t CBNT_WINAPI NetInfo_IsTcpipConfigChange(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `NetInfo_IsTcpipConfigChange` to read DNS query or adapter configuration fields. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_IsTcpipConfigChange(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_ResetServerPriorities`

**Kind:** `Function` | **Ordinal:** `325` | **RVA:** `0x6D800` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `NetInfo_ResetServerPriorities` in the Windows DNS client library (`dnsapi.dll`) implements net info reset server priorities; invokes `dnsapi!WPP_SF_qD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_qD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_SockAddrIsLoopback`, `dnsapi!DnsAddr_IsIp6DefaultDns`, `dnsapi!LocalIp_IsAddrLocal`
- **Callers (4 across corpus):** `dnsapi!NetInfo_BuildEx`, `dnsapi!NetInfo_BuildEx2`, `dnsrslvr!GrabNetworkInfo`, `dnsrslvr!NetInfo_CheckCacheValidity`
- **Signature:** `void CBNT_WINAPI NetInfo_ResetServerPriorities(void** outPointer, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `void` (no return value).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_ResetServerPriorities(&outPointerOut, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_UpdateDnsInterfaceConfigChange`

**Kind:** `Function` | **Ordinal:** `326` | **RVA:** `0x99970` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `NetInfo_UpdateDnsInterfaceConfigChange` in the Windows DNS client library (`dnsapi.dll`) implements net info update DNS interface config change; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!AdapterInfo_UpdateDnsInterfaceConfig`
- **Callers (1 across corpus):** `dnsrslvr!NotifyThread`
- **Signature:** `std::uintptr_t CBNT_WINAPI NetInfo_UpdateDnsInterfaceConfigChange(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dnsState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `NetInfo_UpdateDnsInterfaceConfigChange` to read DNS query or adapter configuration fields. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_UpdateDnsInterfaceConfigChange(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_UpdateNetworkProperties`

**Kind:** `Function` | **Ordinal:** `327` | **RVA:** `0x99B30` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `NetInfo_UpdateNetworkProperties` in the Windows DNS client library (`dnsapi.dll`) implements net info update network properties; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_`, `dnsapi!WPP_SF_d`, `dnsapi!NetInfo_GetPerNetworkAdapter`
- **Callers (1 across corpus):** `dnsrslvr!UpdateNetworkProperties`
- **Signature:** `std::uintptr_t CBNT_WINAPI NetInfo_UpdateNetworkProperties(std::uint32_t flags, std::int32_t value, std::int32_t value2, void* context, std::uintptr_t contextValue, std::int64_t* outInt64, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `NetInfo_UpdateNetworkProperties` to read DNS query or adapter configuration fields. |
| 5 | `outInt64` | `std::int64_t*` | `out` | `8/4B` | Pointer (`std::int64_t*`) to caller-supplied storage receiving out int64 on output. |
| 6 | `dnsValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `NetInfo_UpdateNetworkProperties` with DNS query or adapter configuration output data. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::int64_t outInt64Val{};
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, nullptr, 0ULL, &outInt64Val, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!NetInfo_UpdateServerReachability`

**Kind:** `Function` | **Ordinal:** `328` | **RVA:** `0x6DA60` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `NetInfo_UpdateServerReachability` in the Windows DNS client library (`dnsapi.dll`) implements net info update server reachability; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_qD`, `dnsapi!netinfo_StrikeOutUnreachableDnsServers`, `dnsapi!WPP_SF_d`
- **Callers (2 across corpus):** `dnsapi!NetInfo_Get`, `dnsrslvr!UpdateNetInfoReachableServers`
- **Signature:** `std::uintptr_t CBNT_WINAPI NetInfo_UpdateServerReachability(std::uintptr_t mem, std::uintptr_t contextValue, char* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |
| 1 | `reservedAbiField` | `std::uintptr_t` | `in, opt` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `NetInfo_UpdateServerReachability` in DNS query or adapter configuration; callers should pass zero for calling-convention compatibility. |
| 2 | `buffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for buffer. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::DnsApi::InvokeNetInfo_UpdateServerReachability(0ULL, 0ULL, bufferBuf);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!QueryDirectEx`

**Kind:** `RetiredStub` | **Ordinal:** `329` | **RVA:** `0x92E90` | **CC:** `stdcall` | **x86 stack:** `40B`

On Build 26340, this entry does not perform a direct DNS query. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 40 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI QueryDirectEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 7 | `unused8` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 8 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 8 | `unused9` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 9 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 9 | `unused10` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 10 of 10, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveQueryDirectEx();
```

### `dnsapi!Query_Cancel`

**Kind:** `Function` | **Ordinal:** `330` | **RVA:** `0x6DF20` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `Query_Cancel` in the Windows DNS client library (`dnsapi.dll`) queries cancel; invokes `dnsapi!WPP_SF_qDD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `dnsapi!WPP_SF_qDD`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!AddRefQueryBlobEx`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `dnsapi!Query_CancelBroadcast`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (2 across corpus):** `dnsapi!NetworkQuery_ProcessComplete`, `dnsrslvr!ResolverCancelQuery`
- **Signature:** `std::uintptr_t CBNT_WINAPI Query_Cancel(std::int32_t* mem, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing mem storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_BAD_EXE_FORMAT`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::int32_t memVal{};
const auto res = CbNt::Layers::DnsApi::InvokeQuery_Cancel(&memVal, 0, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Query_InProcSetCompletion`

**Kind:** `Function` | **Ordinal:** `331` | **RVA:** `0x84F00` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Query_InProcSetCompletion` in the Windows DNS client library (`dnsapi.dll`) queries in proc set completion; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `prevValue & 0x800`; Acquires synchronization primitive(s): `EnterCriticalSection`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_q`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (2 across corpus):** `dnsapi!InProc_ProcessQueryResult`, `dnsrslvr!UnreachableServerCache_ProcessQueryResult`
- **Signature:** `void CBNT_WINAPI Query_InProcSetCompletion(void* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeQuery_InProcSetCompletion(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Query_Main`

**Kind:** `Function` | **Ordinal:** `332` | **RVA:** `0x6E270` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Query_Main` in the Windows DNS client library (`dnsapi.dll`) queries main; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `NameAttributesW & 0x1000000`; Acquires synchronization primitive(s): `EnterCriticalSection`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_q`, `dnsapi!Query_AddToGlobalList`, `dnsapi!AddRefQueryBlobEx`, `dnsapi!Dns_GetNameAttributesW`, `dnsapi!CreateCustomNetInfo`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (4 across corpus):** `dnsapi!Query_InProcess`, `dnsrslvr!ZtProbeNode::SendQuery`, `dnsrslvr!ResolverQuery`, `dnsrslvr!UnreachableServerCache_SendQuery`
- **Signature:** `std::uint32_t CBNT_WINAPI Query_Main(std::uint32_t* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing mem storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_BAD_EXE_FORMAT`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t memVal{};
const auto res = CbNt::Layers::DnsApi::InvokeQuery_Main(&memVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Reg_FreeUpdateInfo`

**Kind:** `Function` | **Ordinal:** `333` | **RVA:** `0x9BE20` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `Reg_FreeUpdateInfo` in the Windows DNS client library (`dnsapi.dll`) implements reg free update info; invokes `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!DnsApiFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!Areg_RegisterAddrs`
- **Signature:** `void CBNT_WINAPI Reg_FreeUpdateInfo(void* mem, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mem storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeReg_FreeUpdateInfo(nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Reg_GetValueEx`

**Kind:** `RetiredStub` | **Ordinal:** `334` | **RVA:** `0x92FE0` | **CC:** `stdcall` | **x86 stack:** `28B`

On Build 26340, this entry does not read a resolver setting from the registry. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 28 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Reg_GetValueEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 5 | `unused6` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 6 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 6 | `unused7` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 7 of 7, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveReg_GetValueEx();
```

### `dnsapi!Reg_ReadGlobalsEx`

**Kind:** `Function` | **Ordinal:** `335` | **RVA:** `0x4F740` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `Reg_ReadGlobalsEx` in the Windows DNS client library (`dnsapi.dll`) implements reg read globals extended; invokes `dnsapi!WPP_SF_dq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`, `AcquireSRWLockShared`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `EnterCriticalSection`, `AcquireSRWLockShared`, `Critical Section`, `SRW Lock`
- **Direct Callees:** `dnsapi!WPP_SF_dq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlEnterCriticalSection`, `dnsapi!Reg_OpenSession`, `dnsapi!Dns_IsMicrosoftDnsServer`, `dnsapi!Reg_GetDword`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (9 across corpus):** `dnsapi!NetInfo_Get`, `dnsapi!QueryRequiresTCP`, `dnsapi!Reg_ReadGlobalInfo`, `dnsapi!UpdateDnsConfigPolicyTable`, `dnsapi!Update_Private`, `dnsapi!Update_PrivateOld`
- **Signature:** `std::int32_t CBNT_WINAPI Reg_ReadGlobalsEx(std::uint32_t flags, HKEY* mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `mem` | `HKEY*` | `in` | `8/4B` | Pointer (`HKEY*`) referencing mem storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeReg_ReadGlobalsEx(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!Reg_ReadUpdateInfo`

**Kind:** `Function` | **Ordinal:** `336` | **RVA:** `0x9C070` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `Reg_ReadUpdateInfo` in the Windows DNS client library (`dnsapi.dll`) implements reg read update info; invokes `dnsapi!WPP_SF_Sq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Sq`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Reg_OpenSession`, `dnsapi!Reg_ReadGlobalInfo`, `dnsapi!Reg_ReadAdapterInfoEx`, `dnsapi!WPP_SF_S`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!Areg_RegisterAddrs`
- **Signature:** `std::int32_t CBNT_WINAPI Reg_ReadUpdateInfo(const wchar_t* sourceString, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying source string. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeReg_ReadUpdateInfo(L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dnsapi!Security_ContextListTimeout`

**Kind:** `Function` | **Ordinal:** `337` | **RVA:** `0xB0310` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Security_ContextListTimeout` in the Windows DNS client library (`dnsapi.dll`) implements security context list timeout; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Dns_IsCallerDns`, `dnsapi!Dns_TimeoutSecurityContextList`
- **Callers (2 across corpus):** `dnsrslvr!Areg_RegisterTerm`, `dnsrslvr!Areg_RegistrationThread`
- **Signature:** `void CBNT_WINAPI Security_ContextListTimeout(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeSecurity_ContextListTimeout(0); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Send_AndRecvUdpWithParam`

**Kind:** `RetiredStub` | **Ordinal:** `338` | **RVA:** `0x93130` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not exchange a UDP DNS request with caller-supplied options. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Send_AndRecvUdpWithParam(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSend_AndRecvUdpWithParam();
```

### `dnsapi!Send_MessagePrivate`

**Kind:** `RetiredStub` | **Ordinal:** `339` | **RVA:** `0x93280` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not submit an internal DNS message for delivery. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Send_MessagePrivate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSend_MessagePrivate();
```

### `dnsapi!Send_MessagePrivateEx`

**Kind:** `Function` | **Ordinal:** `340` | **RVA:** `0x45490` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `Send_MessagePrivateEx` in the Windows DNS client library (`dnsapi.dll`) sends message private extended; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reports status codes such as `ERROR_CALL_NOT_IMPLEMENTED`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!WPP_SF_qPqdd`, `dnsapi!Send_SetMsgRemoteSockaddr`, `dnsapi!DnsEtwTraceSendQueryToDnsServer`, `dnsapi!Send_IsServerOptExclude`, `dnsapi!WPP_SF_`
- **Callers (7 across corpus):** `dnsapi!Recv_ProcessUdpResponse`, `dnsapi!Send_TcpConnectComplete`, `dnsapi!sendUsingServerInfo`, `dnsrslvr!MDnsLookupInfo::SendResponse`, `dnsrslvr!MDnsSendMessage`, `dnsrslvr!MDnsSendMessageOnAllInterfaces`
- **Signature:** `std::uint32_t CBNT_WINAPI Send_MessagePrivateEx(void* msgBuf_New, void* buf1, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `msgBuf_New` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing msg buf new storage. |
| 1 | `buf1` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing buf1 storage. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` DNS client argument consumed by `Send_MessagePrivateEx` when dispatching through `Dns_IsCallerDns`. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSend_MessagePrivateEx(nullptr, nullptr, 0ULL, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Send_OpenTcpConnectionAndSend`

**Kind:** `RetiredStub` | **Ordinal:** `341` | **RVA:** `0x933D0` | **CC:** `stdcall` | **x86 stack:** `12B`

On Build 26340, this entry does not establish a DNS TCP channel and transmit the message. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 12 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Send_OpenTcpConnectionAndSend(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 3, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSend_OpenTcpConnectionAndSend();
```

### `dnsapi!Socket_CacheCleanup`

**Kind:** `Function` | **Ordinal:** `342` | **RVA:** `0x93520` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Socket_CacheCleanup` in the Windows DNS client library (`dnsapi.dll`) implements socket cache cleanup; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint32_t CBNT_WINAPI Socket_CacheCleanup()`

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_CacheCleanup();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_CacheInit`

**Kind:** `RetiredStub` | **Ordinal:** `343` | **RVA:** `0x93670` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not initialize the resolver socket cache. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Socket_CacheInit(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSocket_CacheInit();
```

### `dnsapi!Socket_CleanupWinsock`

**Kind:** `Function` | **Ordinal:** `344` | **RVA:** `0x937C0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Socket_CleanupWinsock` in the Windows DNS client library (`dnsapi.dll`) implements socket cleanup winsock; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint32_t CBNT_WINAPI Socket_CleanupWinsock()`

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_CleanupWinsock();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_ClearMessageSockets`

**Kind:** `Function` | **Ordinal:** `345` | **RVA:** `0x176D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Socket_ClearMessageSockets` in the Windows DNS client library (`dnsapi.dll`) implements socket clear message sockets; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Callers (4 across corpus):** `dnsapi!Send_AndRecvTcp`, `dnsapi!Send_AndRecvTcpComplete`, `dnsapi!Send_AndRecvUdpComplete`, `dnsapi!Socket_CloseMessageSocketsEx`
- **Signature:** `void CBNT_WINAPI Socket_ClearMessageSockets(std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
    std::uint64_t outQwordVal{};
if (auto res = CbNt::Layers::DnsApi::InvokeSocket_ClearMessageSockets(&outQwordVal); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Socket_CloseEx`

**Kind:** `Function` | **Ordinal:** `346` | **RVA:** `0x6F740` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `Socket_CloseEx` in the Windows DNS client library (`dnsapi.dll`) implements socket close extended; invokes `dnsapi!WPP_SF_Pl`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Pl`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!shutdown`, `ws2_32!closesocket`, `dnsapi!DnsShutdownWinsock`, `dnsapi!WPP_SF_`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `dnsapi!DnsCloseDnsSocket`, `dnsapi!DnsCloseTcpSocket`, `dnsapi!Faz_IsIpFamilyRunning`, `dnsapi!Socket_CloseMessageSocketsHelper`, `dnsapi!TcpConnectionConnect`, `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `void CBNT_WINAPI Socket_CloseEx(std::uintptr_t param, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `socketTarget` | `std::uintptr_t` | `in` | `8/4B` | `std::uintptr_t` argument forwarded by `Socket_CloseEx` directly into `shutdown` (slot 0) during Winsock provider or socket processing. |
| 1 | `socketAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` Winsock provider or socket argument consumed by `Socket_CloseEx` when dispatching through `WPP_SF_Pl`. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSAECONNABORTED`, `WSAECONNRESET`, `WSAEINPROGRESS`, `WSAEINVAL`, `WSAENETDOWN`, `WSAENOTCONN`, `WSAENOTSOCK`, `WSANOTINITIALISED`, `WSAEINTR`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DnsApi::InvokeSocket_CloseEx(0ULL, 0ULL); !res.has_value()) { /* handle load error */ }
```

### `dnsapi!Socket_CloseMessageSockets`

**Kind:** `RetiredStub` | **Ordinal:** `347` | **RVA:** `0x93910` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not release sockets held by a DNS message. It can report a diagnostic event without consuming the legacy arguments. There is no defined return value. Neither entry path writes to caller storage.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `void CBNT_WINAPI Socket_CloseMessageSockets(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** There is no defined return value. Neither entry path writes to caller storage.
- **Status and boundary behavior** There is no result register or supported status channel for this operation.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSocket_CloseMessageSockets();
```

### `dnsapi!Socket_Create`

**Kind:** `Function` | **Ordinal:** `348` | **RVA:** `0xA6270` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Socket_Create` in the Windows DNS client library (`dnsapi.dll`) implements socket create; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!Socket_CreateEx`
- **Callers (2 across corpus):** `dnsapi!Faz_IsIpFamilyRunning`, `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `std::uintptr_t CBNT_WINAPI Socket_Create(std::uint32_t af, std::uint32_t type, const wchar_t* targetHandle, std::uint16_t codeUnit, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `af` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying af. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 2 | `targetHandle` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying target handle. |
| 3 | `codeUnit` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying code unit. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_Create(0U, 0U, L"", 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_CreateMulticast`

**Kind:** `RetiredStub` | **Ordinal:** `349` | **RVA:** `0x93A60` | **CC:** `stdcall` | **x86 stack:** `20B`

On Build 26340, this entry does not open a multicast endpoint for the DNS resolver. It can report a diagnostic event without consuming the legacy arguments. Sets the thread's last error to DNS_ERROR_NO_TCPIP (9851) and returns zero.

- **Internal Behavior / Modes:** The Win32 epilogue removes 20 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI Socket_CreateMulticast(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 4 | `unused5` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 5 of 5, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Sets the thread's last error to DNS_ERROR_NO_TCPIP (9851) and returns zero.
- **Status and boundary behavior** Sets the thread's last error to DNS_ERROR_NO_TCPIP (9851) and returns zero.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSocket_CreateMulticast();
```

### `dnsapi!Socket_InitWinsock`

**Kind:** `RetiredStub` | **Ordinal:** `350` | **RVA:** `0x93BC0` | **CC:** `stdcall` | **x86 stack:** `4B`

On Build 26340, this entry does not initialize Winsock for DNS operations. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 4 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI Socket_InitWinsock(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 1, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveSocket_InitWinsock();
```

### `dnsapi!Socket_JoinMulticast`

**Kind:** `Function` | **Ordinal:** `351` | **RVA:** `0xA6410` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Socket_JoinMulticast` in the Windows DNS client library (`dnsapi.dll`) implements socket join multicast; invokes `dnsapi!WPP_SF_Pdqdd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Pdqdd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!htonl`, `ws2_32!setsockopt`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_Pd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `std::uint32_t CBNT_WINAPI Socket_JoinMulticast(std::uintptr_t s, std::uint32_t hostlong, std::uintptr_t contextValue, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `s` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying s. |
| 1 | `hostlong` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hostlong. |
| 2 | `socketState` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` structure address dereferenced by `Socket_JoinMulticast` to read Winsock provider or socket fields. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 4 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `WSAEFAULT`, `WSAEINPROGRESS`, `WSAEINVAL`, `WSAENETRESET`, `WSAENOPROTOOPT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_JoinMulticast(0ULL, 0U, 0ULL, 0, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_RecvFrom`

**Kind:** `Function` | **Ordinal:** `352` | **RVA:** `0x6F940` | **CC:** `stdcall` | **x86 stack:** `40B`

Routine `Socket_RecvFrom` in the Windows DNS client library (`dnsapi.dll`) implements socket recv from; invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!WSAIoctl`, `ucrtbase!memmove`, `dnsapi!WPP_SF_q`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!Mcast_Recv`
- **Signature:** `std::uint32_t CBNT_WINAPI Socket_RecvFrom(std::uintptr_t mem, std::int32_t value, std::uintptr_t contextValue, std::int32_t value2, std::int32_t* outInt, const wchar_t* src, std::int32_t* outInt2, char* dst, std::uintptr_t contextValue2, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `reservedAbiField` | `std::uintptr_t` | `in, opt` | `8/4B` | Reserved `std::uintptr_t` ABI slot not read by `Socket_RecvFrom` in Winsock provider or socket; callers should pass zero for calling-convention compatibility. |
| 3 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 4 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 5 | `src` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying src. |
| 6 | `outInt2` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int2 on output. |
| 7 | `dst` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for dst. |
| 8 | `socketSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` Winsock provider or socket argument consumed by `Socket_RecvFrom` when dispatching through `Dns_IsCallerDns`. |
| 9 | `socketValueOut` | `std::uint32_t*` | `out` | `8/4B` | Writable `std::uint32_t*` destination populated by `Socket_RecvFrom` with Winsock provider or socket output data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSA_IO_PENDING`, `WSAENETDOWN`, `WSAEFAULT`, `WSAEINVAL`, `WSAEINPROGRESS`, `WSAENOTSOCK`, `WSAEOPNOTSUPP`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::int32_t outIntVal{};
std::int32_t outInt2Val{};
char dstBuf[64]{};
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DnsApi::InvokeSocket_RecvFrom(0ULL, 0, 0ULL, 0, &outIntVal, L"", &outInt2Val, dstBuf, 0ULL, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_SetMulticastInterface`

**Kind:** `Function` | **Ordinal:** `353` | **RVA:** `0x13810` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `Socket_SetMulticastInterface` in the Windows DNS client library (`dnsapi.dll`) implements socket set multicast interface; invokes `dnsapi!WPP_SF_Pddd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Pddd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!htonl`, `ws2_32!setsockopt`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_Pd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dnsapi!SendUdpMessagePrivate`, `dnsapi!Socket_CreateMessageSocket`
- **Signature:** `std::uintptr_t CBNT_WINAPI Socket_SetMulticastInterface(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t hostlong)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `s` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying s. |
| 1 | `socketAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` Winsock provider or socket argument consumed by `Socket_SetMulticastInterface` when dispatching through `WPP_SF_Pddd`. |
| 2 | `socketControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` Winsock provider or socket argument consumed by `Socket_SetMulticastInterface` when dispatching through `WPP_SF_Pddd`. |
| 3 | `hostlong` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying hostlong. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `WSAEFAULT`, `WSAEINPROGRESS`, `WSAEINVAL`, `WSAENETRESET`, `WSAENOPROTOOPT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_SetMulticastInterface(0ULL, 0ULL, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_SetMulticastLoopBack`

**Kind:** `Function` | **Ordinal:** `354` | **RVA:** `0xA6690` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `Socket_SetMulticastLoopBack` in the Windows DNS client library (`dnsapi.dll`) implements socket set multicast loop back; invokes `dnsapi!WPP_SF_Pdd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Pdd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!WSAIoctl`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_Pd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `std::uintptr_t CBNT_WINAPI Socket_SetMulticastLoopBack(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `s` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying s. |
| 1 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for Winsock provider or socket routine `Socket_SetMulticastLoopBack`. |
| 2 | `__int64Primary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64Primary`) recovered from cross-module export declaration for Winsock provider or socket routine `Socket_SetMulticastLoopBack`. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSA_IO_PENDING`, `WSAENETDOWN`, `WSAEFAULT`, `WSAEINVAL`, `WSAEINPROGRESS`, `WSAENOTSOCK`, `WSAEOPNOTSUPP`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_SetMulticastLoopBack(0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_SetTtl`

**Kind:** `Function` | **Ordinal:** `355` | **RVA:** `0x6FC90` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Socket_SetTtl` in the Windows DNS client library (`dnsapi.dll`) implements socket set ttl; invokes `dnsapi!WPP_SF_Pdddd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_Pdddd`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!setsockopt`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_Pd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dnsapi!SendUdpMessagePrivate`, `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `std::uint32_t CBNT_WINAPI Socket_SetTtl(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `s` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying s. |
| 1 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64`) recovered from cross-module export declaration for Winsock provider or socket routine `Socket_SetTtl`. |
| 2 | `__int64Primary` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument (`__int64Primary`) recovered from cross-module export declaration for Winsock provider or socket routine `Socket_SetTtl`. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 4 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `WSAEFAULT`, `WSAEINPROGRESS`, `WSAEINVAL`, `WSAENETRESET`, `WSAENOPROTOOPT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_SetTtl(0ULL, 0ULL, 0ULL, 0, 0);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Socket_TcpListen`

**Kind:** `Function` | **Ordinal:** `356` | **RVA:** `0xA68A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `Socket_TcpListen` in the Windows DNS client library (`dnsapi.dll`) implements socket TCP listen; invokes `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!WPP_SF_q`, `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `ws2_32!listen`, `ws2_32!WSAGetLastError`, `dnsapi!WPP_SF_Pd`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dnsrslvr!Mcast_CreateIoContext`
- **Signature:** `std::uintptr_t CBNT_WINAPI Socket_TcpListen(std::uintptr_t mem)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mem` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying mem. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `WSAEADDRINUSE`, `WSAEINPROGRESS`, `WSAEINVAL`, `WSAEISCONN`, `WSAEMFILE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeSocket_TcpListen(0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!ThreadPool_QueueWork`

**Kind:** `RetiredStub` | **Ordinal:** `357` | **RVA:** `0x93D10` | **CC:** `stdcall` | **x86 stack:** `8B`

On Build 26340, this entry does not schedule DNS work on a thread pool. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 8 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI ThreadPool_QueueWork(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 2, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveThreadPool_QueueWork();
```

### `dnsapi!Trace_Reset`

**Kind:** `Function` | **Ordinal:** `358` | **RVA:** `0x93E60` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Trace_Reset` in the Windows DNS client library (`dnsapi.dll`) traces reset; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uint32_t CBNT_WINAPI Trace_Reset()`

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeTrace_Reset();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Update_ReplaceAddressRecordsW`

**Kind:** `Function` | **Ordinal:** `359` | **RVA:** `0xA7C80` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `Update_ReplaceAddressRecordsW` in the Windows DNS client library (`dnsapi.dll`) updates replace address records (UTF-16 wide-character variant); invokes `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dnsapi!Dns_IsCallerDns`, `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`, `dnsapi!up_ReplaceAddressRecordsPrivate`
- **Callers (1 across corpus):** `dnsrslvr!areg_ModifyAdapterRegistration`
- **Signature:** `std::uint32_t CBNT_WINAPI Update_ReplaceAddressRecordsW(std::uint64_t* pRecordSet, std::int32_t value, std::uintptr_t contextValue, std::uint32_t* pExtra, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRecordSet` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing record set storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `dnsControl` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `Update_ReplaceAddressRecordsW` directly into `up_ReplaceAddressRecordsPrivate` (slot 2) during DNS client processing. |
| 3 | `pExtra` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing extra storage. |
| 4 | `dnsContext` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `Update_ReplaceAddressRecordsW` directly into `up_ReplaceAddressRecordsPrivate` (slot 4) during DNS client processing. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint64_t pRecordSetVal{};
std::uint32_t pExtraVal{};
const auto res = CbNt::Layers::DnsApi::InvokeUpdate_ReplaceAddressRecordsW(&pRecordSetVal, 0, 0ULL, &pExtraVal, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Util_IsIp6Running`

**Kind:** `Function` | **Ordinal:** `360` | **RVA:** `0x93FB0` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Util_IsIp6Running` in the Windows DNS client library (`dnsapi.dll`) implements util is IP 6 running; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Util_IsIp6Running()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeUtil_IsIp6Running();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!Util_IsRunningOnXboxOne`

**Kind:** `Function` | **Ordinal:** `361` | **RVA:** `0x94100` | **CC:** `stdcall` | **x86 stack:** `0B`

Routine `Util_IsRunningOnXboxOne` in the Windows DNS client library (`dnsapi.dll`) implements util is running on xbox one; invokes `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::uintptr_t CBNT_WINAPI Util_IsRunningOnXboxOne()`

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::DnsApi::InvokeUtil_IsRunningOnXboxOne();
if (res.has_value()) { /* consume *res */ }
```

### `dnsapi!WriteDnsNrptRulesToRegistry`

**Kind:** `RetiredStub` | **Ordinal:** `362` | **RVA:** `0x94250` | **CC:** `stdcall` | **x86 stack:** `16B`

On Build 26340, this entry does not persist DNS name-resolution policy rules in the registry. It can report a diagnostic event without consuming the legacy arguments. Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.

- **Internal Behavior / Modes:** The Win32 epilogue removes 16 bytes from the argument stack.; The x64 and Win32 entry paths were compared with the same image inventory..
- **Direct Callees:** `ucrtbase!memset`, `dnsapi!Dns_GetCallerBinary`, `dnsapi!_tlgCreate1Sz_wchar_t`, `dnsapi!_tlgWriteAgg`
- **Signature:** `std::int32_t CBNT_WINAPI WriteDnsNrptRulesToRegistry(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 1 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 2 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 3 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Legacy argument 4 of 4, passed in the caller's argument stack on Win32. The inspected implementation ignores this position. No historical input type is inferred. |

- **Returns:** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
- **Status and boundary behavior** Returns ERROR_CALL_NOT_IMPLEMENTED (120) in the result register.
```cpp
const auto entry = CbNt::Layers::DnsApi::ResolveWriteDnsNrptRulesToRegistry();
```
