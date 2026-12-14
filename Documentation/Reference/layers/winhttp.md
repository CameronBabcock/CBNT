# CBNT Tier 3 `winhttp.dll` Reference (`WinHttpExports.h` — `92` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `winhttp.dll` (`CbNt::Layers::WinHttp`).

**Total Documented Entries:** `92` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `winhttp!DllCanUnloadNow`

**Kind:** `Function` | **Ordinal:** `1` | **RVA:** `0x95410` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-dllcanunloadnow)

Determines whether the DLL that implements this function is in use. If not, the caller can unload the DLL from memory. OLE does not provide this function. DLLs that support the OLE Component Object Model (COM) should implement and export DllCanUnloadNow .

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Signature:** `std::int32_t CBNT_WINAPI DllCanUnloadNow()`

- **Returns:** If the function succeeds, the return value is S_OK. Otherwise, it is S_FALSE.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeDllCanUnloadNow();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!DllGetClassObject`

**Kind:** `Function` | **Ordinal:** `2` | **RVA:** `0xA1BC0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-dllgetclassobject)

Retrieves the class object from a DLL object handler or object application. OLE does not provide this function. DLLs that support the OLE Component Object Model (COM) must implement DllGetClassObject in OLE object handlers or DLL applications.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::int32_t CBNT_WINAPI DllGetClassObject(const GUID* rclsid, const GUID* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID that will associate the correct data and code. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface that the caller is to use to communicate with the class object. Usually, this is IID_IClassFactory (defined in the OLE headers as the interface identifier for IClassFactory ). |
| 2 | `ppv` | `void**` | `out` | `8/4B` | The address of a pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer. If an error occurs, the interface pointer is NULL . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CLASS_E_CLASSNOTAVAILABLE`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeDllGetClassObject(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!Private1`

**Kind:** `Function` | **Ordinal:** `3` | **RVA:** `0xAECD0` | **CC:** `stdcall` | **x86 stack:** `20B`

Evaluates a host, URL scheme and port against a WinHTTP proxy configuration. A successful result distinguishes hosts on the bypass list from hosts routed through the proxy. This internal entry is also known as WinHttpIsHostInProxyBypassList.

- **Internal Behavior / Modes:** A matching host writes TRUE. A valid host outside the list writes FALSE.
- **Direct Callees:** `ucrtbase!memset`, `winhttp!GetProxyOptions`, `winhttp!WINHTTP_TO_PROXY_SCHEME`, `winhttp!ProxyResolveUrlCreate::WithComponents`, `winhttp!CreateProxyManagerResolverInstance`, `winhttp!WxGetProxyForUrl`, `winhttp!FreeProxyOptions`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!FreeProxyResolveUrl`
- **Signature:** `DWORD CBNT_WINAPI Private1(const WINHTTP_PROXY_INFO* proxyInfo, PCWSTR hostName, INTERNET_SCHEME scheme, INTERNET_PORT port, BOOL* inBypassList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `proxyInfo` | `const WINHTTP_PROXY_INFO*` | `in` | `8/4B` | Proxy access type, server name and bypass rules. The caller retains the strings. |
| 1 | `hostName` | `PCWSTR` | `in` | `8/4B` | Null-terminated host name without the URL scheme. |
| 2 | `scheme` | `INTERNET_SCHEME` | `in` | `4/4B` | URL scheme for the comparison, such as INTERNET_SCHEME_HTTP or INTERNET_SCHEME_HTTPS. |
| 3 | `port` | `INTERNET_PORT` | `in` | `2/2B` | Destination port used when checking the rule. |
| 4 | `inBypassList` | `BOOL*` | `out` | `8/4B` | Receives TRUE for a bypass rule match or FALSE for an unmatched host. Inspect it only after ERROR_SUCCESS. |

- **Returns:** ERROR_SUCCESS means the decision was written. The return code is independent of the Boolean decision. A missing configuration, host or result pointer returns ERROR_INVALID_PARAMETER.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
wchar_t proxy[] = L"proxy.example.invalid:8080";
wchar_t host[] = L"direct.example.invalid";
WINHTTP_PROXY_INFO cfg{WINHTTP_ACCESS_TYPE_NAMED_PROXY, proxy, host};
BOOL bypass = FALSE;
const auto result = CbNt::Layers::WinHttp::InvokePrivate1(&cfg, host, INTERNET_SCHEME_HTTP, 80, &bypass);
```

### `winhttp!SvchostPushServiceGlobals`

**Kind:** `Function` | **Ordinal:** `4` | **RVA:** `0xA6400` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `SvchostPushServiceGlobals` in the WinHTTP client networking library (`winhttp.dll`) implements svchost push service globals, taking 1 argument(s) including `context`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `void CBNT_WINAPI SvchostPushServiceGlobals(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeSvchostPushServiceGlobals(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpAddRequestHeaders`

**Kind:** `Function` | **Ordinal:** `5` | **RVA:** `0xB380` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpaddrequestheaders)

The WinHttpAddRequestHeaders function adds one or more HTTP request headers to the HTTP request handle.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwModifiers & 0xEFF0000`; Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WxStringCchLengthDWordW`, `ucrtbase!_o__resetstkoflw`, `kernelbase!WideCharToMultiByte`, `winhttp!HttpAddRequestHeadersA`, `ntdll!RtlFreeHeap`, `winhttp!WxEtwEndActivity`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlAllocateHeap`, `winhttp!WPP_SF_q_COUNTEDSTRINGW_dD`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (147 across corpus):** `aadauthhelper!WinHttpTransport::AddRequestHeaders`, `aadcloudap!WinHttpTransport::AddRequestHeaders`, `apmon!PrintCore::HttpRestChannel::_AddAdditionalHeaders`, `apmon!PrintCore::HttpRestChannel::_HttpConnect`, `apmon!PrintCore::HttpRestChannel::_SetChunkedTransferEncod`, `appraiser!Windows::Compat::Appraiser::Utilities::SendRequest`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpAddRequestHeaders(void* hRequest, const wchar_t* pwszHeaders, std::uint32_t dwHeadersLength, std::uint32_t dwModifiers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | A HINTERNET handle returned by a call to the WinHttpOpenRequest function. |
| 1 | `pwszHeaders` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string variable that contains the headers to append to the request. Each header except the last must be terminated by a carriage return/line feed (CR/LF). |
| 2 | `dwHeadersLength` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the length, in characters, of pwszHeaders . If this parameter is -1L, the function assumes that pwszHeaders is zero-terminated (ASCIIZ), and the length is computed. |
| 3 | `dwModifiers` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the flags used to modify the semantics of this function. Can be one or more of the following flags. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `EINVAL`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpAddRequestHeaders(nullptr, L"", 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpAddRequestHeadersEx`

**Kind:** `Function` | **Ordinal:** `6` | **RVA:** `0xAF090` | **CC:** `stdcall` | **x86 stack:** `32B`

Routine `WinHttpAddRequestHeadersEx` in the WinHTTP client networking library (`winhttp.dll`) adds request headers extended; invokes `ucrtbase!memset`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qDII`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ucrtbase!memset`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qDII`, `winhttp!WxAlloc<char,WxHeapAllocator>`, `winhttp!GetUnicodeHeaderByteCounts`, `kernelbase!GetLastError`, `winhttp!WxStringCchLengthDWordA`, `kernelbase!WideCharToMultiByte`, `ucrtbase!memmove`, `winhttp!HttpAddRequestHeadersA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpAddRequestHeadersEx(void* hRequest, std::uint32_t dwModifiers, std::uint64_t ullFlags, std::uint64_t ullExtra, std::uint32_t cHeaders, void* pHeaders)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing request storage. |
| 1 | `dwModifiers` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying modifiers. |
| 2 | `ullFlags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 3 | `ullExtra` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying extra. |
| 4 | `cHeaders` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c headers. |
| 5 | `pHeaders` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing headers storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_UNEXPECTED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpAddRequestHeadersEx(nullptr, 0U, 0ULL, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpAutoProxySvcMain`

**Kind:** `Function` | **Ordinal:** `7` | **RVA:** `0xA6410` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpAutoProxySvcMain` in the WinHTTP client networking library (`winhttp.dll`) implements auto proxy svc main; invokes `winhttp!WPP_SF_`, `kernelbase!WerSetFlags`, `sechost!RegisterServiceCtrlHandlerExW`; reaches syscall(s) `NtContinue`, `NtContinueEx`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Checks flag/bitmask branch(es): `kSimd_WinHttpAutoProxySvcMain_CCD0 & 0x10`.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `winhttp!WPP_SF_`, `kernelbase!WerSetFlags`, `sechost!RegisterServiceCtrlHandlerExW`, `kernelbase!GetLastError`, `sechost!GetServiceDirectory`, `winhttp!WPP_SF_d`, `winhttp!WxCreateDirectory`, `winhttp!WPP_SF_Sd`, `kernelbase!CreateEventA`, `winhttp!WinHttpInitializeEtw`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `void CBNT_WINAPI WinHttpAutoProxySvcMain(std::uint32_t argCount, wchar_t** argValues)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `argCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of arg count. |
| 1 | `argValues` | `wchar_t**` | `out` | `8/4B` | Address of a pointer variable (`wchar_t**`) that receives the returned arg values. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_SERVICE_NOT_IN_EXE`, `ERROR_ALREADY_EXISTS`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_MORE_DATA`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
    wchar_t* argValuesOut = nullptr;
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpAutoProxySvcMain(0U, &argValuesOut); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpCheckPlatform`

**Kind:** `Function` | **Ordinal:** `8` | **RVA:** `0x95410` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpcheckplatform)

The WinHttpCheckPlatform function determines whether the current platform is supported by this version of Microsoft Windows HTTP Services (WinHTTP).

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpCheckPlatform()`

- **Returns:** The return value is TRUE if the platform is supported by Microsoft Windows HTTP Services (WinHTTP), or FALSE otherwise.
- **Status and boundary behavior** None observed in Build 26340 binary control flow (direct scalar/pointer return).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCheckPlatform();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpCloseHandle`

**Kind:** `Function` | **Ordinal:** `9` | **RVA:** `0x2A190` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpclosehandle)

The WinHttpCloseHandle function closes a single HINTERNET handle (see HINTERNET Handles in WinHTTP).

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `winhttp!HANDLE_OBJECT::IsValid`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `winhttp!_InternetCloseHandle`, `ntdll!RtlSetLastWin32Error`, `winhttp!WxEtwGetActivityId`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_q`, `winhttp!WPP_SF_qq`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (509 across corpus):** `aadauthhelper!WinHttpTransport::~WinHttpTransport`, `aadauthhelper!WinHttpHandle::Close`, `aadcloudap!WinHttpTransport::~WinHttpTransport`, `aadcloudap!HttpWebSession::Close`, `aadcloudap!WinHttpHandle::Close`, `apmon!HttpHelper::HInternetRAII::Destroy`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpCloseHandle(void* hInternet)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | A valid HINTERNET handle (see HINTERNET Handles in WinHTTP) to be closed. |

- **Returns:** TRUE if the handle is successfully closed, otherwise FALSE. To get extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_SHUTDOWN`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCloseHandle(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpConnect`

**Kind:** `Function` | **Ordinal:** `10` | **RVA:** `0x159C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpconnect)

The WinHttpConnect function specifies the initial target server of an HTTP request and returns an HINTERNET connection handle to an HTTP session for that initial target.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!IsHostLiteralOrLocalHostW`, `kernelbase!IdnToAscii`, `kernelbase!GetLastError`, `winhttp!WPP_SF_d`, `winhttp!WinHttpConnectInternal`, `ntdll!EtwEventActivityIdControl`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_q`
- **Syscall Reach:** `NtGetNlsSectionPtr`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (160 across corpus):** `aadauthhelper!WinHttpTransport::Connect`, `aadauthhelper!WinHttpConnection::Initialize`, `aadcloudap!WinHttpTransport::Connect`, `aadcloudap!WinHttpConnection::Initialize`, `apmon!HttpHelper::GetResourceFromURL`, `apmon!PrintCore::HttpRestChannel::_HttpConnect`
- **Signature:** `void* CBNT_WINAPI WinHttpConnect(void* hSession, const wchar_t* pswzServerName, std::uint16_t nServerPort, std::uint32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Valid HINTERNET WinHTTP session handle returned by a previous call to WinHttpOpen . |
| 1 | `pswzServerName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null -terminated string that contains the host name of an HTTP server. |
| 2 | `nServerPort` | `std::uint16_t` | `in` | `2/2B` | Unsigned integer that specifies the TCP/IP port on the server to which a connection is made. This parameter can be any valid TCP/IP port number, or one of the following values. |
| 3 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |

- **Returns:** Returns a valid connection handle to the HTTP session if the connection is successful, or NULL otherwise. To retrieve extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_WINHTTP_SHUTDOWN`, `ERROR_NOT_ENOUGH_MEMORY`, `E_INVALIDARG`, `S_OK`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_NAME`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_NO_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_IDN_NORMALIZATION`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_UNICODE_TRANSLATION`, `STATUS_BUFFER_OVERFLOW`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnect(nullptr, L"", 0U, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionDeletePolicyEntries`

**Kind:** `Function` | **Ordinal:** `11` | **RVA:** `0xA3080` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpConnectionDeletePolicyEntries` in the WinHTTP client networking library (`winhttp.dll`) implements connection delete policy entries; invokes `winhttp!WPP_SF_qD`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!ConnectionDeletePolicyEntriesInternal`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qD`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!ConnectionDeletePolicyEntriesInternal`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!GetAutoproxyBinding`, `winhttp!CheckAutoProxyServiceIsRunning`, `winhttp!ClientConnectionDeletePolicyEntries`, `winhttp!HandleRpcException`, `winhttp!HANDLE_OBJECT::Dereference`
- **Callers (1 across corpus):** `wcmsvc!sub_1800D15A4`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionDeletePolicyEntries(void* hSession, std::uint32_t policyEntryTag)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `policyEntryTag` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying policy entry tag. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionDeletePolicyEntries(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionDeletePolicyEntriesByAppSid`

**Kind:** `Function` | **Ordinal:** `12` | **RVA:** `0xA3360` | **CC:** `stdcall` | **Min Build:** `26340`

Routine `WinHttpConnectionDeletePolicyEntriesByAppSid` in the WinHTTP client networking library (`winhttp.dll`) implements connection delete policy entries by app SID; invokes `winhttp!WPP_SF_q_sid_`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WxIsSidBufferParamsValid`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_q_sid_`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WxIsSidBufferParamsValid`, `winhttp!ConnectionDeletePolicyEntriesInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `processmodel!SandboxConnectionManager::RemoveProxyPolicies`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionDeletePolicyEntriesByAppSid(void* hSession, std::uint32_t cbAppSid, std::uint8_t* pbAppSid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `cbAppSid` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of app sid. |
| 2 | `pbAppSid` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb app sid storage. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionDeletePolicyEntriesByAppSid(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionDeleteProxyInfo`

**Kind:** `Function` | **Ordinal:** `13` | **RVA:** `0xA4990` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpConnectionDeleteProxyInfo` in the WinHTTP client networking library (`winhttp.dll`) implements connection delete proxy info; invokes `winhttp!WinHttpConnectionDeleteProxyInfoInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!WinHttpConnectionDeleteProxyInfoInternal`, `winhttp!WxReportSwallowedFatalException`
- **Callers (7 across corpus):** `cspproxy!sub_1800040E8`, `networkmobilesettings!SystemSettings::DataModel::CEthernetProxyConfig::_Cl`, `processmodel!SandboxConnectionManager::RemoveProxyPolicies`, `wcmsvc!sub_1800CAF60`, `wificonfigsp!CWiFiCspNode::DeleteValue`, `wificonfigsp!CWiFiCspNode::SetValue`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionDeleteProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionDeleteProxyInfo(L"", 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionFreeNameList`

**Kind:** `Function` | **Ordinal:** `14` | **RVA:** `0xA49E0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpConnectionFreeNameList` in the WinHTTP client networking library (`winhttp.dll`) implements connection free name list; invokes `dnsapi!DnsConnectionFreeNameList`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!DnsConnectionFreeNameList`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `cspproxy!sub_1800043E0`
- **Signature:** `void CBNT_WINAPI WinHttpConnectionFreeNameList(void* pNameList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNameList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing name list storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionFreeNameList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpConnectionFreeProxyInfo`

**Kind:** `Function` | **Ordinal:** `15` | **RVA:** `0xA4A20` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpConnectionFreeProxyInfo` in the WinHTTP client networking library (`winhttp.dll`) implements connection free proxy info; invokes `dnsapi!DnsConnectionFreeProxyInfo`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!DnsConnectionFreeProxyInfo`, `winhttp!WxReportSwallowedFatalException`
- **Callers (12 across corpus):** `mbaeapi!CWwanTranslator::GetProxy`, `mbaeapi!wil::details::ScopeExitFn<`CWwanTranslator::GetProxy`, `ncsi!NCSI_INTERFACE_ATTRIBUTES::DetectConnectionProxy`, `networkmobilesettings!SystemSettings::DataModel::CEthernetProxyConfig::_Lo`, `networkmobilesettings!SystemSettings::DataModel::CWiFiProfileProxyConfig::`
- **Signature:** `void CBNT_WINAPI WinHttpConnectionFreeProxyInfo(void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionFreeProxyInfo(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpConnectionFreeProxyList`

**Kind:** `Function` | **Ordinal:** `16` | **RVA:** `0xA4A60` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpConnectionFreeProxyList` in the WinHTTP client networking library (`winhttp.dll`) implements connection free proxy list; invokes `dnsapi!DnsConnectionFreeProxyList`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!DnsConnectionFreeProxyList`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `cspproxy!sub_1800043E0`
- **Signature:** `void CBNT_WINAPI WinHttpConnectionFreeProxyList(void* pProxyList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy list storage. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionFreeProxyList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpConnectionGetNameList`

**Kind:** `Function` | **Ordinal:** `17` | **RVA:** `0xA4AA0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpConnectionGetNameList` in the WinHTTP client networking library (`winhttp.dll`) implements connection get name list; invokes `dnsapi!DnsConnectionGetNameList`, `winhttp!WxReportSwallowedFatalException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!DnsConnectionGetNameList`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `cspproxy!sub_1800043E0`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionGetNameList(void* pNameList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNameList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing name list storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionGetNameList(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionGetProxyInfo`

**Kind:** `Function` | **Ordinal:** `18` | **RVA:** `0x92240` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `WinHttpConnectionGetProxyInfo` in the WinHTTP client networking library (`winhttp.dll`) implements connection get proxy info; invokes `dnsapi!DnsConnectionGetProxyInfo`, `winhttp!WxReportSwallowedFatalException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `dnsapi!DnsConnectionGetProxyInfo`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (11 across corpus):** `mbaeapi!CWwanTranslator::GetProxy`, `ncsi!NCSI_INTERFACE_ATTRIBUTES::DetectConnectionProxy`, `networkmobilesettings!SystemSettings::DataModel::CEthernetProxyConfig::_Lo`, `networkmobilesettings!SystemSettings::DataModel::CWiFiProfileProxyConfig::`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionGetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 2 | `pProxyInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionGetProxyInfo(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionGetProxyList`

**Kind:** `Function` | **Ordinal:** `19` | **RVA:** `0xA4B00` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpConnectionGetProxyList` in the WinHTTP client networking library (`winhttp.dll`) implements connection get proxy list; invokes `dnsapi!DnsConnectionGetProxyList`, `winhttp!WxReportSwallowedFatalException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dnsapi!DnsConnectionGetProxyList`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `cspproxy!sub_1800043E0`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionGetProxyList(const wchar_t* pwszConnectionName, void* pProxyList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `pProxyList` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy list storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SUCCESS`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionGetProxyList(L"", nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionOnlyConvert`

**Kind:** `Function` | **Ordinal:** `20` | **RVA:** `0xAAA50` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpConnectionOnlyConvert` in the WinHTTP client networking library (`winhttp.dll`) implements connection only convert; invokes `winhttp!WinHttpConnectionOnlyConvertInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!WinHttpConnectionOnlyConvertInternal`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `dnsapi!DotHandleCompleteUpgradeCallback`
- **Signature:** `void* CBNT_WINAPI WinHttpConnectionOnlyConvert(void* objectContext, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `__int64` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `WinHttpConnectionOnlyConvert` directly into `WinHttpConnectionOnlyConvertInternal` (slot 1) during WinHTTP session or request processing. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionOnlyConvert(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionOnlyReceive`

**Kind:** `Function` | **Ordinal:** `21` | **RVA:** `0x8CDB0` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `WinHttpConnectionOnlyReceive` in the WinHTTP client networking library (`winhttp.dll`) implements connection only receive; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpConnectionOnlyReceiveInternal`, `winhttp!WxEtwEndActivity`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpConnectionOnlyReceiveInternal`, `winhttp!WxEtwEndActivity`, `winhttp!WPP_SF_qdi`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `dnsapi!DotConnectionPostReceiveImpl`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionOnlyReceive(void* connection, void* buffer, std::uint32_t bufferBytes, std::uint32_t* bytesRead, std::uint64_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `connection` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection storage. |
| 1 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 2 | `bufferBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer bytes. |
| 3 | `bytesRead` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving bytes read on output. |
| 4 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t bytesReadVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionOnlyReceive(nullptr, nullptr, 0U, &bytesReadVal, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionOnlySend`

**Kind:** `Function` | **Ordinal:** `22` | **RVA:** `0x91350` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `WinHttpConnectionOnlySend` in the WinHTTP client networking library (`winhttp.dll`) implements connection only send; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qdi`, `winhttp!WinHttpConnectionOnlySendInternal`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qdi`, `winhttp!WinHttpConnectionOnlySendInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `dnsapi!DotConnectionSendQueryImpl`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionOnlySend(void* connection, const void* buffer, std::uint32_t bufferBytes, std::uint64_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `connection` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection storage. |
| 1 | `buffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buffer input data. |
| 2 | `bufferBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer bytes. |
| 3 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionOnlySend(nullptr, nullptr, 0U, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionSetPolicyEntries`

**Kind:** `Function` | **Ordinal:** `23` | **RVA:** `0x96E90` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `WinHttpConnectionSetPolicyEntries` in the WinHTTP client networking library (`winhttp.dll`) implements connection set policy entries; invokes `winhttp!WPP_SF_qDq`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`; reports status codes such as `E_INVALIDARG`, `S_OK`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qDq`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`, `winhttp!WxIsSidBufferParamsValid`, `winhttp!ConnectionSetPolicyEntriesInternal`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!GetAutoproxyBinding`, `winhttp!CheckAutoProxyServiceIsRunning`, `winhttp!ClientConnectionSetPolicyEntries`
- **Callers (2 across corpus):** `processmodel!ApplyProxyConfiguration`, `wcmsvc!sub_1800D15A4`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionSetPolicyEntries(void* hSession, std::uint32_t policyEntryTag, void* pPolicyEntryList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `policyEntryTag` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying policy entry tag. |
| 2 | `pPolicyEntryList` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing policy entry list storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionSetPolicyEntries(nullptr, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionSetProxyInfo`

**Kind:** `Function` | **Ordinal:** `24` | **RVA:** `0xA4B60` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `WinHttpConnectionSetProxyInfo` in the WinHTTP client networking library (`winhttp.dll`) implements connection set proxy info; invokes `winhttp!WinHttpConnectionSetProxyInfoInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `winhttp!WinHttpConnectionSetProxyInfoInternal`, `winhttp!WxReportSwallowedFatalException`
- **Callers (5 across corpus):** `cspproxy!sub_1800040E8`, `networkmobilesettings!SystemSettings::DataModel::CEthernetProxyConfig::_Ap`, `processmodel!ApplyProxyConfiguration`, `wcmsvc!sub_1800CAF90`, `wificonfigsp!CWiFiCspNode::SetValue`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionSetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pwsz connection name. |
| 1 | `type` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type. |
| 2 | `pProxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionSetProxyInfo(L"", 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpConnectionUpdateIfIndexTable`

**Kind:** `Function` | **Ordinal:** `25` | **RVA:** `0x88900` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpConnectionUpdateIfIndexTable` in the WinHTTP client networking library (`winhttp.dll`) implements connection update if index table; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`; reports status codes such as `S_OK`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!CheckAutoProxyServiceIsRunning`, `rpcrt4!NdrClientCall3`, `winhttp!HandleRpcException`, `winhttp!WxEtwEndActivity`, `winhttp!WPP_SF_qq`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WPP_SF_d`
- **Callers (1 across corpus):** `wcmsvc!sub_18001DD84`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpConnectionUpdateIfIndexTable(void* hSession, void* pConnectionIfIndexEntries)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `pConnectionIfIndexEntries` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection if index entries storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `S_OK`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpConnectionUpdateIfIndexTable(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCrackUrl`

**Kind:** `Function` | **Ordinal:** `26` | **RVA:** `0x12D10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpcrackurl)

The WinHttpCrackUrl function separates a URL into its component parts such as host name and path.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x6FFFBFFF`, `dwFlags & 0x90000000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!ScanSchemes`, `winhttp!GetUrlAddressW`, `winhttp!winHttpCrackUrlCopyResultToBuffer`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_d`, `winhttp!EtwEx_tidActivityInfo`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (200 across corpus):** `aadauthhelper!Url::Parse`, `aadauthhelper!ParseUrl`, `aadcloudap!Url::Parse`, `aadcloudap!ParseUrl`, `aadwamextension!Url::Parse`, `activesyncprovider!sub_18009AB78`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpCrackUrl(const wchar_t* pwszUrl, std::uint32_t dwUrlLength, std::uint32_t dwFlags, void* urlComponents)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszUrl` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that contains the canonical URL to separate. WinHttpCrackUrl does not check this URL for validity or correct format before attempting to crack it. |
| 1 | `dwUrlLength` | `std::uint32_t` | `in` | `4/4B` | The length of the pwszUrl string, in characters. If dwUrlLength is set to zero, WinHttpCrackUrl assumes that the pwszUrl string is null terminated and determines the length of the pwszUrl string based on that assumption. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The flags that control the operation. This parameter can be a combination of one or more of the following flags (values can be bitwise OR'd together). Or, the parameter can be 0, which performs no special operations. |
| 3 | `urlComponents` | `void*` | `inout` | `8/4B` | Pointer to a URL_COMPONENTS structure that receives the URL components. |

- **Returns:** Returns TRUE if the function succeeds, or FALSE otherwise. To get extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `E_INVALIDARG`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCrackUrl(L"", 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpCreateProxyList`

**Kind:** `Function` | **Ordinal:** `27` | **RVA:** `0x84AD0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `WinHttpCreateProxyList` in the WinHTTP client networking library (`winhttp.dll`) creates proxy list; invokes `winhttp!WPP_SF_d`, `winhttp!WxProxyList::CreateInstance`, `winhttp!WPP_SF_IIq`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_d`, `winhttp!WxProxyList::CreateInstance`, `winhttp!WPP_SF_IIq`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `wininet!GlobalDataInitialize`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpCreateProxyList(std::uint64_t flags, std::uint64_t context, void** proxyList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `context` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying context. |
| 2 | `proxyList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned proxy list. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* proxyListOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateProxyList(0ULL, 0ULL, &proxyListOut);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCreateProxyManager`

**Kind:** `Function` | **Ordinal:** `28` | **RVA:** `0x88700` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `WinHttpCreateProxyManager` in the WinHTTP client networking library (`winhttp.dll`) creates proxy manager; invokes `winhttp!CreateProxyManagerResolverInstance`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_DqD`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!CreateProxyManagerResolverInstance`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_DqD`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxReportSwallowedFatalException`
- **Callers (2 across corpus):** `wininet!INTERNET_HANDLE_OBJECT::SetProxyInfo`, `wininet!GlobalDataInitialize`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpCreateProxyManager(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `httpSubject` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `WinHttpCreateProxyManager` directly into `WPP_SF_DqD` (slot 0) during WinHTTP session or request processing. |
| 1 | `httpAttribute` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `WinHttpCreateProxyManager` directly into `WPP_SF_DqD` (slot 1) during WinHTTP session or request processing. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateProxyManager(0ULL, 0ULL, nullptr, &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCreateProxyResolver`

**Kind:** `Function` | **Ordinal:** `29` | **RVA:** `0x4C8F0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpcreateproxyresolver)

The WinHttpCreateProxyResolver function creates a handle for use by WinHttpGetProxyForUrlEx .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `IsValid & 0x1FFF0000`, `IsValid & 0x10000000`, `IsValid & 0xEFFFFFFF`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `winhttp!RMakeProxyObjectHandle`, `winhttp!HANDLE_OBJECT::Dereference`, `ntdll!EtwEventActivityIdControl`, `winhttp!WPP_SF_qq`, `winhttp!WPP_SF_qqD`, `winhttp!WPP_SF_d`, `winhttp!WX_WIN32_FROM_HR`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (8 across corpus):** `aadauthhelper!WinHttpProxyResolver::Initialize`, `aadcloudap!WinHttpProxyResolver::Initialize`, `doclient!GetProxiesForUrl`, `domiprov!GetProxiesForUrl`, `dsreg!WinHttpProxyResolver::Initialize`, `mpssvc!FwMoneisDiagOperationGetEnterpriseId`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpCreateProxyResolver(void* hSession, void* phResolver)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Valid HINTERNET WinHTTP session handle returned by a previous call to WinHttpOpen . The session handle must be opened using WINHTTP_FLAG_ASYNC . |
| 1 | `phResolver` | `void*` | `out` | `8/4B` | A pointer to a new handle for use by WinHttpGetProxyForUrlEx . When finished or cancelling an outstanding operation, close this handle with WinHttpCloseHandle . |

- **Returns:** A status code indicating the result of the operation.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `E_HANDLE`, `E_INVALIDARG`, `ERROR_MR_MID_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateProxyResolver(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCreateProxyResult`

**Kind:** `Function` | **Ordinal:** `30` | **RVA:** `0x6FE00` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `WinHttpCreateProxyResult` in the WinHTTP client networking library (`winhttp.dll`) creates proxy result; invokes `winhttp!WPP_SF_d`, `winhttp!CreateStaticProxyResultInstance`, `winhttp!WPP_SF_DDSdl`; reports status codes such as `E_INVALIDARG`, `S_OK`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_d`, `winhttp!CreateStaticProxyResultInstance`, `winhttp!WPP_SF_DDSdl`, `winhttp!CreateStaticDirectResultInstance`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `wininet!HTTP_REQUEST_HANDLE_OBJECT::HttpSendRequest_Start`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpCreateProxyResult(std::uint32_t useProxy, std::uint32_t scheme, std::uint32_t proxyPort, const wchar_t* proxyHost, std::int32_t isDirect, void** outProxyResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `useProxy` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying use proxy. |
| 1 | `scheme` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying scheme. |
| 2 | `proxyPort` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proxy port. |
| 3 | `proxyHost` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying proxy host. |
| 4 | `isDirect` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying is direct. |
| 5 | `outProxyResult` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out proxy result. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
void* outProxyResultOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateProxyResult(0U, 0U, 0U, L"", 0, &outProxyResultOut);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCreateUiCompatibleProxyString`

**Kind:** `Function` | **Ordinal:** `31` | **RVA:** `0xA34B0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpCreateUiCompatibleProxyString` in the WinHTTP client networking library (`winhttp.dll`) creates UI compatible proxy string; invokes `winhttp!WPP_SF_S`, `winhttp!CreateUiCompatibleStaticProxy`, `winhttp!WPP_SF_d`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_S`, `winhttp!CreateUiCompatibleStaticProxy`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Callers (1 across corpus):** `wininet!SetPerConnOptions`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpCreateUiCompatibleProxyString(const wchar_t* wideText, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `wideText` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying wide text. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateUiCompatibleProxyString(L"", &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpCreateUrl`

**Kind:** `Function` | **Ordinal:** `32` | **RVA:** `0x10FE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpcreateurl)

The WinHttpCreateUrl function creates a URL from component parts such as the host name and path.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `hr & 0x1FFF0000`, `dwFlags & 0x2000`, `hr2 & 0x1FFF0000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `ucrtbase!_o__wcsnicmp`, `ucrtbase!memmove`, `ntdll!RtlSetLastWin32Error`, `winhttp!operator delete`, `winhttp!WPP_SF_d`, `winhttp!StringCchPrintfExW`, `winhttp!WX_WIN32_FROM_HR`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (32 across corpus):** `aadauthhelper!WinHttpConnection::CreateUrl`, `aadcloudap!WinHttpConnection::CreateUrl`, `authbroker!RemovePiiFromUrl`, `dafwsd!UpdateDirectedDiscoveryURL`, `davsyncprovider!sub_18000D370`, `davsyncprovider!sub_18003D070`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpCreateUrl(void* urlComponents, std::uint32_t dwFlags, wchar_t* pwszUrl, std::uint32_t* pdwUrlLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `urlComponents` | `void*` | `in` | `8/4B` | Pointer to a URL_COMPONENTS structure that contains the components from which to create the URL. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that control the operation of this function. This parameter can be one of the following values. |
| 2 | `pwszUrl` | `wchar_t*` | `out` | `8/4B` | Pointer to a character buffer that receives the URL as a wide character (Unicode) string. |
| 3 | `pdwUrlLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer to a variable of type unsigned long integer that receives the length of the pwszUrl buffer in wide (Unicode) characters. |

- **Returns:** Returns TRUE if the function succeeds, or FALSE otherwise. To get extended error data, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `E_INVALIDARG`, `S_OK`, `EINVAL`, `ERANGE`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
wchar_t pwszUrlBuf[64]{};
std::uint32_t pdwUrlLengthVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpCreateUrl(nullptr, 0U, pwszUrlBuf, &pdwUrlLengthVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpDetectAutoProxyConfigUrl`

**Kind:** `Function` | **Ordinal:** `33` | **RVA:** `0x85390` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpdetectautoproxyconfigurl)

The WinHttpDetectAutoProxyConfigUrl function finds the URL for the Proxy Auto-Configuration (PAC) file. This function reports the URL of the PAC file, but it does not download the file.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwAutoDetectFlags & 0xFFFFFFFC`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!DhcpCompletionContext::CreateInstance`, `winhttp!InternalDetectAutoProxyUrl`, `winhttp!GlobalDataInitialize`, `ntdll!RtlSetLastWin32Error`, `winhttp!WxCoTaskAllocator::Free`, `winhttp!WxEtwEndActivity`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxGlobalAllocator::Free`, `winhttp!WPP_SF_dq`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `dsreg!DsrCmdStatusHelper::GetUrlsWinhttpProxyConfigMessage`, `ipnathlp!DhcpBuildReplyMessage`, `ipnathlp!V2DhcpBuildReplyMessage`, `settingshandlers_nt!CWinHttpConnectionT<...>::CWinHttpProxyInfo::GetAuto`, `winethc!sub_180009CF0`, `wininet!DetectAutoProxyUrl`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpDetectAutoProxyConfigUrl(std::uint32_t dwAutoDetectFlags, void* ppwstrAutoConfigUrl)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwAutoDetectFlags` | `std::uint32_t` | `in` | `4/4B` | A data type that specifies what protocols to use to locate the PAC file. If both the DHCP and DNS auto detect flags are set, DHCP is used first; if no PAC URL is discovered using DHCP, then DNS is used. |
| 1 | `ppwstrAutoConfigUrl` | `void*` | `out` | `8/4B` | A data type that returns a pointer to a null-terminated Unicode string that contains the configuration URL that receives the proxy data. You must free the string pointed to by ppwszAutoConfigUrl using the GlobalFree function. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_AUTODETECTION_FAILED`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpDetectAutoProxyConfigUrl(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpFreeProxyResult`

**Kind:** `Function` | **Ordinal:** `34` | **RVA:** `0x41E40` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpfreeproxyresult)

Frees the data retrieved from a previous call to WinHttpGetProxyResult .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!FreeProxyResult<WxCoTaskAllocator>`, `winhttp!WPP_SF_q`, `winhttp!WPP_SF_`
- **Callers (15 across corpus):** `aadauthhelper!WinHttpRequest::~WinHttpRequest`, `aadauthhelper!WinHttpRequest::BeginAutoProxySendRequest`, `aadcloudap!WinHttpRequest::~WinHttpRequest`, `aadcloudap!WinHttpRequest::BeginAutoProxySendRequest`, `doclient!IsProxyConfiguredForAutoOrStaticSettings`, `doclient!wil::details::lambda_call<`IsProxyConfiguredForAutoO`
- **Signature:** `void CBNT_WINAPI WinHttpFreeProxyResult(void* pProxyResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyResult` | `void*` | `inout` | `8/4B` | A pointer to a WINHTTP_PROXY_RESULT structure retrieved from a previous call to WinHttpGetProxyResult . |

- **Returns:** This function does not return a value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpFreeProxyResult(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpFreeProxyResultEx`

**Kind:** `Function` | **Ordinal:** `35` | **RVA:** `0x43B00` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpFreeProxyResultEx` in the WinHTTP client networking library (`winhttp.dll`) frees proxy result extended; invokes `winhttp!FreeProxyResultEx<WxCoTaskAllocator>`, `winhttp!WPP_SF_q`, `winhttp!WPP_SF_`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~11 decompiled lines.
- **Direct Callees:** `winhttp!FreeProxyResultEx<WxCoTaskAllocator>`, `winhttp!WPP_SF_q`, `winhttp!WPP_SF_`
- **Callers (1 across corpus):** `wininet!InternetGetProxyForUrlInternal`
- **Signature:** `void CBNT_WINAPI WinHttpFreeProxyResultEx(void* pProxyResultEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyResultEx` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving proxy result ex on output. |

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpFreeProxyResultEx(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpFreeProxySettings`

**Kind:** `Function` | **Ordinal:** `36` | **RVA:** `0x6ACF0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpFreeProxySettings` in the WinHTTP client networking library (`winhttp.dll`) frees proxy settings; invokes `winhttp!WPP_SF_q`, `winhttp!WPP_SF_`, `combase!CoTaskMemFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_q`, `winhttp!WPP_SF_`, `combase!CoTaskMemFree`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (12 across corpus):** `networkmobilesettings!wil::unique_struct<...>::~unique_struct<...>`, `networkmobilesettings!SystemSettings::DataModel::GetGlobalProxyData`, `networkmobilesettings!`SystemSettings::DataModel::GetGlobalProxyData'::`1'`, `networkproxycsp!sub_1800033D0`, `rasapi32!RasRestoreDefaultLegacyProxySettings`, `whhelper!SetAdvProxySettings`
- **Signature:** `void CBNT_WINAPI WinHttpFreeProxySettings(void* pWinHttpProxySettings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pWinHttpProxySettings` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing win http proxy settings storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpFreeProxySettings(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpFreeProxySettingsEx`

**Kind:** `Function` | **Ordinal:** `37` | **RVA:** `0xA35B0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpFreeProxySettingsEx` in the WinHTTP client networking library (`winhttp.dll`) frees proxy settings extended; invokes `winhttp!WPP_SF_dq`, `winhttp!FreeProxySettingsEx<...>`, `winhttp!WPP_SF_d`; reports status codes such as `S_OK`, `E_INVALIDARG`.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~25 decompiled lines.
- **Direct Callees:** `winhttp!WPP_SF_dq`, `winhttp!FreeProxySettingsEx<...>`, `winhttp!WPP_SF_d`, `winhttp!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpFreeProxySettingsEx(std::uint32_t proxySettingsType, void* pProxySettingsEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `proxySettingsType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proxy settings type. |
| 1 | `pProxySettingsEx` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy settings ex storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpFreeProxySettingsEx(0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpFreeQueryConnectionGroupResult`

**Kind:** `Function` | **Ordinal:** `38` | **RVA:** `0xA2480` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpFreeQueryConnectionGroupResult` in the WinHTTP client networking library (`winhttp.dll`) frees query connection group result; invokes `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (12 across corpus):** `winhttp!wistd::swap_wil<wil::details_abi::heap_buffer>`, `winhttp!wil::details::EnabledStateManager::~EnabledStateMana`, `winhttp!wil::details::FeatureStateManager::~FeatureStateMana`, `winhttp!wil::details_abi::SubscriptionList::~SubscriptionLis`, `winhttp!wil::details_abi::UsageIndexes::~UsageIndexes`, `winhttp!wistd::unique_ptr<...>::operator=`
- **Signature:** `void CBNT_WINAPI WinHttpFreeQueryConnectionGroupResult(void* pResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pResult` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving result on output. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpFreeQueryConnectionGroupResult(nullptr); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpGetDefaultProxyConfiguration`

**Kind:** `Function` | **Ordinal:** `39` | **RVA:** `0x5C730` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpgetdefaultproxyconfiguration)

The WinHttpGetDefaultProxyConfiguration function retrieves the default WinHTTP proxy configuration from the registry.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpGetDefaultProxyConfigurationInternalA`, `ntdll!RtlSetLastWin32Error`, `winhttp!GlobalDataInitialize`, `winhttp!WPP_SF_`, `winhttp!AsciiToWideChar_UsingGlobalAlloc`, `winhttp!WPP_SF_DSS`, `kernelbase!GlobalFree`, `winhttp!WPP_SF_d`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (39 across corpus):** `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::SetUserP`, `appraiser!Windows::Compat::Appraiser::Utilities::SetUserProxyI`, `axinstsv!WinHttpDownload::GetProxy`, `dmcmnutils!sub_18004DD60`, `doclient!CHttpAgent::IsProxyConfiguredForUrl`, `domiprov!CHttpAgent::IsProxyConfiguredForUrl`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpGetDefaultProxyConfiguration(void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `inout` | `8/4B` | A pointer to a variable of type WINHTTP_PROXY_INFO that receives the default proxy configuration. |

- **Returns:** Returns TRUE if successful or FALSE otherwise. To retrieve a specific error message, call GetLastError . Error codes returned include the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetDefaultProxyConfiguration(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpGetIEProxyConfigForCurrentUser`

**Kind:** `Function` | **Ordinal:** `40` | **RVA:** `0x2D270` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpgetieproxyconfigforcurrentuser)

The WinHttpGetIEProxyConfigForCurrentUser function retrieves the Internet Explorer proxy configuration for the current user.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ucrtbase!memset`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!GetActiveConnectionName`, `winhttp!ReadWinInetProxySettings`, `winhttp!CleanWinInetProxyStruct`, `winhttp!WxEtwSetActivityId`, `ntdll!RtlSetLastWin32Error`, `winhttp!GlobalDataInitialize`, `winhttp!AsciiToWideChar_UsingGlobalAlloc`, `winhttp!GetIEProxyConfigForCurrentUserFromService`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (79 across corpus):** `apmon!HttpHelper::GetResourceFromURL`, `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::SetUserP`, `appraiser!Windows::Compat::Appraiser::Utilities::SetUserProxyI`, `appvpublishing!sub_180037E4C`, `appvreporting!sub_180033D90`, `axinstsv!WinHttpDownload::GetProxy`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpGetIEProxyConfigForCurrentUser(void* pProxyConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyConfig` | `void*` | `inout` | `8/4B` | A pointer, on input, to a WINHTTP_CURRENT_USER_IE_PROXY_CONFIG structure. On output, the structure contains the Internet Explorer proxy settings for the current active network connection (for example, LAN, dial-up, or VPN connection). |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_FILE_NOT_FOUND`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetIEProxyConfigForCurrentUser(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyForUrl`

**Kind:** `Function` | **Ordinal:** `41` | **RVA:** `0x6D2D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpgetproxyforurl)

The WinHttpGetProxyForUrl function retrieves the proxy data for the specified URL.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!ValidateAutoproxyOptions`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!CStringTemplate<unsigned short>::SetStringWStrlen`, `winhttp!OutProcGetProxyForUrl`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!DereferenceObject`, `winhttp!WxEtwSetActivityId`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (67 across corpus):** `apmon!HttpHelper::GetResourceFromURL`, `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::SetUserP`, `appraiser!Windows::Compat::Appraiser::Utilities::SetUserProxyI`, `appvpublishing!sub_180037E4C`, `appvreporting!sub_180033D90`, `axinstsv!WinHttpDownload::GetProxy`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpGetProxyForUrl(void* hSession, const wchar_t* url, void* pAutoProxyOptions, void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | The WinHTTP session handle returned by the WinHttpOpen function. |
| 1 | `url` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the URL of the HTTP request that the application is preparing to send. |
| 2 | `pAutoProxyOptions` | `void*` | `in` | `8/4B` | A pointer to a WINHTTP_AUTOPROXY_OPTIONS structure that specifies the auto-proxy options to use. |
| 3 | `pProxyInfo` | `void*` | `out` | `8/4B` | A pointer to a WINHTTP_PROXY_INFO structure that receives the proxy setting. This structure is then applied to the request handle using the WINHTTP_OPTION_PROXY option. |

- **Returns:** If the function succeeds, the function returns TRUE . If the function fails, it returns FALSE . For extended error data, call GetLastError . Possible error codes include the folllowing.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_AUTO_PROXY_SERVICE_ERROR`, `ERROR_WINHTTP_BAD_AUTO_PROXY_SCRIPT`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_LOGIN_FAILURE`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyForUrl(nullptr, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyForUrlEx`

**Kind:** `Function` | **Ordinal:** `42` | **RVA:** `0xB250` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpgetproxyforurlex)

The WinHttpGetProxyForUrlEx function retrieves the proxy data for the specified URL.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!GetProxyForUrlInternalEx`, `winhttp!WxEtwEndActivity`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WPP_SF_qSq`, `winhttp!WPP_SF_d`
- **Callers (7 across corpus):** `aadauthhelper!WinHttpRequest::BeginAutoProxySendRequest`, `aadcloudap!WinHttpRequest::BeginAutoProxySendRequest`, `doclient!GetProxiesForUrl`, `domiprov!GetProxiesForUrl`, `dsreg!WinHttpRequest::BeginAutoProxySendRequest`, `mpssvc!FwMoneisDiagOperationGetEnterpriseId`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxyForUrlEx(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uintptr_t pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in` | `8/4B` | The WinHTTP resolver handle returned by the WinHttpCreateProxyResolver function. |
| 1 | `pcwszUrl` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains a URL for which proxy information will be determined. |
| 2 | `pAutoProxyOptions` | `void*` | `in` | `8/4B` | A pointer to a WINHTTP_AUTOPROXY_OPTIONS structure that specifies the auto-proxy options to use. |
| 3 | `pContext` | `std::uintptr_t` | `in` | `8/4B` | Context data that will be passed to the completion callback function. |

- **Returns:** A status code indicating the result of the operation.
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_WINHTTP_AUTO_PROXY_SERVICE_ERROR`, `ERROR_WINHTTP_BAD_AUTO_PROXY_SCRIPT`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyForUrlEx(nullptr, L"", nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyForUrlEx2`

**Kind:** `Function` | **Ordinal:** `43` | **RVA:** `0x23420` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `WinHttpGetProxyForUrlEx2` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy for URL extended 2; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!GetProxyForUrlInternalEx`, `ntdll!EtwEventActivityIdControl`; reaches syscall(s) `NtContinue`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!GetProxyForUrlInternalEx`, `ntdll!EtwEventActivityIdControl`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WPP_SF_qSqDq`, `winhttp!WPP_SF_d`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxyForUrlEx2(void* hResolver, const wchar_t* pcwszUrl, void* pAutoProxyOptions, std::uint32_t cbInterfaceSelectionContext, std::uint8_t* pInterfaceSelectionContext, std::uintptr_t pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing resolver storage. |
| 1 | `pcwszUrl` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pcwsz url. |
| 2 | `pAutoProxyOptions` | `void*` | `in` | `8/4B` | Bitmask or mode selector (`void*`) controlling auto proxy options behavior. |
| 3 | `cbInterfaceSelectionContext` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of interface selection context. |
| 4 | `pInterfaceSelectionContext` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing interface selection context storage. |
| 5 | `pContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyForUrlEx2(nullptr, L"", nullptr, 0U, nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyForUrlHvsi`

**Kind:** `Function` | **Ordinal:** `44` | **RVA:** `0x941A0` | **CC:** `stdcall` | **x86 stack:** `36B`

Routine `WinHttpGetProxyForUrlHvsi` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy for URL hvsi; invokes `winhttp!WinHttpGetProxyForUrlHvsiInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~16 decompiled lines, zero internal branches).
- **Direct Callees:** `winhttp!WinHttpGetProxyForUrlHvsiInternal`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxyForUrlHvsi(void* objectContext, std::uint16_t* outputWords, void* context, void* context2, std::uint32_t flags, std::uint8_t* outputBytes, std::int32_t* outInt, void* context3, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 6 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 7 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |
| 8 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::int32_t outIntVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyForUrlHvsi(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, &outIntVal, nullptr, &outPointerOut);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyResult`

**Kind:** `Function` | **Ordinal:** `45` | **RVA:** `0x933A0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpgetproxyresult)

The WinHttpGetProxyResult function retrieves the results of a call to WinHttpGetProxyForUrlEx .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!InternalWinHttpGetProxyResult`
- **Callers (7 across corpus):** `aadauthhelper!WinHttpRequest::CompleteAutoProxySendRequest`, `aadcloudap!WinHttpRequest::CompleteAutoProxySendRequest`, `doclient!`GetProxiesForUrl'::`2'::<lambda_1>::<lambda_invoker`, `domiprov!`GetProxiesForUrl'::`2'::<lambda_1>::<lambda_invoker`, `dsreg!WinHttpRequest::CompleteAutoProxySendRequest`, `mpssvc!GetProxyForUrlCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxyResult(void* hResolver, void* pProxyResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in` | `8/4B` | The resolver handle used to issue a previously completed call to WinHttpGetProxyForUrlEx . |
| 1 | `pProxyResult` | `void*` | `out` | `8/4B` | A pointer to a WINHTTP_PROXY_RESULT structure that contains the results of a previous call to WinHttpGetProxyForUrlEx . The results must be freed by calling WinHttpFreeProxyResult . |

- **Returns:** A status code indicating the result of the operation.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyResult(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxyResultEx`

**Kind:** `Function` | **Ordinal:** `46` | **RVA:** `0xA3650` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpGetProxyResultEx` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy result extended; invokes `winhttp!InternalWinHttpGetProxyResult`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!InternalWinHttpGetProxyResult`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxyResultEx(void* hResolver, void* pProxyResultEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing resolver storage. |
| 1 | `pProxyResultEx` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving proxy result ex on output. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxyResultEx(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxySettingsEx`

**Kind:** `Function` | **Ordinal:** `47` | **RVA:** `0xA3670` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `WinHttpGetProxySettingsEx` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy settings extended; invokes `winhttp!WPP_SF_qdqiSSq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`; reports status codes such as `E_INVALIDARG`, `S_OK`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qdqiSSq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!PROXY_RESOLVE_HANDLE_OBJECT::UpdateContext`, `winhttp!PROXY_RESOLVE_HANDLE_OBJECT::SetResolverSettingsEx`, `winhttp!WxIsPlatformXBox`, `winhttp!PROXY_RESOLVE_HANDLE_OBJECT::StartAsyncCall`, `winhttp!PROXY_RESOLVE_HANDLE_OBJECT::GetInprocStaticProxySetting`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxySettingsEx(void* hResolver, std::uint32_t proxySettingsType, void* pProxySettingsParam, std::uintptr_t pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing resolver storage. |
| 1 | `proxySettingsType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proxy settings type. |
| 2 | `pProxySettingsParam` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing proxy settings param storage. |
| 3 | `pContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_UNEXPECTED`, `E_HANDLE`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxySettingsEx(nullptr, 0U, nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxySettingsResultEx`

**Kind:** `Function` | **Ordinal:** `48` | **RVA:** `0xA38D0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpGetProxySettingsResultEx` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy settings result extended; invokes `winhttp!WPP_SF_qq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`; reports status codes such as `E_HANDLE`, `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!PROXY_RESOLVE_HANDLE_OBJECT::GetProxySettingsResult`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WPP_SF_d`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxySettingsResultEx(void* hResolver, void* pProxySettingsEx)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hResolver` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing resolver storage. |
| 1 | `pProxySettingsEx` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing proxy settings ex storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_HANDLE`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxySettingsResultEx(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetProxySettingsVersion`

**Kind:** `Function` | **Ordinal:** `49` | **RVA:** `0x4BE00` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpGetProxySettingsVersion` in the WinHTTP client networking library (`winhttp.dll`) retrieves proxy settings version; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`; reaches syscall(s) `NtContinue`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!GetProxyCounterValue`, `winhttp!HANDLE_OBJECT::Dereference`, `ntdll!EtwEventActivityIdControl`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_q`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (1 across corpus):** `wininet!InternetProxySettingsChanged`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpGetProxySettingsVersion(void* hSession, std::uint32_t* pdwProxySettingsVersion)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `pdwProxySettingsVersion` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving proxy settings version on output. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t pdwProxySettingsVersionVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetProxySettingsVersion(nullptr, &pdwProxySettingsVersionVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpGetTunnelSocket`

**Kind:** `Function` | **Ordinal:** `50` | **RVA:** `0xA4D10` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `WinHttpGetTunnelSocket` in the WinHTTP client networking library (`winhttp.dll`) retrieves tunnel socket; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_q`, `winhttp!WinHttpGetTunnelSocketInternal`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_q`, `winhttp!WinHttpGetTunnelSocketInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Callers (1 across corpus):** `wpnprv!sub_18006A654`
- **Signature:** `std::uintptr_t CBNT_WINAPI WinHttpGetTunnelSocket(void* objectContext, std::uint64_t* outQword, void** outPointer, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 3 | `httpValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `WinHttpGetTunnelSocket` directly into `WinHttpGetTunnelSocketInternal` (slot 3) during WinHTTP session or request processing. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint64_t outQwordVal{};
void* outPointerOut = nullptr;
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpGetTunnelSocket(nullptr, &outQwordVal, &outPointerOut, &outValueVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpOpen`

**Kind:** `Function` | **Ordinal:** `51` | **RVA:** `0x23BF0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpopen)

The WinHttpOpen function initializes, for an application, the use of WinHTTP functions and returns a WinHTTP-session handle.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xCFFFFFFF`, `dwFlags & 0x30000000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpLogOpenRequestFlags`, `ntdll!RtlAllocateHeap`, `ucrtbase!memset`, `winhttp!INTERNET_SESSION_HANDLE_OBJECT::INTERNET_SESSION_HANDLE_`, `winhttp!WinHttpSetOptionInternal`, `winhttp!WinHttpCloseHandle`, `winhttp!GlobalDataInitialize`, `ntdll!RtlSetLastWin32Error`, `ntdll!EtwEventActivityIdControl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (205 across corpus):** `aadauthhelper!HttpWebSession::CreateSession`, `aadauthhelper!WinHttpSession::Initialize`, `aadcloudap!HttpWebSession::CreateSession`, `aadcloudap!WinHttpSession::Initialize`, `apmon!PrintCore::HttpRestChannel::EnsureSession`, `apmon!HttpHelper::GetResourceFromURL`
- **Signature:** `void* CBNT_WINAPI WinHttpOpen(const wchar_t* pszAgentW, std::uint32_t dwAccessType, const wchar_t* pszProxyW, const wchar_t* pszProxyBypassW, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszAgentW` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a string variable that contains the name of the application or entity calling the WinHTTP functions. This name is used as the user agent in the HTTP protocol. |
| 1 | `dwAccessType` | `std::uint32_t` | `in` | `4/4B` | Type of access required. This can be one of the following values. |
| 2 | `pszProxyW` | `const wchar_t*` | `in` | `8/4B` | A pointer to a string variable that contains the name of the proxy server to use when proxy access is specified by setting dwAccessType to WINHTTP_ACCESS_TYPE_NAMED_PROXY . |
| 3 | `pszProxyBypassW` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a string variable that contains an optional semicolon delimited list of host names or IP addresses, or both, that should not be routed through the proxy when dwAccessType is set to WINHTTP_ACCESS_TYPE_NAMED_PROXY . |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that contains the flags that indicate various options affecting the behavior of this function. This parameter can have the following value. |

- **Returns:** Returns a valid session handle if successful, or NULL otherwise. To retrieve extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `E_INVALIDARG`, `S_OK`, `ERROR_WINHTTP_SHUTDOWN`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpOpen(L"", 0U, L"", L"", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpOpenRequest`

**Kind:** `Function` | **Ordinal:** `52` | **RVA:** `0x45D20` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpopenrequest)

The WinHttpOpenRequest function creates an HTTP request handle. In `winhttp.dll`, it accepts 7 parameter(s) (`hConnect`, `pwszVerb`, `pwszObjectName`, `pwszVersion` (+3 more)); transitions via `NtContinue`, `NtContinueEx`; returns `void*`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFF7FFC33`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpOpenRequestInternal`, `ntdll!EtwEventActivityIdControl`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_qSSSSqD`, `kernelbase!GetLastError`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_q`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (164 across corpus):** `aadauthhelper!WinHttpRequest::Initialize`, `aadauthhelper!WinHttpTransport::Open`, `aadcloudap!WinHttpRequest::Initialize`, `aadcloudap!WinHttpTransport::Open`, `apmon!HttpHelper::GetResourceFromURL`, `apmon!PrintCore::HttpRestChannel::_HttpConnect`
- **Signature:** `void* CBNT_WINAPI WinHttpOpenRequest(void* hConnect, const wchar_t* pwszVerb, const wchar_t* pwszObjectName, const wchar_t* pwszVersion, const wchar_t* pwszReferrer, void* ppwszAcceptTypes, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hConnect` | `void*` | `in` | `8/4B` | HINTERNET connection handle to an HTTP session returned by WinHttpConnect . |
| 1 | `pwszVerb` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that contains the HTTP verb to use in the request. If this parameter is NULL , the function uses GET as the HTTP verb . |
| 2 | `pwszObjectName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null -terminated string that contains the name of the target resource of the specified HTTP verb. This is generally a file name, an executable module, or a search specifier. |
| 3 | `pwszVersion` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that contains the HTTP version. If this parameter is NULL , the function uses HTTP/1.1. |
| 4 | `pwszReferrer` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that specifies the URL of the document from which the URL in the request pwszObjectName was obtained. If this parameter is set to WINHTTP_NO_REFERER , no referring document is specified. |
| 5 | `ppwszAcceptTypes` | `void*` | `in` | `8/4B` | Pointer to a null -terminated array of string pointers that specifies media types accepted by the client. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that contains the Internet flag values. This can be one or more of the following values: |

- **Returns:** Returns a valid HTTP request handle if successful, or NULL if not. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpOpenRequest(nullptr, L"", L"", L"", L"", nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpPacJsWorkerMain`

**Kind:** `Function` | **Ordinal:** `53` | **RVA:** `0x8BCB0` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpPacJsWorkerMain` in the WinHTTP client networking library (`winhttp.dll`) implements pac js worker main; invokes `winhttp!WPP_SF_SS`, `winhttp!WxIsPlatformXBox`, `winhttp!WPP_SF_d`; reports status codes such as `S_OK`.

- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `winhttp!WPP_SF_SS`, `winhttp!WxIsPlatformXBox`, `winhttp!WPP_SF_d`, `winhttp!PacJsWorkerMainLib`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpPacJsWorkerMain(std::uint16_t* stringUuid, std::uint16_t* destination)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringUuid` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for string uuid. |
| 1 | `destination` | `std::uint16_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for destination. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpPacJsWorkerMain(nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpProbeConnectivity`

**Kind:** `Function` | **Ordinal:** `54` | **RVA:** `0xB0870` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `WinHttpProbeConnectivity` in the WinHTTP client networking library (`winhttp.dll`) probes connectivity; invokes `winhttp!WinHttpProbeConnectivityInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `winhttp!WinHttpProbeConnectivityInternal`, `winhttp!WxReportSwallowedFatalException`
- **Callers (4 across corpus):** `ethernetmediamanager!sub_18003344C`, `networkmobilesettings!SystemSettings::DataModel::CProxyProbe::_ProbeConnec`, `winhttp!ConnectionSetProxyCredentials`, `wlanmediamanager!sub_18007DCC8`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpProbeConnectivity(void* hSession, wchar_t* pwszUserName, wchar_t* pwszPassword, wchar_t* pszDest, std::uint32_t* outValue, std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `pwszUserName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for pwsz user name. |
| 2 | `pwszPassword` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for pwsz password. |
| 3 | `pszDest` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dest. |
| 4 | `httpValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `WinHttpProbeConnectivity` directly into `WinHttpProbeConnectivityInternal` (slot 4) during WinHTTP session or request processing. |
| 5 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t pwszUserNameBuf[64]{};
wchar_t pwszPasswordBuf[64]{};
wchar_t pszDestBuf[64]{};
std::uint32_t outValueVal{};
std::int32_t outIntVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpProbeConnectivity(nullptr, pwszUserNameBuf, pwszPasswordBuf, pszDestBuf, &outValueVal, &outIntVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpProtocolCompleteUpgrade`

**Kind:** `Function` | **Ordinal:** `55` | **RVA:** `0xCD370` | **CC:** `stdcall` | **x86 stack:** `8B`

Routine `WinHttpProtocolCompleteUpgrade` in the WinHTTP client networking library (`winhttp.dll`) implements protocol complete upgrade; invokes `winhttp!WinHttpProtocolCompleteUpgradeInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!WinHttpProtocolCompleteUpgradeInternal`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `void* CBNT_WINAPI WinHttpProtocolCompleteUpgrade(void* hRequest, std::uintptr_t dwContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing request storage. |
| 1 | `dwContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpProtocolCompleteUpgrade(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpProtocolReceive`

**Kind:** `Function` | **Ordinal:** `56` | **RVA:** `0xCD4B0` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `WinHttpProtocolReceive` in the WinHTTP client networking library (`winhttp.dll`) implements protocol receive; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qdi`, `winhttp!WinHttpProtocolReceiveInternal`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qdi`, `winhttp!WinHttpProtocolReceiveInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpProtocolReceive(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protocolHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing protocol handle storage. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `pvBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing pv buffer storage. |
| 3 | `dwBufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer length. |
| 4 | `pdwBytesRead` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving bytes read on output. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t pdwBytesReadVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpProtocolReceive(nullptr, 0ULL, nullptr, 0U, &pdwBytesReadVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpProtocolSend`

**Kind:** `Function` | **Ordinal:** `57` | **RVA:** `0xCD680` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `WinHttpProtocolSend` in the WinHTTP client networking library (`winhttp.dll`) implements protocol send; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qD`, `winhttp!WinHttpProtocolSendInternal`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qD`, `winhttp!WinHttpProtocolSendInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpProtocolSend(void* protocolHandle, std::uint64_t flags, void* pvBuffer, std::uint32_t dwBufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protocolHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing protocol handle storage. |
| 1 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 2 | `pvBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing pv buffer storage. |
| 3 | `dwBufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer length. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpProtocolSend(nullptr, 0ULL, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpQueryAuthSchemes`

**Kind:** `Function` | **Ordinal:** `58` | **RVA:** `0x692E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpqueryauthschemes)

The WinHttpQueryAuthSchemes function returns the authorization schemes that are supported by the server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!WxEtwEndActivity`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_d`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::SafeGetUsrReq`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!DereferenceObject`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (38 across corpus):** `apmon!PrintCore::HttpRestChannel::_SelectAuthenticationSch`, `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::Retrieve`, `appraiser!Windows::Compat::Appraiser::Utilities::SendRequest`, `axinstsv!WinHttpDownload::RetrySecureRequest`, `bingonlineservices!sub_18003714C`, `dafipp!PrintCore::HttpRestChannel::_SelectAuthenticationSch`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpQueryAuthSchemes(void* hRequest, std::uint32_t* supportedSchemes, std::uint32_t* firstScheme, std::uint32_t* pdwAuthTarget)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Valid HINTERNET handle returned by WinHttpOpenRequest |
| 1 | `supportedSchemes` | `std::uint32_t*` | `out` | `8/4B` | An unsigned integer that specifies a flag that contains the supported authentication schemes. This parameter can return one or more flags that are identified in the following table. |
| 2 | `firstScheme` | `std::uint32_t*` | `out` | `8/4B` | An unsigned integer that specifies a flag that contains the first authentication scheme listed by the server. This parameter can return one or more flags that are identified in the following table. |
| 3 | `pdwAuthTarget` | `std::uint32_t*` | `out` | `8/4B` | An unsigned integer that specifies a flag that contains the authentication target. This parameter can return one or more flags that are identified in the following table. |

- **Returns:** Returns TRUE if successful, or FALSE if unsuccessful. To get extended error information, call GetLastError . The following table identifies the error codes that are returned.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `S_FALSE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t supportedSchemesVal{};
std::uint32_t firstSchemeVal{};
std::uint32_t pdwAuthTargetVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryAuthSchemes(nullptr, &supportedSchemesVal, &firstSchemeVal, &pdwAuthTargetVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpQueryConnectionGroup`

**Kind:** `Function` | **Ordinal:** `59` | **RVA:** `0xA24C0` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `WinHttpQueryConnectionGroup` in the WinHTTP client networking library (`winhttp.dll`) queries connection group; invokes `winhttp!WPP_SF__guid_Iq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`; reports status codes such as `S_OK`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF__guid_Iq`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!INTERNET_CONNECT_HANDLE_OBJECT::QueryConnectionGroup`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::SafeGetUsrReq`, `winhttp!HTTP_USER_REQUEST::_SafeGetSysReq`, `webio!WebQueryConnectionGroupForRequest`, `winhttp!DereferenceObject`, `winhttp!WPP_SF_d`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpQueryConnectionGroup(void* hInternet, const GUID* pGuidConnection, std::uint64_t ullFlags, void* ppResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing internet storage. |
| 1 | `pGuidConnection` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying guid connection input data. |
| 2 | `ullFlags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 3 | `ppResult` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving result on output. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryConnectionGroup(nullptr, nullptr, 0ULL, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpQueryDataAvailable`

**Kind:** `Function` | **Ordinal:** `60` | **RVA:** `0x18C80` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpquerydataavailable)

The WinHttpQueryDataAvailable function returns the amount of data, in bytes, available to be read with WinHttpReadData .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `winhttp!HANDLE_OBJECT::IsValid`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!HTTP_USER_REQUEST::QueryDataAvailable`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_q`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (118 across corpus):** `aadauthhelper!WinHttpTransport::QueryDataAvailable`, `aadauthhelper!WinHttpRequest::QueryDataTrigger`, `aadcloudap!WinHttpTransport::QueryDataAvailable`, `aadcloudap!WinHttpRequest::QueryDataTrigger`, `appraiser!Windows::Compat::Appraiser::Utilities::DownloadCabFi`, `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::Retrieve`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpQueryDataAvailable(void* hRequest, std::uint32_t* numberOfBytesAvailable)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | A valid HINTERNET handle returned by WinHttpOpenRequest . WinHttpReceiveResponse must have been called for this handle and have completed before WinHttpQueryDataAvailable is called. |
| 1 | `numberOfBytesAvailable` | `std::uint32_t*` | `out` | `8/4B` | A pointer to an unsigned long integer variable that receives the number of available bytes. When WinHTTP is used in asynchronous mode, always set this parameter to NULL and retrieve data in the callback function; not doing so can cause a memory fault. |

- **Returns:** Returns TRUE if the function succeeds, or FALSE otherwise. To get extended error data, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_CONNECTION_ERROR`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_TIMEOUT`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t numberOfBytesAvailableVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryDataAvailable(nullptr, &numberOfBytesAvailableVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpQueryHeaders`

**Kind:** `Function` | **Ordinal:** `61` | **RVA:** `0x82760` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpqueryheaders)

The WinHttpQueryHeaders function retrieves header information associated with an HTTP request. Also see WinHttpQueryHeadersEx, which offers a way to retrieve parsed header name and value strings.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwInfoLevel & 0x1000000`; Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qLDSqqdqd`, `winhttp!WxStringCchLengthDWordW`, `ucrtbase!_o__resetstkoflw`, `ntdll!RtlAllocateHeap`, `kernelbase!WideCharToMultiByte`, `winhttp!HttpQueryInfoA`, `kernelbase!GetLastError`, `kernelbase!MultiByteToWideChar`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (282 across corpus):** `aadauthhelper!WinHttpRequest::QueryHeader`, `aadauthhelper!WinHttpTransport::QueryHeaders`, `aadauthhelper!WinHttpRequest::QueryStatusCode`, `aadcloudap!WinHttpRequest::QueryHeader`, `aadcloudap!WinHttpTransport::QueryHeaders`, `aadcloudap!WinHttpRequest::QueryStatusCode`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpQueryHeaders(void* hRequest, std::uint32_t dwInfoLevel, const wchar_t* pwszName, void* buffer, std::uint32_t* bufferLength, std::uint32_t* index)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | HINTERNET request handle returned by WinHttpOpenRequest . WinHttpReceiveResponse must have been called for this handle and have completed before WinHttpQueryHeaders is called. |
| 1 | `dwInfoLevel` | `std::uint32_t` | `in` | `4/4B` | Value of type DWORD that specifies a combination of attribute and modifier flags listed on the Query Info Flags page. These attribute and modifier flags indicate that the information is being requested and how it is to be formatted. |
| 2 | `pwszName` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a string that contains the header name. If the flag in dwInfoLevel is not WINHTTP_QUERY_CUSTOM , set this parameter to WINHTTP_HEADER_NAME_BY_INDEX. |
| 3 | `buffer` | `void*` | `out` | `8/4B` | Pointer to the buffer that receives the information. Setting this parameter to WINHTTP_NO_OUTPUT_BUFFER causes this function to return FALSE . |
| 4 | `bufferLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer to a value of type DWORD that specifies the length of the data buffer, in bytes. |
| 5 | `index` | `std::uint32_t*` | `inout` | `8/4B` | Pointer to a zero-based header index used to enumerate multiple headers with the same name. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. To get extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_HEADER_NOT_FOUND`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `EINVAL`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t bufferLengthVal{};
std::uint32_t indexVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryHeaders(nullptr, 0U, L"", nullptr, &bufferLengthVal, &indexVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpQueryHeadersEx`

**Kind:** `Function` | **Ordinal:** `62` | **RVA:** `0xB15A0` | **CC:** `stdcall` | **x86 stack:** `44B`

Routine `WinHttpQueryHeadersEx` in the WinHTTP client networking library (`winhttp.dll`) queries headers extended; invokes `winhttp!HttpQueryStructuredHeaders`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~17 decompiled lines, zero internal branches).
- **Direct Callees:** `winhttp!HttpQueryStructuredHeaders`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpQueryHeadersEx(void* request, std::uint32_t infoLevel, std::uint64_t flags, std::uint32_t codePage, std::uint32_t* index, void* headerName, void* buffer, std::uint32_t* bufferLength, void** headers, std::uint32_t* headersCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `request` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing request storage. |
| 1 | `infoLevel` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying info level. |
| 2 | `flags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 3 | `codePage` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying code page. |
| 4 | `index` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing index storage. |
| 5 | `headerName` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing header name storage. |
| 6 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 7 | `bufferLength` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing buffer length storage. |
| 8 | `headers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned headers. |
| 9 | `headersCount` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing headers count storage. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t indexVal{};
std::uint32_t bufferLengthVal{};
void* headersOut = nullptr;
std::uint32_t headersCountVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryHeadersEx(nullptr, 0U, 0ULL, 0U, &indexVal, nullptr, nullptr, &bufferLengthVal, &headersOut, &headersCountVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpQueryOption`

**Kind:** `Function` | **Ordinal:** `63` | **RVA:** `0x42D90` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpqueryoption)

The WinHttpQueryOption function queries an Internet option on the specified handle.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!GlobalDataInitialize`, `ntdll!RtlSetLastWin32Error`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_qLqqd`, `winhttp!WinHttpQueryOptionInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (103 across corpus):** `apmon!PrintCore::HttpRestChannel::_CreateHttpSession`, `appvpublishing!sub_1800414A0`, `appvreporting!sub_18003D4B0`, `bingonlineservices!fnInternetCallback`, `dafipp!PrintCore::HttpRestChannel::_CreateHttpSession`, `dafmcp!PrintCore::HttpRestChannel::_CreateHttpSession`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpQueryOption(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t* bufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | An HINTERNET handle on which to query information. Note that this can be either a Session handle or a Request handle, depending on what option is being queried; see the Option Flags topic to determine which handle is appropriate to use in querying a... |
| 1 | `dwOption` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the Internet option to query. This can be one of the Option Flags values. |
| 2 | `buffer` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the option setting. Strings returned by the WinHttpQueryOption function are globally allocated, so the calling application must globally free the string when it finishes using it. |
| 3 | `bufferLength` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to an unsigned long integer variable that contains the length of lpBuffer , in bytes. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. To get a specific error message, call GetLastError . Among the error codes returned are the following:
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_OPTION`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t bufferLengthVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpQueryOption(nullptr, 0U, nullptr, &bufferLengthVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpReadData`

**Kind:** `Function` | **Ordinal:** `64` | **RVA:** `0x1B0E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpreaddata)

The WinHttpReadData function reads data from a handle opened by the WinHttpOpenRequest function. Also see WinHttpReadDataEx.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpReadDataEx`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_qqdq`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (184 across corpus):** `aadauthhelper!WinHttpRequest::ReadDataTrigger`, `aadauthhelper!WinHttpTransport::ReadResponseData`, `aadcloudap!WinHttpRequest::ReadDataTrigger`, `aadcloudap!WinHttpTransport::ReadResponseData`, `apmon!HttpHelper::GetResourceFromURL`, `apmon!PrintCore::HttpRestChannel::_ReadHttpResponse`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpReadData(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Valid HINTERNET handle returned from a previous call to WinHttpOpenRequest . WinHttpReceiveResponse or WinHttpQueryDataAvailable must have been called for this handle and must have completed before WinHttpReadData is called. |
| 1 | `buffer` | `void*` | `out` | `8/4B` | Pointer to a buffer that receives the data read. Make sure that this buffer remains valid until WinHttpReadData has completed. |
| 2 | `dwNumberOfBytesToRead` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that contains the number of bytes to read. |
| 3 | `numberOfBytesRead` | `std::uint32_t*` | `out` | `8/4B` | Pointer to an unsigned long integer variable that receives the number of bytes read. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . The following table identifies the error codes that are returned.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_CONNECTION_ERROR`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_RESPONSE_DRAIN_OVERFLOW`, `ERROR_WINHTTP_TIMEOUT`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `S_FALSE`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t numberOfBytesReadVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpReadData(nullptr, nullptr, 0U, &numberOfBytesReadVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpReadDataEx`

**Kind:** `Function` | **Ordinal:** `65` | **RVA:** `0x1B1F0` | **CC:** `stdcall` | **x86 stack:** `32B`

Routine `WinHttpReadDataEx` in the WinHTTP client networking library (`winhttp.dll`) reads data extended; invokes `winhttp!HANDLE_OBJECT::IsValid`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`; reaches syscall(s) `NtContinue`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `winhttp!HANDLE_OBJECT::IsValid`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!HTTP_USER_REQUEST::ReadData`, `ntdll!RtlAllocateHeap`, `winhttp!InternetGetThreadInfo`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::_SafeAppCallback`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (1 across corpus):** `winhttp!WinHttpReadData`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpReadDataEx(void* hRequest, void* buffer, std::uint32_t dwNumberOfBytesToRead, std::uint32_t* numberOfBytesRead, std::uint64_t ullFlags, std::uint32_t cbProperty, void* pvProperty)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing request storage. |
| 1 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 2 | `dwNumberOfBytesToRead` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of number of bytes to read. |
| 3 | `numberOfBytesRead` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving number of bytes read on output. |
| 4 | `ullFlags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 5 | `cbProperty` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of property. |
| 6 | `pvProperty` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv property storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t numberOfBytesReadVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpReadDataEx(nullptr, nullptr, 0U, &numberOfBytesReadVal, 0ULL, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpReadProxySettings`

**Kind:** `Function` | **Ordinal:** `66` | **RVA:** `0x4CD90` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `WinHttpReadProxySettings` in the WinHTTP client networking library (`winhttp.dll`) reads proxy settings; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `ucrtbase!memset`, `winhttp!HANDLE_OBJECT::IsValid`; reaches syscall(s) `NtContinue`, `NtContinueEx`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `IsValid & 0x1FFF0000`, `IsValid & 0x10000000`, `IsValid & 0xEFFFFFFF`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `ucrtbase!memset`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `winhttp!ReadProxySettingsInternal`, `winhttp!CopyProxySettings<WxCoTaskAllocator>`, `winhttp!FreeProxySettingsWithAllocator<WxHeapAllocator>`, `winhttp!HANDLE_OBJECT::Dereference`, `ntdll!EtwEventActivityIdControl`, `winhttp!WPP_SF_qq`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (7 across corpus):** `networkmobilesettings!SystemSettings::DataModel::GetGlobalProxyData`, `networkproxycsp!sub_1800033D0`, `rasapi32!RasRestoreDefaultLegacyProxySettings`, `whhelper!SetAdvProxySettings`, `whhelper!ShowAdvProxySettings`, `winhttp!ReadProxySettingsHvsiInternal`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpReadProxySettings(void* hSession, const wchar_t* pcwszConnectionName, std::int32_t fFallBackToDefaultSettings, std::int32_t fSetAutoDiscoverForDefaultSettings, std::uint32_t* pdwSettingsVersion, std::int32_t* pfDefaultSettingsAreReturned, void* pWinHttpProxySettings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `pcwszConnectionName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying pcwsz connection name. |
| 2 | `fFallBackToDefaultSettings` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying fall back to default settings. |
| 3 | `fSetAutoDiscoverForDefaultSettings` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying set auto discover for default settings. |
| 4 | `pdwSettingsVersion` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving settings version on output. |
| 5 | `pfDefaultSettingsAreReturned` | `std::int32_t*` | `out, opt` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving pf default settings are returned on output. |
| 6 | `pWinHttpProxySettings` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing win http proxy settings storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_MR_MID_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_USER_BUFFER`, `ERROR_INVALID_FUNCTION`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`
```cpp
std::uint32_t pdwSettingsVersionVal{};
std::int32_t pfDefaultSettingsAreReturnedVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpReadProxySettings(nullptr, L"", 0, 0, &pdwSettingsVersionVal, &pfDefaultSettingsAreReturnedVal, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpReadProxySettingsHvsi`

**Kind:** `Function` | **Ordinal:** `67` | **RVA:** `0x69630` | **CC:** `stdcall` | **x86 stack:** `32B`

Routine `WinHttpReadProxySettingsHvsi` in the WinHTTP client networking library (`winhttp.dll`) reads proxy settings hvsi; invokes `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!ReadProxySettingsHvsiInternal`, `winhttp!WxEtwEndActivity`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!ReadProxySettingsHvsiInternal`, `winhttp!WxEtwEndActivity`, `winhttp!WxReportSwallowedFatalException`
- **Signature:** `std::uintptr_t CBNT_WINAPI WinHttpReadProxySettingsHvsi(void* objectContext, const std::uint16_t* inputWords, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uint32_t* outValue, std::int32_t* outInt, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 4 | `value3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value3. |
| 5 | `httpValueOut` | `std::uint32_t*` | `out` | `8/4B` | `std::uint32_t*` argument forwarded by `WinHttpReadProxySettingsHvsi` directly into `ReadProxySettingsHvsiInternal` (slot 5) during WinHTTP session or request processing. |
| 6 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 7 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
std::uint32_t outValueVal{};
std::int32_t outIntVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpReadProxySettingsHvsi(nullptr, nullptr, 0, 0, 0, &outValueVal, &outIntVal, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpReceiveResponse`

**Kind:** `Function` | **Ordinal:** `68` | **RVA:** `0x1DA10` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpreceiveresponse)

The WinHttpReceiveResponse function waits to receive the response to an HTTP request initiated by WinHttpSendRequest .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!DereferenceObject`, `winhttp!HTTP_USER_REQUEST::RecvResponse`, `ntdll!RtlAllocateHeap`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::IndicateCompletionStatusComm`, `kernelbase!SetThreadToken`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (172 across corpus):** `aadauthhelper!WinHttpRequest::ReceiveResponseTrigger`, `aadauthhelper!WinHttpTransport::SendRequestComplete`, `aadcloudap!WinHttpRequest::ReceiveResponseTrigger`, `aadcloudap!WinHttpTransport::SendRequestComplete`, `apmon!HttpHelper::GetResourceFromURL`, `apmon!PrintCore::HttpRestChannel::_ReadHttpResponse`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpReceiveResponse(void* hRequest, void* reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | HINTERNET handle returned by WinHttpOpenRequest and sent by WinHttpSendRequest . Wait until WinHttpSendRequest has completed for this handle before calling WinHttpReceiveResponse . |
| 1 | `reserved` | `void*` | `in` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_CANNOT_CONNECT`, `ERROR_WINHTTP_CHUNKED_ENCODING_HEADER_SIZE_OVERFLOW`, `ERROR_WINHTTP_CLIENT_AUTH_CERT_NEEDED`, `ERROR_WINHTTP_CONNECTION_ERROR`, `ERROR_WINHTTP_HEADER_COUNT_EXCEEDED`, `ERROR_WINHTTP_HEADER_SIZE_OVERFLOW`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_SERVER_RESPONSE`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_LOGIN_FAILURE`, `ERROR_WINHTTP_NAME_NOT_RESOLVED`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_REDIRECT_FAILED`, `ERROR_WINHTTP_RESEND_REQUEST`, `ERROR_WINHTTP_RESPONSE_DRAIN_OVERFLOW`, `ERROR_WINHTTP_SECURE_FAILURE`, `ERROR_WINHTTP_TIMEOUT`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_PARAMETER`, `ERROR_PRIVILEGE_NOT_HELD`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpReceiveResponse(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpRefreshProxySettings`

**Kind:** `Function` | **Ordinal:** `69` | **RVA:** `0xA3A70` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `WinHttpRefreshProxySettings` in the WinHTTP client networking library (`winhttp.dll`) implements refresh proxy settings; invokes `winhttp!WPP_SF_qD`, `winhttp!WxRefreshProxySettings`, `winhttp!WPP_SF_d`; reports status codes such as `ERROR_IO_PENDING`, `E_INVALIDARG`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qD`, `winhttp!WxRefreshProxySettings`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Callers (2 across corpus):** `wininet!InternetInitializeAutoProxyAsync`, `wininet!InternetInitializeAutoProxySync`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpRefreshProxySettings(void* objectContext, std::uint32_t flags, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpRefreshProxySettings(nullptr, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpRegisterProxyChangeNotification`

**Kind:** `Function` | **Ordinal:** `70` | **RVA:** `0xA3B90` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `WinHttpRegisterProxyChangeNotification` in the WinHTTP client networking library (`winhttp.dll`) registers proxy change notification; invokes `winhttp!WPP_SF_qqq`, `winhttp!WxProxyChangeNotificationRegister`, `winhttp!WPP_SF_d`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~35 decompiled lines.
- **Direct Callees:** `winhttp!WPP_SF_qqq`, `winhttp!WxProxyChangeNotificationRegister`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpRegisterProxyChangeNotification(std::uint64_t ullFlags, void* pfnCallback, void* pvContext, void* hRegistration)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ullFlags` | `std::uint64_t` | `in` | `8/8B` | Bitmask or mode selector (`std::uint64_t`) controlling flags behavior. |
| 1 | `pfnCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `pvContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv context storage. |
| 3 | `hRegistration` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing registration storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpRegisterProxyChangeNotification(0ULL, nullptr, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpResetAutoProxy`

**Kind:** `Function` | **Ordinal:** `71` | **RVA:** `0x848B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpresetautoproxy)

The WinHttpResetAutoProxy function resets the auto-proxy. In `winhttp.dll`, it accepts 2 parameter(s) (`hSession`, `dwFlags`); delegates to `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x20000`; Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`, `rpcrt4!NdrClientCall3`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WPP_SF_qD`, `winhttp!WPP_SF_d`
- **Callers (5 across corpus):** `httpprxm!sub_180004710`, `ncsi!Ncsi::Proxy::Detector::InitializeWinHttp`, `whhelper!HandleWinHttpResetAutoProxy`, `winhttp!WinHttpClientResolver::OnSendRequestComplete`, `wininet!CacheExtensionFreeContentSpace`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpResetAutoProxy(void* hSession, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | A valid HINTERNET WinHTTP session handle returned by a previous call to the WinHttpOpen function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that affects the reset operation. The following flags are supported as defined in the Winhttp.h header file. |

- **Returns:** A code indicating the success or failure of the operation.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_WINHTTP_INCORRECT_HANDLE`, `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `S_OK`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpResetAutoProxy(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpResolverGetProxyForUrl`

**Kind:** `Function` | **Ordinal:** `72` | **RVA:** `0x5EAF0` | **CC:** `stdcall` | **x86 stack:** `28B`

Routine `WinHttpResolverGetProxyForUrl` in the WinHTTP client networking library (`winhttp.dll`) implements resolver get proxy for URL; invokes `winhttp!WxGetProxyForUrl`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_dq`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `kSimd_WinHttpResolverGetProxyForUr_CCD0 & 0x10`, `hr & 0x1FFF0000`, `hr & 0x10000000`, `hr & 0xEFFFFFFF`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`.
- **Direct Callees:** `winhttp!WxGetProxyForUrl`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_dq`, `winhttp!WPP_SF_Dqqqqq`, `winhttp!WxReportSwallowedFatalException`, `ntdll!RtlNtStatusToDosError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `wininet!HTTP_REQUEST_HANDLE_OBJECT::HttpSendRequest_WindowsG`, `wininet!InternalInternetSyncGetProxyForUrlW`, `wininet!InternetGetProxyForUrlInternal`, `wininet!CPreConnectData::ProcessNext`, `wininet!INTERNET_HANDLE_OBJECT::SessionGetProxyForUrl`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpResolverGetProxyForUrl(std::uintptr_t contextValue, void* context, void* context2, void* context3, void* context4, void* context5, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `httpTarget` | `std::uintptr_t` | `in, opt` | `8/4B` | `std::uintptr_t` argument forwarded by `WinHttpResolverGetProxyForUrl` directly into `WPP_SF_Dqqqqq` (slot 0) during WinHTTP session or request processing. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 3 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |
| 4 | `context4` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context4 storage. |
| 5 | `context5` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context5 storage. |
| 6 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `E_UNEXPECTED`, `E_INVALIDARG`, `S_OK`, `ERROR_MORE_DATA`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpResolverGetProxyForUrl(0ULL, nullptr, nullptr, nullptr, nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpSaveProxyCredentials`

**Kind:** `Function` | **Ordinal:** `73` | **RVA:** `0xB08E0` | **CC:** `stdcall` | **x86 stack:** `16B`

Routine `WinHttpSaveProxyCredentials` in the WinHTTP client networking library (`winhttp.dll`) saves proxy credentials; invokes `winhttp!WinHttpSaveProxyCredentialsInternal`, `winhttp!WxReportSwallowedFatalException`.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `winhttp!WinHttpSaveProxyCredentialsInternal`, `winhttp!WxReportSwallowedFatalException`
- **Callers (1 across corpus):** `winhttp!ConnectionSetProxyCredentials`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpSaveProxyCredentials(std::uint32_t authScheme, wchar_t* pszDest, wchar_t* pwszUserName, std::uint8_t* pwszPassword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `authScheme` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying auth scheme. |
| 1 | `pszDest` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dest. |
| 2 | `pwszUserName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for pwsz user name. |
| 3 | `pwszPassword` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pwsz password storage. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
wchar_t pszDestBuf[64]{};
wchar_t pwszUserNameBuf[64]{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSaveProxyCredentials(0U, pszDestBuf, pwszUserNameBuf, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpSendRequest`

**Kind:** `Function` | **Ordinal:** `74` | **RVA:** `0xBC70` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsendrequest)

The WinHttpSendRequest function sends the specified request to the HTTP server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!WxEtwEndActivity`, `ntdll!RtlSetLastWin32Error`, `winhttp!MapHandleToAddress`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::InitBeginSendRequest`, `winhttp!HTTP_REQUEST_HANDLE_OBJECT::SafeGetUsrReq`, `winhttp!DereferenceObject`, `winhttp!GetRootHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (178 across corpus):** `aadauthhelper!WinHttpRequest::BeginSendRequest`, `aadauthhelper!WinHttpTransport::SendRequestMessage`, `aadcloudap!WinHttpRequest::BeginSendRequest`, `aadcloudap!WinHttpTransport::SendRequestMessage`, `apmon!HttpHelper::GetResourceFromURL`, `apmon!PrintCore::HttpRestChannel::_SendHttpRequest`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpSendRequest(void* hRequest, const wchar_t* headers, std::uint32_t dwHeadersLength, void* optional, std::uint32_t dwOptionalLength, std::uint32_t dwTotalLength, std::uintptr_t dwContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | An HINTERNET handle returned by WinHttpOpenRequest . |
| 1 | `headers` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a string that contains the additional headers to append to the request. This parameter can be WINHTTP_NO_ADDITIONAL_HEADERS if there are no additional headers to append. |
| 2 | `dwHeadersLength` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the length, in characters, of the additional headers. If this parameter is -1L and pwszHeaders is not NULL , this function assumes that pwszHeaders is null -terminated, and the length is calculated. |
| 3 | `optional` | `void*` | `in, opt` | `8/4B` | A pointer to a buffer that contains any optional data to send immediately after the request headers. |
| 4 | `dwOptionalLength` | `std::uint32_t` | `in, opt` | `4/4B` | An unsigned long integer value that contains the length, in bytes, of the optional data. |
| 5 | `dwTotalLength` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the length, in bytes, of the total data sent. |
| 6 | `dwContext` | `std::uintptr_t` | `in` | `8/4B` | A pointer to a pointer-sized variable that contains an application-defined value that is passed, with the request handle, to any callback functions. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Error codes are listed in the following table.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_CANNOT_CONNECT`, `ERROR_WINHTTP_CLIENT_AUTH_CERT_NEEDED`, `ERROR_WINHTTP_CONNECTION_ERROR`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_URL`, `ERROR_WINHTTP_LOGIN_FAILURE`, `ERROR_WINHTTP_NAME_NOT_RESOLVED`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_RESPONSE_DRAIN_OVERFLOW`, `ERROR_WINHTTP_SECURE_FAILURE`, `ERROR_WINHTTP_SHUTDOWN`, `ERROR_WINHTTP_TIMEOUT`, `ERROR_WINHTTP_UNRECOGNIZED_SCHEME`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_WINHTTP_RESEND_REQUEST`, `E_INVALIDARG`, `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSendRequest(nullptr, L"", 0U, nullptr, 0U, 0U, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpSetCredentials`

**Kind:** `Function` | **Ordinal:** `75` | **RVA:** `0x1E00` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsetcredentials)

The WinHttpSetCredentials function passes the required authorization credentials to the server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpSetCredentialsInternal`, `ntdll!EtwEventActivityIdControl`, `ntdll!RtlSetLastWin32Error`, `winhttp!McTemplateU0pqqzz_EtwEventWriteTransfer`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_qDDqSSS`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (46 across corpus):** `apmon!PrintCore::HttpRestChannel::_SetCredentialsForAuthen`, `appraiser!OneCore::Base::Telemetry::OneSettingsQuery::Download`, `appraiser!Windows::Compat::Appraiser::Utilities::SendRequest`, `axinstsv!WinHttpDownload::RetrySecureRequest`, `bingonlineservices!sub_18003714C`, `dafipp!PrintCore::HttpRestChannel::_SetCredentialsForAuthen`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpSetCredentials(void* hRequest, std::uint32_t authTargets, std::uint32_t authScheme, const wchar_t* pwszUserName, const wchar_t* pwszPassword, void* pAuthParams)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Valid HINTERNET handle returned by WinHttpOpenRequest . |
| 1 | `authTargets` | `std::uint32_t` | `in` | `4/4B` | An unsigned integer that specifies a flag that contains the authentication target. Can be one of the values in the following table. |
| 2 | `authScheme` | `std::uint32_t` | `in` | `4/4B` | An unsigned integer that specifies a flag that contains the authentication scheme. Must be one of the supported authentication schemes returned from WinHttpQueryAuthSchemes . The following table identifies the possible values. |
| 3 | `pwszUserName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that contains a valid user name. |
| 4 | `pwszPassword` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string that contains a valid password. The password can be blank. |
| 5 | `pAuthParams` | `void*` | `in` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . The following table identifies the error codes returned.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetCredentials(nullptr, 0U, 0U, L"", L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpSetDefaultProxyConfiguration`

**Kind:** `Function` | **Ordinal:** `76` | **RVA:** `0xA2660` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsetdefaultproxyconfiguration)

Use of WinHttpSetDefaultProxyConfiguration is deprecated on Windows 8.1 and newer.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!GlobalDataInitialize`, `ntdll!RtlSetLastWin32Error`, `winhttp!CStringTemplate<char>::~CStringTemplate<char>`, `winhttp!WxCoTaskAllocator::Free`, `winhttp!CreateUiCompatibleStaticProxy`, `winhttp!WX_WIN32_FROM_HR`, `winhttp!CAnsiString::SetStringWWithStrlen`, `winhttp!WriteProxySettings`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `whhelper!SetProxySettings`, `xblauthmanager!ConfigProxySettingFromFile`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpSetDefaultProxyConfiguration(void* pProxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `in` | `8/4B` | A pointer to a variable of type WINHTTP_PROXY_INFO that specifies the default proxy configuration. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetDefaultProxyConfiguration(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpSetOption`

**Kind:** `Function` | **Ordinal:** `77` | **RVA:** `0x21AC0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsetoption)

The WinHttpSetOption function sets an Internet option. In `winhttp.dll`, it accepts 4 parameter(s) (`hInternet`, `dwOption`, `buffer`, `dwBufferLength`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!SetHeapExtensionInterfaces`, `winhttp!GlobalDataInitialize`, `ntdll!RtlSetLastWin32Error`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!GetTraceValue`, `winhttp!WPP_SF_qLqDd`, `winhttp!WinHttpSetOptionInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (357 across corpus):** `aadauthhelper!WinHttpTransport::ApplyConstrainedConnectOptions`, `aadauthhelper!WinHttpRequest::CompleteAutoProxySendRequest`, `aadauthhelper!WinHttpTransport::SetRequestOptions`, `aadcloudap!WinHttpTransport::ApplyConstrainedConnectOptions`, `aadcloudap!WinHttpRequest::CompleteAutoProxySendRequest`, `aadcloudap!WinHttpHandle::SetOption`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpSetOption(void* hInternet, std::uint32_t dwOption, void* buffer, std::uint32_t dwBufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | The HINTERNET handle on which to set data. Be aware that this can be either a Session handle or a Request handle, depending on what option is being set. |
| 1 | `dwOption` | `std::uint32_t` | `in` | `4/4B` | An unsigned long integer value that contains the Internet option to set. This can be one of the Option Flags values. |
| 2 | `buffer` | `void*` | `in` | `8/4B` | A pointer to a buffer that contains the option setting. |
| 3 | `dwBufferLength` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that contains the length of the lpBuffer buffer. The length of the buffer is specified in characters for the following options; for all other options, the length is specified in bytes. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following:
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_INVALID_OPTION`, `ERROR_INVALID_PARAMETER`, `ERROR_WINHTTP_OPTION_NOT_SETTABLE`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetOption(nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpSetProxySettingsPerUser`

**Kind:** `Function` | **Ordinal:** `78` | **RVA:** `0xA3CA0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpSetProxySettingsPerUser` in the WinHTTP client networking library (`winhttp.dll`) configures proxy settings per user; invokes `winhttp!WPP_SF_qD`, `winhttp!WinHttpOpen`, `kernelbase!GetLastError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qD`, `winhttp!WinHttpOpen`, `kernelbase!GetLastError`, `winhttp!GetAutoproxyBinding`, `winhttp!CheckAutoProxyServiceIsRunning`, `rpcrt4!NdrClientCall3`, `winhttp!HandleRpcException`, `winhttp!WinHttpCloseHandle`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `networkproxycsp!sub_1800033D0`, `whhelper!SetAdvProxySettings`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpSetProxySettingsPerUser(std::int32_t fProxySettingsPerUser)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fProxySettingsPerUser` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying proxy settings per user. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `E_UNEXPECTED`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `E_INVALIDARG`, `S_OK`, `ERROR_WINHTTP_SHUTDOWN`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetProxySettingsPerUser(0);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpSetSecureLegacyServersAppCompat`

**Kind:** `Function` | **Ordinal:** `79` | **RVA:** `0xA2810` | **CC:** `stdcall` | **x86 stack:** `0B`

Updates or configures secure legacy servers app compat within the WinHTTP client; operates directly in `winhttp.dll` with `0` parameter(s).

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `void CBNT_WINAPI WinHttpSetSecureLegacyServersAppCompat()`

- **Returns:** None (`void`); does not return a status value.
- **Status and boundary behavior** None (void return; no error channel observed in Build 26340).
```cpp
if (auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetSecureLegacyServersAppCompat(); !res.has_value()) { /* handle load error */ }
```

### `winhttp!WinHttpSetStatusCallback`

**Kind:** `Function` | **Ordinal:** `80` | **RVA:** `0x21CC0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsetstatuscallback)

The WinHttpSetStatusCallback function sets up a callback function that WinHTTP can call as progress is made during an operation.

- **Internal Behavior / Modes:** Dispatches `switch (v20)` across 5 case(s) (incl. `1398957399`, `1415731024`, `1852731203`, `1902465608`, `2037936720`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `winhttp!GlobalDataInitialize`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `winhttp!DereferenceObject`, `ntdll!RtlSetLastWin32Error`, `winhttp!WxEtwSetActivityId`, `winhttp!WxEtwGetActivityId`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (132 across corpus):** `aadauthhelper!WinHttpTransport::~WinHttpTransport`, `aadauthhelper!WinHttpRequest::CloseHandleTrigger`, `aadauthhelper!WinHttpRequest::Initialize`, `aadcloudap!WinHttpTransport::~WinHttpTransport`, `aadcloudap!WinHttpRequest::CloseHandleTrigger`, `aadcloudap!WinHttpRequest::Initialize`
- **Signature:** `void* CBNT_WINAPI WinHttpSetStatusCallback(void* hInternet, void* internetCallback, std::uint32_t dwNotificationFlags, std::uintptr_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | HINTERNET handle for which the callback is to be set. |
| 1 | `internetCallback` | `void*` | `in` | `8/4B` | Pointer to the callback function to call when progress is made. Set this to NULL to remove the existing callback function. For more information about the callback function, see WINHTTP_STATUS_CALLBACK . |
| 2 | `dwNotificationFlags` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that specifies flags to indicate which events activate the callback function. The possible values are as follows. |
| 3 | `dwReserved` | `std::uintptr_t` | `in` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** If successful, returns a pointer to the previously defined status callback function or NULL if there was no previously defined status callback function.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetStatusCallback(nullptr, nullptr, 0U, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpSetTimeouts`

**Kind:** `Function` | **Ordinal:** `81` | **RVA:** `0x24730` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpsettimeouts)

The WinHttpSetTimeouts function sets time-outs involved with HTTP transactions.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `winhttp!DereferenceObject`, `ntdll!EtwEventActivityIdControl`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_qq`, `winhttp!WPP_SF_qqD`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_qdddd`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (84 across corpus):** `aadauthhelper!WinHttpRequest::Initialize`, `aadauthhelper!WinHttpTransport::SetTimeouts`, `aadcloudap!WinHttpRequest::Initialize`, `aadcloudap!WinHttpTransport::SetTimeouts`, `apmon!PrintCore::HttpRestChannel::_HttpConnect`, `bingonlineservices!sub_1800376D0`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpSetTimeouts(void* hInternet, std::int32_t nResolveTimeout, std::int32_t nConnectTimeout, std::int32_t nSendTimeout, std::int32_t nReceiveTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInternet` | `void*` | `in` | `8/4B` | The HINTERNET handle returned by WinHttpOpen or WinHttpOpenRequest . |
| 1 | `nResolveTimeout` | `std::int32_t` | `in` | `4/4B` | A value of type integer that specifies the time-out value, in milliseconds, to use for name resolution. |
| 2 | `nConnectTimeout` | `std::int32_t` | `in` | `4/4B` | A value of type integer that specifies the time-out value, in milliseconds, to use for server connection requests. |
| 3 | `nSendTimeout` | `std::int32_t` | `in` | `4/4B` | A value of type integer that specifies the time-out value, in milliseconds, to use for sending requests. If sending a request takes longer than this time-out value, the send is canceled. The initial value is 30,000 (30 seconds). |
| 4 | `nReceiveTimeout` | `std::int32_t` | `in` | `4/4B` | A value of type integer that specifies the time-out value, in milliseconds, to receive a response to a request. If a response takes longer than this time-out value, the request is canceled. The initial value is 30,000 (30 seconds). |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `S_OK`, `S_FALSE`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpSetTimeouts(nullptr, 0, 0, 0, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpTimeFromSystemTime`

**Kind:** `Function` | **Ordinal:** `82` | **RVA:** `0xCA90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttptimefromsystemtime)

The WinHttpTimeFromSystemTime function formats a date and time according to the HTTP version 1.0 specification.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `ucrtbase!_o__resetstkoflw`, `winhttp!InternetTimeFromSystemTimeA`, `kernelbase!MultiByteToWideChar`, `winhttp!WxEtwEndActivity`, `ntdll!RtlSetLastWin32Error`, `ntdll!RtlFreeHeap`, `winhttp!WPP_SF_qq`, `winhttp!WPP_SF_d`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (17 across corpus):** `cryptnet!InetCreateRequestHeaders`, `mcrecvsrc!sub_180036990`, `qmgr!AddIf_Unmodified_SinceHeader`, `webclnt!DavAddIfModifiedSinceHeader`, `webclnt!DavAsyncCreateQueryParentDirectory`, `webclnt!DavConvertTimeToXml`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpTimeFromSystemTime(const SYSTEMTIME* pst, wchar_t* pwszTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pst` | `const SYSTEMTIME*` | `in` | `8/4B` | A pointer to a SYSTEMTIME structure that contains the date and time to format. |
| 1 | `pwszTime` | `wchar_t*` | `out` | `8/4B` | A pointer to a string buffer that receives the formatted date and time. The buffer should equal to the size, in bytes, of WINHTTP_TIME_FORMAT_BUFSIZE. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. To get extended error information, call GetLastError . Error codes include the following.
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `S_OK`, `EINVAL`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
wchar_t pwszTimeBuf[64]{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpTimeFromSystemTime(nullptr, pwszTimeBuf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpTimeToSystemTime`

**Kind:** `Function` | **Ordinal:** `83` | **RVA:** `0xB1640` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttptimetosystemtime)

The WinHttpTimeToSystemTime function takes an HTTP time/date string and converts it to a SYSTEMTIME structure.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_Sq`, `winhttp!WxStringCchLengthDWordW`, `ucrtbase!_o__resetstkoflw`, `ntdll!RtlAllocateHeap`, `kernelbase!WideCharToMultiByte`, `winhttp!InternetTimeToSystemTimeA`, `kernelbase!GetLastError`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (14 across corpus):** `doclient!`CHttpAgent::QueryRetryAfter'::`1'::catch$3`, `domiprov!`CHttpAgent::QueryRetryAfter'::`1'::catch$3`, `mcrecvsrc!sub_1800CF734`, `mcrecvsrc!sub_1800CFAE8`, `mfnetsrc!sub_180127AEC`, `mfnetsrc!sub_180127EA0`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpTimeToSystemTime(const wchar_t* pwszTime, SYSTEMTIME* pst)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszTime` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated date/time string to convert. This value must use the format defined in section 3.3 of the RFC2616 . |
| 1 | `pst` | `SYSTEMTIME*` | `out` | `8/4B` | Pointer to the SYSTEMTIME structure that receives the converted time. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned is:
- **Possible Error / Status Codes:** `ERROR_WINHTTP_INTERNAL_ERROR`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `EINVAL`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpTimeToSystemTime(L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpUnregisterProxyChangeNotification`

**Kind:** `Function` | **Ordinal:** `84` | **RVA:** `0xA3EE0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `WinHttpUnregisterProxyChangeNotification` in the WinHTTP client networking library (`winhttp.dll`) unregisters proxy change notification; invokes `winhttp!WPP_SF_q`, `winhttp!WxProxyChangeNotificationUnregister`, `winhttp!WPP_SF_d`.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `winhttp!WPP_SF_q`, `winhttp!WxProxyChangeNotificationUnregister`, `winhttp!WPP_SF_d`, `winhttp!WxReportSwallowedFatalException`, `winhttp!WX_WIN32_FROM_HR`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpUnregisterProxyChangeNotification(void* hRegistration)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRegistration` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing registration storage. |

- **Returns:** Returns `std::uint32_t`.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpUnregisterProxyChangeNotification(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketClose`

**Kind:** `Function` | **Ordinal:** `85` | **RVA:** `0xCC650` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketclose)

The WinHttpWebSocketClose function closes a WebSocket connection. In `winhttp.dll`, it accepts 4 parameter(s) (`hWebSocket`, `usStatus`, `pvReason`, `dwReasonLength`); delegates to `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`, `winhttp!WinHttpWebSocketCloseInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Callers (9 across corpus):** `mstscax!CHttpIoRequestWinHttp::CloseAsync`, `mstscax!CHttpIoRequestWinHttp::Shutdown`, `mstscax!CHttpIoRequestWinHttp::StatusCallback`, `rdpbase!CHttpIoRequestWinHttp::CloseAsync`, `rdpbase!CHttpIoRequestWinHttp::Shutdown`, `rdpbase!CHttpIoRequestWinHttp::StatusCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWebSocketClose(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWebSocket` | `void*` | `in` | `8/4B` | Type: HINTERNET Handle to a WebSocket. Note WinHttpWebSocketClose does not close this handle. To close the handle, call WinHttpCloseHandle on hWebSocket once it is no longer needed. |
| 1 | `usStatus` | `std::uint16_t` | `in` | `2/2B` | Type: USHORT A close status code. See WINHTTP_WEB_SOCKET_CLOSE_STATUS for possible values. |
| 2 | `pvReason` | `void*` | `in, opt` | `8/4B` | Type: PVOID A detailed reason for the close. |
| 3 | `dwReasonLength` | `std::uint32_t` | `in` | `4/4B` | Type: DWORD The length of pvReason , in bytes. If pvReason is NULL, this must be 0. This value must be within the range of 0 to 123. |

- **Returns:** Type: DWORD With the following exception, all error codes indicate that the underlying TCP connection has been aborted.
- **Possible Error / Status Codes:** `ERROR_INVALID_OPERATION`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_SERVER_RESPONSE`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketClose(nullptr, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketCompleteUpgrade`

**Kind:** `Function` | **Ordinal:** `86` | **RVA:** `0xCCA40` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketcompleteupgrade)

The WinHttpWebSocketCompleteUpgrade function completes a WebSocket handshake started by WinHttpSendRequest .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `winhttp!WinHttpWebSocketCompleteUpgradeInternal`
- **Callers (3 across corpus):** `mstscax!CHttpIoRequestWinHttp::WebSocketCompleteUpgrade`, `rdpbase!CHttpIoRequestWinHttp::WebSocketCompleteUpgrade`, `rdprelaytransport!CHttpIoRequestWinHttp::WebSocketCompleteUpgrade`
- **Signature:** `void* CBNT_WINAPI WinHttpWebSocketCompleteUpgrade(void* hRequest, std::uintptr_t pContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Type: HINTERNET HTTP request handle used to send a WebSocket handshake. |
| 1 | `pContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Type: DWORD_PTR Context to be associated with the new handle. |

- **Returns:** Type: HINTERNET A new WebSocket handle. If NULL, call GetLastError to determine the cause of failure.
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketCompleteUpgrade(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketQueryCloseStatus`

**Kind:** `Function` | **Ordinal:** `87` | **RVA:** `0xCC730` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketqueryclosestatus)

The WinHttpWebSocketQueryCloseStatus function retrieves the close status sent by a server.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`, `winhttp!WinHttpWebSocketQueryCloseStatusInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Callers (3 across corpus):** `mstscax!CHttpIoRequestWinHttp::StatusCallback`, `rdpbase!CHttpIoRequestWinHttp::StatusCallback`, `rdprelaytransport!CHttpIoRequestWinHttp::StatusCallback`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWebSocketQueryCloseStatus(void* hWebSocket, std::uint16_t* pusStatus, void* pvReason, std::uint32_t dwReasonLength, std::uint32_t* pdwReasonLengthConsumed)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWebSocket` | `void*` | `in` | `8/4B` | Type: HINTERNET Handle to a WebSocket |
| 1 | `pusStatus` | `std::uint16_t*` | `out` | `8/4B` | Type: USHORT* A pointer to a close status code that will be filled upon return. See WINHTTP_WEB_SOCKET_CLOSE_STATUS for possible values. |
| 2 | `pvReason` | `void*` | `out` | `8/4B` | Type: PVOID A pointer to a buffer that will receive a close reason on return. |
| 3 | `dwReasonLength` | `std::uint32_t` | `in` | `4/4B` | Type: DWORD The length of the pvReason buffer, in bytes. |
| 4 | `pdwReasonLengthConsumed` | `std::uint32_t*` | `out` | `8/4B` | Type: DWORD* The number of bytes consumed. If pvReason is NULL and dwReasonLength is 0, pdwReasonLengthConsumed will contain the size of the buffer that needs to be allocated by the calling application. |

- **Returns:** Type: DWORD NO_ERROR on success. Otherwise an error code.
- **Possible Error / Status Codes:** `NO_ERROR`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_OPERATION`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t pdwReasonLengthConsumedVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketQueryCloseStatus(nullptr, nullptr, nullptr, 0U, &pdwReasonLengthConsumedVal);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketReceive`

**Kind:** `Function` | **Ordinal:** `88` | **RVA:** `0x1E880` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketreceive)

The WinHttpWebSocketReceive function receives data from a WebSocket connection.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!HANDLE_OBJECT::IsValid`, `winhttp!HANDLE_OBJECT::Reference`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WxEtwSetActivityId`, `winhttp!WEB_SOCKET_HANDLE_OBJECT::ShouldStartBackgroundReceive`, `winhttp!WEB_SOCKET_HANDLE_OBJECT::EndReceive`, `winhttp!WEB_SOCKET_HANDLE_OBJECT::CompleteSynchronousReceive`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (3 across corpus):** `mstscax!CHttpIoRequestWinHttp::IoReadDataAsync`, `rdpbase!CHttpIoRequestWinHttp::IoReadDataAsync`, `rdprelaytransport!CHttpIoRequestWinHttp::IoReadDataAsync`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWebSocketReceive(void* hWebSocket, void* pvBuffer, std::uint32_t dwBufferLength, std::uint32_t* pdwBytesRead, void* peBufferType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWebSocket` | `void*` | `in` | `8/4B` | Type: HINTERNET Handle to a WebSocket. |
| 1 | `pvBuffer` | `void*` | `out` | `8/4B` | Type: PVOID Pointer to a buffer to receive the data. |
| 2 | `dwBufferLength` | `std::uint32_t` | `in` | `4/4B` | Type: DWORD Length of pvBuffer , in bytes. |
| 3 | `pdwBytesRead` | `std::uint32_t*` | `out` | `8/4B` | Type: DWORD* Pointer to a DWORD that receives the number of bytes read from the connection at the end of the operation. This is set only if WinHttpWebSocketReceive returns NO_ERROR and the handle was opened in synchronous mode. |
| 4 | `peBufferType` | `void*` | `out` | `8/4B` | Type: WINHTTP_WEB_SOCKET_BUFFER_TYPE * The type of a returned buffer. This is only set if WinHttpWebSocketReceive returns NO_ERROR and the handle was opened in synchronous mode. |

- **Returns:** Type: DWORD NO_ERROR on success. Otherwise an error code.
- **Possible Error / Status Codes:** `NO_ERROR`, `ERROR_INVALID_OPERATION`, `ERROR_INVALID_PARAMETER`, `ERROR_WINHTTP_INVALID_SERVER_RESPONSE`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t pdwBytesReadVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketReceive(nullptr, nullptr, 0U, &pdwBytesReadVal, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketSend`

**Kind:** `Function` | **Ordinal:** `89` | **RVA:** `0xB9A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketsend)

The WinHttpWebSocketSend function sends data over a WebSocket connection.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WinHttpWebSocketSendInternal`, `winhttp!WxEtwEndActivity`, `winhttp!WPP_SF_Dqd`, `winhttp!WPP_SF_d`
- **Callers (3 across corpus):** `mstscax!CHttpIoRequestWinHttp::IoWriteDataAsync`, `rdpbase!CHttpIoRequestWinHttp::IoWriteDataAsync`, `rdprelaytransport!CHttpIoRequestWinHttp::IoWriteDataAsync`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWebSocketSend(void* hWebSocket, std::uint32_t eBufferType, void* pvBuffer, std::uint32_t dwBufferLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWebSocket` | `void*` | `in` | `8/4B` | Type: HINTERNET Handle to a websocket. |
| 1 | `eBufferType` | `std::uint32_t` | `in` | `4/4B` | Type: WINHTTP_WEB_SOCKET_BUFFER_TYPE Type of buffer. Note Do not specify WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE . Use WinHttpWebSocketClose or WinHttpWebSocketShutdown to close the connection. |
| 2 | `pvBuffer` | `void*` | `in` | `8/4B` | Type: PVOID Pointer to a buffer containing the data to send. Can be NULL only if dwBufferLength is 0. |
| 3 | `dwBufferLength` | `std::uint32_t` | `in` | `4/4B` | Type: DWORD Length of pvBuffer . |

- **Returns:** Type: DWORD NO_ERROR on success. Otherwise an error code.
- **Possible Error / Status Codes:** `NO_ERROR`, `ERROR_INVALID_OPERATION`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketSend(nullptr, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWebSocketShutdown`

**Kind:** `Function` | **Ordinal:** `90` | **RVA:** `0xCCF10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwebsocketshutdown)

The WinHttpWebSocketShutdown function sends a close frame to a WebSocket server to close the send channel, but leaves the receive channel open.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!WPP_SF_`, `winhttp!WinHttpWebSocketShutdownInternal`, `winhttp!WPP_SF_d`, `winhttp!WxEtwEndActivity`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWebSocketShutdown(void* hWebSocket, std::uint16_t usStatus, void* pvReason, std::uint32_t dwReasonLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWebSocket` | `void*` | `in` | `8/4B` | Type: HINTERNET Handle to a WebSocket. Note WinHttpWebSocketShutdown does not close this handle. To close the handle, call WinHttpCloseHandle on hWebSocket once it is no longer needed. |
| 1 | `usStatus` | `std::uint16_t` | `in` | `2/2B` | Type: USHORT A close status code. See WINHTTP_WEB_SOCKET_CLOSE_STATUS for possible values. |
| 2 | `pvReason` | `void*` | `in, opt` | `8/4B` | Type: PVOID A detailed reason for the close. |
| 3 | `dwReasonLength` | `std::uint32_t` | `in` | `4/4B` | Type: DWORD The length of pvReason , in bytes. If pvReason is NULL, this must be 0. This value must be within the range of 0 to 123. |

- **Returns:** Type: DWORD With the following exception, all error codes indicate that the underlying TCP connection has been aborted.
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWebSocketShutdown(nullptr, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `winhttp!WinHttpWriteData`

**Kind:** `Function` | **Ordinal:** `91` | **RVA:** `0x16A40` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winhttp/nf-winhttp-winhttpwritedata)

The WinHttpWriteData function writes request data to an HTTP server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `winhttp!HANDLE_OBJECT::IsValid`, `ntdll!EtwEventActivityIdControl`, `kernelbase!GetTickCount`, `kernel32!GetCurrentProcessId`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `winhttp!HTTP_USER_REQUEST::WriteData`, `ntdll!RtlSetLastWin32Error`, `winhttp!WPP_SF_d`, `winhttp!WPP_SF_q`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (53 across corpus):** `apmon!PrintCore::HttpRestChannel::_WriteHttpData`, `bingonlineservices!sub_180032FAC`, `bingonlineservices!sub_180033208`, `bingonlineservices!sub_180035088`, `dafipp!PrintCore::HttpRestChannel::_WriteHttpData`, `dafmcp!PrintCore::HttpRestChannel::_WriteHttpData`
- **Signature:** `std::int32_t CBNT_WINAPI WinHttpWriteData(void* hRequest, const void* buffer, std::uint32_t dwNumberOfBytesToWrite, std::uint32_t* numberOfBytesWritten)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hRequest` | `void*` | `in` | `8/4B` | Valid HINTERNET handle returned by WinHttpOpenRequest . Wait until WinHttpSendRequest has completed before calling this function. |
| 1 | `buffer` | `const void*` | `in` | `8/4B` | Pointer to a buffer that contains the data to be sent to the server. Be sure that this buffer remains valid until after WinHttpWriteData completes. |
| 2 | `dwNumberOfBytesToWrite` | `std::uint32_t` | `in` | `4/4B` | Unsigned long integer value that contains the number of bytes to be written to the file. |
| 3 | `numberOfBytesWritten` | `std::uint32_t*` | `out` | `8/4B` | Pointer to an unsigned long integer variable that receives the number of bytes written to the buffer. |

- **Returns:** Returns TRUE if successful, or FALSE otherwise. For extended error information, call GetLastError . Among the error codes returned are:
- **Possible Error / Status Codes:** `ERROR_WINHTTP_CONNECTION_ERROR`, `ERROR_WINHTTP_INCORRECT_HANDLE_STATE`, `ERROR_WINHTTP_INCORRECT_HANDLE_TYPE`, `ERROR_WINHTTP_INTERNAL_ERROR`, `ERROR_WINHTTP_OPERATION_CANCELLED`, `ERROR_WINHTTP_TIMEOUT`, `ERROR_NOT_ENOUGH_MEMORY`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
std::uint32_t numberOfBytesWrittenVal{};
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWriteData(nullptr, nullptr, 0U, &numberOfBytesWrittenVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `winhttp!WinHttpWriteProxySettings`

**Kind:** `Function` | **Ordinal:** `92` | **RVA:** `0xA3FA0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `WinHttpWriteProxySettings` in the WinHTTP client networking library (`winhttp.dll`) writes proxy settings; invokes `winhttp!WPP_SF_qlq`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`; reports status codes such as `E_INVALIDARG`.

- **Internal Behavior / Modes:** Marshals arguments over RPC client stub (`NdrClientCall*`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `winhttp!WPP_SF_qlq`, `winhttp!WinHttpEtwSetActivityIdFromHandle`, `winhttp!MapHandleToAddress`, `winhttp!RGetHandleType`, `winhttp!GetAutoproxyBinding`, `winhttp!CheckAutoProxyServiceIsRunning`, `rpcrt4!NdrClientCall3`, `winhttp!HandleRpcException`, `winhttp!HANDLE_OBJECT::Dereference`, `winhttp!WPP_SF_d`
- **Callers (6 across corpus):** `networkproxycsp!sub_1800033D0`, `rasapi32!RasSetInternetOptions`, `rasapi32!RasRestoreDefaultLegacyProxySettings`, `whhelper!SetAdvProxySettings`, `wininet!ReadProxySettings`, `wininet!WriteProxySettings`
- **Signature:** `std::uint32_t CBNT_WINAPI WinHttpWriteProxySettings(void* hSession, std::int32_t fForceUpdate, void* pWinHttpProxySettings)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSession` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing session storage. |
| 1 | `fForceUpdate` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying force update. |
| 2 | `pWinHttpProxySettings` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing win http proxy settings storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::WinHttp::InvokeWinHttpWriteProxySettings(nullptr, 0, nullptr);
if (res.has_value()) { /* consume *res */ }
```
