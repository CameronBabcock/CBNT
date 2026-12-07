# CBNT Tier 3 `rpcrt4.dll` Reference (`RpcRt4Exports.h` — `557` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `rpcrt4.dll` (`CbNt::Layers::RpcRt4`).

**Total Documented Entries:** `557` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `rpcrt4!Ordinal_1000`

**Kind:** `OrdinalOnly` | **Ordinal:** `1000` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_1000`) in `rpcrt4.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_1000()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeOrdinal_1000(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!CStdStubBuffer_AddRef`

**Kind:** `Function` | **Ordinal:** `1022` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_addref)

[CStdStubBuffer_AddRef is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_AddRef function implements the IRpcStubBuffer::AddRef method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_AddRef_0`, `catsrvps!CStdStubBuffer_AddRef`, `certcli!CStdStubBuffer_AddRef_0`, `chakra!CStdStubBuffer_AddRef_0`, `comsvcs!CStdStubBuffer_AddRef_0`, `ddp_ps!CStdStubBuffer_AddRef`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer_AddRef(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_AddRef(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_Connect`

**Kind:** `Function` | **Ordinal:** `1023` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_connect)

[CStdStubBuffer_Connect is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Connect function implements the IRpcStubBuffer::Connect method and connects the server object to the stub.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_Connect_0`, `catsrvps!CStdStubBuffer_Connect`, `certcli!CStdStubBuffer_Connect_0`, `chakra!CStdStubBuffer_Connect_0`, `comsvcs!CStdStubBuffer_Connect_0`, `ddp_ps!CStdStubBuffer_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_Connect(void* arg1, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_Connect(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_CountRefs`

**Kind:** `Function` | **Ordinal:** `1024` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_countrefs)

[CStdStubBuffer_CountRefs is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_CountRefs function implements the IRpcStubBuffer::CountRefs method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_CountRefs_0`, `catsrvps!CStdStubBuffer_CountRefs`, `certcli!CStdStubBuffer_CountRefs_0`, `chakra!CStdStubBuffer_CountRefs_0`, `comsvcs!CStdStubBuffer_CountRefs_0`, `ddp_ps!CStdStubBuffer_CountRefs`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer_CountRefs(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns the number of server objects connected to the stub.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_CountRefs(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_DebugServerQueryInterface`

**Kind:** `Function` | **Ordinal:** `1025` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_debugserverqueryinterface)

[CStdStubBuffer_DebugServerQueryInterface is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_DebugServerQueryInterface function implements the IRpcStubBuffer::DebugServerQueryInterface method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_DebugServerQueryInterface_0`, `catsrvps!CStdStubBuffer_DebugServerQueryInterface`, `certcli!CStdStubBuffer_DebugServerQueryInterface_0`, `chakra!CStdStubBuffer_DebugServerQueryInterface_0`, `comsvcs!CStdStubBuffer_DebugServerQueryInterface_0`, `ddp_ps!CStdStubBuffer_DebugServerQueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_DebugServerQueryInterface(void* arg1, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `ppv` | `void**` | `out` | `8/4B` | Pointer to a pointer to the interface of the server object that is connected to the stub. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_DebugServerQueryInterface(nullptr, &ppvOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_DebugServerRelease`

**Kind:** `Function` | **Ordinal:** `1026` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_debugserverrelease)

[CStdStubBuffer_DebugServerRelease is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_DebugServerRelease function implements the IRpcStubBuffer::DebugServerRelease method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_DebugServerRelease_0`, `catsrvps!CStdStubBuffer_DebugServerRelease`, `certcli!CStdStubBuffer_DebugServerRelease_0`, `chakra!CStdStubBuffer_DebugServerRelease_0`, `comsvcs!CStdStubBuffer_DebugServerRelease_0`, `ddp_ps!CStdStubBuffer_DebugServerRelease`
- **Signature:** `void CBNT_WINAPI CStdStubBuffer_DebugServerRelease(void* arg1, void* pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pv` | `void*` | `in` | `8/4B` | Pointer to the interface to release. The interface pointer comes from a call to the CStdStubBuffer_DebugServerQueryInterface method. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_DebugServerRelease(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!CStdStubBuffer_Disconnect`

**Kind:** `Function` | **Ordinal:** `1027` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_disconnect)

[CStdStubBuffer_Disconnect is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Disconnect function implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_Disconnect_0`, `catsrvps!CStdStubBuffer_Disconnect`, `certcli!CStdStubBuffer_Disconnect_0`, `chakra!CStdStubBuffer_Disconnect_0`, `comsvcs!CStdStubBuffer_Disconnect_0`, `ddp_ps!CStdStubBuffer_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdStubBuffer_Disconnect(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!CStdStubBuffer_Invoke`

**Kind:** `Function` | **Ordinal:** `1028` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_invoke)

[CStdStubBuffer_Invoke is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Invoke function implements the IRpcStubBuffer::Invoke method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_Invoke_0`, `catsrvps!CStdStubBuffer_Invoke`, `certcli!CStdStubBuffer_Invoke_0`, `chakra!CStdStubBuffer_Invoke_0`, `comsvcs!CStdStubBuffer_Invoke_0`, `ddp_ps!CStdStubBuffer_Invoke`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_Invoke(void* arg1, void* pRpcMsg, void* pRpcChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer to the RPCOLEMESSAGE structure. On input, the structure contains the marshalled input parameters. On output, the structure contains the marshalled output and return values. |
| 2 | `pRpcChannelBuffer` | `void*` | `in` | `8/4B` | Interface pointer to an IRpcChannelBuffer object. Channel used for communication between the client and server. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_Invoke(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_IsIIDSupported`

**Kind:** `Function` | **Ordinal:** `1029` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_isiidsupported)

[CStdStubBuffer_IsIIDSupported is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_IsIIDSupported function implements the IRpcStubBuffer::IsIIDSupported method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_IsIIDSupported_0`, `catsrvps!CStdStubBuffer_IsIIDSupported`, `certcli!CStdStubBuffer_IsIIDSupported_0`, `chakra!CStdStubBuffer_IsIIDSupported_0`, `comsvcs!CStdStubBuffer_IsIIDSupported_0`, `ddp_ps!CStdStubBuffer_IsIIDSupported`
- **Signature:** `void* CBNT_WINAPI CStdStubBuffer_IsIIDSupported(void* arg1, const void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID being tested for support. |

- **Returns:** If the IID is supported, returns a pointer to the IRpcStubBuffer object associated with the IID.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_IsIIDSupported(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!CStdStubBuffer_QueryInterface`

**Kind:** `Function` | **Ordinal:** `1030` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_queryinterface)

[CStdStubBuffer_QueryInterface is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_QueryInterface function implements the IRpcStubBuffer::QueryInterface method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (38 across corpus):** `blb_ps!CStdStubBuffer_QueryInterface_0`, `catsrvps!CStdStubBuffer_QueryInterface`, `certcli!CStdStubBuffer_QueryInterface_0`, `chakra!CStdStubBuffer_QueryInterface_0`, `comsvcs!CStdStubBuffer_QueryInterface_0`, `ddp_ps!CStdStubBuffer_QueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_QueryInterface(void* arg1, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or NULL when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeCStdStubBuffer_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!CreateProxyFromTypeInfo`

**Kind:** `Function` | **Ordinal:** `1031` | **CC:** `stdcall` | **x86 stack:** `20B`

Creates proxy from type info; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `oleaut32!CreateRealProxy`
- **Signature:** `std::int32_t CBNT_WINAPI CreateProxyFromTypeInfo(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3, std::uintptr_t arg4, std::uintptr_t arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |
| 4 | `arg5` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg5. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCreateProxyFromTypeInfo(0ULL, 0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!CreateStubFromTypeInfo`

**Kind:** `Function` | **Ordinal:** `1032` | **CC:** `stdcall` | **x86 stack:** `16B`

Creates stub from type info; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `oleaut32!Invoke@CUnivStubWrapper`
- **Signature:** `std::int32_t CBNT_WINAPI CreateStubFromTypeInfo(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3, std::uintptr_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeCreateStubFromTypeInfo(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!DceErrorInqTextA`

**Kind:** `Function` | **Ordinal:** `1033` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-dceerrorinqtexta)

The DceErrorInqText function returns the message text for a status code.

- **Direct Callees:** `kernelbase!FormatMessageA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI DceErrorInqTextA(std::int32_t rpcStatus, std::uint8_t* errorText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcStatus` | `std::int32_t` | `in` | `4/4B` | Status code to convert to a text string. |
| 1 | `errorText` | `std::uint8_t*` | `in` | `8/4B` | Returns the text corresponding to the error code. |

- **Returns:** This function returns RPC_S_OK if it is successful, or an error code if not. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_MORE_DATA`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SOME_NOT_MAPPED`, `ERROR_RETURN_ADDRESS_HIJACK_ATTEMPT`, `ERROR_NOT_SUPPORTED`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_OVERFLOW`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeDceErrorInqTextA(0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!DceErrorInqTextW`

**Kind:** `Function` | **Ordinal:** `1034` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-dceerrorinqtextw)

The DceErrorInqText function returns the message text for a status code.

- **Direct Callees:** `kernelbase!FormatMessageW`
- **Signature:** `std::int32_t CBNT_WINAPI DceErrorInqTextW(std::int32_t rpcStatus, std::uint16_t* errorText)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcStatus` | `std::int32_t` | `in` | `4/4B` | Status code to convert to a text string. |
| 1 | `errorText` | `std::uint16_t*` | `in` | `8/4B` | Returns the text corresponding to the error code. |

- **Returns:** This function returns RPC_S_OK if it is successful, or an error code if not. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeDceErrorInqTextW(0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!DllGetClassObject`

**Kind:** `Function` | **Ordinal:** `1035` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-dllgetclassobject)

Retrieves the class object from a DLL object handler or object application. OLE does not provide this function. DLLs that support the OLE Component Object Model (COM) must implement DllGetClassObject in OLE object handlers or DLL applications.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI DllGetClassObject(const void* rclsid, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID that will associate the correct data and code. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface that the caller is to use to communicate with the class object. Usually, this is IID_IClassFactory (defined in the OLE headers as the interface identifier for IClassFactory ). |
| 2 | `ppv` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer. If an error occurs, the interface pointer is NULL . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CLASS_E_CLASSNOTAVAILABLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeDllGetClassObject(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!DllRegisterServer`

**Kind:** `Function` | **Ordinal:** `1036` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/olectl/nf-olectl-dllregisterserver)

Instructs an in-process server to create its registry entries for all classes supported in this server module.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI DllRegisterServer()`

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeDllRegisterServer();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!IUnknown_AddRef_Proxy`

**Kind:** `Function` | **Ordinal:** `1037` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/unknwnbase/nf-unknwnbase-iunknown_addref_proxy)

[IUnknown_AddRef_Proxy is not supported and may be altered or unavailable in the future.] The IUnknown_AddRef_Proxy function implements the AddRef method for all interface proxies.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (99 across corpus):** `actxprxy!IUnknown_AddRef_Proxy_0`, `appvclientps!IUnknown_AddRef_Proxy`, `bitsproxy!IUnknown_AddRef_Proxy_0`, `blb_ps!IUnknown_AddRef_Proxy_0`, `catsrvps!IUnknown_AddRef_Proxy`, `cdp!IUnknown_AddRef_Proxy_0`
- **Signature:** `std::uint32_t CBNT_WINAPI IUnknown_AddRef_Proxy(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the proxy object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeIUnknown_AddRef_Proxy(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!IUnknown_QueryInterface_Proxy`

**Kind:** `Function` | **Ordinal:** `1038` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/unknwnbase/nf-unknwnbase-iunknown_queryinterface_proxy)

[IUnknown_QueryInterface_Proxy is not supported and may be altered or unavailable in the future.] The IUnknown_QueryInterface_Proxy function implements the QueryInterface method for all interface proxies.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (99 across corpus):** `actxprxy!IUnknown_QueryInterface_Proxy_0`, `appvclientps!IUnknown_QueryInterface_Proxy`, `bitsproxy!IUnknown_QueryInterface_Proxy_0`, `blb_ps!IUnknown_QueryInterface_Proxy_0`, `catsrvps!IUnknown_QueryInterface_Proxy`, `cdp!IUnknown_QueryInterface_Proxy_0`
- **Signature:** `std::int32_t CBNT_WINAPI IUnknown_QueryInterface_Proxy(void* arg1, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the proxy object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or null when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeIUnknown_QueryInterface_Proxy(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!IUnknown_Release_Proxy`

**Kind:** `Function` | **Ordinal:** `1039` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/unknwnbase/nf-unknwnbase-iunknown_release_proxy)

[IUnknown_Release_Proxy is not supported and may be altered or unavailable in the future.] The IUnknown_Release_Proxy function implements the Release method for all interface proxies.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (99 across corpus):** `actxprxy!IUnknown_Release_Proxy_0`, `appvclientps!IUnknown_Release_Proxy`, `bitsproxy!IUnknown_Release_Proxy_0`, `blb_ps!IUnknown_Release_Proxy_0`, `catsrvps!IUnknown_Release_Proxy`, `cdp!IUnknown_Release_Proxy_0`
- **Signature:** `std::uint32_t CBNT_WINAPI IUnknown_Release_Proxy(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the proxy object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeIUnknown_Release_Proxy(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcAllocate`

**Kind:** `Function` | **Ordinal:** `1040` | **CC:** `stdcall` | **x86 stack:** `4B`

Allocates the target rpcrt4 object; delegates to `rpcrt4!AllocWrapper`, `rpcrt4!PerformRpcInitialization`.

- **Direct Callees:** `rpcrt4!AllocWrapper`, `rpcrt4!PerformRpcInitialization`
- **Callers (128 across corpus):** `combase!BuildMetadataProxyVtbl@ProxyStubBuilder@Marshali`, `combase!BuildMetadataStubVtbl@ProxyStubBuilder@Marshalin`, `combase!BuildStubVtbl@ProxyStubBuilder@Marshaling@Metada`, `combase!CreateForwardProcBuffer`, `combase!CreateStublessProcBuffer`, `combase!CreateVtblFromTypeInfo`
- **Signature:** `void* CBNT_WINAPI I_RpcAllocate(std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of size. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcAllocate(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcAsyncAbortCall`

**Kind:** `Function` | **Ordinal:** `1041` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Async Abort Call`; delegates to `ntdll!RtlAcquireSRWLockExclusive`, `rpcrt4!ThreadSelf`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!AddReference@REFERENCED_OBJECT`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `combase!CallI_RpcAsyncAbortCall@CAsyncCall`, `rpcrt4!Ndr64pAsyncAbortCall`, `rpcrt4!NdrpAsyncAbortCall`.

- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAcquireSRWLockExclusive`, `rpcrt4!ThreadSelf`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!AddReference@REFERENCED_OBJECT`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (4 across corpus):** `combase!CallI_RpcAsyncAbortCall@CAsyncCall`, `rpcrt4!Ndr64pAsyncAbortCall`, `rpcrt4!NdrpAsyncAbortCall`, `rpcrt4!NdrpAsyncHandlePipeError`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcAsyncAbortCall(void* pAsync, std::uint32_t exceptionCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing async storage. |
| 1 | `exceptionCode` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying exception code. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcAsyncAbortCall(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcAsyncSetHandle`

**Kind:** `Function` | **Ordinal:** `1042` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Async Set Handle`; delegates to `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!RpcStringBindingParseW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `combase!CallI_RpcAsyncSetHandle@CAsyncCall`, `combase!SendReceive2@CSyncClientCall`, `combase!ThreadInvokeWorker`.

- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!RpcStringBindingParseW`, `rpcrt4!FreeWrapper`, `rpcrt4!ShouldSkipLogging`, `kernel32!GetCurrentProcessId`, `kernelbase!GetCommandLineW`, `rpcrt4!McTemplateU0zdzj_EtwEventWriteTransfer`, `rpcrt4!PerformRpcInitialization`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (8 across corpus):** `combase!CallI_RpcAsyncSetHandle@CAsyncCall`, `combase!SendReceive2@CSyncClientCall`, `combase!ThreadInvokeWorker`, `rpcrt4!Bind@LRPC_FAST_BINDING_HANDLE`, `rpcrt4!Ndr64AsyncServerWorker`, `rpcrt4!Ndr64AsyncClientCall`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcAsyncSetHandle(void* message, void* pAsync)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |
| 1 | `pAsync` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing async storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcAsyncSetHandle(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBCacheAllocate`

**Kind:** `Function` | **Ordinal:** `1043` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc BCache Allocate`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!Allocate@BCACHE`; invoked by `combase!MulNdrpSetupBeginClientCall`, `combase!Ndr64pCloneInOnlyCorrArgs`, `combase!Ndr64pSetupBeginStubCall`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!Allocate@BCACHE`
- **Callers (43 across corpus):** `combase!MulNdrpSetupBeginClientCall`, `combase!Ndr64pCloneInOnlyCorrArgs`, `combase!Ndr64pSetupBeginStubCall`, `combase!NdrExtInterfacePointerUnmarshall`, `combase!NdrExtNegotiateTransferSyntax`, `combase!NdrExtSetupClientInterface`
- **Signature:** `void* CBNT_WINAPI I_RpcBCacheAllocate(std::uint32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBCacheAllocate(0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBCacheFree`

**Kind:** `Function` | **Ordinal:** `1044` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc BCache Free`; delegates to `rpcrt4!Free@BCACHE`; invoked by `combase!NdrpFreeDcomAsyncMsg`, `rpcrt4!1LRPC_CALLBACK`, `rpcrt4!1LRPC_CCALLBACK`.

- **Direct Callees:** `rpcrt4!Free@BCACHE`
- **Callers (82 across corpus):** `combase!NdrpFreeDcomAsyncMsg`, `rpcrt4!1LRPC_CALLBACK`, `rpcrt4!1LRPC_CCALLBACK`, `rpcrt4!AckAndFreePipeBuffers@LRPC_BASE_CCALL`, `rpcrt4!AckAndFreePipeBuffers@LRPC_SCALL`, `rpcrt4!ActuallyDoBinding@OSF_CCONNECTION`
- **Signature:** `void CBNT_WINAPI I_RpcBCacheFree(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBCacheFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcBindingCopy`

**Kind:** `Function` | **Ordinal:** `1045` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Copy`; delegates to `rpcrt4!PerformRpcInitialization`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingCopy(void* sourceBinding, void* destinationBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceBinding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing source binding storage. |
| 1 | `destinationBinding` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing destination binding storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingCopy(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingCreateNP`

**Kind:** `Function` | **Ordinal:** `1046` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Create NP`; delegates to `rpcrt4!PerformRpcInitialization`, `ntdll!_wcsnicmp`, `rpcrt4!DuplicateString2`, `rpcrt4!AllocWrapper`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`; invoked by `logoncli!LOGONSRV_HANDLE_bind`, `logoncli!NlRpcpBindRpc`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!_wcsnicmp`, `rpcrt4!DuplicateString2`, `rpcrt4!AllocWrapper`, `ntdll!memmove`, `kernelbase!GetComputerNameExW`, `rpcrt4!RpcStringBindingComposeW`, `rpcrt4!RpcBindingFromStringBindingW`, `rpcrt4!RpcStringFreeW`, `rpcrt4!FreeWrapper`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `logoncli!LOGONSRV_HANDLE_bind`, `logoncli!NlRpcpBindRpc`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingCreateNP(std::uint16_t* serverName, std::uint16_t* serviceName, std::uint16_t* networkOptions, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverName` | `std::uint16_t*` | `out, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for server name. |
| 1 | `serviceName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for service name. |
| 2 | `networkOptions` | `std::uint16_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint16_t*`) controlling network options behavior. |
| 3 | `binding` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving binding on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `ERROR_MORE_DATA`, `ERROR_INVALID_PARAMETER`, `ERROR_GEN_FAILURE`, `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_INTERNAL_ERROR`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_ENVVAR_NOT_FOUND`, `RPC_S_OK`, `RPC_S_INVALID_STRING_UUID`, `STATUS_INVALID_PARAMETER`, `STATUS_UNSUCCESSFUL`, `STATUS_BUFFER_OVERFLOW`, `STATUS_OBJECT_NAME_NOT_FOUND`, `STATUS_ACCESS_DENIED`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_VARIABLE_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingCreateNP(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingHandleToAsyncHandle`

**Kind:** `Function` | **Ordinal:** `1047` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Handle To Async Handle`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingHandleToAsyncHandle(void* binding, void** asyncHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `asyncHandle` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned async handle. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
void* asyncHandleOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingHandleToAsyncHandle(nullptr, &asyncHandleOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqClientTokenAttributes`

**Kind:** `Function` | **Ordinal:** `1048` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Client Token Attributes`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`; invoked by `lsasrv!LsapDbRequestAccessObject`, `lsasrv!LsapDbResolveIsolatedNameForAAD`, `lsasrv!LsapGetRpcClientLUIDAndToken`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (6 across corpus):** `lsasrv!LsapDbRequestAccessObject`, `lsasrv!LsapDbResolveIsolatedNameForAAD`, `lsasrv!LsapGetRpcClientLUIDAndToken`, `lsasrv!LsapLookupSids`, `lsasrv!LsaIRetrieveCurrentUserSid`, `lsasrv!LsarGetUserName`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqClientTokenAttributes(void* binding, void* tokenId, void* authenticationId, void* modifiedId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `tokenId` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving token id on output. |
| 2 | `authenticationId` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving authentication id on output. |
| 3 | `modifiedId` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving modified id on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_ACCESS_DENIED`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqClientTokenAttributes(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqCurrentModifiedId`

**Kind:** `Function` | **Ordinal:** `1001` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Current Modified Id`.

- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcBindingInqCurrentModifiedId(HANDLE* threadContext, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `threadContext` | `HANDLE*` | `out, opt` | `8/4B` | Pointer (`HANDLE*`) to caller-supplied storage receiving thread context on output. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
HANDLE threadContextVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqCurrentModifiedId(&threadContextVal, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqDynamicEndpoint`

**Kind:** `Forwarded` | **Ordinal:** `1049` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `RPCRT4.I_RpcBindingInqDynamicEndpointW`

PE export forwarder `rpcrt4!I_RpcBindingInqDynamicEndpoint` forwarding directly to `RPCRT4.I_RpcBindingInqDynamicEndpointW`.

- **Direct Callees:** `rpcrt4!I_RpcBindingInqDynamicEndpointW`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqDynamicEndpoint(void* binding, void* dynamicEndpoint)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `dynamicEndpoint` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dynamic endpoint storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqDynamicEndpoint(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqDynamicEndpointA`

**Kind:** `Function` | **Ordinal:** `1050` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Dynamic Endpoint A`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqDynamicEndpointA(void* binding, void* dynamicEndpoint)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `dynamicEndpoint` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dynamic endpoint storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqDynamicEndpointA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqDynamicEndpointW`

**Kind:** `Function` | **Ordinal:** `1051` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Dynamic Endpoint W`; delegates to `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!PerformRpcInitialization`; invoked by `rpcrt4!BindingAndIfToTower`.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!PerformRpcInitialization`
- **Callers (1 across corpus):** `rpcrt4!BindingAndIfToTower`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqDynamicEndpointW(void* binding, void* dynamicEndpoint)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `dynamicEndpoint` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dynamic endpoint storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqDynamicEndpointW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqLocalClientPID`

**Kind:** `Function` | **Ordinal:** `1052` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdcep/nf-rpcdcep-i_rpcbindinginqlocalclientpid)

[The I_RpcBindingInqLocalClientPID function is available for use in the operating systems specified in the Requirements section. Instead, call RpcServerInqCallAttributes .] The I_RpcBindingInqLocalClientPID function obtains a client process ID.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`
- **Callers (261 across corpus):** `activationmanager!GetCallingProcessId@UserAwareCallerIdentity`, `appcontracts!GetCallingProcessId@UserAwareCallerIdentity`, `appcontracts!New@ContractBrokerStreamSupport`, `appinfo!sub_18000ADF0`, `appinfo!sub_18000B7B0`, `apxsvc!sub_180006660`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqLocalClientPID(void* binding, std::uint32_t* pid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | RPC_BINDING_HANDLE that specifies the binding handle for an explicit RPC binding from the client to a server application. |
| 1 | `pid` | `std::uint32_t*` | `out` | `8/4B` | Contains the process ID of the client that issued the call upon return. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`
```cpp
std::uint32_t pidVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqLocalClientPID(nullptr, &pidVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqMarshalledTargetInfo`

**Kind:** `Function` | **Ordinal:** `1053` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Marshalled Target Info`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!GetCallSecurityContext@OSF_CCALL`, `rpcrt4!InqMarshalledTargetInfo@SECURITY_CONTEXT`; invoked by `rpcss!RpcSecurityCallbackFunction@CRpcSecurityCallback`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!GetCallSecurityContext@OSF_CCALL`, `rpcrt4!InqMarshalledTargetInfo@SECURITY_CONTEXT`
- **Callers (1 across corpus):** `rpcss!RpcSecurityCallbackFunction@CRpcSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqMarshalledTargetInfo(void* binding, std::uint32_t* marshalledTargetInfoSize, void* marshalledTargetInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `marshalledTargetInfoSize` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing marshalled target info size storage. |
| 2 | `marshalledTargetInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing marshalled target info storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
std::uint32_t marshalledTargetInfoSizeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqMarshalledTargetInfo(nullptr, &marshalledTargetInfoSizeVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqSecurityContext`

**Kind:** `Function` | **Ordinal:** `1054` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Security Context`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqSecurityContext(void* binding, void** securityContextHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `securityContextHandle` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned security context handle. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
void* securityContextHandleOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqSecurityContext(nullptr, &securityContextHandleOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqSecurityContextKeyInfo`

**Kind:** `Function` | **Ordinal:** `1055` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Security Context Key Info`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`; invoked by `rpcrtremote!FwFilter`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (1 across corpus):** `rpcrtremote!FwFilter`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqSecurityContextKeyInfo(void* binding, void* keyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `keyInfo` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing key info storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqSecurityContextKeyInfo(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqTransportType`

**Kind:** `Function` | **Ordinal:** `1056` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Transport Type`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`; invoked by `apxsvc!sub_180006790`, `audioendpointbuilder!LKDIfCallback`, `audiosrv!AudioSrvRpcIfCallback`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (33 across corpus):** `apxsvc!sub_180006790`, `audioendpointbuilder!LKDIfCallback`, `audiosrv!AudioSrvRpcIfCallback`, `combase!AllowServerORPCDebugging`, `combase!ComInvokeWithLockAndIPID`, `combase!IsServerCallOnLocalTransport`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqTransportType(void* binding, std::uint32_t* type)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `type` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing type storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t typeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqTransportType(nullptr, &typeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingInqWireIdForSnego`

**Kind:** `Function` | **Ordinal:** `1057` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Inq Wire Id For Snego`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!GetCallSecurityContext@OSF_CCALL`, `rpcrt4!GetWireIdForSnego@SECURITY_CONTEXT`; invoked by `rpcss!RpcSecurityCallbackFunction@CRpcSecurityCallback`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!GetCallSecurityContext@OSF_CCALL`, `rpcrt4!GetWireIdForSnego@SECURITY_CONTEXT`
- **Callers (1 across corpus):** `rpcss!RpcSecurityCallbackFunction@CRpcSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingInqWireIdForSnego(void* binding, std::uint8_t* wireId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `wireId` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving wire id on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingInqWireIdForSnego(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingIsClientLocal`

**Kind:** `Function` | **Ordinal:** `1058` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Is Client Local`; delegates to `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`; invoked by `adhsvc!sub_180002F60`, `certprop!RootRpcSecurityCallback`, `cryptbase!SystemFunction029`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (99 across corpus):** `adhsvc!sub_180002F60`, `certprop!RootRpcSecurityCallback`, `cryptbase!SystemFunction029`, `cryptcatsvc!CryptSvcSecurityCallback`, `cryptsvc!CryptSvcSecurityCallback`, `crypttpmeksvc!CryptSvcSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingIsClientLocal(void* bindingHandle, std::uint32_t* clientLocalFlag)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `clientLocalFlag` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing client local flag storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t clientLocalFlagVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingIsClientLocal(nullptr, &clientLocalFlagVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingIsServerLocal`

**Kind:** `Function` | **Ordinal:** `1059` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Is Server Local`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`; invoked by `cryptbase!SystemFunction034`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (1 across corpus):** `cryptbase!SystemFunction034`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingIsServerLocal(void* binding, std::uint32_t* serverLocalFlag)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `serverLocalFlag` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing server local flag storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
std::uint32_t serverLocalFlagVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingIsServerLocal(nullptr, &serverLocalFlagVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingSetPrivateOption`

**Kind:** `Function` | **Ordinal:** `1060` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding Set Private Option`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`; invoked by `combase!InitializeBindingHandle@CChannelHandle`, `combase!SetDoNotDisturb@CChannelHandle`, `combase!SetSuppressWake@CChannelHandle`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (4 across corpus):** `combase!InitializeBindingHandle@CChannelHandle`, `combase!SetDoNotDisturb@CChannelHandle`, `combase!SetSuppressWake@CChannelHandle`, `phoneproviders!_OpenRpcConnectionToApp@Line@VoipProvider`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingSetPrivateOption(void* hBinding, std::uint32_t option, std::uintptr_t optionValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hBinding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `option` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying option. |
| 2 | `optionValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying option value. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingSetPrivateOption(nullptr, 0U, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcBindingToStaticStringBindingW`

**Kind:** `Function` | **Ordinal:** `1061` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Binding To Static String Binding W`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!ToStaticStringBinding@SVR_BINDING_HANDLE`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!ToStaticStringBinding@SVR_BINDING_HANDLE`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcBindingToStaticStringBindingW(void* binding, void** stringBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `stringBinding` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned string binding. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`
```cpp
void* stringBindingOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcBindingToStaticStringBindingW(nullptr, &stringBindingOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcCertProcessAndProvision`

**Kind:** `Function` | **Ordinal:** `1062` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Cert Process And Provision`; delegates to `rpcrt4!IsProcessAndProvisionCertificatePresent`, `rpcrtremote!ProcessAndProvisionCertificate`, `rpcrt4!RPC_STATUSFromHRESULT`; invoked by `rpcrt4!SetAuthInformation@BINDING_HANDLE`.

- **Direct Callees:** `rpcrt4!IsProcessAndProvisionCertificatePresent`, `rpcrtremote!ProcessAndProvisionCertificate`, `rpcrt4!RPC_STATUSFromHRESULT`
- **Callers (1 across corpus):** `rpcrt4!SetAuthInformation@BINDING_HANDLE`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcCertProcessAndProvision(std::uintptr_t arg1, std::uintptr_t arg2, std::uint32_t arg3, std::uint64_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `arg4` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg4 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t arg4Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcCertProcessAndProvision(0ULL, 0ULL, 0U, &arg4Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcClearMutex`

**Kind:** `Function` | **Ordinal:** `1063` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `rpcrt4.dll` around `ntdll!RtlLeaveCriticalSection` (leaves critical section (NtRtlMemory subsystem); delegates to `ntdll!RtlpNotOwnerCriticalSection`, `ntdll!NtSetEventEx`, `ntdll!RtlRaiseStatus`, `ntdll!RtlpWakeByAddress`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`).

- **Synchronization / Locks:** `Critical Section`
- **Direct Callees:** `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtRaiseException`, `NtSetEventEx`, `NtSetInformationThread`
- **Callers (14 across corpus):** `combase!CacheRegister`, `combase!GetTemplateForwardVtbl`, `combase!GetTemplateVtbl`, `combase!GetVtbl`, `combase!NdrOleCreateStubFromFileInfo`, `combase!NdrpInitializeForwardVtbl`
- **Signature:** `void CBNT_WINAPI I_RpcClearMutex(void* mutex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mutex` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mutex storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_RESOURCE_NOT_OWNED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcClearMutex(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcCompleteAndFree`

**Kind:** `Function` | **Ordinal:** `1064` | **CC:** `stdcall` | **x86 stack:** `12B`

Completes and free; delegates to `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!ForceCallFailure@LRPC_FAST_CCALL`, `rpcrt4!RpcAsyncCompleteCall`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!ForceCallFailure@LRPC_FAST_CCALL`, `rpcrt4!RpcAsyncCompleteCall`, `rpcrt4!RpcBindingFree`, `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcCompleteAndFree(void* buffer, std::uint32_t status, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 1 | `status` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying status. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ASYNC_HANDLE`, `RPC_S_ASYNC_CALL_PENDING`, `RPC_S_CALL_CANCELLED`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcCompleteAndFree(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcDeleteMutex`

**Kind:** `Function` | **Ordinal:** `1065` | **CC:** `stdcall` | **x86 stack:** `4B`

Deletes mutex; delegates to `rpcrt4!_GMUTEX`.

- **Direct Callees:** `rpcrt4!_GMUTEX`
- **Signature:** `void CBNT_WINAPI I_RpcDeleteMutex(void* mutex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mutex` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing mutex storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcDeleteMutex(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcEnableWmiTrace`

**Kind:** `Function` | **Ordinal:** `1066` | **CC:** `stdcall` | **x86 stack:** `8B`

Minimal stub routine in `rpcrt4.dll` that immediately returns constant `0` without invoking lower-layer APIs.

- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcEnableWmiTrace(std::uintptr_t arg1, std::uint64_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg2 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t arg2Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcEnableWmiTrace(0ULL, &arg2Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcExceptionFilter`

**Kind:** `Function` | **Ordinal:** `1067` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Exception Filter`; delegates to `rpcrt4!RpcpIsFatalError`; invoked by `accountaccessor!sub_1800304D2`, `accountsrt!sub_18003A90C`, `acgenral!`AicLaunchAdminProcess'::`1'::filt$0`.

- **Direct Callees:** `rpcrt4!RpcpIsFatalError`
- **Callers (1,991 across corpus):** `accountaccessor!sub_1800304D2`, `accountsrt!sub_18003A90C`, `acgenral!`AicLaunchAdminProcess'::`1'::filt$0`, `activationmanager!`AicLaunchProcessWithIdentity'::`1'::filt$0`, `advapi32!CloseEventLog_Client$filt$0`, `advapi32!DeregisterEventSource_Client$filt$0`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcExceptionFilter(std::uint32_t exceptionCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `exceptionCode` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying exception code. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcExceptionFilter(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcFilterDCOMActivation`

**Kind:** `Function` | **Ordinal:** `1068` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Filter DCOMActivation`; delegates to `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!FwExtCliConnectToBFEIfNecessary`, `rpcrt4!FwFilter@OSF_SCALL`; invoked by `rpcss!IsTCPPortOpen`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!FwExtCliConnectToBFEIfNecessary`, `rpcrt4!FwFilter@OSF_SCALL`
- **Callers (1 across corpus):** `rpcss!IsTCPPortOpen`
- **Signature:** `std::uint32_t CBNT_WINAPI I_RpcFilterDCOMActivation(void* arg1, void* arg2, std::uint16_t arg3, std::uint16_t* arg4, std::int32_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying arg3. |
| 3 | `arg4` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg4. |
| 4 | `arg5` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg5 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t arg5Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFilterDCOMActivation(nullptr, nullptr, 0U, nullptr, &arg5Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcFixTransferSyntax`

**Kind:** `Function` | **Ordinal:** `1002` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Fix Transfer Syntax`.

- **Signature:** `void CBNT_WINAPI I_RpcFixTransferSyntax(void* rpcMessage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcMessage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc message storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFixTransferSyntax(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcFree`

**Kind:** `Function` | **Ordinal:** `1069` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases the target rpcrt4 object.

- **Signature:** `void CBNT_WINAPI I_RpcFree(void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcFreeBuffer`

**Kind:** `Function` | **Ordinal:** `1070` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases buffer.

- **Direct Callees:** `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`
- **Callers (5 across corpus):** `combase!1CMessageCall`, `combase!ClientFreeRpcBuffer@CMessageCall`, `combase!Finalize@StandardComClientCall`, `combase!RpcSendRequest@CAsyncCall`, `rpcrt4!Ndr64pClientFinally`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcFreeBuffer(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFreeBuffer(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcFreePipeBuffer`

**Kind:** `Function` | **Ordinal:** `1071` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases pipe buffer.

- **Callers (1 across corpus):** `rpcrt4!NdrMarkNextActivePipe`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcFreePipeBuffer(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFreePipeBuffer(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcFreeSystemHandle`

**Kind:** `Function` | **Ordinal:** `1072` | **CC:** `stdcall` | **x86 stack:** `8B`

Releases system handle; delegates to `kernelbase!CloseHandle`, `ws2_32!closesocket`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Handle & 0xFFFFFFFC`.
- **Direct Callees:** `kernelbase!CloseHandle`, `ws2_32!closesocket`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (7 across corpus):** `combase!1MarshaledHandleStorage`, `combase!DuplicateSystemHandleCommon`, `combase!FreeSystemHandle@CCtxChnl`, `combase!SetSystemHandle@CCtxCall`, `combase!SetSystemHandle@CMessageCall`, `rpcrt4!Ndr64SystemHandleMarshall`
- **Signature:** `void CBNT_WINAPI I_RpcFreeSystemHandle(std::uint8_t type, void* handle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `type` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying type. |
| 1 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `SOCKET_ERROR`, `WSANOTINITIALISED`, `WSAENETDOWN`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFreeSystemHandle(0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcFreeSystemHandleCollection`

**Kind:** `Function` | **Ordinal:** `1073` | **CC:** `stdcall`

Releases system handle collection.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `FreeFlags & 0xFFFFFFF8`.
- **Callers (4 across corpus):** `combase!CheckSystemHandleLeak@CMessageCall`, `combase!CheckSystemHandleLeak@StandardComClientCall`, `combase!CheckSystemHandleLeak@StandardComServerCall`, `combase!CleanupAllSystemHandles@CMessageCall`
- **Signature:** `std::uint32_t CBNT_WINAPI I_RpcFreeSystemHandleCollection(void* callObj, std::uint32_t freeFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `callObj` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing call obj storage. |
| 1 | `freeFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling free flags behavior. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFreeSystemHandleCollection(nullptr, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcFwThisIsTheManager`

**Kind:** `Function` | **Ordinal:** `1003` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Fw This Is The Manager`.

- **Signature:** `void CBNT_WINAPI I_RpcFwThisIsTheManager()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcFwThisIsTheManager(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcGetBuffer`

**Kind:** `Function` | **Ordinal:** `1074` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves buffer; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!GetImpersonationLevel@BINDING_HANDLE`, `rpcrt4!McTemplateU0jqqzzzqqq_EtwEventWriteTransfer`
- **Callers (3 across corpus):** `combase!OutofprocServerAllocateResponseBuffer@CAsyncCall`, `combase!ServerAllocateResponseBuffer@CMessageCall`, `combase!ServerAllocateResponseMessage@CMessageCall`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcGetBuffer(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetBuffer(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcGetBufferWithObject`

**Kind:** `Function` | **Ordinal:** `1075` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves buffer with object; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!IsNullUuid@RPC_UUID`, `rpcrt4!IsEEInfoEtwEnabled`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!IsNullUuid@RPC_UUID`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!GetImpersonationLevel@BINDING_HANDLE`, `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`
- **Callers (3 across corpus):** `combase!ClientAllocateRequestBuffer@CMessageCall`, `rpcrt4!Ndr64StubWorker`, `rpcrt4!NdrStubCall2`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcGetBufferWithObject(void* message, void* objectUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |
| 1 | `objectUuid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object uuid storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetBufferWithObject(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcGetCurrentCallHandle`

**Kind:** `Function` | **Ordinal:** `1076` | **CC:** `stdcall` | **x86 stack:** `0B`

Retrieves current call handle; delegates to `rpcrt4!RpcpGetThreadContext`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`
- **Callers (1 across corpus):** `doclient!NetworkCompliance::_VerifyAppCapability`
- **Signature:** `void* CBNT_WINAPI I_RpcGetCurrentCallHandle()`

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetCurrentCallHandle();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcGetDefaultSD`

**Kind:** `Function` | **Ordinal:** `1077` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves default sd; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpCopySecurityDescriptor`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpCopySecurityDescriptor`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcGetDefaultSD(void** ppSecurityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppSecurityDescriptor` | `void**` | `out, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppSecurityDescriptorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetDefaultSD(&ppSecurityDescriptorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcGetExtendedError`

**Kind:** `Function` | **Ordinal:** `1078` | **CC:** `stdcall` | **x86 stack:** `0B`

Retrieves extended error; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`
- **Callers (23 across corpus):** `ntdsapi!DsAddCloneDCW`, `ntdsapi!DsAddSidHistoryW`, `ntdsapi!DsBindByInstanceW2`, `ntdsapi!DsCrackNamesWWorker`, `ntdsapi!DsFinishDemotionW`, `ntdsapi!DsGetDomainControllerInfoWWorker`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcGetExtendedError()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetExtendedError();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcGetPortAllocationData`

**Kind:** `Function` | **Ordinal:** `1079` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves port allocation data; delegates to `kernelbase!RegOpenKeyExW`, `kernelbase!RegGetValueW`, `rpcrt4!VerifyStackAvailable`, `ntdll!_alloca_probe`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`.
- **Direct Callees:** `kernelbase!RegOpenKeyExW`, `kernelbase!RegGetValueW`, `rpcrt4!VerifyStackAvailable`, `kernelbase!RegCloseKey`, `ntdll!wcstol`, `rpcrt4!AllocWrapper`, `rpcrt4!FreeWrapper`, `ntdll!wcschr`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `rpcepmap!StartEndpointMapper`
- **Signature:** `void CBNT_WINAPI I_RpcGetPortAllocationData(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetPortAllocationData(0ULL); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcGetSystemHandle`

**Kind:** `Function` | **Ordinal:** `1080` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves system handle.

- **Callers (1 across corpus):** `combase!GetSystemHandle@CMessageCall`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcGetSystemHandle(std::uint8_t* pMemory, std::uint8_t type, std::uint32_t accessMask, std::uint32_t handleIndex, void* callObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 1 | `type` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying type. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `handleIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying handle index. |
| 4 | `callObj` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing call obj storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_E_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcGetSystemHandle(nullptr, 0U, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcIfInqTransferSyntaxes`

**Kind:** `Function` | **Ordinal:** `1081` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc If Inq Transfer Syntaxes`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcIfInqTransferSyntaxes(void* rpcIfHandle, void* transferSyntaxes, std::uint32_t transferSyntaxSize, std::uint32_t* transferSyntaxCount)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcIfHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rpc if handle storage. |
| 1 | `transferSyntaxes` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving transfer syntaxes on output. |
| 2 | `transferSyntaxSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of transfer syntax size. |
| 3 | `transferSyntaxCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving transfer syntax count on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SUCCESS`
```cpp
std::uint32_t transferSyntaxCountVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcIfInqTransferSyntaxes(nullptr, nullptr, 0U, &transferSyntaxCountVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcInitFwImports`

**Kind:** `Function` | **Ordinal:** `1004` | **CC:** `stdcall` | **x86 stack:** `4B`

Initializes fw imports.

- **Signature:** `void CBNT_WINAPI I_RpcInitFwImports(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcInitFwImports(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcInitHttpImports`

**Kind:** `Function` | **Ordinal:** `1005` | **CC:** `stdcall` | **x86 stack:** `4B`

Initializes http imports.

- **Signature:** `void CBNT_WINAPI I_RpcInitHttpImports(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcInitHttpImports(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcInitImports`

**Kind:** `Function` | **Ordinal:** `1006` | **CC:** `stdcall` | **x86 stack:** `4B`

Initializes imports.

- **Signature:** `void CBNT_WINAPI I_RpcInitImports(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcInitImports(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcInitNdrImports`

**Kind:** `Function` | **Ordinal:** `1007` | **CC:** `stdcall` | **x86 stack:** `4B`

Initializes ndr imports.

- **Signature:** `void CBNT_WINAPI I_RpcInitNdrImports(void** arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    void* arg1Out = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcInitNdrImports(&arg1Out); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcLogEvent`

**Kind:** `Function` | **Ordinal:** `1082` | **CC:** `stdcall` | **x86 stack:** `28B`

Logs event; delegates to `rpcrt4!LogEvent`.

- **Direct Callees:** `rpcrt4!LogEvent`
- **Callers (100 across corpus):** `rpchttp!HTTP2ProcessComplexTReceive`, `rpchttp!HTTP2ProcessComplexTSend`, `rpchttp!HttpParseNetworkOptions`, `rpchttp!I_RpcReplyToClientWithStatus`, `rpchttp!fnInternetCallback`, `rpchttp!sub_180003AD0`
- **Signature:** `void CBNT_WINAPI I_RpcLogEvent(std::uint8_t subject, std::uint8_t verb, void* subjectPointer, void* objectPointer, std::uintptr_t data, std::int32_t eventType, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `subject` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying subject. |
| 1 | `verb` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying verb. |
| 2 | `subjectPointer` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing subject pointer storage. |
| 3 | `objectPointer` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object pointer storage. |
| 4 | `data` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying data. |
| 5 | `eventType` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying event type. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcLogEvent(0U, 0U, nullptr, nullptr, 0ULL, 0, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcMapWin32Status`

**Kind:** `Function` | **Ordinal:** `1083` | **CC:** `stdcall` | **x86 stack:** `4B`

Maps win32 status.

- **Callers (847 across corpus):** `advapi32!BackupEventLogW_Client`, `advapi32!ClearEventLogW_Client`, `advapi32!CloseEventLog_Client`, `advapi32!DeregisterEventSource_Client`, `advapi32!GetEventLogInformation_Client`, `advapi32!GetNumberOfEventLogRecords_Client`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcMapWin32Status(std::int32_t status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `status` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying status. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `STATUS_UNSUCCESSFUL`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcMapWin32Status(0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcMarshalBindingHandleAndInterfaceForNDF`

**Kind:** `Function` | **Ordinal:** `1084` | **CC:** `stdcall` | **x86 stack:** `24B`

Marshals binding handle and interface for ndf; delegates to `rpcrt4!InvalidHandle@GENERIC_OBJECT`.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcMarshalBindingHandleAndInterfaceForNDF(void* bindingHandle, const void* interfaceId, std::uint32_t flags, void* buffer, std::uint32_t* bufferBytes, void* reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `interfaceId` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying interface id input data. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 4 | `bufferBytes` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing buffer bytes storage. |
| 5 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved ABI parameter (`void*`); ignored by the retired stub. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t bufferBytesVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(nullptr, nullptr, 0U, nullptr, &bufferBytesVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcMgmtEnableDedicatedThreadPool`

**Kind:** `Function` | **Ordinal:** `1085` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Mgmt Enable Dedicated Thread Pool`; invoked by `combase!Set@CGlobalOptions`.

- **Callers (1 across corpus):** `combase!Set@CGlobalOptions`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcMgmtEnableDedicatedThreadPool()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcMgmtEnableDedicatedThreadPool();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcMgmtQueryDedicatedThreadPool`

**Kind:** `Function` | **Ordinal:** `1008` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Mgmt Query Dedicated Thread Pool`.

- **Signature:** `std::uint8_t CBNT_WINAPI I_RpcMgmtQueryDedicatedThreadPool()`

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcMgmtQueryDedicatedThreadPool();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNDRCGetWireRepresentation`

**Kind:** `Function` | **Ordinal:** `1086` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc NDRCGet Wire Representation`.

- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcNDRCGetWireRepresentation(std::uintptr_t arg1, std::uintptr_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNDRCGetWireRepresentation(0ULL, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNDRSContextEmergencyCleanup`

**Kind:** `Function` | **Ordinal:** `1087` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc NDRSContext Emergency Cleanup`; delegates to `rpcrt4!NDRSContextEmergencyCleanup`.

- **Direct Callees:** `rpcrt4!NDRSContextEmergencyCleanup`
- **Signature:** `void CBNT_WINAPI I_RpcNDRSContextEmergencyCleanup(void* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNDRSContextEmergencyCleanup(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcNegotiateTransferSyntax`

**Kind:** `Function` | **Ordinal:** `1088` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Negotiate Transfer Syntax`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!GetImpersonationLevel@BINDING_HANDLE`, `rpcrt4!IsEEInfoEtwEnabled`; invoked by `combase!CallI_RpcNegotiateTransferSyntax@CMessageCall`, `rpcrt4!Ndr64pClientSetupTransferSyntax`, `rpcrt4!NdrpClientCall3`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!GetImpersonationLevel@BINDING_HANDLE`, `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`
- **Callers (3 across corpus):** `combase!CallI_RpcNegotiateTransferSyntax@CMessageCall`, `rpcrt4!Ndr64pClientSetupTransferSyntax`, `rpcrt4!NdrpClientCall3`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNegotiateTransferSyntax(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNegotiateTransferSyntax(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNsBindingSetEntryName`

**Kind:** `Forwarded` | **Ordinal:** `1089` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `RPCRT4.I_RpcNsBindingSetEntryNameW`

PE export forwarder `rpcrt4!I_RpcNsBindingSetEntryName` forwarding directly to `RPCRT4.I_RpcNsBindingSetEntryNameW`.

- **Direct Callees:** `rpcrt4!I_RpcNsBindingSetEntryNameW`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNsBindingSetEntryName(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying entry name syntax. |
| 2 | `entryName` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing entry name storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNsBindingSetEntryName(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNsBindingSetEntryNameA`

**Kind:** `Function` | **Ordinal:** `1090` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Ns Binding Set Entry Name A`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNsBindingSetEntryNameA(void* binding, std::uint32_t entryNameSyntax, std::uint8_t* entryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying entry name syntax. |
| 2 | `entryName` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing entry name storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNsBindingSetEntryNameA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNsBindingSetEntryNameW`

**Kind:** `Function` | **Ordinal:** `1091` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Ns Binding Set Entry Name W`; delegates to `rpcrt4!ShouldSkipLogging`, `kernel32!GetCurrentProcessId`, `kernelbase!GetCommandLineW`; invoked by `rpcrt4!RpcNsBindingInqEntryNameA`.

- **Direct Callees:** `rpcrt4!ShouldSkipLogging`, `kernel32!GetCurrentProcessId`, `kernelbase!GetCommandLineW`, `rpcrt4!McTemplateU0zd_EtwEventWriteTransfer`
- **Callers (1 across corpus):** `rpcrt4!RpcNsBindingInqEntryNameA`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNsBindingSetEntryNameW(void* binding, std::uint32_t entryNameSyntax, std::uint16_t* entryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying entry name syntax. |
| 2 | `entryName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for entry name. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNsBindingSetEntryNameW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNsInterfaceExported`

**Kind:** `Function` | **Ordinal:** `1092` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Ns Interface Exported`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNsInterfaceExported(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying entry name syntax. |
| 1 | `entryName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for entry name. |
| 2 | `rpcInterfaceInformation` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rpc interface information storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNsInterfaceExported(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcNsInterfaceUnexported`

**Kind:** `Function` | **Ordinal:** `1093` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Ns Interface Unexported`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcNsInterfaceUnexported(std::uint32_t entryNameSyntax, std::uint16_t* entryName, void* rpcInterfaceInformation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying entry name syntax. |
| 1 | `entryName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for entry name. |
| 2 | `rpcInterfaceInformation` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rpc interface information storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcNsInterfaceUnexported(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcOpenClientProcess`

**Kind:** `Function` | **Ordinal:** `1094` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to client process; delegates to `ntdll!NtAlpcOpenSenderProcess`, `rpcrt4!RpcpGetThreadContext`; reaches syscall(s) `NtAlpcOpenSenderProcess`.

- **Direct Callees:** `ntdll!NtAlpcOpenSenderProcess`, `rpcrt4!RpcpGetThreadContext`
- **Syscall Reach:** `NtAlpcOpenSenderProcess`
- **Callers (23 across corpus):** `combase!GetTargetProcessHandle@CRestrictedError`, `combase!OpenCallerProcessHandle@CServerSecurity`, `deviceaccess!GetRpcClientProcess`, `doclient!NetworkCompliance::_VerifyAppCapability`, `efssvc!EdpResolveAppHashForAppKeyCaching`, `efssvc!EdpRpcCredSvcControl`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcOpenClientProcess(void* binding, std::uint32_t desiredAccess, void** clientProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `desiredAccess` | `std::uint32_t` | `in` | `4/4B` | Bitmask of `ACCESS_MASK` rights requested for the operation. |
| 2 | `clientProcess` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned client process. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_NO_CALL_ACTIVE`, `RPC_S_INVALID_BINDING`, `ERROR_ACCESS_DENIED`, `RPC_S_CALL_CANCELLED`, `ERROR_OUTOFMEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_REQUEST_CANCELED`, `STATUS_INVALID_CID`, `STATUS_PORT_DISCONNECTED`, `STATUS_SUCCESS`, `STATUS_OBJECTID_NOT_FOUND`, `STATUS_RESOURCE_IN_USE`, `STATUS_INVALID_MESSAGE`
```cpp
void* clientProcessOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcOpenClientProcess(nullptr, 0U, &clientProcessOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcOpenClientThread`

**Kind:** `Function` | **Ordinal:** `1009` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to client thread.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcOpenClientThread(void* arg1, std::uint32_t arg2, void** arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg3. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* arg3Out = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcOpenClientThread(nullptr, 0U, &arg3Out);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcParseSecurity`

**Kind:** `Function` | **Ordinal:** `1095` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `rpcrt4.dll` around `ntdll!_wcsnicmp` (compares or transforms strings for ordering/collation).

- **Direct Callees:** `ntdll!_wcsnicmp`
- **Callers (3 across corpus):** `rpcrt4!NMP_Open`, `rpcrt4!PrepareBindingHandle@LRPC_BINDING_HANDLE`, `rpcrt4!PrepareBindingHandle@OSF_BINDING_HANDLE`
- **Signature:** `void* CBNT_WINAPI I_RpcParseSecurity(const wchar_t* str1, std::uintptr_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str1` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying str1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcParseSecurity(L"", 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcPauseExecution`

**Kind:** `Function` | **Ordinal:** `1096` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `rpcrt4.dll` around `kernelbase!Sleep` (suspends the execution of the current thread until the time-out interval elapses).

- **Direct Callees:** `kernelbase!Sleep`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI I_RpcPauseExecution(std::uint32_t milliseconds)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `milliseconds` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying milliseconds. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `WAIT_IO_COMPLETION`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_SXS_CORRUPT_ACTIVATION_STACK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcPauseExecution(0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcReallocPipeBuffer`

**Kind:** `Function` | **Ordinal:** `1097` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Realloc Pipe Buffer`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfo`; invoked by `rpcrt4!NdrGetPartialBuffer`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfo`
- **Callers (1 across corpus):** `rpcrt4!NdrGetPartialBuffer`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcReallocPipeBuffer(void* message, std::uint32_t newSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |
| 1 | `newSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of new size. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcReallocPipeBuffer(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcReceive`

**Kind:** `Function` | **Ordinal:** `1098` | **CC:** `stdcall` | **x86 stack:** `8B`

Receives the target rpcrt4 object; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`
- **Callers (7 across corpus):** `combase!RpcReceiveResponse@CAsyncCall`, `rpcrt4!MakeSureWeHaveNonPipeArgs`, `rpcrt4!Ndr64ServerInitialize`, `rpcrt4!Ndr64StubWorker`, `rpcrt4!NdrReceive`, `rpcrt4!NdrServerInitializeNew`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcReceive(void* message, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |
| 1 | `size` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of size. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `STATUS_VOLSNAP_HIBERNATE_READY`, `STATUS_USER_APC`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcReceive(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcRecordCalloutFailure`

**Kind:** `Function` | **Ordinal:** `1099` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Record Callout Failure`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcpErrorAddRecord`, `rpcrt4!RpcpErrorAddRecord`, `rpcrt4!RpcpErrorAddRecord`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpErrorAddRecord`
- **Signature:** `void CBNT_WINAPI I_RpcRecordCalloutFailure(std::int32_t rpcStatus, void* callOutState, std::uint16_t* dllName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcStatus` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying rpc status. |
| 1 | `callOutState` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving call out state on output. |
| 2 | `dllName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dll name. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcRecordCalloutFailure(0, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcRequestMutex`

**Kind:** `Function` | **Ordinal:** `1100` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Request Mutex`; delegates to `ntdll!RtlEnterCriticalSection`, `rpcrt4!AllocWrapper`, `ntdll!RtlInitializeCriticalSectionAndSpinCount`, `rpcrt4!_GMUTEX`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`; invoked by `combase!CacheRegister`, `combase!GetTemplateForwardVtbl`, `combase!GetTemplateVtbl`.

- **Synchronization / Locks:** `RtlEnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `rpcrt4!AllocWrapper`, `ntdll!RtlInitializeCriticalSectionAndSpinCount`, `rpcrt4!_GMUTEX`, `rpcrt4!RpcpRaiseException`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (14 across corpus):** `combase!CacheRegister`, `combase!GetTemplateForwardVtbl`, `combase!GetTemplateVtbl`, `combase!GetVtbl`, `combase!NdrOleCreateStubFromFileInfo`, `combase!NdrpInitializeForwardVtbl`
- **Signature:** `void CBNT_WINAPI I_RpcRequestMutex(void* mutex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mutex` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving mutex on output. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcRequestMutex(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcSNCHOption`

**Kind:** `Function` | **Ordinal:** `1101` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc SNCHOption`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`; invoked by `advapi32!RemoteRegEnumValueWrapper`, `advapi32!RemoteRegQueryMultipleValues2Wrapper`, `advapi32!RemoteRegQueryMultipleValuesWrapper`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (4 across corpus):** `advapi32!RemoteRegEnumValueWrapper`, `advapi32!RemoteRegQueryMultipleValues2Wrapper`, `advapi32!RemoteRegQueryMultipleValuesWrapper`, `advapi32!RemoteRegQueryValueWrapper`
- **Signature:** `std::uint32_t CBNT_WINAPI I_RpcSNCHOption(std::int32_t arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSNCHOption(0, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcSend`

**Kind:** `Function` | **Ordinal:** `1102` | **CC:** `stdcall` | **x86 stack:** `4B`

Sends the target rpcrt4 object; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`
- **Callers (5 across corpus):** `combase!RpcSendRequest@CAsyncCall`, `combase!RpcSendResponse@CAsyncCall`, `rpcrt4!Ndr64pCompleteAsyncServerCall`, `rpcrt4!NdrAsyncSend`, `rpcrt4!NdrSend`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcSend(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `STATUS_PAGE_FAULT_RETRY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSend(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcSendReceive`

**Kind:** `Function` | **Ordinal:** `1103` | **CC:** `stdcall` | **x86 stack:** `4B`

Sends receive; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`
- **Callers (2 across corpus):** `combase!RpcSendRequestReceiveResponse@CMessageCall`, `rpcrt4!NdrpSendReceive`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcSendReceive(void* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSendReceive(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerAllocateIpPort`

**Kind:** `Function` | **Ordinal:** `1104` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Allocate Ip Port`; delegates to `rpcrt4!SqmPortAllocation`, `rpcrt4!RpcBindingFromStringBindingW`, `rpcrt4!RpcBindingSetAuthInfoExW`, `rpcrt4!NdrClientCall3`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; invoked by `rpcrt4!WS_Bind`.

- **Synchronization / Locks:** `RtlEnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!SqmPortAllocation`, `rpcrt4!RpcBindingFromStringBindingW`, `rpcrt4!RpcBindingSetAuthInfoExW`, `rpcrt4!NdrClientCall3`, `rpcrt4!RpcBindingFree`, `ntdll!RtlEnterCriticalSection`, `rpcrt4!RpcSmDestroyClientContext`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `rpcrt4!WS_Bind`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerAllocateIpPort(char arg1, std::uint16_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying arg1. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_STRING_TOO_LONG`, `RPC_S_INVALID_NET_ADDR`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerAllocateIpPort(char{}, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerCheckClientRestriction`

**Kind:** `Function` | **Ordinal:** `1105` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Check Client Restriction`; delegates to `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!IsSecureClient`; invoked by `rpcepmap!RemoteEpmpServerSecurityCallback`.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!IsSecureClient`
- **Callers (1 across corpus):** `rpcepmap!RemoteEpmpServerSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerCheckClientRestriction(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerCheckClientRestriction(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerDisableExceptionFilter`

**Kind:** `Function` | **Ordinal:** `1106` | **CC:** `stdcall` | **x86 stack:** `0B`

Minimal stub routine in `rpcrt4.dll` that immediately returns constant `0` without invoking lower-layer APIs.

- **Callers (3 across corpus):** `bdesvc!BdeSvcRpcRegisterServer`, `mispace!Initialize@CSpProvider`, `termsrv!Start@CService`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerDisableExceptionFilter()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerDisableExceptionFilter();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerGetAssociationID`

**Kind:** `Function` | **Ordinal:** `1107` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Get Association ID`; delegates to `rpcrt4!RpcpGetThreadContext`; invoked by `combase!FindExisting@OutParameterMarshalingClient`, `combase!FindOrCreate@OutParameterMarshalingClient`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`
- **Callers (2 across corpus):** `combase!FindExisting@OutParameterMarshalingClient`, `combase!FindOrCreate@OutParameterMarshalingClient`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerGetAssociationID(void* binding, std::uint32_t* associationID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `associationID` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving association id on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t associationIDVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerGetAssociationID(nullptr, &associationIDVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerInqAddressChangeFn`

**Kind:** `Function` | **Ordinal:** `1108` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Inq Address Change Fn`.

- **Signature:** `void* CBNT_WINAPI I_RpcServerInqAddressChangeFn()`

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerInqAddressChangeFn();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerInqLocalConnAddress`

**Kind:** `Function` | **Ordinal:** `1109` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Inq Local Conn Address`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`; invoked by `rpcepmap!GetEntriesNoLock`, `rpcrt4!FwFilter@OSF_SCALL`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (2 across corpus):** `rpcepmap!GetEntriesNoLock`, `rpcrt4!FwFilter@OSF_SCALL`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerInqLocalConnAddress(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 2 | `bufferSize` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing buffer size storage. |
| 3 | `addressFormat` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing address format storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_CANNOT_SUPPORT`
```cpp
std::uint32_t bufferSizeVal{};
std::uint32_t addressFormatVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerInqLocalConnAddress(nullptr, nullptr, &bufferSizeVal, &addressFormatVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerInqRemoteConnAddress`

**Kind:** `Function` | **Ordinal:** `1110` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Inq Remote Conn Address`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`; invoked by `netlogon!NlpGetClientAddress`, `rpcepmap!GetEntriesNoLock`, `rpcrt4!AuditInboundRpcCall_old@OSF_SCALL`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InqRemoteConnAddress@OSF_SCONNECTION`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (3 across corpus):** `netlogon!NlpGetClientAddress`, `rpcepmap!GetEntriesNoLock`, `rpcrt4!AuditInboundRpcCall_old@OSF_SCALL`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerInqRemoteConnAddress(void* binding, void* buffer, std::uint32_t* bufferSize, std::uint32_t* addressFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 2 | `bufferSize` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing buffer size storage. |
| 3 | `addressFormat` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing address format storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_CANNOT_SUPPORT`
```cpp
std::uint32_t bufferSizeVal{};
std::uint32_t addressFormatVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerInqRemoteConnAddress(nullptr, nullptr, &bufferSizeVal, &addressFormatVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerInqTransportType`

**Kind:** `Function` | **Ordinal:** `1111` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Inq Transport Type`; delegates to `rpcrt4!RpcpGetThreadContext`; invoked by `rpcrt4!MakeSureWeHaveNonPipeArgs`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`
- **Callers (1 across corpus):** `rpcrt4!MakeSureWeHaveNonPipeArgs`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerInqTransportType(std::uint32_t* type)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `type` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing type storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_NO_CALL_ACTIVE`, `ERROR_SUCCESS`
```cpp
std::uint32_t typeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerInqTransportType(&typeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerIsClientDisconnected`

**Kind:** `Function` | **Ordinal:** `1112` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Is Client Disconnected`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcServerIsClientDisconnected(HANDLE* arg1, std::uintptr_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `HANDLE*` | `in` | `8/4B` | Pointer (`HANDLE*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
HANDLE arg1Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerIsClientDisconnected(&arg1Val, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerRegisterForwardFunction`

**Kind:** `Function` | **Ordinal:** `1113` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Register Forward Function`; delegates to `rpcrt4!PerformRpcInitialization`; invoked by `rpcepmap!StartEndpointMapper`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (1 across corpus):** `rpcepmap!StartEndpointMapper`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerRegisterForwardFunction(void* pForwardFunction)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pForwardFunction` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing forward function storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerRegisterForwardFunction(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerSetAddressChangeFn`

**Kind:** `Function` | **Ordinal:** `1114` | **CC:** `stdcall` | **x86 stack:** `4B`

Minimal stub routine in `rpcrt4.dll` that immediately returns constant `ERROR_SUCCESS` without invoking lower-layer APIs.

- **Callers (1 across corpus):** `rpcepmap!StartEndpointMapper`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerSetAddressChangeFn(void* pAddressChangeFn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAddressChangeFn` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing address change fn storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerSetAddressChangeFn(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerStartService`

**Kind:** `Function` | **Ordinal:** `1115` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Start Service`; delegates to `rpcrt4!IsEndpointRegistered@RPC_SERVER`, `rpcrt4!RpcServerUseProtseqEpW`, `rpcrt4!RpcServerRegisterIfEx`.

- **Direct Callees:** `rpcrt4!IsEndpointRegistered@RPC_SERVER`, `rpcrt4!RpcServerUseProtseqEpW`, `rpcrt4!RpcServerRegisterIfEx`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerStartService(std::uint16_t* protseq, std::uint16_t* endpoint, void* ifSpec)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for protseq. |
| 1 | `endpoint` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for endpoint. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing if spec storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `RPC_S_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerStartService(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerSubscribeForDisconnectNotification`

**Kind:** `Function` | **Ordinal:** `1116` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Subscribe For Disconnect Notification`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerSubscribeForDisconnectNotification(void* binding, void* hEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `hEvent` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing event storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerSubscribeForDisconnectNotification(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerSubscribeForDisconnectNotification2`

**Kind:** `Function` | **Ordinal:** `1117` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Subscribe For Disconnect Notification2`; delegates to `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `kernel32!GetCurrentProcess`, `kernelbase!DuplicateHandle`, `rpcrt4!NDRSContextUnmarshall2`; reaches syscall(s) `NtDuplicateObject`, `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`; invoked by `combase!FindOrCreate@OutParameterMarshalingClient`.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `kernel32!GetCurrentProcess`, `kernelbase!DuplicateHandle`, `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!NDRSContextMarshall2`, `kernelbase!CloseHandle`, `kernelbase!GetLastError`, `rpcrt4!RpcpGetThreadContext`
- **Syscall Reach:** `NtDuplicateObject`, `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`, `NtProtectVirtualMemory`, `NtQueryInformationToken`
- **Callers (1 across corpus):** `combase!FindOrCreate@OutParameterMarshalingClient`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerSubscribeForDisconnectNotification2(void* binding, void* hEvent, void* subscriptionId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `hEvent` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing event storage. |
| 2 | `subscriptionId` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving subscription id on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_HANDLE_REVOKED`, `ERROR_NO_SYSTEM_RESOURCES`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `STATUS_WAIT_2`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_HANDLE_REVOKED`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerSubscribeForDisconnectNotification2(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerTurnOnOffKeepalives`

**Kind:** `Function` | **Ordinal:** `1010` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Turn On Off Keepalives`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerTurnOnOffKeepalives(void* arg1, std::int32_t arg2, std::uint32_t arg3, std::uint32_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `arg4` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg4. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerTurnOnOffKeepalives(nullptr, 0, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerUnsubscribeForDisconnectNotification`

**Kind:** `Function` | **Ordinal:** `1118` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Unsubscribe For Disconnect Notification`; delegates to `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!NDRSContextUnmarshall2`, `kernelbase!CloseHandle`, `rpcrt4!NDRSContextMarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `combase!FindOrCreate@OutParameterMarshalingClient`, `combase!ReceiveAcknowledgmentOfSets@OutParameterMarshali`.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!NDRSContextUnmarshall2`, `kernelbase!CloseHandle`, `rpcrt4!NDRSContextMarshall2`, `rpcrt4!RpcpGetThreadContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`, `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`
- **Callers (2 across corpus):** `combase!FindOrCreate@OutParameterMarshalingClient`, `combase!ReceiveAcknowledgmentOfSets@OutParameterMarshali`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerUnsubscribeForDisconnectNotification(void* binding, GUID subscriptionId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `subscriptionId` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `subscription id`, 16 bytes). |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerUnsubscribeForDisconnectNotification(nullptr, GUID{});
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerUseProtseq2A`

**Kind:** `Function` | **Ordinal:** `1119` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Use Protseq2 A`; delegates to `rpcrt4!PerformRpcInitialization`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!_alloca_probe`; invoked by `rpcrt4!RpcServerUseProtseqA`, `rpcrt4!RpcServerUseProtseqExA`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!I_RpcServerUseProtseq2W`, `rpcrt4!1CHeapUnicode`, `rpcrt4!1CStackUnicode`
- **Callers (2 across corpus):** `rpcrt4!RpcServerUseProtseqA`, `rpcrt4!RpcServerUseProtseqExA`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerUseProtseq2A(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `networkAddress` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing network address storage. |
| 1 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing protseq storage. |
| 2 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying max calls. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing policy storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BOUND`, `ERROR_OUTOFMEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerUseProtseq2A(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerUseProtseq2W`

**Kind:** `Function` | **Ordinal:** `1120` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Use Protseq2 W`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!UseRpcProtocolSequence@RPC_SERVER`; invoked by `rpcrt4!I_RpcServerUseProtseq2A`, `rpcrt4!RpcServerUseProtseqExW`, `rpcrt4!RpcServerUseProtseqW`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!UseRpcProtocolSequence@RPC_SERVER`
- **Callers (3 across corpus):** `rpcrt4!I_RpcServerUseProtseq2A`, `rpcrt4!RpcServerUseProtseqExW`, `rpcrt4!RpcServerUseProtseqW`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerUseProtseq2W(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `networkAddress` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for network address. |
| 1 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for protseq. |
| 2 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying max calls. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing policy storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BOUND`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerUseProtseq2W(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerUseProtseqEp2A`

**Kind:** `Function` | **Ordinal:** `1121` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Use Protseq Ep2 A`; delegates to `rpcrt4!PerformRpcInitialization`, `ntdll!RtlFreeAnsiString`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`; invoked by `rpcrt4!RpcServerUseAllProtseqsIfEx`, `rpcrt4!RpcServerUseProtseqEpA`, `rpcrt4!RpcServerUseProtseqEpExA`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!RtlFreeAnsiString`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!1CHeapUnicode`, `rpcrt4!1CStackUnicode`, `rpcrt4!I_RpcServerUseProtseqEp2W`
- **Callers (4 across corpus):** `rpcrt4!RpcServerUseAllProtseqsIfEx`, `rpcrt4!RpcServerUseProtseqEpA`, `rpcrt4!RpcServerUseProtseqEpExA`, `rpcrt4!RpcServerUseProtseqIfExW`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerUseProtseqEp2A(std::uint8_t* networkAddress, std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `networkAddress` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing network address storage. |
| 1 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing protseq storage. |
| 2 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying max calls. |
| 3 | `endpoint` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing endpoint storage. |
| 4 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 5 | `policy` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing policy storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerUseProtseqEp2A(nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcServerUseProtseqEp2W`

**Kind:** `Function` | **Ordinal:** `1122` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Server Use Protseq Ep2 W`; delegates to `rpcrt4!UseRpcProtocolSequence@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`; invoked by `rpcrt4!I_RpcServerUseProtseqEp2A`, `rpcrt4!RpcServerUseProtseqEpExW`, `rpcrt4!RpcServerUseProtseqEpW`.

- **Direct Callees:** `rpcrt4!UseRpcProtocolSequence@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (3 across corpus):** `rpcrt4!I_RpcServerUseProtseqEp2A`, `rpcrt4!RpcServerUseProtseqEpExW`, `rpcrt4!RpcServerUseProtseqEpW`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcServerUseProtseqEp2W(std::uint16_t* networkAddress, std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `networkAddress` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for network address. |
| 1 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for protseq. |
| 2 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying max calls. |
| 3 | `endpoint` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for endpoint. |
| 4 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 5 | `policy` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing policy storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcServerUseProtseqEp2W(nullptr, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcSessionStrictContextHandle`

**Kind:** `Function` | **Ordinal:** `1123` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Session Strict Context Handle`; delegates to `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `void CBNT_WINAPI I_RpcSessionStrictContextHandle()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSessionStrictContextHandle(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcSetDCOMAppId`

**Kind:** `Function` | **Ordinal:** `1124` | **CC:** `stdcall` | **x86 stack:** `4B`

Updates or configures dcom app id.

- **Callers (2 across corpus):** `combase!Set@CGlobalOptions`, `combase!CoInitializeSecurity`
- **Signature:** `void CBNT_WINAPI I_RpcSetDCOMAppId(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSetDCOMAppId(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcSetSystemHandle`

**Kind:** `Function` | **Ordinal:** `1125` | **CC:** `stdcall` | **x86 stack:** `20B`

Updates or configures system handle.

- **Callers (2 across corpus):** `combase!SetSystemHandle@CMessageCall`, `combase!SetSystemHandlesOnRpcForRetry@CMessageCall`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcSetSystemHandle(void* handle, std::uint8_t type, std::uint32_t accessMask, void* callObj, std::uint32_t* handleIndex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `type` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying type. |
| 2 | `accessMask` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying access mask. |
| 3 | `callObj` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing call obj storage. |
| 4 | `handleIndex` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) referencing handle index storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t handleIndexVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSetSystemHandle(nullptr, 0U, 0U, nullptr, &handleIndexVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcSsDontSerializeContext`

**Kind:** `Function` | **Ordinal:** `1126` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Ss Dont Serialize Context`.

- **Signature:** `void CBNT_WINAPI I_RpcSsDontSerializeContext()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSsDontSerializeContext(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcSystemFunction001`

**Kind:** `Function` | **Ordinal:** `1127` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc System Function001`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcBindingFromStringBindingA`; invoked by `rpcepmap!SetRestrictRemoteClients`, `rpcepmap!SqmUploadMachineConfig`, `rpcepmap!StartEndpointMapper`.

- **Internal Behavior / Modes:** Dispatches `switch (a1)` across 16 case(s) (incl. `6`, `7`, `8`, `9`, `2`, `3`).
- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcBindingFromStringBindingA`, `rpcrt4!NdrClientCall3`, `rpcrt4!RpcBindingFree`, `rpcrt4!LoadHttpExtensionIfNecessary`, `rpcrt4!InquireInterfaceId@RPC_INTERFACE`
- **Callers (3 across corpus):** `rpcepmap!SetRestrictRemoteClients`, `rpcepmap!SqmUploadMachineConfig`, `rpcepmap!StartEndpointMapper`
- **Signature:** `std::uint32_t CBNT_WINAPI I_RpcSystemFunction001(std::int32_t arg1, std::uint64_t* arg2, void** arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg3. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_STRING_TOO_LONG`, `RPC_S_INVALID_NET_ADDR`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
std::uint64_t arg2Val{};
void* arg3Out = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSystemFunction001(0, &arg2Val, &arg3Out);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcSystemHandleTypeSpecificWork`

**Kind:** `Function` | **Ordinal:** `1128` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc System Handle Type Specific Work`; delegates to `rpcrt4!RpcpSystemHandleTypeSpecificWork`; invoked by `combase!DuplicateSystemHandleCommon`, `combase!FixHandleOnAttach`.

- **Direct Callees:** `rpcrt4!RpcpSystemHandleTypeSpecificWork`
- **Callers (2 across corpus):** `combase!DuplicateSystemHandleCommon`, `combase!FixHandleOnAttach`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcSystemHandleTypeSpecificWork(void* handle, std::uint8_t actualType, std::uint8_t idlType, std::uint32_t marshalDirection)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `actualType` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying actual type. |
| 2 | `idlType` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying idl type. |
| 3 | `marshalDirection` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying marshal direction. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcSystemHandleTypeSpecificWork(nullptr, 0U, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransConnectionAllocatePacket`

**Kind:** `Function` | **Ordinal:** `1129` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Connection Allocate Packet`.

- **Signature:** `std::uint8_t* CBNT_WINAPI I_RpcTransConnectionAllocatePacket(void* arg1, std::uint32_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransConnectionAllocatePacket(nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransConnectionFreePacket`

**Kind:** `Function` | **Ordinal:** `1130` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Connection Free Packet`.

- **Signature:** `void CBNT_WINAPI I_RpcTransConnectionFreePacket(void* connection, void* packet)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `connection` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection storage. |
| 1 | `packet` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing packet storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransConnectionFreePacket(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!I_RpcTransConnectionReallocPacket`

**Kind:** `Function` | **Ordinal:** `1131` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Connection Realloc Packet`; delegates to `rpcrt4!Allocate@BCACHE`, `ntdll!memmove`, `rpcrt4!I_RpcBCacheFree`; invoked by `rpcrt4!ProcessRead@BASE_CONNECTION`, `rpcrt4!TransConnectionReallocPacket`.

- **Direct Callees:** `rpcrt4!Allocate@BCACHE`, `ntdll!memmove`, `rpcrt4!I_RpcBCacheFree`
- **Callers (2 across corpus):** `rpcrt4!ProcessRead@BASE_CONNECTION`, `rpcrt4!TransConnectionReallocPacket`
- **Signature:** `std::uint32_t CBNT_WINAPI I_RpcTransConnectionReallocPacket(void* arg1, void** arg2, std::uint32_t arg3, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* arg2Out = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransConnectionReallocPacket(nullptr, &arg2Out, 0U, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransDatagramAllocate`

**Kind:** `Function` | **Ordinal:** `1132` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Datagram Allocate`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcTransDatagramAllocate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused4. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransDatagramAllocate(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransDatagramAllocate2`

**Kind:** `Function` | **Ordinal:** `1133` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Datagram Allocate2`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcTransDatagramAllocate2(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |
| 3 | `unused4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused4. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransDatagramAllocate2(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransDatagramFree`

**Kind:** `Function` | **Ordinal:** `1134` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Datagram Free`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcTransDatagramFree(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransDatagramFree(0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransGetThreadEvent`

**Kind:** `Function` | **Ordinal:** `1135` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Get Thread Event`; delegates to `rpcrt4!RpcpGetThreadPointer`; invoked by `rpchttp!sub_180009688`, `rpchttp!sub_180011AF4`, `rpchttp!sub_18001B6F0`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadPointer`
- **Callers (3 across corpus):** `rpchttp!sub_180009688`, `rpchttp!sub_180011AF4`, `rpchttp!sub_18001B6F0`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcTransGetThreadEvent()`

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransGetThreadEvent();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransGetThreadEventThreadOptional`

**Kind:** `Function` | **Ordinal:** `1136` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Get Thread Event Thread Optional`; delegates to `rpcrt4!RpcpGetThreadPointer`; invoked by `rpchttp!sub_180009688`, `rpchttp!sub_18001B9A0`, `rpcrt4!NMP_SyncSend`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadPointer`
- **Callers (4 across corpus):** `rpchttp!sub_180009688`, `rpchttp!sub_18001B9A0`, `rpcrt4!NMP_SyncSend`, `rpcrt4!WS_SyncSend`
- **Signature:** `std::uintptr_t CBNT_WINAPI I_RpcTransGetThreadEventThreadOptional()`

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransGetThreadEventThreadOptional();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransIoCancelled`

**Kind:** `Function` | **Ordinal:** `1137` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Io Cancelled`; delegates to `rpcrt4!RpcpGetThreadPointer`, `rpcrt4!CallCancelled@OSF_CCONNECTION`; invoked by `rpchttp!sub_180020ED8`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadPointer`, `rpcrt4!CallCancelled@OSF_CCONNECTION`
- **Callers (1 across corpus):** `rpchttp!sub_180020ED8`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcTransIoCancelled(void* connection, std::uint32_t* outBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `connection` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing connection storage. |
| 1 | `outBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out bytes on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outBytesVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransIoCancelled(nullptr, &outBytesVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTransServerNewConnection`

**Kind:** `Function` | **Ordinal:** `1138` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Trans Server New Connection`; delegates to `rpcrt4!NewConnection@OSF_ADDRESS`; invoked by `rpcrt4!NMP_NewConnection`, `rpcrt4!WS_NewConnection`.

- **Direct Callees:** `rpcrt4!NewConnection@OSF_ADDRESS`
- **Callers (2 across corpus):** `rpcrt4!NMP_NewConnection`, `rpcrt4!WS_NewConnection`
- **Signature:** `void* CBNT_WINAPI I_RpcTransServerNewConnection(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTransServerNewConnection(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!I_RpcTurnOnEEInfoPropagation`

**Kind:** `Function` | **Ordinal:** `1139` | **CC:** `stdcall` | **x86 stack:** `0B`

Minimal stub routine in `rpcrt4.dll` that immediately returns constant `ERROR_SUCCESS` without invoking lower-layer APIs.

- **Callers (1 across corpus):** `comsvcs!InitComPlusInternal@CMTSPackage`
- **Signature:** `std::int32_t CBNT_WINAPI I_RpcTurnOnEEInfoPropagation()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcTurnOnEEInfoPropagation();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_RpcVerifierCorruptionExpected`

**Kind:** `Function` | **Ordinal:** `1011` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `I Rpc Verifier Corruption Expected`.

- **Signature:** `std::int32_t CBNT_WINAPI I_RpcVerifierCorruptionExpected()`

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_RpcVerifierCorruptionExpected();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!I_UuidCreate`

**Kind:** `Function` | **Ordinal:** `1140` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `rpcrt4.dll` around `rpcrt4!UuidCreateSequential` (the UuidCreateSequential function creates a new UUID ).

- **Direct Callees:** `rpcrt4!UuidCreateSequential`
- **Signature:** `std::int32_t CBNT_WINAPI I_UuidCreate(void* uuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing uuid storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeI_UuidCreate(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesBufferHandleReset`

**Kind:** `Function` | **Ordinal:** `1141` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesbufferhandlereset)

The MesBufferHandleReset function re-initializes the handle for buffer serialization.

- **Internal Behavior / Modes:** Dispatches `switch (Operation)` across 3 case(s) (incl. `MES_ENCODE`, `MES_ENCODE_NDR64`, `MES_DECODE`).
- **Direct Callees:** `rpcrt4!NdrpValidateMesHandleReturnStatus`, `ntdll!memset`
- **Callers (46 across corpus):** `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `cloudap!$Serialize@U_CloudAPCache`, `combase!GetSizeMax@CImpAccessControl@COAccessControl`, `combase!ReadACLFromStream`, `combase!Reset@DecodeIncrementalHandleBase@EncodeDecodeDe`
- **Signature:** `std::int32_t CBNT_WINAPI MesBufferHandleReset(void* handle, std::uint32_t handleStyle, std::uint32_t operation, char** pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `in` | `8/4B` | Handle to be initialized. |
| 1 | `handleStyle` | `std::uint32_t` | `in` | `4/4B` | Style of Handle . Valid styles are MES_FIXED_BUFFER_HANDLE or MES_DYNAMIC_BUFFER_HANDLE . |
| 2 | `operation` | `std::uint32_t` | `in` | `4/4B` | Operation code. Valid codes are MES_ENCODE , MES_ENCODE_NDR64 , or MES_DECODE . |
| 3 | `pBuffer` | `char**` | `in` | `8/4B` | For MES_DECODE , pointer to a pointer to the buffer containing the data to be decoded. |
| 4 | `bufferSize` | `std::uint32_t` | `in` | `4/4B` | Bytes of data to be decoded in the buffer. Note that this is used only for the fixed buffer style of serialization. |
| 5 | `pEncodedSize` | `std::uint32_t*` | `in` | `8/4B` | Pointer to the size of the completed encoding. Note that this is used only when the operation is MES_ENCODE or MES_ENCODE_NDR64 . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`
```cpp
char* pBufferOut = nullptr;
std::uint32_t pEncodedSizeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeMesBufferHandleReset(nullptr, 0U, 0U, &pBufferOut, 0U, &pEncodedSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesDecodeBufferHandleCreate`

**Kind:** `Function` | **Ordinal:** `1142` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesdecodebufferhandlecreate)

The MesDecodeBufferHandleCreate function creates a decoding handle and initializes it for a (fixed) buffer style of serialization.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!RtlAllocateHeap`, `ntdll!memset`, `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`, `rpcrt4!FreeWrapper`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (148 across corpus):** `aadcloudap!$DeserializeObject@VAadCredentialBagSerializer`, `aphostservice!_DecodeFromByteBuffer@SnasJobArguments`, `bfe!WfpMidlObjectDecode`, `cloudap!$Deserialize@U_CloudAPCache`, `cloudap!$Deserialize@U_DPAPICloudKeyCache`, `cloudap!$Deserialize@U_WlidPropertyBag`
- **Signature:** `std::int32_t CBNT_WINAPI MesDecodeBufferHandleCreate(char* buffer, std::uint32_t bufferSize, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `char*` | `in` | `8/4B` | Pointer to the buffer containing the data to decode. |
| 1 | `bufferSize` | `std::uint32_t` | `in` | `4/4B` | Bytes of data to decode in the buffer. |
| 2 | `pHandle` | `void*` | `in` | `8/4B` | Pointer to the address to which the handle will be written. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_USER_BUFFER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char bufferBuf[64]{};
const auto res = CbNt::Layers::RpcRt4::InvokeMesDecodeBufferHandleCreate(bufferBuf, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesDecodeIncrementalHandleCreate`

**Kind:** `Function` | **Ordinal:** `1143` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesdecodeincrementalhandlecreate)

The MesDecodeIncrementalHandleCreate function creates a decoding handle for the incremental style of serialization.

- **Direct Callees:** `rpcrt4!NdrpHandleAllocate`, `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!I_NdrMesMessageInit`, `rpcrt4!MesHandleFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (24 across corpus):** `cfgmgr32!IoCallback@TIoctlQuery`, `cfgmgr32!SyncQuery@TIoctlQuery`, `cfgmgr32!SyncQuery@TRpcQuery`, `cfgmgr32!WaitCallback@TRpcQuery`, `combase!Initialize@DecodeIncrementalHandleBase@EncodeDec`, `das!RemoteProviderQueryWaitCallback`
- **Signature:** `std::int32_t CBNT_WINAPI MesDecodeIncrementalHandleCreate(void* userState, void* readFn, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `userState` | `void*` | `in` | `8/4B` | Pointer to the user-supplied state object that coordinates the user-supplied Alloc , Write , and Read functions. |
| 1 | `readFn` | `void*` | `in` | `8/4B` | Pointer to the Read function. |
| 2 | `pHandle` | `void*` | `in` | `8/4B` | Pointer to the newly created handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeMesDecodeIncrementalHandleCreate(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesEncodeDynBufferHandleCreate`

**Kind:** `Function` | **Ordinal:** `1144` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesencodedynbufferhandlecreate)

The MesEncodeDynBufferHandleCreate function creates an encoding handle and then initializes it for a dynamic buffer style of serialization.

- **Direct Callees:** `rpcrt4!NdrpHandleAllocate`, `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!I_NdrMesMessageInit`, `rpcrt4!MesHandleFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (124 across corpus):** `aphostservice!InitializeFromRPC@SnasJobArguments`, `bfe!WfpMidlObjectEncode`, `bfe!WfpMidlObjectInit`, `cfgmgr32!Create@TIoctlQuery`, `cfgmgr32!PropertySet@TIoctlQuery`, `cfgmgr32!SyncQuery@TIoctlQuery`
- **Signature:** `std::int32_t CBNT_WINAPI MesEncodeDynBufferHandleCreate(char** pBuffer, std::uint32_t* pEncodedSize, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pBuffer` | `char**` | `in` | `8/4B` | Pointer to a pointer to the stub-supplied buffer containing the encoding after serialization is complete. |
| 1 | `pEncodedSize` | `std::uint32_t*` | `in` | `8/4B` | Pointer to the size of the completed encoding. The size will be written to the memory location pointed to by pEncodedSize by subsequent encoding operations. |
| 2 | `pHandle` | `void*` | `in` | `8/4B` | Pointer to the address to which the handle will be written. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
char* pBufferOut = nullptr;
std::uint32_t pEncodedSizeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeMesEncodeDynBufferHandleCreate(&pBufferOut, &pEncodedSizeVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesEncodeFixedBufferHandleCreate`

**Kind:** `Function` | **Ordinal:** `1145` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesencodefixedbufferhandlecreate)

The MesEncodeFixedBufferHandleCreate function creates an encoding handle and then initializes it for a fixed buffer style of serialization.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!RtlAllocateHeap`, `ntdll!memset`, `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!FreeWrapper`, `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (52 across corpus):** `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$FreeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `cloudap!$Serialize@U_CloudAPCache`, `combase!GetMarshalSizeMax@ActivationProperties`, `combase!GetSize@ComWinRTActivationProperties`
- **Signature:** `std::int32_t CBNT_WINAPI MesEncodeFixedBufferHandleCreate(char* pBuffer, std::uint32_t bufferSize, std::uint32_t* pEncodedSize, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pBuffer` | `char*` | `in` | `8/4B` | Pointer to the user-supplied buffer. |
| 1 | `bufferSize` | `std::uint32_t` | `in` | `4/4B` | Size of the user-supplied buffer, in bytes. |
| 2 | `pEncodedSize` | `std::uint32_t*` | `in` | `8/4B` | Pointer to the size of the completed encoding. The size will be written to the pointee by the subsequent encoding operation(s). |
| 3 | `pHandle` | `void*` | `in` | `8/4B` | Pointer to the newly created handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_USER_BUFFER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
char pBufferBuf[64]{};
std::uint32_t pEncodedSizeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeMesEncodeFixedBufferHandleCreate(pBufferBuf, 0U, &pEncodedSizeVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesEncodeIncrementalHandleCreate`

**Kind:** `Function` | **Ordinal:** `1146` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesencodeincrementalhandlecreate)

The MesEncodeIncrementalHandleCreate function creates an encoding and then initializes it for the incremental style of serialization.

- **Direct Callees:** `rpcrt4!NdrpHandleAllocate`, `rpcrt4!MesIncrementalHandleReset`, `rpcrt4!MesHandleFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (18 across corpus):** `combase!Initialize@EncodeIncrementalHandleBase@EncodeDec`, `das!DasSerializeResults`, `devquerybroker!EncodeEvents`, `kerberos!PAC_EncodeCredentialData`, `kerberos!PAC_EncodeValidationInformation`, `kerberos!PAC_EncodeValidationInformationEx`
- **Signature:** `std::int32_t CBNT_WINAPI MesEncodeIncrementalHandleCreate(void* userState, void* allocFn, void* writeFn, void* pHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `userState` | `void*` | `in` | `8/4B` | Pointer to the user-supplied state object that coordinates the user-supplied Alloc , Write , and Read functions. |
| 1 | `allocFn` | `void*` | `in` | `8/4B` | Pointer to the user-supplied Alloc function. |
| 2 | `writeFn` | `void*` | `in` | `8/4B` | Pointer to the user-supplied Write function. |
| 3 | `pHandle` | `void*` | `in` | `8/4B` | Pointer to the newly created handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeMesEncodeIncrementalHandleCreate(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesHandleFree`

**Kind:** `Function` | **Ordinal:** `1147` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-meshandlefree)

The MesHandleFree function frees the memory allocated by the serialization handle.

- **Direct Callees:** `ntdll!RtlFreeHeap`, `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (258 across corpus):** `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$DeserializeObject@VAadCredentialBagSerializer`, `aadcloudap!$FreeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `aphostservice!_Delete@?$auto_xxx@PEAXP6AJPEAX@Z$1?MesHandleFre`, `bfe!WfpMidlObjectDecode`
- **Signature:** `std::int32_t CBNT_WINAPI MesHandleFree(void* handle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `in` | `8/4B` | Handle to be freed. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeMesHandleFree(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesIncrementalHandleReset`

**Kind:** `Function` | **Ordinal:** `1148` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesincrementalhandlereset)

The MesIncrementalHandleReset function re-initializes the handle for incremental serialization.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Operation & 0xFFFFFFFD`.
- **Direct Callees:** `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!I_NdrMesMessageInit`
- **Callers (18 across corpus):** `cfgmgr32!SyncQuery@TIoctlQuery`, `cfgmgr32!SyncQuery@TRpcQuery`, `das!DasSerializeResults`, `devquerybroker!EncodeEvents`, `kerberos!PAC_EncodeCredentialData`, `kerberos!PAC_EncodeValidationInformation`
- **Signature:** `std::int32_t CBNT_WINAPI MesIncrementalHandleReset(void* handle, void* userState, void* allocFn, void* writeFn, void* readFn, std::uint32_t operation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `in` | `8/4B` | Handle to be re-initialized. |
| 1 | `userState` | `void*` | `in` | `8/4B` | Depending on the function, pointer to the user-supplied block that coordinates successive calls to the user-supplied Alloc , Write , and Read functions. |
| 2 | `allocFn` | `void*` | `in` | `8/4B` | Pointer to the user-supplied Alloc function. This parameter can be NULL if the operation does not require it, or if the handle was previously initiated with the pointer. |
| 3 | `writeFn` | `void*` | `in` | `8/4B` | Pointer to the user-supplied Write function. This parameter can be NULL if the operation does not require it, or if the handle was previously initiated with the pointer. |
| 4 | `readFn` | `void*` | `in` | `8/4B` | Pointer to the user-supplied Read function. This parameter can be NULL if the operation does not require it, or if the handle was previously initiated with the pointer. |
| 5 | `operation` | `std::uint32_t` | `in` | `4/4B` | Specifies the operation. Valid operations are MES_ENCODE , MES_ENCODE_NDR64 , or MES_DECODE . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeMesIncrementalHandleReset(nullptr, nullptr, nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!MesInqProcEncodingId`

**Kind:** `Function` | **Ordinal:** `1149` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-mesinqprocencodingid)

The MesInqProcEncodingId function provides the identity of an encoding.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandleReturnStatus`, `rpcrt4!NdrpProcHeaderUnmarshallAll`
- **Signature:** `std::int32_t CBNT_WINAPI MesInqProcEncodingId(void* handle, void* pInterfaceId, std::uint32_t* pProcNum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `in` | `8/4B` | An encoding or decoding handle. |
| 1 | `pInterfaceId` | `void*` | `in` | `8/4B` | Pointer to the address in which the identity of the interface used to encode the data will be written. The pInterfaceId consists of the interface universally unique identifier UUID and the version number. |
| 2 | `pProcNum` | `std::uint32_t*` | `in` | `8/4B` | Number of the function used to encode the data. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_UNKNOWN_IF`, `RPC_S_UNSUPPORTED_TRANS_SYN`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t pProcNumVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeMesInqProcEncodingId(nullptr, nullptr, &pProcNumVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NDRCContextBinding`

**Kind:** `Function` | **Ordinal:** `1150` | **CC:** `stdcall`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (6 across corpus):** `cryptbase!SystemFunction028`, `ntdsapi!DsReplicaSyncAllMain`, `rpcrt4!ExplicitBindHandleMgr`, `rpcrt4!Ndr64ExplicitBindHandleMgr`, `rpcrt4!NdrpClientCall2`, `rpcrt4!RpcSsDestroyClientContext`
- **Signature:** `void* CBNT_WINAPI NDRCContextBinding(void* CContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `CContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNDRCContextBinding(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NDRCContextMarshall`

**Kind:** `Function` | **Ordinal:** `1151` | **CC:** `stdcall`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (3 across corpus):** `rpcrt4!Ndr64MarshallHandle`, `rpcrt4!NdrMarshallHandle`, `rpcrt4!NdrClientContextMarshall`
- **Signature:** `void CBNT_WINAPI NDRCContextMarshall(void* CContext, void* pBuff)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `CContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |
| 1 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNDRCContextMarshall(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NDRCContextUnmarshall`

**Kind:** `Function` | **Ordinal:** `1152` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `NDRCContext Unmarshall`; delegates to `rpcrt4!NDRCContextUnmarshallInternal`.

- **Direct Callees:** `rpcrt4!NDRCContextUnmarshallInternal`
- **Signature:** `void CBNT_WINAPI NDRCContextUnmarshall(void* pCContext, void* hBinding, void* pBuff, std::uint32_t dataRepresentation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |
| 1 | `hBinding` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 2 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 3 | `dataRepresentation` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data representation. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNDRCContextUnmarshall(nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NDRSContextMarshall`

**Kind:** `Function` | **Ordinal:** `1153` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Marshall`; delegates to `rpcrt4!RpcpGetThreadContext`, `rpcrt4!NDRSContextMarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!NDRSContextMarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`
- **Signature:** `void CBNT_WINAPI NDRSContextMarshall(void* CContext, void* pBuff, void* userRunDownIn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `CContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |
| 1 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 2 | `userRunDownIn` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user run down in storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextMarshall(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NDRSContextMarshall2`

**Kind:** `Function` | **Ordinal:** `1154` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Marshall2`; delegates to `rpcrt4!UuidCreate`, `rpcrt4!NDRSRundownContextHandle`, `rpcrt4!_GServerContextHandle`, `rpcrt4!RpcpErrorAddRecord`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!Ndr64ServerContextNewMarshall`, `rpcrt4!I_RpcServerSubscribeForDisconnectNotification2`, `rpcrt4!I_RpcServerUnsubscribeForDisconnectNotification`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Flags & 0x80000000`.
- **Synchronization / Locks:** `RtlAcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `rpcrt4!UuidCreate`, `rpcrt4!NDRSRundownContextHandle`, `rpcrt4!_GServerContextHandle`, `rpcrt4!RpcpErrorAddRecord`, `rpcrt4!RpcpRaiseException`, `rpcrt4!FinishUsingContextHandle`, `rpcrt4!AddToActiveContextHandles@SCALL`, `rpcrt4!GetContextCollection`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`
- **Callers (7 across corpus):** `rpcrt4!Ndr64ServerContextNewMarshall`, `rpcrt4!I_RpcServerSubscribeForDisconnectNotification2`, `rpcrt4!I_RpcServerUnsubscribeForDisconnectNotification`, `rpcrt4!NDRSContextMarshall`, `rpcrt4!NDRSContextMarshallEx`, `rpcrt4!NdrServerContextMarshall`
- **Signature:** `void CBNT_WINAPI NDRSContextMarshall2(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn, void* ctxGuard, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `CContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |
| 2 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 3 | `userRunDownIn` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user run down in storage. |
| 4 | `ctxGuard` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ctx guard storage. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextMarshall2(nullptr, nullptr, nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NDRSContextMarshallEx`

**Kind:** `Function` | **Ordinal:** `1155` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `rpcrt4.dll` around `rpcrt4!NDRSContextMarshall2` (internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Marshall2`; delegates to `rpcrt4!UuidCreate`, `rpcrt4!NDRSRundownContextHandle`, `rpcrt4!_GServerContextHandle`, `rpcrt4!RpcpErrorAddRecord`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!Ndr64ServerContextNewMarshall`, `rpcrt4!I_RpcServerSubscribeForDisconnectNotification2`, `rpcrt4!I_RpcServerUnsubscribeForDisconnectNotification`).

- **Direct Callees:** `rpcrt4!NDRSContextMarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`
- **Signature:** `void CBNT_WINAPI NDRSContextMarshallEx(void* bindingHandle, void* CContext, void* pBuff, void* userRunDownIn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `CContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing c context storage. |
| 2 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 3 | `userRunDownIn` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user run down in storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextMarshallEx(nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NDRSContextUnmarshall`

**Kind:** `Function` | **Ordinal:** `1156` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Unmarshall`; delegates to `rpcrt4!RpcpGetThreadContext`, `rpcrt4!NDRSContextUnmarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!NDRSContextUnmarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Signature:** `void* CBNT_WINAPI NDRSContextUnmarshall(void* pBuff, std::uint32_t dataRepresentation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 1 | `dataRepresentation` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data representation. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextUnmarshall(nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NDRSContextUnmarshall2`

**Kind:** `Function` | **Ordinal:** `1157` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Unmarshall2`; delegates to `rpcrt4!AllocWrapper`, `ntdll!RtlRunOnceInitialize`, `ntdll!memmove`, `ntdll!RtlAcquireSRWLockShared`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!Ndr64ContextHandleInitialize`, `rpcrt4!Ndr64OutInit`, `rpcrt4!Ndr64UnmarshallHandle`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Checks flag/bitmask branch(es): `DataRepresentation & 0xF0`, `Flags & 0x30000000`, `prevCount & 0xFFFFFFFC`.
- **Synchronization / Locks:** `RtlAcquireSRWLockShared`, `Interlocked Atomic`, `SRW Lock`
- **Direct Callees:** `rpcrt4!AllocWrapper`, `ntdll!RtlRunOnceInitialize`, `ntdll!memmove`, `ntdll!RtlAcquireSRWLockShared`, `ntdll!RtlLookupElementGenericTableAvl`, `ntdll!RtlReleaseSRWLockShared`, `rpcrt4!RpcpErrorAddRecord`, `rpcrt4!RpcpRaiseException`, `rpcrt4!AddReference@ServerContextHandle`, `rpcrt4!RemoveReference@ServerContextHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Callers (12 across corpus):** `rpcrt4!Ndr64ContextHandleInitialize`, `rpcrt4!Ndr64OutInit`, `rpcrt4!Ndr64UnmarshallHandle`, `rpcrt4!NdrUnmarshallHandle`, `rpcrt4!I_RpcServerSubscribeForDisconnectNotification2`, `rpcrt4!I_RpcServerUnsubscribeForDisconnectNotification`
- **Signature:** `void* CBNT_WINAPI NDRSContextUnmarshall2(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation, void* ctxGuard, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `pBuff` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 2 | `dataRepresentation` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data representation. |
| 3 | `ctxGuard` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing ctx guard storage. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextUnmarshall2(nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NDRSContextUnmarshallEx`

**Kind:** `Function` | **Ordinal:** `1158` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `rpcrt4.dll` around `rpcrt4!NDRSContextUnmarshall2` (internal/undocumented `rpcrt4.dll` routine implementing `NDRSContext Unmarshall2`; delegates to `rpcrt4!AllocWrapper`, `ntdll!RtlRunOnceInitialize`, `ntdll!memmove`, `ntdll!RtlAcquireSRWLockShared`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!Ndr64ContextHandleInitialize`, `rpcrt4!Ndr64OutInit`, `rpcrt4!Ndr64UnmarshallHandle`).

- **Direct Callees:** `rpcrt4!NDRSContextUnmarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Signature:** `void* CBNT_WINAPI NDRSContextUnmarshallEx(void* bindingHandle, void* pBuff, std::uint32_t dataRepresentation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |
| 1 | `pBuff` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buff storage. |
| 2 | `dataRepresentation` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying data representation. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNDRSContextUnmarshallEx(nullptr, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!Ndr64AsyncClientCall`

**Kind:** `Function` | **Ordinal:** `1159` | **CC:** `cdecl` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndr64asyncclientcall)

Ndr64AsyncClientCall is not intended to be directly called by applications.

- **Direct Callees:** `rpcrt4!I_RpcBCacheAllocate`, `ntdll!memset`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!NdrpInitializeAsyncMsg`, `rpcrt4!AsyncCliCallStartVerify`, `rpcrt4!Ndr64pClientSetupTransferSyntax`, `rpcrt4!Ndr64GetBuffer`, `rpcrt4!I_RpcAsyncSetHandle`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`
- **Callers (836 across corpus):** `acgenral!AicLaunchAdminProcess`, `activationmanager!AicLaunchProcessWithIdentity`, `adhapi!AdhStatusEventSubscribe`, `adhapi!pfnwa`, `aphostclient!sub_18000A29C`, `apisethost.appexecutionalias!AicGetPackageActivationTokenForAlias`
- **Signature:** `std::intptr_t __cdecl Ndr64AsyncClientCall(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `nProcNum` | `std::uint32_t` | `in` | `4/4B` | Reserved. |
| 2 | `pReturnValue` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdr64AsyncClientCall(); fn.has_value())
{
    (*fn)(nullptr, 0U, nullptr);
}
```

### `rpcrt4!Ndr64AsyncServerCall64`

**Kind:** `Function` | **Ordinal:** `1160` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr64 Async Server Call64`; delegates to `rpcrt4!Ndr64AsyncServerWorker`.

- **Direct Callees:** `rpcrt4!Ndr64AsyncServerWorker`
- **Signature:** `void CBNT_WINAPI Ndr64AsyncServerCall64(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdr64AsyncServerCall64(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!Ndr64AsyncServerCallAll`

**Kind:** `Function` | **Ordinal:** `1161` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndr64asyncservercallall)

Ndr64AsyncServerCallAll is not intended to be directly called by applications.

- **Direct Callees:** `rpcrt4!Ndr64AsyncServerWorker`
- **Callers (41 across corpus):** `aphostservice!Ndr64AsyncServerCallAll_0`, `appidsvc!Ndr64AsyncServerCallAll`, `appinfo!Ndr64AsyncServerCallAll`, `appxdeploymentserver!Ndr64AsyncServerCallAll`, `bisrv!Ndr64AsyncServerCallAll_0`, `d3d10warp!Ndr64AsyncServerCallAll_0`
- **Signature:** `void CBNT_WINAPI Ndr64AsyncServerCallAll(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdr64AsyncServerCallAll(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!Ndr64DcomAsyncClientCall`

**Kind:** `Function` | **Ordinal:** `1162` | **CC:** `cdecl`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr64 Dcom Async Client Call`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::intptr_t __cdecl Ndr64DcomAsyncClientCall(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing proxy info storage. |
| 1 | `nProcNum` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proc num. |
| 2 | `pReturnValue` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving return value on output. |

- **Returns:** Returns `std::intptr_t`.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdr64DcomAsyncClientCall(); fn.has_value())
{
    (*fn)(nullptr, 0U, nullptr);
}
```

### `rpcrt4!Ndr64DcomAsyncStubCall`

**Kind:** `Function` | **Ordinal:** `1163` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr64 Dcom Async Stub Call`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI Ndr64DcomAsyncStubCall(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pThis` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing this storage. |
| 1 | `pChannel` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing channel storage. |
| 2 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 3 | `pdwStubPhase` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing stub phase storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t pdwStubPhaseVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdr64DcomAsyncStubCall(nullptr, nullptr, nullptr, &pdwStubPhaseVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrAllocate`

**Kind:** `Function` | **Ordinal:** `1164` | **CC:** `stdcall` | **x86 stack:** `8B`

Allocates the target rpcrt4 object; delegates to `rpcrt4!NdrSafeAllocate`.

- **Direct Callees:** `rpcrt4!NdrSafeAllocate`
- **Signature:** `void* CBNT_WINAPI NdrAllocate(void* pStubMsg, std::size_t len)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `len` | `std::size_t` | `in` | `8/4B` | Value parameter (`std::size_t`) specifying len. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrAllocate(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrAsyncClientCall`

**Kind:** `Function` | **Ordinal:** `1165` | **CC:** `cdecl` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrasyncclientcall)

The NdrAsyncClientCall function is the asynchronous client-side entry point for the /Oi and /Oic mode stub.

- **Direct Callees:** `rpcrt4!I_RpcBCacheAllocate`, `ntdll!memset`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!NdrpInitializeAsyncMsg`, `rpcrt4!NdrpSetTracingActivityIDIfEnabled`, `rpcrt4!AsyncCliCallStartVerify`, `rpcrt4!NdrClientInitializeNew`, `rpcrt4!ExplicitBindHandleMgr`, `rpcrt4!NdrpClientInit`, `rpcrt4!NdrpSizing`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`
- **Callers (45 across corpus):** `appointmentapis!<lambda_f406b53dc364f6b21a400d280ee1ce5d>::opera`, `appointmentapis!LaunchAsyncRpcCall<<lambda_3f1df3f541a1ad5cb0b75`, `appointmentapis!LaunchAsyncRpcCall<<lambda_53471a229ce0e6d9f2130`, `appointmentapis!LaunchAsyncRpcCall<<lambda_ab5290d7f21f7e68795ba`, `appointmentapis!LaunchAsyncRpcCall<<lambda_efbd15ab2a0ab168ec315`, `callhistoryclient!sub_180002CE4`
- **Signature:** `std::intptr_t __cdecl NdrAsyncClientCall(void* pStubDescriptor, const std::uint8_t* pFormat, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer to the MIDL-generated MIDL_STUB_DESC structure that contains information about the description of the remote interface. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the MIDL-generated procedure format string that describes the method and parameters. |

- **Returns:** Return value of the remote call. The maximum size of a return value is equivalent to the register size of the system.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrAsyncClientCall(); fn.has_value())
{
    (*fn)(nullptr, nullptr);
}
```

### `rpcrt4!NdrAsyncServerCall`

**Kind:** `Function` | **Ordinal:** `1166` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrasyncservercall)

NdrAsyncServerCall is not intended to be directly called by applications.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!I_RpcBCacheAllocate`, `ntdll!memset`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!NdrpInitializeAsyncMsg`, `rpcrt4!SqmCallRecvNdr`, `rpcrt4!NdrpServerInit`, `rpcrt4!I_RpcAsyncSetHandle`, `rpcrt4!NdrpServerUnMarshal`, `rpcrt4!NdrpServerOutInit`, `rpcrt4!NdrMarkNextActivePipe`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (44 across corpus):** `aphostservice!NdrAsyncServerCall_0`, `appidsvc!NdrAsyncServerCall`, `appinfo!NdrAsyncServerCall`, `appxdeploymentserver!NdrAsyncServerCall`, `bisrv!NdrAsyncServerCall_0`, `combase!NdrAsyncServerCall_0`
- **Signature:** `void CBNT_WINAPI NdrAsyncServerCall(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrAsyncServerCall(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrByteCountPointerBufferSize`

**Kind:** `Function` | **Ordinal:** `1167` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Byte Count Pointer Buffer Size`; delegates to `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrByteCountPointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrByteCountPointerBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrByteCountPointerFree`

**Kind:** `Function` | **Ordinal:** `1168` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Byte Count Pointer Free`.

- **Signature:** `void CBNT_WINAPI NdrByteCountPointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrByteCountPointerFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrByteCountPointerMarshall`

**Kind:** `Function` | **Ordinal:** `1169` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Byte Count Pointer Marshall`; delegates to `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`, `rpcrt4!NdrComplexArrayMarshall`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`, `rpcrt4!NdrComplexArrayMarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpSimpleTypeLongMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrByteCountPointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrByteCountPointerMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrByteCountPointerUnmarshall`

**Kind:** `Function` | **Ordinal:** `1170` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Byte Count Pointer Unmarshall`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrUserMarshalMemorySize`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`, `rpcrt4!NdrSimpleTypeUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrByteCountPointerUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrByteCountPointerUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrCStdStubBuffer2_Release`

**Kind:** `Function` | **Ordinal:** `1171` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrcstdstubbuffer2_release)

[IUnknown_Release_Proxy is not supported and may be altered or unavailable in the future.] The NdrCStdStubBuffer2_Release function implements the IRpcStubBuffer::Release method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (19 across corpus):** `catsrvps!sub_180001BB0`, `comsvcs!CStdStubBuffer2_Release`, `edgecontent!CStdStubBuffer2_Release`, `ieproxy!sub_180004A30`, `imapi2!CStdStubBuffer2_Release`, `imapi2fs!CStdStubBuffer2_Release`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrCStdStubBuffer2_Release(void* arg1, void* pPSF)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pPSF` | `void*` | `in` | `8/4B` | Pointer to the IPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrCStdStubBuffer2_Release(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrCStdStubBuffer_Release`

**Kind:** `Function` | **Ordinal:** `1172` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrcstdstubbuffer_release)

[IUnknown_Release_Proxy is not supported and may be altered or unavailable in the future.] The NdrCStdStubBuffer_Release function implements the IRpcStubBuffer::Release method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (39 across corpus):** `blb_ps!CStdStubBuffer_Release`, `catsrvps!sub_180001BD0`, `certcli!CStdStubBuffer_Release`, `chakra!CStdStubBuffer_Release`, `comsvcs!CStdStubBuffer_Release`, `ddp_ps!sub_180001F80`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrCStdStubBuffer_Release(void* arg1, void* pPSF)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pPSF` | `void*` | `in` | `8/4B` | Pointer to the IPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrCStdStubBuffer_Release(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrClearOutParameters`

**Kind:** `Function` | **Ordinal:** `1173` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrclearoutparameters)

The NdrClearOutParameters function frees resources of the out parameter and clears its memory if the RPC call to the server fails.

- **Direct Callees:** `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrpMemoryIncrement`, `ntdll!memset`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`
- **Callers (2 across corpus):** `combase!NdrpFinishDcomAsyncClientCall`, `rpcrt4!NdrpDcomClientExceptionHandling`
- **Signature:** `void CBNT_WINAPI NdrClearOutParameters(void* pStubMsg, const std::uint8_t* pFormat, void* argAddr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The structure is for internal use only and should not be modified. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 2 | `argAddr` | `void*` | `inout` | `8/4B` | Pointer to the out parameter to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrClearOutParameters(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrClientCall2`

**Kind:** `Function` | **Ordinal:** `1174` | **CC:** `cdecl` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrclientcall2)

The NdrClientCall2 function is the client-side entry point for the /Oicf mode stub.

- **Direct Callees:** `rpcrt4!NdrpClientCall2`
- **Callers (499 across corpus):** `advapi32!EnumDependentServicesA`, `advapi32!GetServiceDisplayNameA`, `advapi32!GetServiceKeyNameA`, `advapi32!LockServiceDatabase`, `advapi32!NotifyBootConfigStatus`, `advapi32!REnumServiceGroupW`
- **Signature:** `std::intptr_t __cdecl NdrClientCall2(void* pStubDescriptor, const std::uint8_t* pFormat, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer to the MIDL-generated MIDL_STUB_DESC structure that contains information about the description of the remote interface. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the MIDL-generated procedure format string that describes the method and parameters. |

- **Returns:** Return value of the remote call. The maximum size of a return value is equivalent to the register size of the system.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrClientCall2(); fn.has_value())
{
    (*fn)(nullptr, nullptr);
}
```

### `rpcrt4!NdrClientCall3`

**Kind:** `Function` | **Ordinal:** `1175` | **CC:** `cdecl` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrclientcall3)

[NdrClientCall3 is not supported and may be altered or unavailable in the future.] NdrClientCall3 may be altered or unavailable.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!NdrpClientCall3`, `rpcrt4!RpcRaiseException`
- **Callers (6,201 across corpus):** `accountaccessor!sub_18002F224`, `accountaccessor!sub_18002F26C`, `accountaccessor!sub_18002F2B0`, `accountaccessor!sub_18002F2F0`, `accountaccessor!sub_18002F32C`, `accountaccessor!sub_18002F370`
- **Signature:** `std::intptr_t __cdecl NdrClientCall3(void* pProxyInfo, std::uint32_t nProcNum, void* pReturnValue, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxyInfo` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `nProcNum` | `std::uint32_t` | `in` | `4/4B` | Reserved. |
| 2 | `pReturnValue` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrClientCall3(); fn.has_value())
{
    (*fn)(nullptr, 0U, nullptr);
}
```

### `rpcrt4!NdrClientContextMarshall`

**Kind:** `Function` | **Ordinal:** `1176` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Client Context Marshall`; delegates to `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `rpcrt4!NDRCContextMarshall`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `ntdll!memset`, `rpcrt4!NDRCContextMarshall`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrClientContextMarshall(void* pStubMsg, void* contextHandle, std::int32_t fCheck)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `contextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 2 | `fCheck` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying check. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrClientContextMarshall(nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrClientContextUnmarshall`

**Kind:** `Function` | **Ordinal:** `1177` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Client Context Unmarshall`; delegates to `rpcrt4!NDRCContextUnmarshallInternal`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NDRCContextUnmarshallInternal`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrClientContextUnmarshall(void* pStubMsg, void* pContextHandle, void* bindHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pContextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 2 | `bindHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing bind handle storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrClientContextUnmarshall(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrClientInitialize`

**Kind:** `Function` | **Ordinal:** `1178` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Client Initialize`.

- **Signature:** `void CBNT_WINAPI NdrClientInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |
| 3 | `procNum` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proc num. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrClientInitialize(nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrClientInitializeNew`

**Kind:** `Function` | **Ordinal:** `1179` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (3 across corpus):** `combase!NdrExtpProxyInitialize`, `ole32!ProxyInitialize`, `rpcrt4!NdrAsyncClientCall`
- **Signature:** `void CBNT_WINAPI NdrClientInitializeNew(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |
| 3 | `procNum` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proc num. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrClientInitializeNew(nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrComplexArrayBufferSize`

**Kind:** `Function` | **Ordinal:** `1180` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexarraybuffersize)

The NdrComplexArrayBufferSize function calculates the required buffer size, in bytes, to marshal the complex array.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpComplexArrayBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`
- **Callers (19 across corpus):** `rpcrt4!BufferSizeType@NDR_PIPE_HELPER32`, `rpcrt4!Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrSupplementBufferSize`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrpUnionBufferSize`, `rpcrt4!NdrByteCountPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrComplexArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the complex array to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexArrayBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrComplexArrayFree`

**Kind:** `Function` | **Ordinal:** `1181` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Complex Array Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrPointerFree`; invoked by `rpcrt4!Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!NdrSupplementFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrPointerFree`, `rpcrt4!NdrpComputeVariance`
- **Callers (13 across corpus):** `rpcrt4!Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!NdrSupplementFree`, `rpcrt4!NdrpFreeMemoryList`, `rpcrt4!NdrpUnionFree`, `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`
- **Signature:** `void CBNT_WINAPI NdrComplexArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexArrayFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrComplexArrayMarshall`

**Kind:** `Function` | **Ordinal:** `1182` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexarraymarshall)

The NdrComplexArrayMarshall function marshals the complex array into a network buffer.

- **Direct Callees:** `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrpComplexArrayMarshall`, `rpcrt4!Dispatch@NDR_POINTER_QUEUE`, `rpcrt4!0?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!RpcRaiseException`, `rpcrt4!1NONOICF_POINTER_QUEUE_STATE`
- **Callers (14 across corpus):** `rpcrt4!Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT`, `rpcrt4!MarshallType@NDR_PIPE_HELPER32`, `rpcrt4!NdrSupplementMarshal`, `rpcrt4!NdrpPointerMarshall`, `rpcrt4!NdrpUnionMarshall`, `rpcrt4!NdrByteCountPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrComplexArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the complex array to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexArrayMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrComplexArrayMemorySize`

**Kind:** `Function` | **Ordinal:** `1183` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Complex Array Memory Size`; delegates to `rpcrt4!NdrpComplexArrayMemorySize`, `rpcrt4!NdrComplexArrayMemorySize`, `rpcrt4!RpcRaiseException`; invoked by `rpcrt4!NdrComplexArrayMemorySize`, `rpcrt4!NdrComplexArrayUnmarshall`.

- **Direct Callees:** `rpcrt4!NdrpComplexArrayMemorySize`, `rpcrt4!NdrComplexArrayMemorySize`, `rpcrt4!RpcRaiseException`
- **Callers (2 across corpus):** `rpcrt4!NdrComplexArrayMemorySize`, `rpcrt4!NdrComplexArrayUnmarshall`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrComplexArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexArrayMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrComplexArrayUnmarshall`

**Kind:** `Function` | **Ordinal:** `1184` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexarrayunmarshall)

The NdrComplexArrayUnmarshall function unmarshals the complex array from the network buffer to memory.

- **Direct Callees:** `rpcrt4!NdrComplexArrayMemorySize`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpComplexArrayUnmarshall`, `rpcrt4!NdrpUserMemoryValidate`, `rpcrt4!NdrFullPointerInsertRefId`
- **Callers (11 across corpus):** `rpcrt4!NdrSupplementUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`, `rpcrt4!UnmarshallType@NDR_PIPE_HELPER32`, `rpcrt4!NdrByteCountPointerUnmarshall`, `rpcrt4!NdrMesTypeDecode`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrComplexArrayUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address to a pointer to the unmarshalled complex array. If set to null, or if the fMustAlloc parameter is set to TRUE , the stub will allocate the memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the complex array is to be marshaled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexArrayUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrComplexStructBufferSize`

**Kind:** `Function` | **Ordinal:** `1185` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexstructbuffersize)

The NdrComplexStructBufferSize function calculates the required buffer size, in bytes, to marshal the complex structure.

- **Internal Behavior / Modes:** Dispatches `switch (*v72)` across 15 case(s).
- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!NdrComplexStructBufferSize`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrpEmbeddedPointerBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!FixWireRepForDComVerGTE54`
- **Callers (2 across corpus):** `rpcrt4!NdrComplexStructBufferSize`, `rpcrt4!NdrComplexStructMarshall`
- **Signature:** `void CBNT_WINAPI NdrComplexStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the complex structure to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexStructBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrComplexStructFree`

**Kind:** `Function` | **Ordinal:** `1186` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Complex Struct Free`; delegates to `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!RpcRaiseException`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`.

- **Direct Callees:** `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!RpcRaiseException`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`, `rpcrt4!NdrFullPointerFree`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`
- **Signature:** `void CBNT_WINAPI NdrComplexStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexStructFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrComplexStructMarshall`

**Kind:** `Function` | **Ordinal:** `1187` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexstructmarshall)

The NdrComplexStructMarshall function marshals the complex structure into a network buffer.

- **Internal Behavior / Modes:** Dispatches `switch (v69)` across 3 case(s) (incl. `1`, `2`, `3`).
- **Direct Callees:** `rpcrt4!NdrpArrayDimensions`, `rpcrt4!NdrpLoadNdrOleExtension`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!0?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `rpcrt4!0?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrComplexStructBufferSize`, `rpcrt4!FixWireRepForDComVerGTE54`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrComplexStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the complex structure to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexStructMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrComplexStructMemorySize`

**Kind:** `Function` | **Ordinal:** `1188` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Complex Struct Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!NdrUserMarshalMemorySize`; invoked by `rpcrt4!NdrComplexStructMemorySize`, `rpcrt4!NdrComplexStructUnmarshall`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`, `rpcrt4!NdrComplexStructMemorySize`, `rpcrt4!FixWireRepForDComVerGTE54`, `rpcrt4!NdrpArrayDimensions`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrFullPointerQueryRefId`
- **Callers (2 across corpus):** `rpcrt4!NdrComplexStructMemorySize`, `rpcrt4!NdrComplexStructUnmarshall`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrComplexStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexStructMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrComplexStructUnmarshall`

**Kind:** `Function` | **Ordinal:** `1189` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcomplexstructunmarshall)

The NdrComplexStructUnmarshall function unmarshals the complex structure from the network buffer to memory.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `uFlags2 & 0x11`.
- **Direct Callees:** `rpcrt4!NdrComplexStructComputeConformanceSetup`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!NdrComplexStructMemorySize`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrSimpleStructComputeConformanceSetup`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`, `ntdll!memmove`, `rpcrt4!NdrpEndComputeConformanceContext`, `rpcrt4!NdrpArrayDimensions`
- **Callers (11 across corpus):** `rpcrt4!NdrSupplementUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`, `rpcrt4!UnmarshallType@NDR_PIPE_HELPER32`, `rpcrt4!NdrByteCountPointerUnmarshall`, `rpcrt4!NdrMesTypeDecode`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrComplexStructUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address to a pointer to the unmarshalled complex structure. If set to null, or if the fMustAlloc parameter is set to TRUE , the stub will allocate the memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the complex structure is to be marshaled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrComplexStructUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantArrayBufferSize`

**Kind:** `Function` | **Ordinal:** `1190` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantarraybuffersize)

The NdrConformantArrayBufferSize function calculates the required buffer size, in bytes, to marshal the conformant array.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Callers (17 across corpus):** `rpcrt4!BufferSizeType@NDR_PIPE_HELPER32`, `rpcrt4!Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrSupplementBufferSize`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrpUnionBufferSize`, `rpcrt4!NdrByteCountPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrConformantArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the conformant array to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantArrayBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantArrayFree`

**Kind:** `Function` | **Ordinal:** `1191` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Array Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpEmbeddedPointerFree`; invoked by `rpcrt4!Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!NdrSupplementFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpEmbeddedPointerFree`
- **Callers (15 across corpus):** `rpcrt4!Dispatch@NDR_FREE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!NdrSupplementFree`, `rpcrt4!NdrpFreeMemoryList`, `rpcrt4!NdrpUnionFree`
- **Signature:** `void CBNT_WINAPI NdrConformantArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantArrayFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantArrayMarshall`

**Kind:** `Function` | **Ordinal:** `1192` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantarraymarshall)

The NdrConformantArrayMarshall function marshals the conformant array into a network buffer.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the conformant array to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantArrayMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantArrayMemorySize`

**Kind:** `Function` | **Ordinal:** `1193` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Array Memory Size`; delegates to `rpcrt4!NdrpConformantArrayMemorySize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpConformantArrayMemorySize`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrConformantArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantArrayMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantArrayUnmarshall`

**Kind:** `Function` | **Ordinal:** `1194` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantarrayunmarshall)

The NdrConformantArrayUnmarshall function unmarshals a conformant array.

- **Direct Callees:** `rpcrt4!NdrpConformantArrayUnmarshall`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpUserMemoryValidate`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantArrayUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address to a pointer to the buffer where the conformant array is unmarshalled. If set to null , or if the fMustAlloc is set to TRUE , the stub will allocate the memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the conformant array is to be marshalled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns null upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantArrayUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStringBufferSize`

**Kind:** `Function` | **Ordinal:** `1195` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantstringbuffersize)

The NdrConformantStringBufferSize function calculates the size of the buffer, in bytes, needed to marshal the conformant string.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`
- **Signature:** `void CBNT_WINAPI NdrConformantStringBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the null-terminated conformant string to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** This function has no return values. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStringBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantStringMarshall`

**Kind:** `Function` | **Ordinal:** `1196` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantstringmarshall)

The NdrConformantStringMarshall function marshals the conformant string into a network buffer to be sent to the server.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`
- **Callers (2 across corpus):** `rpcrt4!NdrpPointerMarshall`, `rpcrt4!NdrPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantStringMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the null-terminated conformant string to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStringMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStringMemorySize`

**Kind:** `Function` | **Ordinal:** `1197` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant String Memory Size`; delegates to `rpcrt4!NdrpConformantStringMemorySize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpConformantStringMemorySize`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrConformantStringMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStringMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStringUnmarshall`

**Kind:** `Function` | **Ordinal:** `1198` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconformantstringunmarshall)

The NdrConformantStringUnmarshall function unmarshals the conformant string from the network buffer to memory.

- **Direct Callees:** `rpcrt4!NdrpConformantStringUnmarshall`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!RpcRaiseException`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpUserMemoryValidate`
- **Callers (4 across corpus):** `rpcrt4!Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrpPointerUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrPointerUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantStringUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address to a pointer to the unmarshalled conformant string. If set to null, or if the fMustAlloc is set to TRUE , the stub will allocate the memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the conformant string is to be marshaled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns null upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStringUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStructBufferSize`

**Kind:** `Function` | **Ordinal:** `1199` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Struct Buffer Size`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrConformantStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStructBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantStructFree`

**Kind:** `Function` | **Ordinal:** `1200` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Struct Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrConformantStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStructFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantStructMarshall`

**Kind:** `Function` | **Ordinal:** `1201` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Struct Marshall`; delegates to `rpcrt4!NdrpComputeConformance`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStructMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStructMemorySize`

**Kind:** `Function` | **Ordinal:** `1202` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Struct Memory Size`; delegates to `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpConformanceRangeSizeCheck`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpConformanceRangeSizeCheck`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrConformantStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStructMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantStructUnmarshall`

**Kind:** `Function` | **Ordinal:** `1203` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Struct Unmarshall`; delegates to `rpcrt4!NdrpValidateCorrelatedValue`, `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrConformantStructComputeConformanceSetup`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `uFlags2 & 0x11`.
- **Direct Callees:** `rpcrt4!NdrpValidateCorrelatedValue`, `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrConformantStructComputeConformanceSetup`, `rpcrt4!NdrpValidateComputeConformanceValue`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrpAddCorrelationData`, `rpcrt4!NdrpCheckClientTopLevelConformance`, `rpcrt4!NdrpUserMemoryValidate`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantStructUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in, opt` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantStructUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingArrayBufferSize`

**Kind:** `Function` | **Ordinal:** `1204` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Array Buffer Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpConformantVaryingArrayBufferSize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpConformantVaryingArrayBufferSize`
- **Signature:** `void CBNT_WINAPI NdrConformantVaryingArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingArrayBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantVaryingArrayFree`

**Kind:** `Function` | **Ordinal:** `1205` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Array Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrConformantVaryingArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingArrayFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantVaryingArrayMarshall`

**Kind:** `Function` | **Ordinal:** `1206` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Array Marshall`; delegates to `rpcrt4!NdrpConformantVaryingArrayMarshall`.

- **Direct Callees:** `rpcrt4!NdrpConformantVaryingArrayMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantVaryingArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingArrayMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingArrayMemorySize`

**Kind:** `Function` | **Ordinal:** `1207` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Array Memory Size`; delegates to `rpcrt4!NdrpConformantVaryingArrayMemorySize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpConformantVaryingArrayMemorySize`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrConformantVaryingArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingArrayMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingArrayUnmarshall`

**Kind:** `Function` | **Ordinal:** `1208` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Array Unmarshall`; delegates to `rpcrt4!NdrpConformantVaryingArrayUnmarshall`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpUserMemoryValidate`, `rpcrt4!NdrFullPointerInsertRefId`.

- **Direct Callees:** `rpcrt4!NdrpConformantVaryingArrayUnmarshall`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpUserMemoryValidate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantVaryingArrayUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingArrayUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingStructBufferSize`

**Kind:** `Function` | **Ordinal:** `1209` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Struct Buffer Size`; delegates to `rpcrt4!NdrpEmbeddedPointerBufferSize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpEmbeddedPointerBufferSize`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrConformantVaryingStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingStructBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantVaryingStructFree`

**Kind:** `Function` | **Ordinal:** `1210` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Struct Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrConformantVaryingStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingStructFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConformantVaryingStructMarshall`

**Kind:** `Function` | **Ordinal:** `1211` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Struct Marshall`; delegates to `ntdll!memmove`, `rpcrt4!NdrpConformantVaryingArrayMarshall`, `rpcrt4!NdrpConformantStringMarshall`, `rpcrt4!NdrpEmbeddedPointerMarshall`.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!NdrpConformantVaryingArrayMarshall`, `rpcrt4!NdrpConformantStringMarshall`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantVaryingStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingStructMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingStructMemorySize`

**Kind:** `Function` | **Ordinal:** `1212` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Struct Memory Size`; delegates to `rpcrt4!NdrpConformantVaryingArrayMemorySize`, `rpcrt4!NdrpConformantStringMemorySize`, `rpcrt4!NdrpEmbeddedPointerMemorySize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpConformantVaryingArrayMemorySize`, `rpcrt4!NdrpConformantStringMemorySize`, `rpcrt4!NdrpEmbeddedPointerMemorySize`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrConformantVaryingStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingStructMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrConformantVaryingStructUnmarshall`

**Kind:** `Function` | **Ordinal:** `1213` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Conformant Varying Struct Unmarshall`; delegates to `rpcrt4!NdrConformantVaryingStructComputeConformanceSetup`, `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpCheckCorrelation`, `rpcrt4!MultiplyWithOverflowCheck`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `uFlags2 & 0x11`.
- **Direct Callees:** `rpcrt4!NdrConformantVaryingStructComputeConformanceSetup`, `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpCheckCorrelation`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!Feature_4038823224__private_IsEnabledDeviceUsageNoInline`, `rpcrt4!NdrpGetDisableClientHardeningAndLog`, `rpcrt4!NdrpCheckClientTopLevelConformance`, `rpcrt4!NdrpValidateComputeConformanceValue`, `rpcrt4!NdrpStringStructLen`, `rpcrt4!NdrpGetLHBackwardCompatOption`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrConformantVaryingStructUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrConformantVaryingStructUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrContextHandleInitialize`

**Kind:** `Function` | **Ordinal:** `1214` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcontexthandleinitialize)

The NdrContextHandleInitialize function initializes a new RPC context handle.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `pFormat & 0x18`, `pFormat & 0x10`.
- **Direct Callees:** `rpcrt4!NDRSContextUnmarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Callers (1 across corpus):** `rpcrt4!NdrMarshallHandle`
- **Signature:** `void* CBNT_WINAPI NdrContextHandleInitialize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that contains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to a FORMAT_STRING structure that contains the format of the new context handle. |

- **Returns:** Returns a NDR_SCONTEXT structure that provides a newly initialized context on return or raises exception upon error.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrContextHandleInitialize(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrContextHandleSize`

**Kind:** `Function` | **Ordinal:** `1215` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrcontexthandlesize)

The NdrContextHandleSize function returns the size of the supplied RPC context handle.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrContextHandleSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that contains the current status of the RPC stub. The BufferLength member contains the size of the context handle, in bytes. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string buffer that contains an RPC context handle. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to a FORMAT_STRING structure that contains the format of the context handle specified in pMemory . |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrContextHandleSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConvert`

**Kind:** `Function` | **Ordinal:** `1216` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrconvert)

The NdrConvert function converts the network buffer from the data representation of the sender to the data representation of the receiver if they are different.

- **Direct Callees:** `rpcrt4!NdrSimpleTypeConvert`
- **Callers (1 across corpus):** `rpcrt4!NdrpDataBufferInit`
- **Signature:** `void CBNT_WINAPI NdrConvert(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The pRpcMsg member points to a structure whose Buffer member contains the data to convert. This structure is for internal use only and should not be modified. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to type format of the data to convert. |

- **Returns:** This function has no return values. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConvert(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrConvert2`

**Kind:** `Function` | **Ordinal:** `1217` | **CC:** `stdcall` | **x86 stack:** `12B`

Converts 2; delegates to `rpcrt4!NdrSimpleTypeConvert`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `pFormat & 0x800`.
- **Direct Callees:** `rpcrt4!NdrSimpleTypeConvert`
- **Callers (3 across corpus):** `combase!NdrpReleaseMarshalBuffer`, `ole32!Unmarshal@CallFrame`, `rpcrt4!NdrpClientUnMarshal`
- **Signature:** `void CBNT_WINAPI NdrConvert2(void* pStubMsg, const std::uint8_t* pFormat, std::int32_t numberParams)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 2 | `numberParams` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying number params. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrConvert2(nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrCorrelationFree`

**Kind:** `Function` | **Ordinal:** `1218` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Correlation Free`; delegates to `rpcrt4!FreeWrapper`; invoked by `combase!NdrpFreeDcomAsyncMsg`, `rpcrt4!NdrMesProcEncodeDecode2`, `rpcrt4!NdrMesProcEncodeDecode2$fin$0`.

- **Direct Callees:** `rpcrt4!FreeWrapper`
- **Callers (6 across corpus):** `combase!NdrpFreeDcomAsyncMsg`, `rpcrt4!NdrMesProcEncodeDecode2`, `rpcrt4!NdrMesProcEncodeDecode2$fin$0`, `rpcrt4!NdrMesTypeDecode2$fin$1`, `rpcrt4!NdrStubCall2$fin$3`, `rpcrt4!NdrpPicklingClientFinally`
- **Signature:** `void CBNT_WINAPI NdrCorrelationFree(void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrCorrelationFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrCorrelationInitialize`

**Kind:** `Function` | **Ordinal:** `1219` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Correlation Initialize`; invoked by `combase!NdrpBeginDcomAsyncClientCall`, `combase!NdrpFinishDcomAsyncClientCall`, `combase!NdrDcomAsyncStubCall`.

- **Callers (8 across corpus):** `combase!NdrpBeginDcomAsyncClientCall`, `combase!NdrpFinishDcomAsyncClientCall`, `combase!NdrDcomAsyncStubCall`, `ole32!GetMarshalSizeMax@CallFrame`, `ole32!Marshal@CallFrame`, `ole32!Unmarshal@CallFrame`
- **Signature:** `void CBNT_WINAPI NdrCorrelationInitialize(void* pStubMsg, void* pMemory, std::uint32_t cacheSize, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing memory storage. |
| 2 | `cacheSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of cache size. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrCorrelationInitialize(nullptr, nullptr, 0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrCorrelationPass`

**Kind:** `Function` | **Ordinal:** `1220` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Correlation Pass`; delegates to `rpcrt4!NdrpValidateCorrelatedValue`.

- **Direct Callees:** `rpcrt4!NdrpValidateCorrelatedValue`
- **Signature:** `void CBNT_WINAPI NdrCorrelationPass(void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrCorrelationPass(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrCreateServerInterfaceFromStub`

**Kind:** `Function` | **Ordinal:** `1221` | **CC:** `stdcall` | **x86 stack:** `8B`

Creates server interface from stub; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrCreateServerInterfaceFromStub(void* pStub, void* pServerIf)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStub` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub storage. |
| 1 | `pServerIf` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing server if storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrCreateServerInterfaceFromStub(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrDcomAsyncClientCall`

**Kind:** `Function` | **Ordinal:** `1222` | **CC:** `cdecl` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrdcomasyncclientcall)

[NdrDcomAsyncClientCall is not supported and may be altered or unavailable in the future.] NdrDcomAsyncClientCall may be altered or unavailable.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::intptr_t __cdecl NdrDcomAsyncClientCall(void* pStubDescriptor, const std::uint8_t* pFormat, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrDcomAsyncClientCall(); fn.has_value())
{
    (*fn)(nullptr, nullptr);
}
```

### `rpcrt4!NdrDcomAsyncStubCall`

**Kind:** `Function` | **Ordinal:** `1223` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Dcom Async Stub Call`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrDcomAsyncStubCall(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pThis` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing this storage. |
| 1 | `pChannel` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing channel storage. |
| 2 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 3 | `pdwStubPhase` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing stub phase storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t pdwStubPhaseVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrDcomAsyncStubCall(nullptr, nullptr, nullptr, &pdwStubPhaseVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrDllCanUnloadNow`

**Kind:** `Function` | **Ordinal:** `1224` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrdllcanunloadnow)

The NdrDllCanUnloadNow function determines whether the DLL that implements the proxy and stub is still in use. If not, the caller can safely unload the DLL from memory.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (389 across corpus):** `aadtb!DllCanUnloadNow`, `acppage!DllCanUnloadNow`, `actioncenter!DllCanUnloadNow`, `actxprxy!DllCanUnloadNow`, `adaptivecards!DllCanUnloadNow`, `amsiproxy!DllCanUnloadNow`
- **Signature:** `std::int32_t CBNT_WINAPI NdrDllCanUnloadNow(void* pPSFactoryBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pPSFactoryBuffer` | `void*` | `in` | `8/4B` | Pointer to the CStdPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns S_OK if the DLL can be unloaded. Otherwise, it returns S_FALSE if the DLL cannot be unloaded.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrDllCanUnloadNow(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrDllGetClassObject`

**Kind:** `Function` | **Ordinal:** `1225` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrdllgetclassobject)

The NdrDllGetClassObject function retrieves the class object of the proxy or stub.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (410 across corpus):** `aadtb!DllGetClassObject`, `acppage!DllGetClassObject`, `actioncenter!DllGetClassObject`, `actxprxy!DllGetClassObject`, `adaptivecards!DllGetClassObject`, `amsiproxy!DllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI NdrDllGetClassObject(const void* rclsid, const void* riid, void** ppv, void** pProxyFileList, const void* pclsid, void* pPSFactoryBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | Class identifier of the proxy or stub to retrieve. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | Interface identifier of the IPSFactoryBuffer interface. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | Address of the output variable that receives the interface pointer requested in riid . |
| 3 | `pProxyFileList` | `void**` | `in` | `8/4B` | Pointer to the ProxyFileInfo structure, which contains information about the proxy and stub. |
| 4 | `pclsid` | `const void*` | `in` | `8/4B` | Pointer to the class identifier of the proxy or stub. Specify pclsid if the PROXY_CLSID constant is defined in the source code or as a C compiler option. |
| 5 | `pPSFactoryBuffer` | `void*` | `in` | `8/4B` | Pointer to the IPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* ppvOut = nullptr;
void* pProxyFileListOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrDllGetClassObject(nullptr, nullptr, &ppvOut, &pProxyFileListOut, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrDllRegisterProxy`

**Kind:** `Function` | **Ordinal:** `1226` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrdllregisterproxy)

The NdrDllRegisterProxy function creates a registry entry for the interfaces contained in the proxy DLL.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (157 across corpus):** `actxprxy!DllRegisterServer`, `amsiproxy!DllRegisterServer`, `audioses!DllRegisterServer`, `authhostproxy!DllRegisterServer`, `bcastdvr.proxy!DllRegisterServer`, `bitsproxy!DllRegisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI NdrDllRegisterProxy(HMODULE hDll, void** pProxyFileList, const void* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDll` | `HMODULE` | `in` | `8/4B` | Handle to the proxy DLL. |
| 1 | `pProxyFileList` | `void**` | `in` | `8/4B` | Pointer to a ProxyFileInfo structure generated by MIDL. |
| 2 | `pclsid` | `const void*` | `in` | `8/4B` | Pointer to the class identifier of the proxy being registered. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* pProxyFileListOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrDllRegisterProxy(nullptr, &pProxyFileListOut, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrDllUnregisterProxy`

**Kind:** `Function` | **Ordinal:** `1227` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrdllunregisterproxy)

The NdrDllUnregisterProxy function removes a registry entry for the interfaces contained in the proxy DLL.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (148 across corpus):** `actxprxy!DllUnregisterServer`, `amsiproxy!DllUnregisterServer`, `audioses!DllUnregisterServer`, `authhostproxy!DllUnregisterServer`, `bcastdvr.proxy!DllUnregisterServer`, `bitsproxy!DllUnregisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI NdrDllUnregisterProxy(HMODULE hDll, void** pProxyFileList, const void* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDll` | `HMODULE` | `in` | `8/4B` | Handle to the proxy DLL. |
| 1 | `pProxyFileList` | `void**` | `in` | `8/4B` | Pointer to a ProxyFileInfo structure generated by MIDL. |
| 2 | `pclsid` | `const void*` | `in` | `8/4B` | Pointer to a class identifier of the proxy being unregistered. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* pProxyFileListOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrDllUnregisterProxy(nullptr, &pProxyFileListOut, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrEncapsulatedUnionBufferSize`

**Kind:** `Function` | **Ordinal:** `1228` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Encapsulated Union Buffer Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionBufferSize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionBufferSize`
- **Signature:** `void CBNT_WINAPI NdrEncapsulatedUnionBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrEncapsulatedUnionBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrEncapsulatedUnionFree`

**Kind:** `Function` | **Ordinal:** `1229` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Encapsulated Union Free`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionFree`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionFree`
- **Signature:** `void CBNT_WINAPI NdrEncapsulatedUnionFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrEncapsulatedUnionFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrEncapsulatedUnionMarshall`

**Kind:** `Function` | **Ordinal:** `1230` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Encapsulated Union Marshall`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionMarshall`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrEncapsulatedUnionMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrEncapsulatedUnionMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrEncapsulatedUnionMemorySize`

**Kind:** `Function` | **Ordinal:** `1231` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Encapsulated Union Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionMemorySize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpUnionMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrEncapsulatedUnionMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrEncapsulatedUnionMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrEncapsulatedUnionUnmarshall`

**Kind:** `Function` | **Ordinal:** `1232` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Encapsulated Union Unmarshall`; delegates to `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrSimpleTypeUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`.

- **Direct Callees:** `rpcrt4!NdrSafeAllocate`, `ntdll!memset`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrSimpleTypeUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrEncapsulatedUnionUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrEncapsulatedUnionUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrFixedArrayBufferSize`

**Kind:** `Function` | **Ordinal:** `1233` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Fixed Array Buffer Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrFixedArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrFixedArrayBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrFixedArrayFree`

**Kind:** `Function` | **Ordinal:** `1234` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Fixed Array Free`; delegates to `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrFixedArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrFixedArrayFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrFixedArrayMarshall`

**Kind:** `Function` | **Ordinal:** `1235` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Fixed Array Marshall`; delegates to `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrFixedArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFixedArrayMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrFixedArrayMemorySize`

**Kind:** `Function` | **Ordinal:** `1236` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Fixed Array Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerMemorySize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrFixedArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFixedArrayMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrFixedArrayUnmarshall`

**Kind:** `Function` | **Ordinal:** `1237` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Fixed Array Unmarshall`; delegates to `ntdll!memmove`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrFixedArrayUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in, opt` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFixedArrayUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrFreeBuffer`

**Kind:** `Function` | **Ordinal:** `1238` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases buffer.

- **Direct Callees:** `rpcrt4!McGenEventWrite_EtwEventWriteTransfer`
- **Callers (4 across corpus):** `rpcrt4!NdrpAsyncHandlePipeError`, `rpcrt4!NdrpClientCall2`, `rpcrt4!NdrpFreeAsyncMsg`, `rpcrt4!NdrpClientFinally`
- **Signature:** `void CBNT_WINAPI NdrFreeBuffer(void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrFreeBuffer(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrFullPointerFree`

**Kind:** `Function` | **Ordinal:** `1012` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Free`.

- **Signature:** `std::int32_t CBNT_WINAPI NdrFullPointerFree(void* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerFree(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrFullPointerInsertRefId`

**Kind:** `Function` | **Ordinal:** `1013` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Insert Ref Id`.

- **Signature:** `void CBNT_WINAPI NdrFullPointerInsertRefId(void* arg1, std::uint32_t arg2, std::uint8_t* arg3, void* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg3 storage. |
| 3 | `arg4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg4 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerInsertRefId(nullptr, 0U, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrFullPointerQueryPointer`

**Kind:** `Function` | **Ordinal:** `1014` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Query Pointer`.

- **Signature:** `std::int32_t CBNT_WINAPI NdrFullPointerQueryPointer(void* arg1, void* arg2, std::uint8_t* arg3, std::uint8_t arg4, std::uint32_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg3 storage. |
| 3 | `arg4` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg4. |
| 4 | `arg5` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg5 storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg5Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerQueryPointer(nullptr, nullptr, nullptr, 0U, &arg5Val);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrFullPointerQueryRefId`

**Kind:** `Function` | **Ordinal:** `1015` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Query Ref Id`.

- **Signature:** `std::int32_t CBNT_WINAPI NdrFullPointerQueryRefId(void* arg1, std::uint32_t arg2, std::uint8_t arg3, void** arg4, void** arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg3. |
| 3 | `arg4` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg4. |
| 4 | `arg5` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg5. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* arg4Out = nullptr;
void* arg5Out = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerQueryRefId(nullptr, 0U, 0U, &arg4Out, &arg5Out);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrFullPointerXlatFree`

**Kind:** `Function` | **Ordinal:** `1239` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Xlat Free`; delegates to `rpcrt4!FreeWrapper`, `rpcrt4!1?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT`, `rpcrt4!1?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT`; invoked by `combase!NdrpFreeDcomAsyncMsg`, `combase!NdrpReleaseMarshalBuffer`, `combase!Ndr64pReleaseMarshalBuffer`.

- **Direct Callees:** `rpcrt4!FreeWrapper`, `rpcrt4!1?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT`, `rpcrt4!1?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT`
- **Callers (15 across corpus):** `combase!NdrpFreeDcomAsyncMsg`, `combase!NdrpReleaseMarshalBuffer`, `combase!Ndr64pReleaseMarshalBuffer`, `combase!Ndr64pReleaseMarshalBuffer$fin$1`, `rpcrt4!Ndr64AsyncServerWorker`, `rpcrt4!Ndr64StubWorker`
- **Signature:** `void CBNT_WINAPI NdrFullPointerXlatFree(void* pXlatTables)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pXlatTables` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing xlat tables storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerXlatFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrFullPointerXlatInit`

**Kind:** `Function` | **Ordinal:** `1240` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Full Pointer Xlat Init`; delegates to `rpcrt4!I_RpcAllocate`, `rpcrt4!AllocWrapper`, `rpcrt4!Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT`, `rpcrt4!Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT`; invoked by `combase!NdrpBeginDcomAsyncClientCall`, `combase!NdrpReleaseMarshalBuffer`, `combase!Ndr64DcomAsyncStubCall`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `NumberOfPointers & 0x80000000`.
- **Direct Callees:** `rpcrt4!I_RpcAllocate`, `rpcrt4!AllocWrapper`, `rpcrt4!Init@?$NDRHash@U_REFID_TO_FULLPTR_ELEMENT`, `rpcrt4!Init@?$NDRHash@U_FULL_PTR_TO_REFID_ELEMENT`, `rpcrt4!NdrFullPointerXlatFree`, `rpcrt4!RpcRaiseException`
- **Callers (9 across corpus):** `combase!NdrpBeginDcomAsyncClientCall`, `combase!NdrpReleaseMarshalBuffer`, `combase!Ndr64DcomAsyncStubCall`, `combase!Ndr64pReleaseMarshalBuffer`, `combase!NdrDcomAsyncStubCall`, `rpcrt4!Ndr64pClientInit`
- **Signature:** `void* CBNT_WINAPI NdrFullPointerXlatInit(std::uint32_t numberOfPointers, std::uint32_t xlatSide)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `numberOfPointers` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying number of pointers. |
| 1 | `xlatSide` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying xlat side. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrFullPointerXlatInit(0U, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrGetBaseInterfaceFromStub`

**Kind:** `Function` | **Ordinal:** `1241` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves base interface from stub; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrGetBaseInterfaceFromStub(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetBaseInterfaceFromStub(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrGetBuffer`

**Kind:** `Function` | **Ordinal:** `1242` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves buffer; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!RpcRaiseException`, `rpcrt4!IsEEInfoEtwEnabled`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoChain`, `rpcrt4!RpcRaiseException`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!GetImpersonationLevel@BINDING_HANDLE`, `rpcrt4!McTemplateU0jqqzzzqqq_EtwEventWriteTransfer`
- **Callers (3 across corpus):** `rpcrt4!NdrGetPipeBuffer`, `rpcrt4!NdrpCompleteAsyncServerCall`, `rpcrt4!NdrAsyncClientCall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrGetBuffer(void* pStubMsg, std::uint32_t bufferLength, void* handle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `bufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer length. |
| 2 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetBuffer(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrGetDcomProtocolVersion`

**Kind:** `Function` | **Ordinal:** `1243` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves dcom protocol version; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrGetDcomProtocolVersion(void* pStubMsg, void* pVersion)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pVersion` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing version storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetDcomProtocolVersion(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrGetSimpleTypeBufferAlignment`

**Kind:** `Function` | **Ordinal:** `1244` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves simple type buffer alignment.

- **Callers (3 across corpus):** `ole32!MarshalParam@CallFrame`, `ole32!Unmarshal@Interceptor`, `ole32!UnmarshalParam@CallFrame`
- **Signature:** `std::uint8_t CBNT_WINAPI NdrGetSimpleTypeBufferAlignment(std::uint8_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetSimpleTypeBufferAlignment(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrGetSimpleTypeBufferSize`

**Kind:** `Function` | **Ordinal:** `1245` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves simple type buffer size.

- **Callers (3 across corpus):** `ole32!MarshalParam@CallFrame`, `ole32!Unmarshal@Interceptor`, `ole32!UnmarshalParam@CallFrame`
- **Signature:** `std::uint8_t CBNT_WINAPI NdrGetSimpleTypeBufferSize(std::uint8_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetSimpleTypeBufferSize(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrGetSimpleTypeMemorySize`

**Kind:** `Function` | **Ordinal:** `1246` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves simple type memory size.

- **Callers (10 across corpus):** `ole32!Copy@CallFrame`, `ole32!CopyWorker@CallFrame`, `ole32!Free@CallFrame`, `ole32!FreeWorker@CallFrame`, `ole32!MemoryIncrement@CallFrame`, `ole32!OutCopy@CallFrame`
- **Signature:** `std::size_t CBNT_WINAPI NdrGetSimpleTypeMemorySize(std::size_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::size_t` | `in` | `8/4B` | Value parameter (`std::size_t`) specifying arg1. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetSimpleTypeMemorySize(0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrGetTypeFlags`

**Kind:** `Function` | **Ordinal:** `1247` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves type flags.

- **Callers (12 across corpus):** `combase!GetMemorySize@WinrtTypeSerializerNdrHelper`, `combase!NdrpCheckFirstElementForUDT`, `combase!NdrpCloneInOnlyCorrArgs`, `ole32!CopyWorker@CallFrame`, `ole32!Free@CallFrame`, `ole32!FreeParam@CallFrame`
- **Signature:** `std::uintptr_t CBNT_WINAPI NdrGetTypeFlags(std::uint8_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg1. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetTypeFlags(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrGetUserMarshalInfo`

**Kind:** `Function` | **Ordinal:** `1248` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrgetusermarshalinfo)

The NdrGetUserMarshalInfo function provides additional information to wire_marshal and user_marshal helper functions.

- **Callers (32 across corpus):** `actxprxy!_GetMarshalBufferSize`, `combase!0CUserMarshalInfo`, `combase!HSTRING_UserMarshal_impl`, `combase!WdtpRemotableHandle_UserUnmarshal`, `combase!CLIPFORMAT_UserUnmarshal64`, `combase!HSTRING_UserMarshal`
- **Signature:** `std::int32_t CBNT_WINAPI NdrGetUserMarshalInfo(std::uint32_t* pFlags, std::uint32_t informationLevel, void* pMarshalInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFlags` | `std::uint32_t*` | `in` | `8/4B` | Pointer by the same name that RPC passed to the helper function. |
| 1 | `informationLevel` | `std::uint32_t` | `in` | `4/4B` | Desired level of detail to be received. Different levels imply different sets of information fields. Only level 1 is currently defined. |
| 2 | `pMarshalInfo` | `void*` | `in` | `8/4B` | Address of a memory buffer, supplied by the application, to receive the requested information. The buffer must be at least as large as the information structure indicated by InformationLevel . |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t pFlagsVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrGetUserMarshalInfo(&pFlagsVal, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrInterfacePointerBufferSize`

**Kind:** `Function` | **Ordinal:** `1249` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrinterfacepointerbuffersize)

The NdrInterfacePointerBufferSize function calculates the size of the buffer, in bytes, needed to marshal the interface pointer.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `rpcrt4!Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrComplexStructBufferSize`, `rpcrt4!NdrPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrInterfacePointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the interface pointer to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** This function has no return values. If an error occurs, the function throws one of the following exception codes. In addition, the function can throw exception codes from CoGetMarshalSizeMax .
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrInterfacePointerBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrInterfacePointerFree`

**Kind:** `Function` | **Ordinal:** `1250` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrinterfacepointerfree)

The NdrInterfacePointerFree function releases the interface pointer.

- **Signature:** `void CBNT_WINAPI NdrInterfacePointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the interface pointer to be released. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrInterfacePointerFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrInterfacePointerMarshall`

**Kind:** `Function` | **Ordinal:** `1251` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrinterfacepointermarshall)

The NdrInterfacePointerMarshall function marshals the interface pointer into a network buffer to be sent to the server.

- **Callers (3 across corpus):** `rpcrt4!Dispatch@NDR_MRSHL_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrpPointerMarshall`, `rpcrt4!NdrPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrInterfacePointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the interface pointer to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. If an error occurs, the function throws one of the following exception codes. In addition, the function can throw exception codes from CoMarshalInterface .
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrInterfacePointerMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrInterfacePointerMemorySize`

**Kind:** `Function` | **Ordinal:** `1252` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (3 across corpus):** `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrpPointerMemorySize`, `rpcrt4!NdrComplexStructMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrInterfacePointerMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrInterfacePointerMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrInterfacePointerUnmarshall`

**Kind:** `Function` | **Ordinal:** `1253` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrinterfacepointerunmarshall)

The NdrInterfacePointerUnmarshall function unmarshalls the data referenced by the interface pointer from the network buffer to memory.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `rpcrt4!Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrpPointerUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrPointerUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrInterfacePointerUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Pointer to a pointer to the unmarshalled interface pointer. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Unused. |

- **Returns:** Returns NULL upon success. If an error occurs, the function throws one of the following exception codes. In addition, the function can throw exception codes from CoUnmarshalInterface .
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrInterfacePointerUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrMapCommAndFaultStatus`

**Kind:** `Function` | **Ordinal:** `1254` | **CC:** `stdcall` | **x86 stack:** `16B`

Maps comm and fault status.

- **Callers (2 across corpus):** `rpcrt4!NdrAsyncClientCall`, `rpcrt4!NdrClientMapCommFault`
- **Signature:** `std::int32_t CBNT_WINAPI NdrMapCommAndFaultStatus(void* pStubMsg, std::uint32_t* pCommStatus, std::uint32_t* pFaultStatus, std::int32_t status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pCommStatus` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving comm status on output. |
| 2 | `pFaultStatus` | `std::uint32_t*` | `out, opt` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving fault status on output. |
| 3 | `status` | `std::int32_t` | `in, opt` | `4/4B` | Value parameter (`std::int32_t`) specifying status. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`
```cpp
std::uint32_t pCommStatusVal{};
std::uint32_t pFaultStatusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMapCommAndFaultStatus(nullptr, &pCommStatusVal, &pFaultStatusVal, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrMesProcEncodeDecode`

**Kind:** `Function` | **Ordinal:** `1255` | **CC:** `cdecl` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Proc Encode Decode`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrFullPointerXlatInit`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpProcHeaderMarshall`.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrFullPointerXlatInit`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpProcHeaderMarshall`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `ntdll!memset`, `rpcrt4!NdrpWritePicklingBuffer`, `rpcrt4!NdrpProcHeaderUnmarshall`, `rpcrt4!NdrpDataBufferInit`
- **Signature:** `void __cdecl NdrMesProcEncodeDecode(void* handle, const void* stubDesc, const std::uint8_t* formatString, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `stubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 2 | `formatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrMesProcEncodeDecode(); fn.has_value())
{
    (*fn)(nullptr, nullptr, nullptr);
}
```

### `rpcrt4!NdrMesProcEncodeDecode2`

**Kind:** `Function` | **Ordinal:** `1256` | **CC:** `cdecl` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/midles/nf-midles-ndrmesprocencodedecode2)

[NdrMesProcEncodeDecode2 is not supported and may be altered or unavailable in the future.] NdrMesProcEncodeDecode2 may be altered or unavailable.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpClientInit`, `rpcrt4!NdrpSizing`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpProcHeaderMarshall`, `rpcrt4!NdrpClientMarshal`, `rpcrt4!NdrpWritePicklingBuffer`
- **Signature:** `std::intptr_t __cdecl NdrMesProcEncodeDecode2(void* handle, const void* stubDesc, const std::uint8_t* formatString, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `stubDesc` | `const void*` | `in` | `8/4B` | Reserved. |
| 2 | `formatString` | `const std::uint8_t*` | `in` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrMesProcEncodeDecode2(); fn.has_value())
{
    (*fn)(nullptr, nullptr, nullptr);
}
```

### `rpcrt4!NdrMesProcEncodeDecode3`

**Kind:** `Function` | **Ordinal:** `1257` | **CC:** `cdecl`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Proc Encode Decode3`; delegates to `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!NdrMesProcDecode3`, `rpcrt4!NdrMesProcEncode3`; invoked by `localspl!JobNamedPropertyPickleArrayDecode`, `localspl!JobNamedPropertyPickleArrayEncode`, `srumsvc!SruDbMarshalCheckpointData`.

- **Direct Callees:** `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!NdrMesProcDecode3`, `rpcrt4!NdrMesProcEncode3`
- **Callers (6 across corpus):** `localspl!JobNamedPropertyPickleArrayDecode`, `localspl!JobNamedPropertyPickleArrayEncode`, `srumsvc!SruDbMarshalCheckpointData`, `srumsvc!SruDbUnmarshalCheckpointData`, `win32spl!sub_180080910`, `win32spl!sub_180080950`
- **Signature:** `std::intptr_t __cdecl NdrMesProcEncodeDecode3(void* handle, const void* proxyInfo, std::uint32_t procNum, void* returnValue, ...)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 2 | `procNum` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying proc num. |
| 3 | `returnValue` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving return value on output. |

- **Returns:** Returns `std::intptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto fn = CbNt::Layers::RpcRt4::ResolveNdrMesProcEncodeDecode3(); fn.has_value())
{
    (*fn)(nullptr, nullptr, 0U, nullptr);
}
```

### `rpcrt4!NdrMesSimpleTypeAlignSize`

**Kind:** `Function` | **Ordinal:** `1258` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Align Size`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpCommonTypeHeaderSize`; invoked by `rpcrt4!NdrMesSimpleTypeEncode`.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpCommonTypeHeaderSize`
- **Callers (1 across corpus):** `rpcrt4!NdrMesSimpleTypeEncode`
- **Signature:** `std::size_t CBNT_WINAPI NdrMesSimpleTypeAlignSize(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeAlignSize(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrMesSimpleTypeAlignSizeAll`

**Kind:** `Function` | **Ordinal:** `1259` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Align Size All`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!ValidateMesSimpleTypeAll`, `rpcrt4!NdrpCommonTypeHeaderSize`; invoked by `rpcrt4!NdrMesSimpleTypeEncodeAll`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!ValidateMesSimpleTypeAll`, `rpcrt4!NdrpCommonTypeHeaderSize`, `rpcrt4!Ndr64pCommonTypeHeaderSize`
- **Callers (1 across corpus):** `rpcrt4!NdrMesSimpleTypeEncodeAll`
- **Signature:** `std::size_t CBNT_WINAPI NdrMesSimpleTypeAlignSizeAll(void* handle, const void* proxyInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeAlignSizeAll(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrMesSimpleTypeDecode`

**Kind:** `Function` | **Ordinal:** `1260` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Decode`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpReadPicklingBuffer`, `rpcrt4!NdrSimpleTypeConvert`.

- **Internal Behavior / Modes:** Dispatches `switch (Size)` across 7 case(s) (incl. `9`, `10`, `14`, `16`, `11`, `12`).
- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpReadPicklingBuffer`, `rpcrt4!NdrSimpleTypeConvert`
- **Signature:** `void CBNT_WINAPI NdrMesSimpleTypeDecode(void* handle, void* pObject, std::int16_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |
| 2 | `size` | `std::int16_t` | `in` | `2/2B` | Count or size value (`std::int16_t`) specifying the extent of size. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeDecode(nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesSimpleTypeDecodeAll`

**Kind:** `Function` | **Ordinal:** `1261` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Decode All`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!Ndr64pCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpReadPicklingBuffer`.

- **Internal Behavior / Modes:** Dispatches `switch (Size)` across 6 case(s) (incl. `9`, `10`, `14`, `16`, `11`, `12`).
- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!Ndr64pCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpReadPicklingBuffer`, `rpcrt4!ValidateMesSimpleTypeAll`, `rpcrt4!NdrSimpleTypeConvert`
- **Signature:** `void CBNT_WINAPI NdrMesSimpleTypeDecodeAll(void* handle, const void* proxyInfo, void* object, std::int16_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 2 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |
| 3 | `size` | `std::int16_t` | `in` | `2/2B` | Count or size value (`std::int16_t`) specifying the extent of size. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeDecodeAll(nullptr, nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesSimpleTypeEncode`

**Kind:** `Function` | **Ordinal:** `1262` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Encode`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrMesSimpleTypeAlignSize`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpCommonTypeHeaderMarshall`.

- **Internal Behavior / Modes:** Dispatches `switch (Size)` across 4 case(s) (incl. `1`, `2`, `4`, `8`).
- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrMesSimpleTypeAlignSize`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpCommonTypeHeaderMarshall`, `rpcrt4!NdrpWritePicklingBuffer`
- **Signature:** `void CBNT_WINAPI NdrMesSimpleTypeEncode(void* handle, const void* pStubDesc, const void* pObject, std::int16_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 2 | `pObject` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |
| 3 | `size` | `std::int16_t` | `in` | `2/2B` | Count or size value (`std::int16_t`) specifying the extent of size. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeEncode(nullptr, nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesSimpleTypeEncodeAll`

**Kind:** `Function` | **Ordinal:** `1263` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Simple Type Encode All`; delegates to `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!NdrMesSimpleTypeAlignSizeAll`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpCommonTypeHeaderMarshall`.

- **Internal Behavior / Modes:** Dispatches `switch (Size)` across 4 case(s) (incl. `1`, `2`, `4`, `8`).
- **Direct Callees:** `rpcrt4!Ndr64pValidateMesHandle`, `rpcrt4!NdrMesSimpleTypeAlignSizeAll`, `rpcrt4!NdrpAllocPicklingBuffer`, `rpcrt4!NdrpCommonTypeHeaderMarshall`, `rpcrt4!Ndr64pCommonTypeHeaderMarshall`, `rpcrt4!NdrpWritePicklingBuffer`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrMesSimpleTypeEncodeAll(void* handle, const void* proxyInfo, const void* object, std::int16_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 2 | `object` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |
| 3 | `size` | `std::int16_t` | `in` | `2/2B` | Count or size value (`std::int16_t`) specifying the extent of size. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesSimpleTypeEncodeAll(nullptr, nullptr, nullptr, 0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeAlignSize`

**Kind:** `Function` | **Ordinal:** `1264` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Align Size`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`
- **Signature:** `std::size_t CBNT_WINAPI NdrMesTypeAlignSize(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 2 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 3 | `pObject` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeAlignSize(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrMesTypeAlignSize2`

**Kind:** `Function` | **Ordinal:** `1265` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Align Size2`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`; invoked by `combase!$GetSizeForEncodingWorker@UErrorInformationExten`, `combase!GetMarshalSizeMax@ActivationProperties`, `combase!GetSize@ComWinRTActivationProperties`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!NdrpEmbeddedPointerBufferSize`, `rpcrt4!Free@BCACHE`
- **Callers (25 across corpus):** `combase!$GetSizeForEncodingWorker@UErrorInformationExten`, `combase!GetMarshalSizeMax@ActivationProperties`, `combase!GetSize@ComWinRTActivationProperties`, `combase!GetSize@ContextInfo`, `combase!GetSize@ExtensionActivationContextProperties`, `combase!GetSize@InstanceInfo`
- **Signature:** `std::size_t CBNT_WINAPI NdrMesTypeAlignSize2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pPicklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 3 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 4 | `pObject` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** `ERROR_ARITHMETIC_OVERFLOW`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeAlignSize2(nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrMesTypeAlignSize3`

**Kind:** `Function` | **Ordinal:** `1266` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Align Size3`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`; invoked by `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `cloudap!CloudAPCacheAlignSize`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`
- **Callers (67 across corpus):** `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `cloudap!CloudAPCacheAlignSize`, `das!DasSerializeResults`, `devquerybroker!EncodeEvents`, `dispbroker.desktop!GetDataSizeInternal@?$SerializationHelper@UDatab`
- **Signature:** `std::size_t CBNT_WINAPI NdrMesTypeAlignSize3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `picklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 3 | `arrTypeOffset` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arr type offset input data. |
| 4 | `typeIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type index. |
| 5 | `object` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeAlignSize3(nullptr, nullptr, nullptr, nullptr, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrMesTypeDecode`

**Kind:** `Function` | **Ordinal:** `1267` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Decode`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleTypeConvert`
- **Signature:** `void CBNT_WINAPI NdrMesTypeDecode(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 2 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 3 | `pObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeDecode(nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeDecode2`

**Kind:** `Function` | **Ordinal:** `1268` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Decode2`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpValidateCorrelatedValue`, `rpcrt4!NdrComplexStructUnmarshall`; invoked by `combase!$DecodeWorker@UErrorInformationExtentV1`, `combase!SetupForUnserializing@ActivationProperties`, `combase!UnSerialize@ComWinRTActivationProperties`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!NdrpCommonTypeHeaderUnmarshall`, `rpcrt4!NdrpValidateCorrelatedValue`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleTypeConvert`, `rpcrt4!NdrpFreeMemoryList`
- **Callers (27 across corpus):** `combase!$DecodeWorker@UErrorInformationExtentV1`, `combase!SetupForUnserializing@ActivationProperties`, `combase!UnSerialize@ComWinRTActivationProperties`, `combase!UnSerialize@ContextInfo`, `combase!UnSerialize@ExtensionActivationContextProperties`, `combase!UnSerialize@InstanceInfo`
- **Signature:** `void CBNT_WINAPI NdrMesTypeDecode2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pPicklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 3 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 4 | `pObject` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeDecode2(nullptr, nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeDecode3`

**Kind:** `Function` | **Ordinal:** `1269` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Decode3`; delegates to `rpcrt4!Ndr64pCommonTypeHeaderUnmarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`; invoked by `aadcloudap!$DeserializeObject@VAadCredentialBagSerializer`, `aphostservice!SerializableJob_Decode`, `bfe!BFE_NOTIFY_BATCH_UPDATE_MARSHAL_Decode`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!Ndr64pCommonTypeHeaderUnmarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`
- **Callers (217 across corpus):** `aadcloudap!$DeserializeObject@VAadCredentialBagSerializer`, `aphostservice!SerializableJob_Decode`, `bfe!BFE_NOTIFY_BATCH_UPDATE_MARSHAL_Decode`, `bfe!BFE_NOTIFY_MARSHAL_Decode`, `bfe!BFE_PERSISTENT_OBJECT_MARSHAL_Decode`, `bfe!FWPI_VPN_TRIGGER_EVENT_SUBSCRIPTION0_MARSHAL_Dec`
- **Signature:** `void CBNT_WINAPI NdrMesTypeDecode3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `picklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 3 | `arrTypeOffset` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arr type offset input data. |
| 4 | `typeIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type index. |
| 5 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeDecode3(nullptr, nullptr, nullptr, nullptr, 0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeEncode`

**Kind:** `Function` | **Ordinal:** `1270` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Encode`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`.

- **Direct Callees:** `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!NdrComplexArrayMarshall`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrMesTypeEncode(void* handle, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 2 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 3 | `pObject` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeEncode(nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeEncode2`

**Kind:** `Function` | **Ordinal:** `1271` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Encode2`; delegates to `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`; invoked by `combase!$EncodeWorker@UErrorInformationExtentV1`, `combase!MarshalInterface@ActivationProperties`, `combase!Serialize@ComWinRTActivationProperties`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrpValidateMesHandle`, `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!NdrComplexArrayMarshall`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`
- **Callers (25 across corpus):** `combase!$EncodeWorker@UErrorInformationExtentV1`, `combase!MarshalInterface@ActivationProperties`, `combase!Serialize@ComWinRTActivationProperties`, `combase!Serialize@ContextInfo`, `combase!Serialize@ExtensionActivationContextProperties`, `combase!Serialize@InstanceInfo`
- **Signature:** `void CBNT_WINAPI NdrMesTypeEncode2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, const void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pPicklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 3 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 4 | `pObject` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_ARITHMETIC_OVERFLOW`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeEncode2(nullptr, nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeEncode3`

**Kind:** `Function` | **Ordinal:** `1272` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Encode3`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`; invoked by `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `aphostservice!SerializableJob_Encode`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`
- **Callers (222 across corpus):** `aadauthhelper!$SerializeObject@VAadCredentialBagSerializer`, `aadcloudap!$SerializeObject@VAadCredentialBagSerializer`, `aphostservice!SerializableJob_Encode`, `bfe!BFE_NOTIFY_BATCH_UPDATE_MARSHAL_Encode`, `bfe!BFE_NOTIFY_MARSHAL_Encode`, `bfe!BFE_PERSISTENT_OBJECT_MARSHAL_Encode`
- **Signature:** `void CBNT_WINAPI NdrMesTypeEncode3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, const void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `picklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 3 | `arrTypeOffset` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arr type offset input data. |
| 4 | `typeIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type index. |
| 5 | `object` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying object input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeEncode3(nullptr, nullptr, nullptr, nullptr, 0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeFree2`

**Kind:** `Function` | **Ordinal:** `1273` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Free2`; delegates to `rpcrt4!NdrCorrelationInitialize`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!I_RpcBCacheFree`; invoked by `combase!$FreeWorker@UErrorInformationExtentV1`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrCorrelationInitialize`, `rpcrt4!NdrMesTypeFree`, `rpcrt4!I_RpcBCacheFree`
- **Callers (1 across corpus):** `combase!$FreeWorker@UErrorInformationExtentV1`
- **Signature:** `void CBNT_WINAPI NdrMesTypeFree2(void* handle, const void* pPicklingInfo, const void* pStubDesc, const std::uint8_t* pFormatString, void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `pPicklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `pStubDesc` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub desc input data. |
| 3 | `pFormatString` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format string input data. |
| 4 | `pObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeFree2(nullptr, nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrMesTypeFree3`

**Kind:** `Function` | **Ordinal:** `1274` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Mes Type Free3`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`; invoked by `aadcloudap!$FreeObject@VAadCredentialBagSerializer`, `dispbroker.desktop!1DecodedData@?1??DecodeFromStream@?$Serializatio`.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!RpcRaiseException`, `rpcrt4!Ndr64pMesTypeInit`
- **Callers (82 across corpus):** `aadcloudap!$FreeObject@VAadCredentialBagSerializer`, `dispbroker.desktop!1DecodedData@?1??DecodeFromStream@?$Serializatio`
- **Signature:** `void CBNT_WINAPI NdrMesTypeFree3(void* handle, const void* picklingInfo, const void* proxyInfo, const void* arrTypeOffset, std::uint32_t typeIndex, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |
| 1 | `picklingInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying pickling info input data. |
| 2 | `proxyInfo` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying proxy info input data. |
| 3 | `arrTypeOffset` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arr type offset input data. |
| 4 | `typeIndex` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying type index. |
| 5 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrMesTypeFree3(nullptr, nullptr, nullptr, nullptr, 0U, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrNonConformantStringBufferSize`

**Kind:** `Function` | **Ordinal:** `1275` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Conformant String Buffer Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`
- **Signature:** `void CBNT_WINAPI NdrNonConformantStringBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrNonConformantStringBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrNonConformantStringMarshall`

**Kind:** `Function` | **Ordinal:** `1276` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Conformant String Marshall`; delegates to `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpStringStructLen`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNonConformantStringMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonConformantStringMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrNonConformantStringMemorySize`

**Kind:** `Function` | **Ordinal:** `1277` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Conformant String Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!MultiplyWithOverflowCheck`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!MultiplyWithOverflowCheck`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrNonConformantStringMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonConformantStringMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrNonConformantStringUnmarshall`

**Kind:** `Function` | **Ordinal:** `1278` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Conformant String Unmarshall`; delegates to `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrSafeAllocate`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `ntdll!memmove`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNonConformantStringUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonConformantStringUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrNonEncapsulatedUnionBufferSize`

**Kind:** `Function` | **Ordinal:** `1279` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Encapsulated Union Buffer Size`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrSimpleStructBufferSize`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`
- **Signature:** `void CBNT_WINAPI NdrNonEncapsulatedUnionBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrNonEncapsulatedUnionBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrNonEncapsulatedUnionFree`

**Kind:** `Function` | **Ordinal:** `1280` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Encapsulated Union Free`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`
- **Signature:** `void CBNT_WINAPI NdrNonEncapsulatedUnionFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrNonEncapsulatedUnionFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrNonEncapsulatedUnionMarshall`

**Kind:** `Function` | **Ordinal:** `1281` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Encapsulated Union Marshall`; delegates to `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`.

- **Direct Callees:** `rpcrt4!NdrpComputeConformance`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`, `rpcrt4!NdrpPointerMarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrComplexArrayMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNonEncapsulatedUnionMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonEncapsulatedUnionMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrNonEncapsulatedUnionMemorySize`

**Kind:** `Function` | **Ordinal:** `1282` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Encapsulated Union Memory Size`; delegates to `rpcrt4!NdrpUnionMemorySize`; invoked by `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`.

- **Direct Callees:** `rpcrt4!NdrpUnionMemorySize`
- **Callers (11 across corpus):** `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`, `rpcrt4!NdrTypeMemorySize`, `rpcrt4!NdrpGetAllocateAllNodesContext`, `rpcrt4!NdrpPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrNonEncapsulatedUnionMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonEncapsulatedUnionMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrNonEncapsulatedUnionUnmarshall`

**Kind:** `Function` | **Ordinal:** `1283` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Non Encapsulated Union Unmarshall`; delegates to `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`.

- **Direct Callees:** `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrSafeAllocate`, `ntdll!memset`, `rpcrt4!NdrFullPointerInsertRefId`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNonEncapsulatedUnionUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in, opt` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNonEncapsulatedUnionUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrNsGetBuffer`

**Kind:** `Function` | **Ordinal:** `1284` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Ns Get Buffer`.

- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNsGetBuffer(void* pStubMsg, std::uint32_t bufferLength, void* handle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `bufferLength` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of buffer length. |
| 2 | `handle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing handle storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNsGetBuffer(nullptr, 0U, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrNsSendReceive`

**Kind:** `Function` | **Ordinal:** `1285` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (1 across corpus):** `rpcrt4!NdrpNsSendReceive`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrNsSendReceive(void* pStubMsg, std::uint8_t* pBufferEnd, void* pAutoHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pBufferEnd` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer end storage. |
| 2 | `pAutoHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing auto handle storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrNsSendReceive(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrOleAllocate`

**Kind:** `Function` | **Ordinal:** `1286` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndroleallocate)

The NdrOleAllocate function is used by RPC to allocate memory for an object interface. This function is a wrapper for the CoTaskMemAlloc function.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (413 across corpus):** `aadtb!NdrOleAllocate_0`, `acppage!NdrOleAllocate_0`, `actioncenter!NdrOleAllocate_0`, `actxprxy!NdrOleAllocate_0`, `adaptivecards!NdrOleAllocate`, `amsiproxy!NdrOleAllocate_0`
- **Signature:** `void* CBNT_WINAPI NdrOleAllocate(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Memory to allocate, in bytes. |

- **Returns:** Returns a void pointer to the allocated space upon success. Returns null upon failure due to insufficient memory.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrOleAllocate(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrOleFree`

**Kind:** `Function` | **Ordinal:** `1287` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrolefree)

The NdrOleFree function is a wrapper for the CoTaskMemFree function.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (414 across corpus):** `aadtb!NdrOleFree_0`, `acppage!NdrOleFree_0`, `actioncenter!NdrOleFree_0`, `actxprxy!NdrOleFree_0`, `adaptivecards!NdrOleFree`, `amsiproxy!NdrOleFree_0`
- **Signature:** `void CBNT_WINAPI NdrOleFree(void* nodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nodeToFree` | `void*` | `in` | `8/4B` | Pointer to the memory to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrOleFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrOutInit`

**Kind:** `Function` | **Ordinal:** `1288` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Out Init`; delegates to `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!RpcRaiseException`, `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!NdrSaveContextHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `ole32!Unmarshal@Interceptor`, `rpcrt4!NdrPartialIgnoreServerInitialize`, `rpcrt4!NdrpServerOutInit`.

- **Direct Callees:** `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!RpcRaiseException`, `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!NdrSaveContextHandle`, `ntdll!memset`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Callers (3 across corpus):** `ole32!Unmarshal@Interceptor`, `rpcrt4!NdrPartialIgnoreServerInitialize`, `rpcrt4!NdrpServerOutInit`
- **Signature:** `void CBNT_WINAPI NdrOutInit(void* pStubMsg, const std::uint8_t* pFormat, void** ppMemory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 2 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
    void* ppMemoryOut = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrOutInit(nullptr, nullptr, &ppMemoryOut); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPartialIgnoreClientBufferSize`

**Kind:** `Function` | **Ordinal:** `1289` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrPartialIgnoreClientBufferSize(void* pStubMsg, void* pMemory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing memory storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPartialIgnoreClientBufferSize(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPartialIgnoreClientMarshall`

**Kind:** `Function` | **Ordinal:** `1290` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Partial Ignore Client Marshall`; delegates to `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`.

- **Direct Callees:** `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `ntdll!memset`
- **Signature:** `void CBNT_WINAPI NdrPartialIgnoreClientMarshall(void* pStubMsg, void* pMemory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing memory storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPartialIgnoreClientMarshall(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPartialIgnoreServerInitialize`

**Kind:** `Function` | **Ordinal:** `1291` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `rpcrt4.dll` around `rpcrt4!NdrOutInit` (internal/undocumented `rpcrt4.dll` routine implementing `Ndr Out Init`; delegates to `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!RpcRaiseException`, `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!NdrSaveContextHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `ole32!Unmarshal@Interceptor`, `rpcrt4!NdrPartialIgnoreServerInitialize`, `rpcrt4!NdrpServerOutInit`).

- **Direct Callees:** `rpcrt4!NdrOutInit`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Signature:** `void CBNT_WINAPI NdrPartialIgnoreServerInitialize(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
    void* ppMemoryOut = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPartialIgnoreServerInitialize(nullptr, &ppMemoryOut, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPartialIgnoreServerUnmarshall`

**Kind:** `Function` | **Ordinal:** `1292` | **CC:** `stdcall` | **x86 stack:** `8B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrPartialIgnoreServerUnmarshall(void* pStubMsg, void** ppMemory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    void* ppMemoryOut = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPartialIgnoreServerUnmarshall(nullptr, &ppMemoryOut); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPointerBufferSize`

**Kind:** `Function` | **Ordinal:** `1293` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrpointerbuffersize)

The NdrPointerBufferSize function computes the needed buffer size, in bytes, for a top-level pointer to anything.

- **Direct Callees:** `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!RpcRaiseException`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!NdrFullPointerQueryPointer`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!NdrInterfacePointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrPointerBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the data being sized. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** This function has no return values. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPointerBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPointerFree`

**Kind:** `Function` | **Ordinal:** `1294` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrpointerfree)

The NdrPointerFree function frees memory.

- **Direct Callees:** `rpcrt4!NdrConformantArrayFree`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`, `rpcrt4!NdrFullPointerFree`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`
- **Callers (4 across corpus):** `rpcrt4!NdrpEmbeddedPointerFree`, `rpcrt4!NdrpEmbeddedRepeatPointerFree`, `rpcrt4!NdrpFreeOlePointer`, `rpcrt4!NdrComplexArrayFree`
- **Signature:** `void CBNT_WINAPI NdrPointerFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. This structure is for internal use only and should not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to memory to be freed. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrPointerFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrPointerMarshall`

**Kind:** `Function` | **Ordinal:** `1295` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrpointermarshall)

The NdrPointerMarshall function marshalls a top level pointer to anything. Pointers embedded in structures, arrays, or unions call NdrPointerMarshall directly.

- **Direct Callees:** `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VOICF_POINTER_QUEUE_STATE`, `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!$EnQueueElement@V?$NDR_POINTER_CONTEXT@VNONOICF_POINTER_QUEUE_STATE`, `rpcrt4!NdrConformantStringMarshall`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!NdrComplexArrayMarshall`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrFullPointerQueryPointer`, `rpcrt4!NdrInterfacePointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrPointerMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the pointer to be marshalled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns NULL upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrPointerMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrPointerMemorySize`

**Kind:** `Function` | **Ordinal:** `1296` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Pointer Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpPointerMemorySize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrPointerMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrPointerMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrPointerUnmarshall`

**Kind:** `Function` | **Ordinal:** `1297` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrpointerunmarshall)

The NdrPointerUnmarshall function unmarshalls a top level pointer to anything. Pointers embedded in structures, arrays, or unions call NdrPointerUnmarshall directly.

- **Direct Callees:** `rpcrt4!NdrInterfacePointerUnmarshall`, `rpcrt4!NdrFullPointerQueryRefId`, `rpcrt4!NdrpAreFullPointerFormatsEquivalent`, `rpcrt4!NdrpCleanupClientOrphaning`, `rpcrt4!NdrpFreeOlePointer`, `rpcrt4!NdrpCheckMaybeNULLSizeisPointer`, `rpcrt4!NdrpGetAllocateAllNodesContext`, `rpcrt4!NdrpLogAllocateLeakEvent`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrPointerUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `ppMemory` | `void**` | `in` | `8/4B` | Pointer to memory where pointer will be unmarshalled. Please see MCCP Buffer Protection for information on buffer overrun protections in RPC: http://msdn.microsoft.com/en-us/library/ff621497(VS.85).aspx |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Unused. |

- **Returns:** Returns NULL upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrPointerUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrProxyErrorHandler`

**Kind:** `Function` | **Ordinal:** `1298` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrproxyerrorhandler)

The NdrProxyErrorHandler function maps an exception into an HRESULT, with RPC facility code.

- **Callers (2 across corpus):** `rpcrt4!Ndr64pDcomClientExceptionHandling`, `rpcrt4!NdrpDcomClientExceptionHandling`
- **Signature:** `std::int32_t CBNT_WINAPI NdrProxyErrorHandler(std::uint32_t dwExceptionCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwExceptionCode` | `std::uint32_t` | `in` | `4/4B` | Exception code to be mapped. |

- **Returns:** Returns the HRESULT.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrProxyErrorHandler(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrProxyFreeBuffer`

**Kind:** `Function` | **Ordinal:** `1299` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrproxyfreebuffer)

The NdrProxyFreeBuffer function frees an RPC buffer.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `void CBNT_WINAPI NdrProxyFreeBuffer(void* arg1, void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the interface proxy. |
| 1 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The pRpcMsg member points to a structure whose Buffer member is to be freed. Structure is for internal use only; do not modify. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrProxyFreeBuffer(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrProxyGetBuffer`

**Kind:** `Function` | **Ordinal:** `1300` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrproxygetbuffer)

The NdrProxyGetBuffer function obtains a network buffer from COM through the use of an IRpcChannelBuffer::GetBuffer method call.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `void CBNT_WINAPI NdrProxyGetBuffer(void* arg1, void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the interface proxy. |
| 1 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The pRpcMsg member points to a structure whose Buffer member points to the newly allocated buffer. Structure is for internal use only; do not modify. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrProxyGetBuffer(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrProxyInitialize`

**Kind:** `Function` | **Ordinal:** `1301` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrproxyinitialize)

The NdrProxyInitialize function initializes the proxy for an object method.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrProxyInitialize(void* arg1, void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t procNum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the interface proxy. |
| 1 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer to an RPC_MESSAGE structure that contains information about the RPC request. |
| 2 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 3 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_DESC structure that contains a descriptor for the RPC stub. Structure is for internal use only; do not modify. |
| 4 | `procNum` | `std::uint32_t` | `in` | `4/4B` | Procedure number for the object method. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrProxyInitialize(nullptr, nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrProxySendReceive`

**Kind:** `Function` | **Ordinal:** `1302` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrproxysendreceive)

The NdrProxySendReceive function sends a message to the server then waits for a reply.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `void CBNT_WINAPI NdrProxySendReceive(void* arg1, void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the interface proxy. |
| 1 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrProxySendReceive(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrRangeUnmarshall`

**Kind:** `Function` | **Ordinal:** `1303` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Range Unmarshall`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSafeAllocate`.

- **Internal Behavior / Modes:** Dispatches `switch ((int)v7)` across 9 case(s) (incl. `1`, `2`, `4`, `3`, `5`, `13`).
- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSafeAllocate`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrRangeUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in, opt` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrRangeUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrRpcSmClientAllocate`

**Kind:** `Function` | **Ordinal:** `1304` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Sm Client Allocate`; delegates to `rpcrt4!GetAllocContext`, `rpcrt4!DefaultAllocate`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetAllocContext`, `rpcrt4!DefaultAllocate`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `void* CBNT_WINAPI NdrRpcSmClientAllocate(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSmClientAllocate(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrRpcSmClientFree`

**Kind:** `Function` | **Ordinal:** `1305` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Sm Client Free`; delegates to `rpcrt4!GetAllocContext`, `rpcrt4!DefaultFree`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`; invoked by `rpcrt4!RpcSmClientFree`.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetAllocContext`, `rpcrt4!DefaultFree`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmClientFree`
- **Signature:** `void CBNT_WINAPI NdrRpcSmClientFree(void* nodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nodeToFree` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing node to free storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSmClientFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrRpcSmSetClientToOsf`

**Kind:** `Function` | **Ordinal:** `1306` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Sm Set Client To Osf`.

- **Signature:** `void CBNT_WINAPI NdrRpcSmSetClientToOsf(void* pMessage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMessage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSmSetClientToOsf(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrRpcSsDefaultAllocate`

**Kind:** `Function` | **Ordinal:** `1307` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `rpcrt4.dll` around `rpcrt4!I_RpcAllocate` (allocates the target rpcrt4 object; delegates to `rpcrt4!AllocWrapper`, `rpcrt4!PerformRpcInitialization`).

- **Direct Callees:** `rpcrt4!I_RpcAllocate`
- **Signature:** `void* CBNT_WINAPI NdrRpcSsDefaultAllocate(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of size. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSsDefaultAllocate(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrRpcSsDefaultFree`

**Kind:** `Function` | **Ordinal:** `1308` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Ss Default Free`; delegates to `rpcrt4!FreeWrapper`; invoked by `combase!BuildMetadataProxyVtbl@ProxyStubBuilder@Marshali`, `combase!BuildProxy@ProxyStubBuilder@Marshaling@Metadata@`, `combase!BuildStub@ProxyStubBuilder@Marshaling@Metadata@W`.

- **Direct Callees:** `rpcrt4!FreeWrapper`
- **Callers (142 across corpus):** `combase!BuildMetadataProxyVtbl@ProxyStubBuilder@Marshali`, `combase!BuildProxy@ProxyStubBuilder@Marshaling@Metadata@`, `combase!BuildStub@ProxyStubBuilder@Marshaling@Metadata@W`, `combase!CacheRegister`, `combase!CreateForwardProcBuffer`, `combase!CreateStublessProcBuffer`
- **Signature:** `void CBNT_WINAPI NdrRpcSsDefaultFree(void* nodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nodeToFree` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing node to free storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSsDefaultFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrRpcSsDisableAllocate`

**Kind:** `Function` | **Ordinal:** `1309` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Ss Disable Allocate`; delegates to `rpcrt4!NdrpDisableAllocate`.

- **Direct Callees:** `rpcrt4!NdrpDisableAllocate`
- **Signature:** `void CBNT_WINAPI NdrRpcSsDisableAllocate(void* pMessage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMessage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSsDisableAllocate(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrRpcSsEnableAllocate`

**Kind:** `Function` | **Ordinal:** `1310` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Rpc Ss Enable Allocate`; delegates to `ntdll!RtlEndStrongEnumerationHashTable`, `rpcrt4!NdrpEnableAllocate`; invoked by `rpcrt4!Ndr64AsyncServerWorker`, `rpcrt4!Ndr64StubWorker`, `rpcrt4!NdrpServerInit`.

- **Direct Callees:** `ntdll!RtlEndStrongEnumerationHashTable`, `rpcrt4!NdrpEnableAllocate`
- **Callers (3 across corpus):** `rpcrt4!Ndr64AsyncServerWorker`, `rpcrt4!Ndr64StubWorker`, `rpcrt4!NdrpServerInit`
- **Signature:** `void CBNT_WINAPI NdrRpcSsEnableAllocate(void* pMessage)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMessage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrRpcSsEnableAllocate(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrSendReceive`

**Kind:** `Function` | **Ordinal:** `1311` | **CC:** `stdcall` | **x86 stack:** `8B`

Sends receive; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!RpcRaiseException`, `rpcrt4!IsEEInfoEtwEnabled`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!RpcRaiseException`, `rpcrt4!IsEEInfoEtwEnabled`, `rpcrt4!LogEEInfoToEtw`, `rpcrt4!McTemplateU0q_EtwEventWriteTransfer`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrSendReceive(void* pStubMsg, std::uint8_t* pBufferEnd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pBufferEnd` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer end storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrSendReceive(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrServerCall2`

**Kind:** `Function` | **Ordinal:** `1312` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrservercall2)

NdrServerCall2 is not intended to be directly called by applications.

- **Direct Callees:** `rpcrt4!NdrStubCall2`
- **Callers (148 across corpus):** `acpbackgroundmanagerpolicy!NdrServerCall2_0`, `aphostservice!NdrServerCall2_0`, `appinfo!NdrServerCall2`, `appmgmts!NdrServerCall2_0`, `appventsubsystemcontroller!NdrServerCall2_0`, `appventsubsystems64!NdrServerCall2_0`
- **Signature:** `void CBNT_WINAPI NdrServerCall2(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerCall2(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerCallAll`

**Kind:** `Function` | **Ordinal:** `1313` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrservercallall)

NdrServerCallAll is not intended to be directly called by applications.

- **Direct Callees:** `rpcrt4!Ndr64StubWorker`
- **Callers (143 across corpus):** `acpbackgroundmanagerpolicy!NdrServerCallAll_0`, `aphostservice!NdrServerCallAll_0`, `appinfo!NdrServerCallAll`, `appmgmts!NdrServerCallAll_0`, `appxdeploymentserver!NdrServerCallAll`, `apxsvc!NdrServerCallAll`
- **Signature:** `void CBNT_WINAPI NdrServerCallAll(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerCallAll(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerCallNdr64`

**Kind:** `Function` | **Ordinal:** `1314` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Call Ndr64`; delegates to `rpcrt4!Ndr64StubWorker`; invoked by `chakra!NdrServerCallNdr64_0`.

- **Direct Callees:** `rpcrt4!Ndr64StubWorker`
- **Callers (1 across corpus):** `chakra!NdrServerCallNdr64_0`
- **Signature:** `void CBNT_WINAPI NdrServerCallNdr64(void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerCallNdr64(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerContextMarshall`

**Kind:** `Function` | **Ordinal:** `1315` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Context Marshall`; delegates to `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `rpcrt4!NDRSContextMarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Direct Callees:** `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `ntdll!memset`, `rpcrt4!NDRSContextMarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`
- **Signature:** `void CBNT_WINAPI NdrServerContextMarshall(void* pStubMsg, void* contextHandle, void* rundownRoutine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `contextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 2 | `rundownRoutine` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving rundown routine on output. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerContextMarshall(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerContextNewMarshall`

**Kind:** `Function` | **Ordinal:** `1316` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Context New Marshall`; delegates to `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `rpcrt4!NDRSContextMarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!NdrMarshallHandle`, `rpcrt4!NdrOiMarshallHandle`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `pStubMsg & 0x18`, `pStubMsg & 0x10`.
- **Direct Callees:** `rpcrt4!Feature_958368058__private_IsEnabledDeviceUsageNoInline`, `ntdll!memset`, `rpcrt4!NDRSContextMarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`
- **Callers (2 across corpus):** `rpcrt4!NdrMarshallHandle`, `rpcrt4!NdrOiMarshallHandle`
- **Signature:** `void CBNT_WINAPI NdrServerContextNewMarshall(void* pStubMsg, void* contextHandle, void* rundownRoutine, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `contextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 2 | `rundownRoutine` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving rundown routine on output. |
| 3 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerContextNewMarshall(nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerContextNewUnmarshall`

**Kind:** `Function` | **Ordinal:** `1317` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Context New Unmarshall`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NDRSContextUnmarshall2`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`; invoked by `rpcrt4!NdrUnmarshallHandle`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NDRSContextUnmarshall2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Callers (1 across corpus):** `rpcrt4!NdrUnmarshallHandle`
- **Signature:** `void* CBNT_WINAPI NdrServerContextNewUnmarshall(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrServerContextNewUnmarshall(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrServerContextUnmarshall`

**Kind:** `Function` | **Ordinal:** `1318` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Context Unmarshall`; delegates to `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!RpcRaiseException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Direct Callees:** `rpcrt4!NDRSContextUnmarshall2`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`
- **Signature:** `void* CBNT_WINAPI NdrServerContextUnmarshall(void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_SERIAL_MORE_WRITES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrServerContextUnmarshall(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrServerInitialize`

**Kind:** `Function` | **Ordinal:** `1319` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Initialize`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`; invoked by `combase!NdrpReleaseMarshalBuffer`, `combase!NdrExtStubInitialize`, `rpcrt4!NdrServerInitializePartial`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `combase!NdrpReleaseMarshalBuffer`, `combase!NdrExtStubInitialize`, `rpcrt4!NdrServerInitializePartial`, `rpcrt4!NdrServerInitializeUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrServerInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrServerInitialize(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrServerInitializeMarshall`

**Kind:** `Function` | **Ordinal:** `1320` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Initialize Marshall`.

- **Signature:** `void CBNT_WINAPI NdrServerInitializeMarshall(void* pRpcMsg, void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerInitializeMarshall(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerInitializeNew`

**Kind:** `Function` | **Ordinal:** `1321` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Initialize New`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`, `rpcrt4!I_RpcReceive`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`, `rpcrt4!I_RpcReceive`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrServerInitializeNew(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `STATUS_VOLSNAP_HIBERNATE_READY`, `STATUS_USER_APC`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrServerInitializeNew(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrServerInitializePartial`

**Kind:** `Function` | **Ordinal:** `1322` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Initialize Partial`; delegates to `rpcrt4!NdrServerInitialize`, `rpcrt4!RpcRaiseException`, `rpcrt4!MakeSureWeHaveNonPipeArgs`; invoked by `rpcrt4!NdrpServerInit`.

- **Direct Callees:** `rpcrt4!NdrServerInitialize`, `rpcrt4!RpcRaiseException`, `rpcrt4!MakeSureWeHaveNonPipeArgs`
- **Callers (1 across corpus):** `rpcrt4!NdrpServerInit`
- **Signature:** `void CBNT_WINAPI NdrServerInitializePartial(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, std::uint32_t requestedBufferSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |
| 3 | `requestedBufferSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of requested buffer size. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrServerInitializePartial(nullptr, nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrServerInitializeUnmarshall`

**Kind:** `Function` | **Ordinal:** `1323` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `rpcrt4.dll` around `rpcrt4!NdrServerInitialize` (internal/undocumented `rpcrt4.dll` routine implementing `Ndr Server Initialize`; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcRaiseException`; invoked by `combase!NdrpReleaseMarshalBuffer`, `combase!NdrExtStubInitialize`, `rpcrt4!NdrServerInitializePartial`).

- **Direct Callees:** `rpcrt4!NdrServerInitialize`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrServerInitializeUnmarshall(void* pStubMsg, void* pStubDescriptor, void* pRpcMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub descriptor storage. |
| 2 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrServerInitializeUnmarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrSimpleStructBufferSize`

**Kind:** `Function` | **Ordinal:** `1324` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrsimplestructbuffersize)

The NdrSimpleStructBufferSize function calculates the required buffer size, in bytes, to marshal the simple structure.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedRepeatPointerBufferSize`, `rpcrt4!NdrpPointerBufferSize`
- **Callers (9 across corpus):** `rpcrt4!BufferSizeType@NDR_PIPE_HELPER32`, `rpcrt4!Dispatch@NDR_BUFSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrSupplementBufferSize`, `rpcrt4!NdrpPointerBufferSize`, `rpcrt4!NdrByteCountPointerBufferSize`, `rpcrt4!NdrMesTypeAlignSize`
- **Signature:** `void CBNT_WINAPI NdrSimpleStructBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the simple structure to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleStructBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrSimpleStructFree`

**Kind:** `Function` | **Ordinal:** `1325` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Simple Struct Free`; delegates to `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrSimpleStructFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleStructFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrSimpleStructMarshall`

**Kind:** `Function` | **Ordinal:** `1326` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrsimplestructmarshall)

The NdrSimpleStructMarshall function marshals the simple structure into a network buffer.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Callers (6 across corpus):** `rpcrt4!MarshallType@NDR_PIPE_HELPER32`, `rpcrt4!NdrSupplementMarshal`, `rpcrt4!NdrpUnionMarshall`, `rpcrt4!NdrByteCountPointerMarshall`, `rpcrt4!NdrNonEncapsulatedUnionMarshall`, `rpcrt4!NdrXmitOrRepAsMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrSimpleStructMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the simple structure to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleStructMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrSimpleStructMemorySize`

**Kind:** `Function` | **Ordinal:** `1327` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Simple Struct Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerMemorySize`; invoked by `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerMemorySize`
- **Callers (10 across corpus):** `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`, `rpcrt4!NdrpGetAllocateAllNodesContext`, `rpcrt4!NdrpPointerMemorySize`, `rpcrt4!NdrpUnionMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrSimpleStructMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleStructMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrSimpleStructUnmarshall`

**Kind:** `Function` | **Ordinal:** `1328` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrsimplestructunmarshall)

The NdrSimpleStructUnmarshall function unmarshals the simple structure from the network buffer to memory.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrpEndComputeConformanceContext`, `rpcrt4!NdrSimpleStructComputeConformanceSetup`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`
- **Callers (11 across corpus):** `rpcrt4!NdrSupplementUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`, `rpcrt4!UnmarshallType@NDR_PIPE_HELPER32`, `rpcrt4!NdrByteCountPointerUnmarshall`, `rpcrt4!NdrMesTypeDecode`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrSimpleStructUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address to a pointer to the unmarshalled simple structure. If set to null, or if the fMustAlloc parameter is set to TRUE , the stub will allocate the memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the simple structure is to be marshaled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns null upon success. Raises one of the following exceptions upon failure.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleStructUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrSimpleTypeMarshall`

**Kind:** `Function` | **Ordinal:** `1329` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrsimpletypemarshall)

The NdrSimpleTypeMarshall function marshalls a simple type.

- **Direct Callees:** `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrSimpleTypeMarshall(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the simple type to be marshalled. |
| 2 | `formatChar` | `std::uint8_t` | `in` | `1/1B` | Simple type format character. |

- **Returns:** If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleTypeMarshall(nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrSimpleTypeUnmarshall`

**Kind:** `Function` | **Ordinal:** `1330` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrsimpletypeunmarshall)

The NdrSimpleTypeUnmarshall function unmarshalls a simple type.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (10 across corpus):** `rpcrt4!Dispatch@NDR_UNMRSHL_POINTER_QUEUE_ELEMENT`, `rpcrt4!NdrUDTSimpleTypeUnmarshall1`, `rpcrt4!NdrpPointerUnmarshall`, `rpcrt4!NdrpUnionUnmarshall`, `rpcrt4!NdrByteCountPointerUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`
- **Signature:** `void CBNT_WINAPI NdrSimpleTypeUnmarshall(void* pStubMsg, std::uint8_t* pMemory, std::uint8_t formatChar)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to memory to unmarshall. |
| 2 | `formatChar` | `std::uint8_t` | `in` | `1/1B` | Format string of the simple type. |

- **Returns:** If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrSimpleTypeUnmarshall(nullptr, nullptr, 0U); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrStubCall2`

**Kind:** `Function` | **Ordinal:** `1331` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrstubcall2)

The NdrStubCall2 function is the server-side entry point for /Oicf mode stubs.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!ThreadSelf`, `rpcrt4!Allocate@BCACHE`, `rpcrt4!MulNdrpInitializeContextFromProc`, `rpcrt4!NdrpServerInit`, `rpcrt4!NdrpServerUnMarshal`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpServerOutInit`, `rpcrt4!NdrpFreeMemoryList`, `rpcrt4!Invoke`
- **Callers (7 across corpus):** `bitsproxy!NdrStubCall2_0`, `combase!CStdAsyncStubBuffer_Invoke`, `combase!CStdStubBuffer_Invoke`, `oleaut32!NdrStubCall2_0`, `rpcrt4!NdrServerCall2`, `rpcrt4!NdrStubCall3`
- **Signature:** `std::int32_t CBNT_WINAPI NdrStubCall2(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pThis` | `void*` | `in` | `8/4B` | Pointer to an instance of the CStdStubBuffer object, implementing IRpcStubBuffer , for the DCOM interface. Set to NULL for nonobject RPC interfaces. |
| 1 | `pChannel` | `void*` | `in` | `8/4B` | Pointer to IRpcChannelBuffer for the DCOM interface, often provided by OLE. Set to NULL for nonobject interfaces. |
| 2 | `pRpcMsg` | `void*` | `inout` | `8/4B` | Pointer to an RPC_MESSAGE structure that contains information about the RPC request. In nonobject interfaces, pRpcMsg also contains information about the remoting method. |
| 3 | `pdwStubPhase` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a flag that tracks the current interpreter call's activity. |

- **Returns:** Returns S_OK upon success. Raises an exception upon error.
- **Possible Error / Status Codes:** `S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
std::uint32_t pdwStubPhaseVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrStubCall2(nullptr, nullptr, nullptr, &pdwStubPhaseVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrStubCall3`

**Kind:** `Function` | **Ordinal:** `1332` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrstubcall3)

NdrStubCall3 is not intended to be directly called by applications.

- **Direct Callees:** `rpcrt4!Ndr64StubWorker`, `rpcrt4!NdrStubCall2`, `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`
- **Callers (66 across corpus):** `actxprxy!NdrStubCall3_0`, `appvclientps!NdrStubCall3`, `catsrvps!NdrStubCall3`, `combase!CStdAsyncStubBuffer_Invoke`, `combase!CStdStubBuffer_Invoke`, `comsvcs!NdrStubCall3_0`
- **Signature:** `std::int32_t CBNT_WINAPI NdrStubCall3(void* pThis, void* pChannel, void* pRpcMsg, std::uint32_t* pdwStubPhase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pThis` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `pChannel` | `void*` | `in` | `8/4B` | Reserved. |
| 2 | `pRpcMsg` | `void*` | `in` | `8/4B` | Reserved. |
| 3 | `pdwStubPhase` | `std::uint32_t*` | `in` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** `RPC_S_UNSUPPORTED_TRANS_SYN`, `S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
std::uint32_t pdwStubPhaseVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrStubCall3(nullptr, nullptr, nullptr, &pdwStubPhaseVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrStubForwardingFunction`

**Kind:** `Function` | **Ordinal:** `1333` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrstubforwardingfunction)

The NdrStubForwardingFunction function is the entry point for server-side object methods that are defined in a base interface.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (102 across corpus):** `actxprxy!NdrStubForwardingFunction_0`, `appvclientps!NdrStubForwardingFunction`, `bcastdvr.proxy!NdrStubForwardingFunction`, `bitsproxy!NdrStubForwardingFunction_0`, `capabilityaccessmanagerclient!NdrStubForwardingFunction_0`, `catsrvps!NdrStubForwardingFunction`
- **Signature:** `void CBNT_WINAPI NdrStubForwardingFunction(void* arg1, void* pChannel, void* pmsg, std::uint32_t* pdwStubPhase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to an instance of the CStdStubBuffer object, implementing IRpcStubBuffer , for the DCOM interface. |
| 1 | `pChannel` | `void*` | `in` | `8/4B` | Pointer to IRpcChannelBuffer for the DCOM interface, often provided by OLE. |
| 2 | `pmsg` | `void*` | `inout` | `8/4B` | Pointer to an RPC_MESSAGE structure that contains information about the RPC request. |
| 3 | `pdwStubPhase` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a flag that tracks the current interpreter call's activity. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
    std::uint32_t pdwStubPhaseVal{};
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrStubForwardingFunction(nullptr, nullptr, nullptr, &pdwStubPhaseVal); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrStubGetBuffer`

**Kind:** `Function` | **Ordinal:** `1334` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrstubgetbuffer)

The NdrStubGetBuffer function retrieves a buffer from the RPC channel.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `void CBNT_WINAPI NdrStubGetBuffer(void* arg1, void* pRpcChannelBuffer, void* pStubMsg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the stub. |
| 1 | `pRpcChannelBuffer` | `void*` | `in` | `8/4B` | Pointer to RPC channel. |
| 2 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The pRpcMsg member points to a structure whose Buffer member points to the newly allocated buffer. Structure is for internal use only; do not modify. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrStubGetBuffer(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrStubInitialize`

**Kind:** `Function` | **Ordinal:** `1335` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrstubinitialize)

The NdrStubInitialize function is called by the server stub before unmarshalling. It sets up some stub message fields.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrStubInitialize(void* pRpcMsg, void* pStubMsg, void* pStubDescriptor, void* pRpcChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer to the RPC_MESSAGE structure which contains the RPC message. |
| 1 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 2 | `pStubDescriptor` | `void*` | `in` | `8/4B` | Pointer to a MIDL_STUB_DESC structure that contains a descriptor for the RPC stub. Structure is for internal use only; do not modify. |
| 3 | `pRpcChannelBuffer` | `void*` | `in` | `8/4B` | Pointer to RPC channel buffer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrStubInitialize(nullptr, nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrStubInitializeMarshall`

**Kind:** `Function` | **Ordinal:** `1336` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Stub Initialize Marshall`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uintptr_t CBNT_WINAPI NdrStubInitializeMarshall(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrStubInitializeMarshall(0ULL, 0ULL, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrTypeFlags`

**Kind:** `DataExport` | **Ordinal:** `1337`

Exported data global `rpcrt4!NdrTypeFlags` (ordinal `#1337`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1337U);
```

### `rpcrt4!NdrTypeFree`

**Kind:** `Function` | **Ordinal:** `1338` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Type Free`; delegates to `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`.

- **Direct Callees:** `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrSupplementFree`
- **Signature:** `void CBNT_WINAPI NdrTypeFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrTypeFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrTypeMarshall`

**Kind:** `Function` | **Ordinal:** `1339` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Type Marshall`; delegates to `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!NdrComplexArrayMarshall`; invoked by `ole32!MarshalParam@CallFrame`.

- **Direct Callees:** `ntdll!memmove`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrpEmbeddedPointerMarshall`, `rpcrt4!NdrComplexArrayMarshall`
- **Callers (1 across corpus):** `ole32!MarshalParam@CallFrame`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrTypeMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrTypeMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrTypeSize`

**Kind:** `Function` | **Ordinal:** `1340` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Type Size`; delegates to `rpcrt4!ULongAdd`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`; invoked by `ole32!GetMarshalSizeMax@CallFrame`.

- **Direct Callees:** `rpcrt4!ULongAdd`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Callers (1 across corpus):** `ole32!GetMarshalSizeMax@CallFrame`
- **Signature:** `void CBNT_WINAPI NdrTypeSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrTypeSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrTypeUnmarshall`

**Kind:** `Function` | **Ordinal:** `1341` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Type Unmarshall`; delegates to `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`; invoked by `ole32!Unmarshal@Interceptor`, `ole32!UnmarshalParam@CallFrame`.

- **Direct Callees:** `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`
- **Callers (2 across corpus):** `ole32!Unmarshal@Interceptor`, `ole32!UnmarshalParam@CallFrame`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrTypeUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrTypeUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrUnmarshallBasetypeInline`

**Kind:** `Function` | **Ordinal:** `1342` | **CC:** `stdcall` | **x86 stack:** `12B`

Wrapper in `rpcrt4.dll` around `rpcrt4!RpcRaiseException` (use the RpcRaiseException function to raise an exception).

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (2 across corpus):** `ole32!Unmarshal@Interceptor`, `rpcrt4!NdrpServerUnMarshal`
- **Signature:** `std::uintptr_t CBNT_WINAPI NdrUnmarshallBasetypeInline(void* pStubMsg, std::uint32_t* arg2, std::uint8_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `arg2` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying arg3. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg2Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrUnmarshallBasetypeInline(nullptr, &arg2Val, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrUserMarshalBufferSize`

**Kind:** `Function` | **Ordinal:** `1343` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrusermarshalbuffersize)

The NdrUserMarshalBufferSize function calculates the size of the buffer, in bytes, needed to marshal the user marshal object.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Signature:** `void CBNT_WINAPI NdrUserMarshalBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The BufferLength member contains the size of the buffer. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the user marshal object to be calculated. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrUserMarshalFree`

**Kind:** `Function` | **Ordinal:** `1344` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrusermarshalfree)

The NdrUserMarshalFree function frees the user marshal object.

- **Signature:** `void CBNT_WINAPI NdrUserMarshalFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to be freed. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer's format string description. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrUserMarshalMarshall`

**Kind:** `Function` | **Ordinal:** `1345` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrusermarshalmarshall)

The NdrUserMarshalMarshall function marshals the supplied data buffer.

- **Direct Callees:** `rpcrt4!NdrpUserMarshalMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrUserMarshalMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. Structure is for internal use only; do not modify. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer to user data object to be marshaled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Pointer's format string description. |

- **Returns:** Returns NULL upon success. If an error occurs, the function throws one of the following exception codes.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrUserMarshalMemorySize`

**Kind:** `Function` | **Ordinal:** `1346` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr User Marshal Memory Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`; invoked by `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`
- **Callers (11 across corpus):** `rpcrt4!Dispatch@NDR_MEMSIZE_POINTER_QUEUE_ELEMENT`, `rpcrt4!Dispatch@NDR_USR_MRSHL_MEMSIZE_POINTER_QUEUE_ELE`, `rpcrt4!NdrSupplementMemorySize`, `rpcrt4!NdrTypeMemorySize`, `rpcrt4!NdrpGetAllocateAllNodesContext`, `rpcrt4!NdrpPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrUserMarshalMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrUserMarshalSimpleTypeConvert`

**Kind:** `Function` | **Ordinal:** `1347` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr User Marshal Simple Type Convert`; delegates to `rpcrt4!NdrSimpleTypeConvert`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrSimpleTypeConvert`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrUserMarshalSimpleTypeConvert(std::uint32_t* pFlags, std::uint8_t* pBuffer, std::uint8_t formatChar)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `pBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `formatChar` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying format char. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t pFlagsVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalSimpleTypeConvert(&pFlagsVal, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrUserMarshalUnmarshall`

**Kind:** `Function` | **Ordinal:** `1348` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-ndrusermarshalunmarshall)

The NdrUserMarshalUnmarshall function calls a user-defined unmarshal routine to unmarshal data with the attribute.

- **Direct Callees:** `rpcrt4!NdrSafeAllocate`, `ntdll!memset`, `rpcrt4!NdrpUserMarshalUnmarshall`, `rpcrt4!Feature_Servicing_MSRC106852RegressionFix__private_IsEnabledDeviceUsageNoInline`, `rpcrt4!NdrpRecordCustomUnmarshal`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrUserMarshalUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `inout` | `8/4B` | Pointer to a MIDL_STUB_MESSAGE structure that maintains the current status of the RPC stub. The MIDL_STUB_MESSAGE structure is for internal use only, and must not be modified. |
| 1 | `ppMemory` | `void**` | `in` | `8/4B` | Pointer to user data object to be unmarshalled. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Format string description of the pointer. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Flag that specifies whether the stub must allocate the memory into which the user data object is to be unmarshalled. Specify TRUE if RPC must allocate ppMemory . |

- **Returns:** Returns NULL upon success. Returns one of the following exception codes upon error.
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `RPC_S_INTERNAL_ERROR`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrUserMarshalUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrVaryingArrayBufferSize`

**Kind:** `Function` | **Ordinal:** `1349` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Varying Array Buffer Size`; delegates to `rpcrt4!NdrpComputeVariance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ActualCount & 0x80000000`.
- **Direct Callees:** `rpcrt4!NdrpComputeVariance`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpEmbeddedPointerBufferSize`
- **Signature:** `void CBNT_WINAPI NdrVaryingArrayBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrVaryingArrayBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrVaryingArrayFree`

**Kind:** `Function` | **Ordinal:** `1350` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Varying Array Free`; delegates to `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`.

- **Direct Callees:** `rpcrt4!NdrpComputeVariance`, `rpcrt4!NdrpEmbeddedPointerFree`
- **Signature:** `void CBNT_WINAPI NdrVaryingArrayFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrVaryingArrayFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrVaryingArrayMarshall`

**Kind:** `Function` | **Ordinal:** `1351` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Varying Array Marshall`; delegates to `rpcrt4!NdrpComputeVariance`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`.

- **Direct Callees:** `rpcrt4!NdrpComputeVariance`, `ntdll!memmove`, `rpcrt4!NdrpEmbeddedPointerMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrVaryingArrayMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrVaryingArrayMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrVaryingArrayMemorySize`

**Kind:** `Function` | **Ordinal:** `1352` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Varying Array Memory Size`; delegates to `rpcrt4!NdrpCheckBound`, `rpcrt4!RpcRaiseException`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpEmbeddedPointerMemorySize`.

- **Direct Callees:** `rpcrt4!NdrpCheckBound`, `rpcrt4!RpcRaiseException`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!NdrpEmbeddedPointerMemorySize`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrVaryingArrayMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrVaryingArrayMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrVaryingArrayUnmarshall`

**Kind:** `Function` | **Ordinal:** `1353` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Varying Array Unmarshall`; delegates to `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpCheckCorrelation`, `rpcrt4!MultiplyWithOverflowCheck`, `ntdll!memmove`.

- **Direct Callees:** `rpcrt4!NdrpCheckBound`, `rpcrt4!NdrpCheckCorrelation`, `rpcrt4!MultiplyWithOverflowCheck`, `ntdll!memmove`, `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrFullPointerInsertRefId`, `rpcrt4!NdrpEmbeddedPointerUnmarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrVaryingArrayUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrVaryingArrayUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrXmitOrRepAsBufferSize`

**Kind:** `Function` | **Ordinal:** `1354` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Xmit Or Rep As Buffer Size`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrSimpleStructBufferSize`, `rpcrt4!NdrComplexArrayBufferSize`, `rpcrt4!NdrConformantArrayBufferSize`
- **Signature:** `void CBNT_WINAPI NdrXmitOrRepAsBufferSize(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrXmitOrRepAsBufferSize(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrXmitOrRepAsFree`

**Kind:** `Function` | **Ordinal:** `1355` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Xmit Or Rep As Free`.

- **Signature:** `void CBNT_WINAPI NdrXmitOrRepAsFree(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeNdrXmitOrRepAsFree(nullptr, nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!NdrXmitOrRepAsMarshall`

**Kind:** `Function` | **Ordinal:** `1356` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Xmit Or Rep As Marshall`; delegates to `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `rpcrt4!NdrpSimpleTypeLongMarshall`, `rpcrt4!NdrSimpleStructMarshall`, `rpcrt4!NdrpRangeMarshall`, `rpcrt4!NdrComplexArrayMarshall`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrXmitOrRepAsMarshall(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrXmitOrRepAsMarshall(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrXmitOrRepAsMemorySize`

**Kind:** `Function` | **Ordinal:** `1357` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Xmit Or Rep As Memory Size`; delegates to `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`, `rpcrt4!RpcRaiseException`.

- **Direct Callees:** `rpcrt4!NdrSimpleStructMemorySize`, `rpcrt4!NdrUserMarshalMemorySize`, `rpcrt4!NdrNonEncapsulatedUnionMemorySize`, `rpcrt4!RpcRaiseException`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrXmitOrRepAsMemorySize(void* pStubMsg, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrXmitOrRepAsMemorySize(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrXmitOrRepAsUnmarshall`

**Kind:** `Function` | **Ordinal:** `1358` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndr Xmit Or Rep As Unmarshall`; delegates to `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`, `rpcrt4!NdrSafeAllocate`, `rpcrt4!NdrSimpleTypeUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`.

- **Direct Callees:** `rpcrt4!NdrpXmitOrRepAsPtrUnmarshall`, `rpcrt4!NdrSafeAllocate`, `ntdll!memset`, `rpcrt4!NdrSimpleTypeUnmarshall`, `rpcrt4!NdrComplexStructUnmarshall`, `rpcrt4!NdrComplexArrayUnmarshall`, `rpcrt4!NdrSimpleStructUnmarshall`, `rpcrt4!NdrComplexArrayFree`, `rpcrt4!NdrConformantArrayFree`, `rpcrt4!NdrSupplementFree`
- **Signature:** `std::uint8_t* CBNT_WINAPI NdrXmitOrRepAsUnmarshall(void* pStubMsg, void** ppMemory, const std::uint8_t* pFormat, std::uint8_t fMustAlloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `ppMemory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned memory. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 3 | `fMustAlloc` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying must alloc. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `RPC_S_INTERNAL_ERROR`, `RPC_S_OUT_OF_MEMORY`
```cpp
void* ppMemoryOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeNdrXmitOrRepAsUnmarshall(nullptr, &ppMemoryOut, nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!NdrpClientCall2`

**Kind:** `Function` | **Ordinal:** `1016` | **CC:** `stdcall`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Client Call2`.

- **Signature:** `std::intptr_t CBNT_WINAPI NdrpClientCall2(const void* stubDescriptor, const std::uint8_t* format, std::uint8_t* startOfStack, std::uint8_t useOldWay)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stubDescriptor` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub descriptor input data. |
| 1 | `format` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |
| 2 | `startOfStack` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing start of stack storage. |
| 3 | `useOldWay` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying use old way. |

- **Returns:** Returns `std::intptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpClientCall2(nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrpCreateProxy`

**Kind:** `Function` | **Ordinal:** `1359` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Create Proxy`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpCreateProxy(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3, std::uintptr_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `arg4` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg4. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpCreateProxy(0ULL, 0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpCreateStub`

**Kind:** `Function` | **Ordinal:** `1360` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Create Stub`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpCreateStub(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpCreateStub(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpGetProcFormatString`

**Kind:** `Function` | **Ordinal:** `1361` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Get Proc Format String`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!CreateNdrTypeInfoFromTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!CreateNdrTypeInfoFromTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpGetProcFormatString(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3, std::uint16_t arg4, std::uintptr_t arg5, std::uintptr_t arg6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `arg4` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying arg4. |
| 4 | `arg5` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg5. |
| 5 | `arg6` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg6. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpGetProcFormatString(0ULL, 0ULL, 0ULL, 0U, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpGetTypeFormatString`

**Kind:** `Function` | **Ordinal:** `1362` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Get Type Format String`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!CreateNdrTypeInfoFromTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!CreateNdrTypeInfoFromTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpGetTypeFormatString(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpGetTypeFormatString(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpGetTypeGenCookie`

**Kind:** `Function` | **Ordinal:** `1363` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Get Type Gen Cookie`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!CreateNdrTypeInfoFromTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!CreateNdrTypeInfoFromTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpGetTypeGenCookie(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpGetTypeGenCookie(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpMemoryIncrement`

**Kind:** `Function` | **Ordinal:** `1364` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Memory Increment`; delegates to `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!NdrpComputeConformance`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!RpcRaiseException`; invoked by `ole32!Unmarshal@CallFrame`, `rpcrt4!NdrComplexStructComputeConformanceSetup`, `rpcrt4!NdrpComplexArrayBufferSize`.

- **Direct Callees:** `rpcrt4!NdrpMemoryIncrement`, `rpcrt4!NdrpComputeConformance`, `rpcrt4!MultiplyWithOverflowCheck`, `rpcrt4!RpcRaiseException`
- **Callers (16 across corpus):** `ole32!Unmarshal@CallFrame`, `rpcrt4!NdrComplexStructComputeConformanceSetup`, `rpcrt4!NdrpComplexArrayBufferSize`, `rpcrt4!NdrpComplexArrayMarshall`, `rpcrt4!NdrpComplexArrayMemorySize`, `rpcrt4!NdrpComplexArrayUnmarshall`
- **Signature:** `std::size_t CBNT_WINAPI NdrpMemoryIncrement(void* pStubMsg, std::uint8_t* pMemory, const std::uint8_t* pFormat)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 1 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |
| 2 | `pFormat` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying format input data. |

- **Returns:** Returns `std::size_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpMemoryIncrement(nullptr, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!NdrpReleaseTypeFormatString`

**Kind:** `Function` | **Ordinal:** `1365` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Release Type Format String`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!1NdrTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!1NdrTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpReleaseTypeFormatString(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpReleaseTypeFormatString(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpReleaseTypeGenCookie`

**Kind:** `Function` | **Ordinal:** `1366` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Release Type Gen Cookie`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!CreateNdrTypeInfoFromTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!CreateNdrTypeInfoFromTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpReleaseTypeGenCookie(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpReleaseTypeGenCookie(0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!NdrpVarVtOfTypeDesc`

**Kind:** `Function` | **Ordinal:** `1367` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `rpcrt4.dll` routine implementing `Ndrp Var Vt Of Type Desc`; delegates to `rpcrt4!NdrpLoadNdrOleExtension`; invoked by `ole32!CreateNdrTypeInfoFromTypeInfo`.

- **Direct Callees:** `rpcrt4!NdrpLoadNdrOleExtension`
- **Callers (1 across corpus):** `ole32!CreateNdrTypeInfoFromTypeInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NdrpVarVtOfTypeDesc(std::uintptr_t arg1, std::uintptr_t arg2, std::uintptr_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeNdrpVarVtOfTypeDesc(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncAbortCall`

**Kind:** `Function` | **Ordinal:** `1368` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasyncabortcall)

The server calls RpcAsyncAbortCall to abort an asynchronous call.

- **Direct Callees:** `rpcrt4!NdrValidateBoth`, `rpcrt4!Ndr64pAsyncAbortCall`, `rpcrt4!NdrpAsyncAbortCall`, `ntdll!EtwEventActivityIdControl`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
- **Callers (94 across corpus):** `adhsvc!sub_180004DF4`, `adhsvc!sub_1800062E4`, `adhsvc!sub_180006F60`, `adhsvc!sub_180008CF4`, `appidsvc!sub_18000BFB0`, `appidsvc!sub_18000C010`
- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncAbortCall(void* pAsync, std::uint32_t exceptionCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. |
| 1 | `exceptionCode` | `std::uint32_t` | `in` | `4/4B` | A nonzero application-specific exception code. Can be an application-defined error code, or a standard RPC error code. For more information, see RPC Return Values . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ASYNC_HANDLE`, `RPC_S_INVALID_ASYNC_CALL`, `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_NO_MEMORY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PENDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncAbortCall(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncCancelCall`

**Kind:** `Function` | **Ordinal:** `1369` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasynccancelcall)

The client calls the RpcAsyncCancelCall function to cancel an asynchronous call.

- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `rpcrt4!ThreadSelf`, `ntdll!RtlAcquireSRWLockExclusive`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!AddReference@REFERENCED_OBJECT`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!RpcpReportFatalError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (491 across corpus):** `acgenral!AicpAsyncFinishCall`, `activationmanager!AicpAsyncFinishCall`, `adhapi!AdhStatusEventUnsubscribe`, `apisethost.appexecutionalias!AicpAsyncFinishCall`, `appxdeploymentclient!AppxValidatePackagesWithOptions`, `axinstsv!AicpAsyncFinishCall`
- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncCancelCall(void* pAsync, std::int32_t fAbort)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. |
| 1 | `fAbort` | `std::int32_t` | `in` | `4/4B` | If TRUE , the call is canceled immediately. If FALSE , wait for the server to complete the call. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ASYNC_HANDLE`, `ERROR_SUCCESS`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncCancelCall(nullptr, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncCompleteCall`

**Kind:** `Function` | **Ordinal:** `1370` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasynccompletecall)

The client and the server call the RpcAsyncCompleteCall function to complete an asynchronous remote procedure call.

- **Direct Callees:** `rpcrt4!NdrValidateBoth`, `rpcrt4!Ndr64pCompleteAsyncCall`
- **Callers (1,002 across corpus):** `acgenral!AicpAsyncFinishCall`, `activationmanager!AicpAsyncFinishCall`, `adhapi!AdhStatusEventUnsubscribe`, `adhapi!pfnwa`, `adhsvc!sub_180004DF4`, `adhsvc!sub_180006920`
- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncCompleteCall(void* pAsync, void* reply)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. |
| 1 | `reply` | `void*` | `in` | `8/4B` | Pointer to a buffer containing the return value of the remote procedure call. |

- **Returns:** In addition to the following values, RpcAsyncCompleteCall can also return any general RPC or application-specific error. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ASYNC_HANDLE`, `RPC_S_ASYNC_CALL_PENDING`, `RPC_S_CALL_CANCELLED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncCompleteCall(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncGetCallStatus`

**Kind:** `Function` | **Ordinal:** `1371` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasyncgetcallstatus)

The client calls the RpcAsyncGetCallStatus function to determine the current status of an asynchronous remote call.

- **Synchronization / Locks:** `AcquireSRWLockExclusive`, `SRW Lock`
- **Direct Callees:** `rpcrt4!ThreadSelf`, `ntdll!RtlAcquireSRWLockExclusive`, `ntdll!RtlReleaseSRWLockExclusive`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`
- **Callers (20 across corpus):** `combase!GetState@CAsyncCall`, `cxcredprov!sub_180017D90`, `d3d10warp!DoRpcBindAsync`, `energyprov!SrumtelBindDeManagementAsync`, `rpcrt4!AsyncCliCallStateInCompletion`, `rpcrt4!LookupNotifyRoutine@EP_LOOKUP_DATA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncGetCallStatus(void* pAsync)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ASYNC_HANDLE`, `RPC_S_ASYNC_CALL_PENDING`, `ERROR_OUTOFMEMORY`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ALERTED`, `STATUS_TIMEOUT`, `STATUS_KERNEL_APC`, `STATUS_USER_APC`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncGetCallStatus(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncInitializeHandle`

**Kind:** `Function` | **Ordinal:** `1372` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasyncinitializehandle)

The client calls the RpcAsyncInitializeHandle function to initialize the RPC_ASYNC_STATE structure to be used to make an asynchronous call.

- **Direct Callees:** `ntdll!RtlRunOnceInitialize`, `rpcrt4!PerformRpcInitialization`
- **Callers (585 across corpus):** `acgenral!AicpAsyncInitializeHandle`, `activationmanager!AicpAsyncInitializeHandle`, `adhapi!sub_180003068`, `aphostclient!sub_1800097C0`, `apisethost.appexecutionalias!AicpAsyncInitializeHandle`, `appointmentapis!CommonGetMore@QueryResultBase`
- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncInitializeHandle(void* pAsync, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. |
| 1 | `size` | `std::uint32_t` | `in` | `4/4B` | Size of the RPC_ASYNC_STATE structure. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_ASYNC_HANDLE`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncInitializeHandle(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcAsyncRegisterInfo`

**Kind:** `Function` | **Ordinal:** `1373` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcasyncregisterinfo)

The RpcAsyncRegisterInfo function is obsolete.

- **Signature:** `std::int32_t CBNT_WINAPI RpcAsyncRegisterInfo(void* pAsync)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in` | `8/4B` | TBD |

- **Returns:** This function does not return a value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcAsyncRegisterInfo(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingBind`

**Kind:** `Function` | **Ordinal:** `1374` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcbindingbind)

The RpcBindingBind function contacts an RPC server and binds to it.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (208 across corpus):** `advapi32!LsapCreateBindingHandleForLocal`, `advapi32!PLSAPR_SERVER_NAME_bind`, `appointmentapis!CreateUdmBindingHandle`, `appsruprov!sub_180022438`, `appxdeploymentclient!CreateAndBindRpcBindingHandle`, `appxdeploymentextensions.onecore!CreateUdmBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingBind(void* pAsync, void* binding, void* ifSpec)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAsync` | `void*` | `in, opt` | `8/4B` | Pointer to the RPC_ASYNC_STATE structure that contains asynchronous call information. This state information contains the completion method used to signal when the bind operation is complete. |
| 1 | `binding` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE structure that contains the binding handle created with a previous call to RpcBindingCreate . |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | RPC_IF_HANDLE value that specifies the interface on which calls for this binding handle will be made. |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. For information on these error codes, see RPC Return Values . Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_SERVER_UNAVAILABLE`, `RPC_S_CALL_FAILED`, `RPC_S_ACCESS_DENIED`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingBind(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingCopy`

**Kind:** `Function` | **Ordinal:** `1375` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingcopy)

The RpcBindingCopy function copies binding information and creates a new binding handle.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!NDRCCopyContextHandle`
- **Callers (16 across corpus):** `combase!0CChannelHandle`, `combase!CreateFromBindingHandle@CFastBH`, `combase!GetRpcBindingHandle@OXIDEntry`, `daxexec!CallCamPackagedProcessCreatedHandler`, `rpcrt4!0EP_LOOKUP_DATA`, `rpcrt4!NDRCCopyContextHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingCopy(void* sourceBinding, void* destinationBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceBinding` | `void*` | `in` | `8/4B` | Server binding handle whose referenced binding information is copied. |
| 1 | `destinationBinding` | `void*` | `in` | `8/4B` | Returns a pointer to the server binding handle that refers to the copied binding information. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingCopy(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingCreateA`

**Kind:** `Function` | **Ordinal:** `1376` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingcreatea)

The RpcBindingCreate function creates a new fast RPC binding handle based on a supplied template.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!Attach@CHeapUnicode`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!ThunkSecurityQOS`, `rpcrt4!ConvertAuthIdentity`, `rpcrt4!FreeSecurityQOSThunk`, `rpcrt4!RpcBindingCreateW`, `rpcrt4!WipeOutAuthIdentity`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingCreateA(void* arg1, void* security, void* options, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE_TEMPLATE structure that describes the binding handle to be created by this call. |
| 1 | `security` | `void*` | `in, opt` | `8/4B` | RPC_BINDING_HANDLE_SECURITY structure that describes the security options for this binding handle. |
| 2 | `options` | `void*` | `in, opt` | `8/4B` | RPC_BINDING_HANDLE_OPTIONS structure that describes additional options for the binding handle. |
| 3 | `binding` | `void*` | `out` | `8/4B` | RPC_BINDING_HANDLE structure that contains the newly-created binding handle. If this function did not return RPC_S_OK, then the contents of this structure are undefined. For non-local RPC calls, this handle must be passed to RpcBindingBind . |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. For information on these error codes, see RPC Return Values . Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingCreateA(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingCreateW`

**Kind:** `Function` | **Ordinal:** `1377` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingcreatew)

The RpcBindingCreate function creates a new fast RPC binding handle based on a supplied template.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!ValidateSecurityQOS`, `rpcrt4!AllocWrapper`, `rpcrt4!0LRPC_FAST_BINDING_HANDLE`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!ValidateAuthIdentity`
- **Callers (183 across corpus):** `advapi32!LsapCreateBindingHandleForLocal`, `advapi32!PLSAPR_SERVER_NAME_bind`, `appointmentapis!CreateUdmBindingHandle`, `appsruprov!sub_180022438`, `appxdeploymentclient!CreateAndBindRpcBindingHandle`, `appxdeploymentextensions.onecore!CreateUdmBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingCreateW(void* arg1, void* security, void* options, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE_TEMPLATE structure that describes the binding handle to be created by this call. |
| 1 | `security` | `void*` | `in, opt` | `8/4B` | RPC_BINDING_HANDLE_SECURITY structure that describes the security options for this binding handle. |
| 2 | `options` | `void*` | `in, opt` | `8/4B` | RPC_BINDING_HANDLE_OPTIONS structure that describes additional options for the binding handle. |
| 3 | `binding` | `void*` | `out` | `8/4B` | RPC_BINDING_HANDLE structure that contains the newly-created binding handle. If this function did not return RPC_S_OK, then the contents of this structure are undefined. For non-local RPC calls, this handle must be passed to RpcBindingBind . |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. For information on these error codes, see RPC Return Values . Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingCreateW(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingFree`

**Kind:** `Function` | **Ordinal:** `1378` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingfree)

The RpcBindingFree function releases binding-handle resources.

- **Direct Callees:** `ntdll!RtlDllShutdownInProgress`, `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (1,409 across corpus):** `accountaccessor!sub_18002CB40`, `accountaccessor!sub_18002F158`, `accountsrt!sub_180039828`, `acgenral!AicLaunchAdminProcess`, `acgenral!AicpCreateBindingHandleEx`, `activationmanager!AicLaunchProcessWithIdentity`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingFree(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Pointer to the server binding to be freed. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingFree(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingFromStringBindingA`

**Kind:** `Function` | **Ordinal:** `1379` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingfromstringbindinga)

The RpcBindingFromStringBinding function returns a binding handle from a string representation of a binding handle.

- **Direct Callees:** `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!RpcBindingFromStringBindingW`, `ntdll!RtlFreeAnsiString`, `rpcrt4!PerformRpcInitialization`
- **Callers (10 across corpus):** `crypt32!CertBindA`, `edgehtml!PtpInitializeRpcClient`, `energyprov!SrumtelInitializeProcessTagRpcClient`, `iscsidsc!DllMain`, `netlogon!I_ISMBind`, `rpcrt4!I_RpcSystemFunction001`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingFromStringBindingA(std::uint8_t* stringBinding, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringBinding` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string representation of a binding handle. |
| 1 | `binding` | `void*` | `in` | `8/4B` | Returns a pointer to the server binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_STRING_TOO_LONG`, `RPC_S_INVALID_NET_ADDR`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_NAF_ID`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingFromStringBindingA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingFromStringBindingW`

**Kind:** `Function` | **Ordinal:** `1380` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingfromstringbindingw)

The RpcBindingFromStringBinding function returns a binding handle from a string representation of a binding handle.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!DuplicateString`, `rpcrt4!AllocWrapper`, `rpcrt4!0DCE_BINDING`, `rpcrt4!LrpcCreateBindingHandle`, `rpcrt4!_GDCE_BINDING`, `rpcrt4!FreeWrapper`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!0OSF_BINDING_HANDLE`
- **Callers (379 across corpus):** `accountaccessor!sub_18002DFD4`, `accountsrt!sub_180038C50`, `acgenral!AicpCreateBindingHandleEx`, `activationmanager!AicpCreateBindingHandleEx`, `adhapi!sub_1800030E8`, `advapi32!GetBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingFromStringBindingW(std::uint16_t* stringBinding, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringBinding` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string representation of a binding handle. |
| 1 | `binding` | `void*` | `in` | `8/4B` | Returns a pointer to the server binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_STRING_TOO_LONG`, `RPC_S_INVALID_NET_ADDR`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_NAF_ID`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingFromStringBindingW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthClientA`

**Kind:** `Function` | **Ordinal:** `1381` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthclienta)

A server application calls the RpcBindingInqAuthClient function to obtain the principal name or privilege attributes of the authenticated client that made the remote procedure call.

- **Direct Callees:** `rpcrt4!RpcBindingInqAuthClientExA`
- **Callers (1 across corpus):** `ssdpsrv!RpcSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthClientA(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in` | `8/4B` | Client binding handle of the client that made the remote procedure call. This value can be zero. See Remarks. |
| 1 | `privs` | `void*` | `inout` | `8/4B` | Returns a pointer to a handle to the privileged information for the client application that made the remote procedure call on the ClientBinding binding handle. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the server principal name specified by the server application that called the RpcServerRegisterAuthInfo function. |
| 3 | `authnLevel` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the level of authentication requested by the client application that made the remote procedure call on the ClientBinding binding handle. Specify a null value to prevent RpcBindingInqAuthClient from returning the AuthnLevel parameter. |
| 4 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 5 | `authzSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthClientA(nullptr, nullptr, nullptr, &authnLevelVal, &authnSvcVal, &authzSvcVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthClientExA`

**Kind:** `Function` | **Ordinal:** `1382` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthclientexa)

A server application calls the RpcBindingInqAuthClientEx function to obtain extended information about the client program that made the remote procedure call.

- **Direct Callees:** `rpcrt4!RpcBindingInqAuthClientExW`, `rpcrt4!FreeWrapper`, `rpcrt4!Convert@CNlDelUnicodeAnsi`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Callers (3 across corpus):** `msdtcprx!sub_18004F7E0`, `msdtcprx!sub_18004F9B0`, `rpcrt4!RpcBindingInqAuthClientA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthClientExA(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in` | `8/4B` | Client binding handle of the client that made the remote procedure call. This value can be zero. See Remarks. |
| 1 | `privs` | `void*` | `inout` | `8/4B` | Returns a pointer to a handle to the privileged information for the client application that made the remote procedure call on the ClientBinding binding handle. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the server principal name specified by the server application that called the RpcServerRegisterAuthInfo function. |
| 3 | `authnLevel` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the level of authentication requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 4 | `authnSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authentication service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 5 | `authzSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on the Binding binding handle. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Controls the format of the principal name. This parameter can be set to the following value. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthClientExA(nullptr, nullptr, nullptr, &authnLevelVal, &authnSvcVal, &authzSvcVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthClientExW`

**Kind:** `Function` | **Ordinal:** `1383` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthclientexw)

A server application calls the RpcBindingInqAuthClientEx function to obtain extended information about the client program that made the remote procedure call.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (3 across corpus):** `msdtcprx!sub_180055B9C`, `msdtcprx!sub_180055DC4`, `rpcrt4!RpcBindingInqAuthClientExA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthClientExW(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in` | `8/4B` | Client binding handle of the client that made the remote procedure call. This value can be zero. See Remarks. |
| 1 | `privs` | `void*` | `inout` | `8/4B` | Returns a pointer to a handle to the privileged information for the client application that made the remote procedure call on the ClientBinding binding handle. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the server principal name specified by the server application that called the RpcServerRegisterAuthInfo function. |
| 3 | `authnLevel` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the level of authentication requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 4 | `authnSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authentication service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 5 | `authzSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on the Binding binding handle. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Controls the format of the principal name. This parameter can be set to the following value. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthClientExW(nullptr, nullptr, nullptr, &authnLevelVal, &authnSvcVal, &authzSvcVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthClientW`

**Kind:** `Function` | **Ordinal:** `1384` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthclientw)

A server application calls the RpcBindingInqAuthClient function to obtain the principal name or privilege attributes of the authenticated client that made the remote procedure call.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (36 across corpus):** `adhsvc!sub_180002F60`, `appventsubsystemcontroller!VerifyAuthLevelAndService`, `appventsubsystems64!VerifyAuthLevelAndService`, `authz!AuthzpAllocateQuotaHandle`, `bthserv!BthServRpcAuthenticate`, `combase!QueryBlanket@CServerSecurity`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthClientW(void* clientBinding, void* privs, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, std::uint32_t* authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in` | `8/4B` | Client binding handle of the client that made the remote procedure call. This value can be zero. See Remarks. |
| 1 | `privs` | `void*` | `inout` | `8/4B` | Returns a pointer to a handle to the privileged information for the client application that made the remote procedure call on the ClientBinding binding handle. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the server principal name specified by the server application that called the RpcServerRegisterAuthInfo function. |
| 3 | `authnLevel` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the level of authentication requested by the client application that made the remote procedure call on the ClientBinding binding handle. Specify a null value to prevent RpcBindingInqAuthClient from returning the AuthnLevel parameter. |
| 4 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |
| 5 | `authzSvc` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on the ClientBinding binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthClientW(nullptr, nullptr, nullptr, &authnLevelVal, &authnSvcVal, &authzSvcVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthInfoA`

**Kind:** `Function` | **Ordinal:** `1385` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthinfoa)

The RpcBindingInqAuthInfo function returns authentication and authorization information from a binding handle.

- **Direct Callees:** `rpcrt4!RpcBindingInqAuthInfoExA`
- **Callers (1 across corpus):** `ntdsapi!DsReplicaSyncAllMain`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthInfoA(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Server binding handle from which authentication and authorization information is returned. |
| 1 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the expected principal name of the server referenced in Binding . |
| 2 | `authnLevel` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the level of authentication used for remote procedure calls made using Binding . |
| 3 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service specified for remote procedure calls made using Binding . See Note. Specify a null value to prevent RpcBindingInqAuthInfo from returning the AuthnSvc parameter. |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Returns a pointer to a handle to the data structure that contains the client's authentication and authorization credentials specified for remote procedure calls made using Binding . |
| 5 | `authzSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on Binding See Note. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthInfoA(nullptr, nullptr, &authnLevelVal, &authnSvcVal, nullptr, &authzSvcVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthInfoExA`

**Kind:** `Function` | **Ordinal:** `1386` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthinfoexa)

The RpcBindingInqAuthInfoEx function returns authentication, authorization, and security quality-of-service information from a binding handle.

- **Direct Callees:** `rpcrt4!RpcBindingInqAuthInfoExW`, `rpcrt4!Convert@CNlDelUnicodeAnsi`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Callers (1 across corpus):** `rpcrt4!RpcBindingInqAuthInfoA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthInfoExA(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Server binding handle from which authentication and authorization information is returned. |
| 1 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the expected principal name of the server referenced in Binding . |
| 2 | `authnLevel` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the level of authentication used for remote procedure calls made using Binding . |
| 3 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service specified for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Returns a pointer to a handle to the data structure that contains the client's authentication and authorization credentials specified for remote procedure calls made using Binding . |
| 5 | `authzSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on Binding . |
| 6 | `rpcQosVersion` | `std::uint32_t` | `in` | `4/4B` | Passes value of current version (needed for forward compatibility if extensions are made to this function). Always set this parameter to RPC_C_SECURITY_QOS_VERSION. |
| 7 | `securityQOS` | `void*` | `in` | `8/4B` | Returns pointer to the RPC_SECURITY_QOS structure, which defines quality-of-service settings. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthInfoExA(nullptr, nullptr, &authnLevelVal, &authnSvcVal, nullptr, &authzSvcVal, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthInfoExW`

**Kind:** `Function` | **Ordinal:** `1387` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthinfoexw)

The RpcBindingInqAuthInfoEx function returns authentication, authorization, and security quality-of-service information from a binding handle.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!DuplicateString`, `rpcrt4!IsStdCredsSecurityProvider@CLIENT_AUTH_INFO`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!FreeWrapper`
- **Callers (3 across corpus):** `combase!QueryBlanketFromChannel`, `rpcrt4!RpcBindingInqAuthInfoExA`, `rpcrt4!RpcBindingInqAuthInfoW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthInfoExW(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc, std::uint32_t rpcQosVersion, void* securityQOS)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Server binding handle from which authentication and authorization information is returned. |
| 1 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the expected principal name of the server referenced in Binding . |
| 2 | `authnLevel` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the level of authentication used for remote procedure calls made using Binding . |
| 3 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service specified for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Returns a pointer to a handle to the data structure that contains the client's authentication and authorization credentials specified for remote procedure calls made using Binding . |
| 5 | `authzSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on Binding . |
| 6 | `rpcQosVersion` | `std::uint32_t` | `in` | `4/4B` | Passes value of current version (needed for forward compatibility if extensions are made to this function). Always set this parameter to RPC_C_SECURITY_QOS_VERSION. |
| 7 | `securityQOS` | `void*` | `in` | `8/4B` | Returns pointer to the RPC_SECURITY_QOS structure, which defines quality-of-service settings. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthInfoExW(nullptr, nullptr, &authnLevelVal, &authnSvcVal, nullptr, &authzSvcVal, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqAuthInfoW`

**Kind:** `Function` | **Ordinal:** `1388` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqauthinfow)

The RpcBindingInqAuthInfo function returns authentication and authorization information from a binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcBindingInqAuthInfoExW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqAuthInfoW(void* binding, void* serverPrincName, std::uint32_t* authnLevel, std::uint32_t* authnSvc, void* authIdentity, std::uint32_t* authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Server binding handle from which authentication and authorization information is returned. |
| 1 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a pointer to a pointer to the expected principal name of the server referenced in Binding . |
| 2 | `authnLevel` | `std::uint32_t*` | `out` | `8/4B` | Returns a pointer set to the level of authentication used for remote procedure calls made using Binding . |
| 3 | `authnSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authentication service specified for remote procedure calls made using Binding . See Note. Specify a null value to prevent RpcBindingInqAuthInfo from returning the AuthnSvc parameter. |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Returns a pointer to a handle to the data structure that contains the client's authentication and authorization credentials specified for remote procedure calls made using Binding . |
| 5 | `authzSvc` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer set to the authorization service requested by the client application that made the remote procedure call on Binding See Note. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_BINDING_HAS_NO_AUTH`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
std::uint32_t authnLevelVal{};
std::uint32_t authnSvcVal{};
std::uint32_t authzSvcVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqAuthInfoW(nullptr, nullptr, &authnLevelVal, &authnSvcVal, nullptr, &authzSvcVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqMaxCalls`

**Kind:** `Function` | **Ordinal:** `1389` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Rpc Binding Inq Max Calls`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!InsureRealBindingHandle@SVR_BINDING_HANDLE`; invoked by `lsasrv!LsapRegisterTcpIp`, `netlogon!NlShouldFreeBindingHandle`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!InsureRealBindingHandle@SVR_BINDING_HANDLE`
- **Callers (2 across corpus):** `lsasrv!LsapRegisterTcpIp`, `netlogon!NlShouldFreeBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqMaxCalls(void* binding, std::uint32_t* maxCalls)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing binding storage. |
| 1 | `maxCalls` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving max calls on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`
```cpp
std::uint32_t maxCallsVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqMaxCalls(nullptr, &maxCallsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqObject`

**Kind:** `Function` | **Ordinal:** `1390` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqobject)

The RpcBindingInqObject function returns the object UUID from a binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (8 across corpus):** `authz!AuthzpRmHandleFromBindingHandle`, `brokerlib!GetBrokerEndpointByBinding@Broker`, `combase!ORPCInterfaceSecCallback`, `combase!ThreadInvokeWorker`, `combase!WinrtAsyncChannelCreateServerCall`, `rpcrt4!RpcMgmtEpEltInqBegin`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqObject(void* binding, void* objectUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Client or server binding handle. |
| 1 | `objectUuid` | `void*` | `in` | `8/4B` | Returns a pointer to the object UUID found in the Binding parameter. ObjectUuid is a unique identifier of an object to which a remote procedure call can be made. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqObject(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingInqOption`

**Kind:** `Function` | **Ordinal:** `1391` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindinginqoption)

RPC client processes use RpcBindingInqOption to determine current values of the binding options for a given binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingInqOption(void* hBinding, std::uint32_t option, std::uintptr_t* pOptionValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hBinding` | `void*` | `in` | `8/4B` | Server binding about which to determine binding-option values. |
| 1 | `option` | `std::uint32_t` | `in` | `4/4B` | Binding handle property to inquire about. |
| 2 | `pOptionValue` | `std::uintptr_t*` | `in` | `8/4B` | Memory location to place the value for the specified Option Note For a list of binding options and their possible values, see Binding Option Constants . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `ERROR_INVALID_PARAMETER`
```cpp
std::uintptr_t pOptionValueVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingInqOption(nullptr, 0U, &pOptionValueVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingReset`

**Kind:** `Function` | **Ordinal:** `1392` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingreset)

The RpcBindingReset function resets a binding handle so that the host is specified but the server on that host is unspecified.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (5 across corpus):** `clusapi!GetClusterNameWrapper`, `rpcrt4!AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER`, `rpcss!Activate@CRemoteMachine`, `rpcss!GetBinding@CMid`, `rpcss!GetInfo@CClientOxid`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingReset(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle to reset. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_COMM_FAILURE`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingReset(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingServerFromClient`

**Kind:** `Function` | **Ordinal:** `1393` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingserverfromclient)

An application calls RpcBindingServerFromClient to convert a client binding handle into a partially-bound server binding handle.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (28 across corpus):** `combase!CheckAccess`, `combase!GetClientNetworkAddress`, `localspl!bAddMachineName`, `lsasrv!LsapDbRequestAccessObject`, `lsasrv!TracePrintCallerInformation`, `lsasrv!LsarOpenPolicy3`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingServerFromClient(void* clientBinding, void* serverBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in` | `8/4B` | Client binding handle to convert to a server binding handle. If a value of zero is specified, the server impersonates the client that is being served by this server thread. Note This parameter cannot be NULL in Windows NT 4.0. |
| 1 | `serverBinding` | `void*` | `in` | `8/4B` | Returns a server binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_CANNOT_SUPPORT`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingServerFromClient(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetAuthInfoA`

**Kind:** `Function` | **Ordinal:** `1394` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetauthinfoa)

The RpcBindingSetAuthInfo function sets a binding handle's authentication and authorization information.

- **Direct Callees:** `rpcrt4!RpcBindingSetAuthInfoExA`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `advapi32!BaseBindToMachine`, `advapi32!LsapCreateCapRpcBindingHandle`, `edgehtml!PtpInitializeRpcClient`, `energyprov!SrumtelInitializeProcessTagRpcClient`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetAuthInfoA(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle to which authentication and authorization information is to be applied. |
| 1 | `serverPrincName` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the expected principal name of the server referenced by Binding . The content of the name and its syntax are defined by the authentication service in use. |
| 2 | `authnLevel` | `std::uint32_t` | `in` | `4/4B` | Level of authentication to be performed on remote procedure calls made using Binding . For a list of the RPC-supported authentication levels, see the list of Authentication-Level Constants . |
| 3 | `authnSvc` | `std::uint32_t` | `in` | `4/4B` | Authentication service to use. See Note. Specify RPC_C_AUTHN_NONE to turn off authentication for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Handle to the structure containing the client's authentication and authorization credentials appropriate for the selected authentication and authorization service.When using the RPC_C_AUTHN_WINNT authentication service AuthIdentity should be a pointer to a... |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Authorization service implemented by the server for the interface of interest. See Note. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_UNKNOWN_AUTHN_SERVICE`, `ERROR_INVALID_PARAMETER`, `RPC_S_UNKNOWN_AUTHN_LEVEL`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_SID`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetAuthInfoA(nullptr, nullptr, 0U, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetAuthInfoExA`

**Kind:** `Function` | **Ordinal:** `1395` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetauthinfoexa)

The RpcBindingSetAuthInfoEx function sets a binding handle's authentication, authorization, and security quality-of-service information.

- **Direct Callees:** `rpcrt4!Attach@CHeapUnicode`, `ntdll!RtlFreeAnsiString`, `rpcrt4!ThunkSecurityQOS`, `rpcrt4!1CHeapUnicode`, `rpcrt4!RpcBindingSetAuthInfoExW`, `rpcrt4!FreeSecurityQOSThunk`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `rpcrt4!RpcBindingSetAuthInfoA`, `tapi3!AllocClientResources`, `vpnikeapi!InitializeVpnIkeRpcClient`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetAuthInfoExA(void* binding, std::uint8_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQos)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle into which authentication and authorization information is set. |
| 1 | `serverPrincName` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the expected principal name of the server referenced by Binding . The content of the name and its syntax are defined by the authentication service in use. |
| 2 | `authnLevel` | `std::uint32_t` | `in` | `4/4B` | Level of authentication to be performed on remote procedure calls made using Binding . For a list of the RPC-supported authentication levels, see Authentication-Level Constants . |
| 3 | `authnSvc` | `std::uint32_t` | `in` | `4/4B` | Authentication service to use. Specify RPC_C_AUTHN_NONE to turn off authentication for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Handle for the structure that contains the client's authentication and authorization credentials appropriate for the selected authentication and authorization service. |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Authorization service implemented by the server for the interface of interest. The validity and trustworthiness of authorization data, like any application data, depends on the authentication service and authentication level selected. |
| 6 | `securityQos` | `void*` | `in` | `8/4B` | Pointer to the RPC_SECURITY_QOS structure, which defines the security quality-of-service. Note For a list of the RPC-supported authentication services, see Authentication-Service Constants . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_UNKNOWN_AUTHN_SERVICE`, `ERROR_INVALID_PARAMETER`, `RPC_S_UNKNOWN_AUTHN_LEVEL`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_SID`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetAuthInfoExA(nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetAuthInfoExW`

**Kind:** `Function` | **Ordinal:** `1396` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetauthinfoexw)

The RpcBindingSetAuthInfoEx function sets a binding handle's authentication, authorization, and security quality-of-service information.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Capabilities & 0x20`.
- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `kernelbase!IsValidSid`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetDefaultSecurityProviderInfo`, `ntdll!RtlValidSecurityDescriptor`, `rpcrt4!DuplicateHttpTransportCredentials`, `rpcrt4!ValidateAuthIdentity`, `rpcrt4!ValidateHttpCredentialsCommon`, `rpcrt4!ValidateSChannelFullAuthIdentity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (209 across corpus):** `accountaccessor!sub_18002DFD4`, `accountsrt!sub_180038C50`, `acgenral!AicpCreateBindingHandleEx`, `activationmanager!AicpCreateBindingHandleEx`, `adhapi!sub_1800030E8`, `advapi32!GetBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetAuthInfoExW(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc, void* securityQOS)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle into which authentication and authorization information is set. |
| 1 | `serverPrincName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the expected principal name of the server referenced by Binding . The content of the name and its syntax are defined by the authentication service in use. |
| 2 | `authnLevel` | `std::uint32_t` | `in` | `4/4B` | Level of authentication to be performed on remote procedure calls made using Binding . For a list of the RPC-supported authentication levels, see Authentication-Level Constants . |
| 3 | `authnSvc` | `std::uint32_t` | `in` | `4/4B` | Authentication service to use. Specify RPC_C_AUTHN_NONE to turn off authentication for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Handle for the structure that contains the client's authentication and authorization credentials appropriate for the selected authentication and authorization service. |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Authorization service implemented by the server for the interface of interest. The validity and trustworthiness of authorization data, like any application data, depends on the authentication service and authentication level selected. |
| 6 | `securityQOS` | `void*` | `in` | `8/4B` | Pointer to the RPC_SECURITY_QOS structure, which defines the security quality-of-service. Note For a list of the RPC-supported authentication services, see Authentication-Service Constants . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_UNKNOWN_AUTHN_SERVICE`, `ERROR_INVALID_PARAMETER`, `RPC_S_UNKNOWN_AUTHN_LEVEL`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_SID`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetAuthInfoExW(nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetAuthInfoW`

**Kind:** `Function` | **Ordinal:** `1397` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetauthinfow)

The RpcBindingSetAuthInfo function sets a binding handle's authentication and authorization information.

- **Direct Callees:** `rpcrt4!RpcBindingSetAuthInfoExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (37 across corpus):** `advapi32!BaseBindToMachine`, `advapi32!LsapCreateBindingHandleWithCreds`, `certcli!crSetRPCSecurity`, `dhcpcsvc!STRING_HANDLE_bind_helper`, `dhcpcsvc6!STRING_HANDLE_bind_helper`, `dhcpsapi!sub_180001FA0`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetAuthInfoW(void* binding, std::uint16_t* serverPrincName, std::uint32_t authnLevel, std::uint32_t authnSvc, void* authIdentity, std::uint32_t authzSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle to which authentication and authorization information is to be applied. |
| 1 | `serverPrincName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the expected principal name of the server referenced by Binding . The content of the name and its syntax are defined by the authentication service in use. |
| 2 | `authnLevel` | `std::uint32_t` | `in` | `4/4B` | Level of authentication to be performed on remote procedure calls made using Binding . For a list of the RPC-supported authentication levels, see the list of Authentication-Level Constants . |
| 3 | `authnSvc` | `std::uint32_t` | `in` | `4/4B` | Authentication service to use. See Note. Specify RPC_C_AUTHN_NONE to turn off authentication for remote procedure calls made using Binding . |
| 4 | `authIdentity` | `void*` | `in` | `8/4B` | Handle to the structure containing the client's authentication and authorization credentials appropriate for the selected authentication and authorization service.When using the RPC_C_AUTHN_WINNT authentication service AuthIdentity should be a pointer to a... |
| 5 | `authzSvc` | `std::uint32_t` | `in` | `4/4B` | Authorization service implemented by the server for the interface of interest. See Note. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_UNKNOWN_AUTHN_SERVICE`, `ERROR_INVALID_PARAMETER`, `RPC_S_UNKNOWN_AUTHN_LEVEL`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_SID`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetAuthInfoW(nullptr, nullptr, 0U, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetObject`

**Kind:** `Function` | **Ordinal:** `1398` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetobject)

The RpcBindingSetObject function sets the object UUID value in a binding handle.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!SetObjectUuid@BINDING_HANDLE`, `rpcrt4!PerformRpcInitialization`
- **Callers (6 across corpus):** `napinsp!sub_18000A380`, `rpcrt4!ConvertToServerBinding@OSF_SCALL`, `rpcrt4!ToStringBinding@OSF_SCALL`, `rpcss!CreateFromBindingHandle@CFastBH`, `win32spl!sub_1800AE800`, `windows.internal.graphics.display.displaycolormanagement!OpenRpcBinding@ColorManagementRpcClientAdapterIm`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetObject(void* binding, void* objectUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding into which the ObjectUuid is set. |
| 1 | `objectUuid` | `void*` | `in` | `8/4B` | Pointer to the UUID of the object serviced by the server specified in the Binding parameter. ObjectUuid is a unique identifier of an object to which a remote procedure call can be made. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetObject(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingSetOption`

**Kind:** `Function` | **Ordinal:** `1399` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingsetoption)

The RpcBindingSetOption function enables client applications to specify message-queuing options on a binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!RpcSsGetContextBinding`
- **Callers (80 across corpus):** `adhapi!sub_1800030E8`, `cfgmgr32!Create@TRpcQuery`, `cfgmgr32!PropertySet@TRpcQuery`, `cfgmgr32!SyncQuery@TRpcQuery`, `cmintegrator!Int_VpnLocalRpcBindingCreate`, `combase!FreeHandle@CFastBH`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingSetOption(void* hBinding, std::uint32_t option, std::uintptr_t optionValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hBinding` | `void*` | `in` | `8/4B` | Server binding to modify. |
| 1 | `option` | `std::uint32_t` | `in` | `4/4B` | Binding property to modify. For a list of binding options and their possible values, see Binding Option Constants . See Remarks for information on the RPC Call time-out feature. |
| 2 | `optionValue` | `std::uintptr_t` | `in` | `8/4B` | New value for the binding property. See Remarks. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_CANCELLED`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingSetOption(nullptr, 0U, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingToStringBindingA`

**Kind:** `Function` | **Ordinal:** `1400` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingtostringbindinga)

The RpcBindingToStringBinding function returns a string representation of a binding handle.

- **Direct Callees:** `rpcrt4!RpcBindingToStringBindingW`, `rpcrt4!W2AAttachHelper`, `rpcrt4!FreeWrapper`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Callers (2 across corpus):** `rpcrt4!BindingAndIfToTower`, `samsrv!SampGetClientIpAddrA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingToStringBindingA(void* binding, void* stringBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Client or server binding handle to convert to a string representation of a binding handle. |
| 1 | `stringBinding` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to the string representation of the binding handle specified in the Binding parameter. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingToStringBindingA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingToStringBindingW`

**Kind:** `Function` | **Ordinal:** `1401` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingtostringbindingw)

The RpcBindingToStringBinding function returns a string representation of a binding handle.

- **Direct Callees:** `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!PerformRpcInitialization`
- **Callers (99 across corpus):** `adhsvc!sub_180002F60`, `appmgmts!AllowLocalOnlyServerSecurityCallback@CRpcServerU`, `audiosrv!ServerEndpointIsStarted`, `combase!CheckAccess`, `combase!GetClientNetworkAddress`, `combase!InquireStringBindings`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingToStringBindingW(void* binding, void* stringBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Client or server binding handle to convert to a string representation of a binding handle. |
| 1 | `stringBinding` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to the string representation of the binding handle specified in the Binding parameter. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingToStringBindingW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingUnbind`

**Kind:** `Function` | **Ordinal:** `1402` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcbindingunbind)

The RpcBindingUnbind function unbinds a binding handle previously bound by RpcBindingBind .

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (93 across corpus):** `appxdeploymentclient!PrepareForRpcCall`, `appxdeploymentclient!UnbindAndFreeRpcBindingHandle`, `appxdeploymentclient!AppxValidatePackagesWithOptions`, `bluetoothapis!UnbindFromWin32Adapter@GattLegacyApiClientRpcAda`, `combase!0CChannelHandle`, `combase!CreateFromBindingHandle@CFastBH`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingUnbind(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE structure that contains the binding handle to unbind from the RPC server. |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingUnbind(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcBindingVectorFree`

**Kind:** `Function` | **Ordinal:** `1403` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcbindingvectorfree)

The RpcBindingVectorFree function frees the binding handles contained in the vector and the vector itself.

- **Direct Callees:** `rpcrt4!RpcBindingFree`, `rpcrt4!FreeWrapper`, `rpcrt4!PerformRpcInitialization`
- **Callers (224 across corpus):** `acpbackgroundmanagerpolicy!MVOIPpRegisterInterface`, `acpbackgroundmanagerpolicy!UninitRpcServer`, `adhsvc!sub_18000AC94`, `aphostservice!$replace@PEAU_RPC_BINDING_VECTOR`, `aphostservice!DeleteAllInterfaces@CommsSecureRpcServer`, `aphostservice!_Delete@?$auto_xxx@PEAU_RPC_BINDING_VECTOR`
- **Signature:** `std::int32_t CBNT_WINAPI RpcBindingVectorFree(void** bindingVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingVector` | `void**` | `in` | `8/4B` | Pointer to a pointer to a vector of server binding handles. On return, the pointer is set to NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`
```cpp
void* bindingVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcBindingVectorFree(&bindingVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcCancelThread`

**Kind:** `Function` | **Ordinal:** `1404` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpccancelthread)

The RpcCancelThread function cancels a thread. The RpcCancelThread function should not be used to cancel asynchronous RPC calls; instead, use the RpcAsyncCancelCall function to cancel an asynchronous RPC call.

- **Direct Callees:** `rpcrt4!LrpcCancelThread@THREAD`, `kernel32!QueueUserAPCStub`
- **Callers (7 across corpus):** `appvintegration!sub_1800189F0`, `msdtcprx!sub_180001E74`, `netlogon!NlSetStatusClientSession`, `netlogon!NlTimeoutOneApiClientSession`, `rpcrt4!BeginRpcCall@OSF_SCALL`, `tapisrv!SPEventHandlerThread`
- **Signature:** `std::int32_t CBNT_WINAPI RpcCancelThread(void* thread)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `thread` | `void*` | `in` | `8/4B` | Handle of the thread to cancel. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ACCESS_DENIED`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_FAILED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcCancelThread(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcCancelThreadEx`

**Kind:** `Function` | **Ordinal:** `1405` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpccancelthreadex)

The RpcCancelThreadEx function stops the execution of a thread. The RpcCancelThreadEx function should not be used to stop the execution of an asynchronous RPC call; instead, use the RpcAsyncCancelCall function to stop the execution of an asynchronous RPC call.

- **Direct Callees:** `rpcrt4!LrpcCancelThread@THREAD`, `kernel32!QueueUserAPCStub`
- **Callers (3 across corpus):** `appinfo!sub_18002ADD8`, `certcli!crRPCTimeoutCallback`, `combase!Cancel@CClientCall`
- **Signature:** `std::int32_t CBNT_WINAPI RpcCancelThreadEx(void* thread, std::int32_t timeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `thread` | `void*` | `in` | `8/4B` | Handle of the thread to cancel. |
| 1 | `timeout` | `std::int32_t` | `in` | `4/4B` | Number of seconds to wait for the thread to be canceled before this function returns. To specify that a client waits an indefinite amount of time, pass the value RPC_C_CANCEL_INFINITE_TIMEOUT. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ACCESS_DENIED`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_CANCELLED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcCancelThreadEx(nullptr, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcCertGeneratePrincipalNameA`

**Kind:** `Function` | **Ordinal:** `1406` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcssl/nf-rpcssl-rpccertgenerateprincipalnamea)

Server programs use the RpcCertGeneratePrincipalName function to generate principal names for security certificates.

- **Direct Callees:** `rpcrt4!RpcCertGeneratePrincipalNameW`, `rpcrt4!Convert@CNlDelUnicodeAnsi`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Signature:** `std::int32_t CBNT_WINAPI RpcCertGeneratePrincipalNameA(const void* context, std::uint32_t flags, void* pBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `const void*` | `in` | `8/4B` | Pointer to the security-certificate context. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Currently, the only valid flag for this parameter is RPC_C_FULL_CERT_CHAIN. Using this flag causes the principal name to be generated in fullsic format. |
| 2 | `pBuffer` | `void*` | `in` | `8/4B` | Pointer to a pointer. The RpcCertGeneratePrincipalName function sets this to point at a null-terminated string that contains the principal name . |

- **Returns:** This function does not return a value.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcCertGeneratePrincipalNameA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcCertGeneratePrincipalNameW`

**Kind:** `Function` | **Ordinal:** `1407` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcssl/nf-rpcssl-rpccertgenerateprincipalnamew)

Server programs use the RpcCertGeneratePrincipalName function to generate principal names for security certificates.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!IsProcessAndProvisionCertificatePresent`, `rpcrtremote!GeneratePrincipalName`, `rpcrt4!RPC_STATUSFromHRESULT`
- **Callers (5 across corpus):** `combase!PrincipalName@CSSL`, `msdtcprx!sub_18004FCCC`, `msdtcprx!sub_180063228`, `rpcrt4!GetServerPrincipalName@OSF_SCALL`, `rpcrt4!RpcCertGeneratePrincipalNameA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcCertGeneratePrincipalNameW(const void* context, std::uint32_t flags, void* pBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `const void*` | `in` | `8/4B` | Pointer to the security-certificate context. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Currently, the only valid flag for this parameter is RPC_C_FULL_CERT_CHAIN. Using this flag causes the principal name to be generated in fullsic format. |
| 2 | `pBuffer` | `void*` | `in` | `8/4B` | Pointer to a pointer. The RpcCertGeneratePrincipalName function sets this to point at a null-terminated string that contains the principal name . |

- **Returns:** This function does not return a value.
- **Possible Error / Status Codes:** `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcCertGeneratePrincipalNameW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcCertMatchPrincipalName`

**Kind:** `Function` | **Ordinal:** `1017` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Rpc Cert Match Principal Name`.

- **Signature:** `std::int32_t CBNT_WINAPI RpcCertMatchPrincipalName(const void* arg1, std::uint16_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg1 input data. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg2. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcCertMatchPrincipalName(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpRegisterA`

**Kind:** `Function` | **Ordinal:** `1408` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepregistera)

The RpcEpRegister function adds to or replaces server address information in the local endpoint-map database.

- **Direct Callees:** `rpcrt4!RegisterRpcEndpointsA`
- **Callers (5 across corpus):** `certprop!RootRpcInitialize`, `d3d10warp!WARPInitializeRpcServer`, `diagsvc!sub_1800077DC`, `msdtcprx!sub_180050684`, `ssdpsrv!RpcServerStart`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpRegisterA(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to register with the local endpoint-map database. |
| 1 | `bindingVector` | `void*` | `in` | `8/4B` | Pointer to a vector of binding handles over which the server can receive remote procedure calls. |
| 2 | `uuidVector` | `void*` | `in` | `8/4B` | Pointer to a vector of object UUIDs offered by the server. The server application constructs this vector.A null argument value indicates there are no object UUIDs to register. |
| 3 | `annotation` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the character-string comment applied to each cross-product element added to the local endpoint-map database. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpRegisterA(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpRegisterNoReplaceA`

**Kind:** `Function` | **Ordinal:** `1409` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepregisternoreplacea)

The RpcEpRegisterNoReplace function adds server-address information to the local endpoint-map database.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RegisterEntries`
- **Callers (1 across corpus):** `rpcrt4!RpcEpRegisterNoReplaceW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpRegisterNoReplaceA(void* ifSpec, void* bindingVector, void* uuidVector, std::uint8_t* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to register with the local endpoint-map database. |
| 1 | `bindingVector` | `void*` | `in` | `8/4B` | Pointer to a vector of binding handles over which the server can receive remote procedure calls. |
| 2 | `uuidVector` | `void*` | `in` | `8/4B` | Pointer to a vector of object UUIDs offered by the server. The server application constructs this vector. A null parameter value indicates there are no object UUIDs to register. |
| 3 | `annotation` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the character-string comment applied to each cross-product element added to the local endpoint-map database. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpRegisterNoReplaceA(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpRegisterNoReplaceW`

**Kind:** `Function` | **Ordinal:** `1410` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepregisternoreplacew)

The RpcEpRegisterNoReplace function adds server-address information to the local endpoint-map database.

- **Direct Callees:** `rpcrt4!Attach@CHeapAnsi`, `rpcrt4!RpcEpRegisterNoReplaceA`, `rpcrt4!1CHeapAnsi`
- **Callers (1 across corpus):** `edgehtml!StartServer@RpcServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpRegisterNoReplaceW(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to register with the local endpoint-map database. |
| 1 | `bindingVector` | `void*` | `in` | `8/4B` | Pointer to a vector of binding handles over which the server can receive remote procedure calls. |
| 2 | `uuidVector` | `void*` | `in` | `8/4B` | Pointer to a vector of object UUIDs offered by the server. The server application constructs this vector. A null parameter value indicates there are no object UUIDs to register. |
| 3 | `annotation` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the character-string comment applied to each cross-product element added to the local endpoint-map database. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpRegisterNoReplaceW(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpRegisterW`

**Kind:** `Function` | **Ordinal:** `1411` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepregisterw)

The RpcEpRegister function adds to or replaces server address information in the local endpoint-map database.

- **Direct Callees:** `rpcrt4!RegisterRpcEndpointsW`
- **Callers (118 across corpus):** `acpbackgroundmanagerpolicy!MVOIPpRegisterInterface`, `adhsvc!sub_180004890`, `aphostservice!CreateInterface@CommsSecureRpcServer`, `appidsvc!sub_18000BDBC`, `appinfo!AiEnableDesktopRpcInterface`, `appinfo!ServiceMain`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpRegisterW(void* ifSpec, void* bindingVector, void* uuidVector, std::uint16_t* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to register with the local endpoint-map database. |
| 1 | `bindingVector` | `void*` | `in` | `8/4B` | Pointer to a vector of binding handles over which the server can receive remote procedure calls. |
| 2 | `uuidVector` | `void*` | `in` | `8/4B` | Pointer to a vector of object UUIDs offered by the server. The server application constructs this vector.A null argument value indicates there are no object UUIDs to register. |
| 3 | `annotation` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the character-string comment applied to each cross-product element added to the local endpoint-map database. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpRegisterW(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpResolveBinding`

**Kind:** `Function` | **Ordinal:** `1412` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepresolvebinding)

The RpcEpResolveBinding function resolves a partially-bound server binding handle into a fully-bound server binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (53 across corpus):** `advapi32!BaseBindToMachine`, `aepic!GetInventoryFromRpc@CInstalledDesktopAppStatics@`, `aepic!RetrieveFileInfoFromRpc`, `certcli!_SSSetupRPCConnection_New`, `certcli!_SSSetupRPCConnection_Old`, `certcli!crOpenRPCConnection`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpResolveBinding(void* binding, void* ifSpec)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Partially-bound server binding handle to resolve to a fully-bound server binding handle. |
| 1 | `ifSpec` | `void*` | `in` | `8/4B` | Stub-generated structure specifying the interface of interest. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpResolveBinding(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcEpUnregister`

**Kind:** `Function` | **Ordinal:** `1413` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcepunregister)

The RpcEpUnregister function removes server-address information from the local endpoint-map database.

- **Direct Callees:** `rpcrt4!RpcpEpUnregister`
- **Callers (137 across corpus):** `acpbackgroundmanagerpolicy!UninitRpcServer`, `adhsvc!sub_18000AC94`, `aphostservice!R<lambda_04d422d2aacc695a575b68584ecb61da>`, `aphostservice!DeleteAllInterfaces@CommsSecureRpcServer`, `appidsvc!sub_180002DE8`, `appinfo!AiDisableDesktopRpcInterface`
- **Signature:** `std::int32_t CBNT_WINAPI RpcEpUnregister(void* ifSpec, void* bindingVector, void* uuidVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to unregister from the local endpoint-map database. |
| 1 | `bindingVector` | `void*` | `in` | `8/4B` | Pointer to a vector of binding handles to unregister. |
| 2 | `uuidVector` | `void*` | `in, opt` | `8/4B` | Pointer to an optional vector of object UUIDs to unregister. The server application constructs this vector. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcEpUnregister(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorAddRecord`

**Kind:** `Function` | **Ordinal:** `1414` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerroraddrecord)

The RpcErrorAddRecord function adds extended error information to a chain of extended error information records.

- **Direct Callees:** `rpcrt4!AllocateExtendedErrorInfoRecord`, `rpcrt4!ConvertPublicEEInfoToPrivateEEInfo`, `rpcrt4!FreeWrapper`, `rpcrt4!LogEvent`, `rpcrt4!AddPrivateRecord`, `rpcrt4!FreeEEInfoRecord`
- **Callers (14 across corpus):** `combase!PropagateResponseViaRpcExtendedErrorInfo@CMessag`, `rpchttp!sub_1800201A8`, `rpchttp!sub_18002022C`, `rpchttp!sub_1800202CC`, `rpchttp!sub_180020388`, `rpchttp!sub_180020438`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorAddRecord(void* errorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `errorInfo` | `void*` | `in` | `8/4B` | Error information to be added, in the form of an RPC_EXTENDED_ERROR_INFO structure. |

- **Returns:** Successful completion returns RPC_S_OK. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorAddRecord(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorClearInformation`

**Kind:** `Function` | **Ordinal:** `1415` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorclearinformation)

The RpcErrorClearInformation function clears all extended error information on the current thread.

- **Direct Callees:** `rpcrt4!RpcpPurgeEEInfo`
- **Callers (2 across corpus):** `rpcrtremote!RpcRemoteCertMatchPrincipalNameEx`, `rpcrtremote!RpcRemoteGeneratePrincipalName`
- **Signature:** `void CBNT_WINAPI RpcErrorClearInformation()`

- **Returns:** This function has no return values. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorClearInformation(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcErrorEndEnumeration`

**Kind:** `Function` | **Ordinal:** `1416` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorendenumeration)

The RpcErrorEndEnumeration function ends enumeration of extended error information and frees all resources allocated by RPC for the enumeration.

- **Direct Callees:** `rpcrt4!FreeEEInfoChain`
- **Callers (5 across corpus):** `clusapi!cxl::ScopeGuardImpl<<lambda_1e54ec72bada8c8e15f4`, `combase!SendReceive2@CSyncClientCall`, `msdtcprx!sub_1800554A8`, `netlogon!NlPrintRpcDebug`, `rpcss!GetCurrentEEInfo@CRpcEEInfo`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorEndEnumeration(void* enumHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle. |

- **Returns:** Successful completion returns RPC_S_OK. The RpcErrorEndEnumeration function call cannot fail unless its parameters are invalid. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorEndEnumeration(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorGetNextRecord`

**Kind:** `Function` | **Ordinal:** `1417` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorgetnextrecord)

The RpcErrorGetNextRecord function retrieves the next extended error information record for an enumeration handle.

- **Direct Callees:** `rpcrt4!ConvertPrivateEEInfoToPublicEEInfo`
- **Callers (5 across corpus):** `clusapi!LogExtendedErrorInformationInternal`, `combase!SendReceive2@CSyncClientCall`, `msdtcprx!sub_1800554A8`, `netlogon!NlPrintRpcDebug`, `rpcss!ParseEEInfo@CRpcEEInfoTextual`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorGetNextRecord(void* enumHandle, std::int32_t copyStrings, void* errorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle, in the form of an RPC_ERROR_ENUM_HANDLE structure. The structure must be allocated by the caller, and cannot be freed until the operation is complete. All members are ignored on input. |
| 1 | `copyStrings` | `std::int32_t` | `in` | `4/4B` | Specifies whether the string fields in ErrorInfo are copied to the default system heap, at which point ownership of those buffers is transferred to the caller. |
| 2 | `errorInfo` | `void*` | `out` | `8/4B` | Pointer to an RPC_EXTENDED_ERROR_INFO structure. See Remarks. |

- **Returns:** If CopyStrings is false the function call cannot fail unless its parameters are invalid.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ENTRY_NOT_FOUND`, `RPC_S_BUFFER_TOO_SMALL`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorGetNextRecord(nullptr, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorGetNumberOfRecords`

**Kind:** `Function` | **Ordinal:** `1418` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorgetnumberofrecords)

The RpcErrorGetNumberOfRecords function returns the number of records in the extended error information.

- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorGetNumberOfRecords(void* enumHandle, std::int32_t* records)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle. |
| 1 | `records` | `std::int32_t*` | `out` | `8/4B` | Number of records for the extended error information. |

- **Returns:** Successful completion returns RPC_S_OK. The RpcErrorGetNumberOfRecords function call cannot fail unless its parameters are invalid. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`
```cpp
std::int32_t recordsVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorGetNumberOfRecords(nullptr, &recordsVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorLoadErrorInfo`

**Kind:** `Function` | **Ordinal:** `1419` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorloaderrorinfo)

The RpcErrorLoadErrorInfo function converts a BLOB obtained by a call to RpcErrorSaveErrorInfo into extended error information.

- **Direct Callees:** `rpcrt4!UnpickleEEInfo`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorLoadErrorInfo(void* errorBlob, std::size_t blobSize, void* enumHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `errorBlob` | `void*` | `in` | `8/4B` | Pointer to the BLOB containing the error information. |
| 1 | `blobSize` | `std::size_t` | `in` | `8/4B` | Size of ErrorBlob , in bytes. |
| 2 | `enumHandle` | `void*` | `out` | `8/4B` | Pointer to the enumeration handle associated with the extended error information. |

- **Returns:** Successful completion returns RPC_S_OK. The RpcErrorLoadInfo function call can fail if not enough memory is available. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorLoadErrorInfo(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorResetEnumeration`

**Kind:** `Function` | **Ordinal:** `1420` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorresetenumeration)

The RpcErrorResetEnumeration function resets an enumeration cursor for any in-process enumeration, resetting the process such that a subsequent call to the RpcErrorGetNextRecord retrieves the first extended error information record.

- **Callers (1 across corpus):** `rpcss!ParseEEInfo@CRpcEEInfoTextual`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorResetEnumeration(void* enumHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle. |

- **Returns:** Successful completion returns RPC_S_OK. The RpcErrorResetEnumeration function call cannot fail unless its parameters are invalid. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_SNTRY_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorResetEnumeration(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorSaveErrorInfo`

**Kind:** `Function` | **Ordinal:** `1421` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorsaveerrorinfo)

The RpcErrorSaveErrorInfo function returns all error information for an enumeration handle as a BLOB.

- **Direct Callees:** `rpcrt4!MesEncodeDynBufferHandleCreate`, `rpcrt4!NdrMesTypeAlignSize3`, `rpcrt4!AllocatePublicInfoMemory`, `rpcrt4!MesHandleFree`, `rpcrt4!MesBufferHandleReset`, `rpcrt4!FreePublicInfoMemory`, `rpcrt4!NdrMesTypeEncode3`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `rpcss!LoadEEInfoNative@CRpcEEInfoNative`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorSaveErrorInfo(void* enumHandle, void* errorBlob, std::size_t* blobSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle. |
| 1 | `errorBlob` | `void*` | `out` | `8/4B` | Pointer to the BLOB containing the error information. |
| 2 | `blobSize` | `std::size_t*` | `out` | `8/4B` | Size of ErrorBlob , in bytes. |

- **Returns:** Successful completion returns RPC_S_OK. The RpcErrorSaveErrorInfo function call may fail if not enough memory is available. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_ARG`, `RPC_S_OUT_OF_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::size_t blobSizeVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorSaveErrorInfo(nullptr, nullptr, &blobSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcErrorStartEnumeration`

**Kind:** `Function` | **Ordinal:** `1422` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcerrorstartenumeration)

The RpcErrorStartEnumeration function begins enumeration of extended error information.

- **Direct Callees:** `rpcrt4!RpcpGetAndLockEEInfo`, `rpcrt4!CloneEEInfoChain`
- **Callers (6 across corpus):** `clusapi!LogExtendedErrorInformationInternal`, `combase!SendReceive2@CSyncClientCall`, `msdtcprx!sub_1800554A8`, `netlogon!NlPrintRpcDebug`, `rpcrt4!LogEEInfoToEtw`, `rpcss!GetCurrentEEInfo@CRpcEEInfo`
- **Signature:** `std::int32_t CBNT_WINAPI RpcErrorStartEnumeration(void* enumHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumHandle` | `void*` | `in` | `8/4B` | Pointer to the enumeration handle, in the form of an RPC_ERROR_ENUM_HANDLE structure. The structure must be allocated by the caller, and cannot be freed until the operation is complete. All members are ignored on input. |

- **Returns:** Successful completion returns RPC_S_OK. Returns RPC_S_ENTRY_NOT_FOUND if no extended error information is on the thread. If an enumeration is in progress, starting a second enumeration starts from the beginning. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ENTRY_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcErrorStartEnumeration(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcExceptionFilter`

**Kind:** `Function` | **Ordinal:** `1423` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcexceptionfilter)

The RpcExceptionFilter function is a default exception filter that determines whether an exception is fatal or non-fatal. RpcExceptionFilter is recommended for structured exception handling for the most common exceptions as an alternative to custom filters with RpcExcept .

- **Signature:** `std::int32_t CBNT_WINAPI RpcExceptionFilter(std::uint32_t exceptionCode)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `exceptionCode` | `std::uint32_t` | `in` | `4/4B` | Value of an exception. Any of the following exception values will return EXCEPTION_CONTINUE_SEARCH : STATUS_ACCESS_VIOLATION STATUS_POSSIBLE_DEADLOCK STATUS_INSTRUCTION_MISALIGNMENT STATUS_DATATYPE_MISALIGNMENT STATUS_PRIVILEGED_INSTRUCTION... |

- **Returns:** A value that specifies whether the exception was fatal or non-fatal.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcExceptionFilter(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcFreeAuthorizationContext`

**Kind:** `Function` | **Ordinal:** `1424` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcfreeauthorizationcontext)

The RpcFreeAuthorizationContext function frees an Authz context obtained by a previous call to the RpcGetAuthorizationContextForClient function.

- **Direct Callees:** `authz!AuthzFreeContext`, `kernelbase!GetLastError`
- **Callers (13 across corpus):** `bfe!BfeRpcFreeAuthzContext`, `bfe!BfeSessionCreate`, `httpprxm!sub_180007730`, `httpprxm!sub_18000CE00`, `ias!sub_1800039B4`, `ias!sub_18000563F`
- **Signature:** `std::int32_t CBNT_WINAPI RpcFreeAuthorizationContext(void* pAuthzClientContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuthzClientContext` | `void*` | `in` | `8/4B` | Pointer to the previously obtained Authz client context to be freed. |

- **Returns:** Successful completion returns RPC_S_OK. This function does not fail unless an invalid parameter is provided. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcFreeAuthorizationContext(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcGetAuthorizationContextForClient`

**Kind:** `Function` | **Ordinal:** `1425` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcgetauthorizationcontextforclient)

The RpcGetAuthorizationContextForClient function returns the Authz context for an RPC client that can be used with Authz functions for high-performance authentication. Supported for ncalrpc and ncacn_* protocol sequences only.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!CreateDummyResourceManagerIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (11 across corpus):** `bfe!BfeSessionCreate`, `httpprxm!sub_180007730`, `httpprxm!sub_18000CE00`, `ias!sub_1800039B4`, `ikeext!IkeGetAuthzContextFromRpcClientBinding`, `ipsecsvc!RpcInterfaceSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI RpcGetAuthorizationContextForClient(void* clientBinding, std::int32_t impersonateOnReturn, void* reserved1, void* pExpirationTime, LUID reserved2, std::uint32_t reserved3, void* reserved4, void* pAuthzClientContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in, opt` | `8/4B` | Binding handle on the server that represents a binding to a client. The server impersonates the client indicated by this handle. If a value of zero is specified, the server impersonates the client that is being served by this server thread. |
| 1 | `impersonateOnReturn` | `std::int32_t` | `in` | `4/4B` | Directs the function to impersonate the client on return, and then return an AUTHZ_CLIENT_CONTEXT_HANDLE structure. Set this parameter to nonzero to impersonate the client. See Remarks. |
| 2 | `reserved1` | `void*` | `in` | `8/4B` | Reserved. Must be null. |
| 3 | `pExpirationTime` | `void*` | `in, opt` | `8/4B` | Pointer to the expiration date and time of the token. If no value is passed, the token never expires. Expiration time is not currently enforced. |
| 4 | `reserved2` | `LUID` | `in` | `8/8B` | Reserved. Must be a LUID structure with each member set to zero. |
| 5 | `reserved3` | `std::uint32_t` | `in` | `4/4B` | Reserved. Must be zero. |
| 6 | `reserved4` | `void*` | `in` | `8/4B` | Reserved. Must be null. |
| 7 | `pAuthzClientContext` | `void*` | `out` | `8/4B` | Pointer to an AUTHZ_CLIENT_CONTEXT_HANDLE structure that can be passed directly to Authz functions. If the function fails, the content of this parameter is undefined. |

- **Returns:** Failure returns an RPC_S_* error code, or a Windows error code. Extended error information is available through standard RPC or Windows error code retrieval mechanisms. For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CONTEXT_AVAILABLE`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcGetAuthorizationContextForClient(nullptr, 0, nullptr, nullptr, LUID{}, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcIfIdVectorFree`

**Kind:** `Function` | **Ordinal:** `1426` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcifidvectorfree)

The RpcIfIdVectorFree function frees the vector and the interface-identification structures contained in the vector.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!FreeWrapper`
- **Callers (1 across corpus):** `rpcrt4!RpcMgmtInqIfIds`
- **Signature:** `std::int32_t CBNT_WINAPI RpcIfIdVectorFree(void** ifIdVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifIdVector` | `void**` | `in` | `8/4B` | Address of a pointer to a vector of interface information. On return, the pointer is set to NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_SUCCESS`
```cpp
void* ifIdVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcIfIdVectorFree(&ifIdVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcIfInqId`

**Kind:** `Function` | **Ordinal:** `1427` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcifinqid)

The RpcIfInqId function returns the interface-identification part of an interface specification.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (2 across corpus):** `ntdsapi!DRSGetPartialRpcBindingByInstance`, `rpcrt4!BindingAndIfToTower`
- **Signature:** `std::int32_t CBNT_WINAPI RpcIfInqId(void* rpcIfHandle, void* rpcIfId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcIfHandle` | `void*` | `in` | `8/4B` | Stub-generated structure specifying the interface to query. |
| 1 | `rpcIfId` | `void*` | `out` | `8/4B` | Returns a pointer to the interface identification. The application provides memory for the returned data. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcIfInqId(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcImpersonateClient`

**Kind:** `Function` | **Ordinal:** `1428` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcimpersonateclient)

A server thread that is processing client remote procedure calls can call the RpcImpersonateClient function to impersonate the active client.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!FreeEEInfoRecord`, `rpcrt4!PerformRpcInitialization`
- **Callers (1,042 across corpus):** `activationmanager!GetRPCClientUserContextToken@Shared@DevPlat`, `adhsvc!sub_180002840`, `adhsvc!sub_180003370`, `appidsvc!sub_180004FD4`, `appidsvc!sub_18000C010`, `appinfo!sub_18000ADF0`
- **Signature:** `std::int32_t CBNT_WINAPI RpcImpersonateClient(void* bindingHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `in` | `8/4B` | Binding handle on the server that represents a binding to a client. The server impersonates the client indicated by this handle. If a value of zero is specified, the server impersonates the client that is being served by this server thread. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_NO_CONTEXT_AVAILABLE`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcImpersonateClient(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcImpersonateClient2`

**Kind:** `Function` | **Ordinal:** `1429` | **CC:** `stdcall` | **x86 stack:** `4B`

Impersonates client2; delegates to `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Callers (14 across corpus):** `combase!CheckConditionsForOutofprocOutParameterMitigatio`, `combase!IsRpcClientTokenAppContainer`, `semgrsvc!sub_18006850C`, `semgrsvc!sub_18006AD90`, `semgrsvc!sub_18006B050`, `semgrsvc!sub_18006B2E0`
- **Signature:** `std::int32_t CBNT_WINAPI RpcImpersonateClient2(void* bindingHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing binding handle storage. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcImpersonateClient2(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcImpersonateClientContainer`

**Kind:** `Function` | **Ordinal:** `1430` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcimpersonateclientcontainer)

[RpcImpersonateClientContainer is not supported and may be altered or unavailable in the future.] RpcImpersonateClientContainer may be altered or unavailable.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Signature:** `std::int32_t CBNT_WINAPI RpcImpersonateClientContainer(void* bindingHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `in, opt` | `8/4B` | Reserved. |

- **Returns:** Reserved.
- **Possible Error / Status Codes:** `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcImpersonateClientContainer(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEnableIdleCleanup`

**Kind:** `Function` | **Ordinal:** `1431` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtenableidlecleanup)

The RpcMgmtEnableIdleCleanup function enables RPC to close idle resources, such as network connections, on the client.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (2 across corpus):** `lsasrv!LsapRPCInit`, `rpcss!InitializeSCMAfterListen`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEnableIdleCleanup()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_THREADS`, `RPC_S_OUT_OF_RESOURCES`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEnableIdleCleanup();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEpEltInqBegin`

**Kind:** `Function` | **Ordinal:** `1432` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtepeltinqbegin)

The RpcMgmtEpEltInqBegin function creates an inquiry context for viewing the elements in an endpoint map.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcBindingInqObject`, `rpcrt4!IsNullUuid@RPC_UUID`, `rpcrt4!RpcBindingToStringBindingW`, `rpcrt4!RpcStringBindingParseW`, `rpcrt4!RpcStringFreeW`, `rpcrt4!RpcMgmtInqComTimeout`, `rpcrt4!AllocWrapper`, `rpcrt4!BindToEpMapper`, `rpcrt4!FreeWrapper`
- **Callers (1 across corpus):** `ntdsapi!DRSGetPartialRpcBindingByInstance`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEpEltInqBegin(void* epBinding, std::uint32_t inquiryType, void* ifId, std::uint32_t versOption, void* objectUuid, void* inquiryContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `epBinding` | `void*` | `in` | `8/4B` | Binding handle to a host whose endpoint-map elements is to be viewed. Specify NULL to view elements from the local host. |
| 1 | `inquiryType` | `std::uint32_t` | `in` | `4/4B` | Integer value that indicates the type of inquiry to perform on the endpoint map. The following are valid inquiry types. |
| 2 | `ifId` | `void*` | `out` | `8/4B` | Interface identifier of the endpoint-map elements to be returned by RpcMgmtEpEltInqNext . This parameter is only used when InquiryType is either RPC_C_EP_MATCH_BY_IF or RPC_C_EP_MATCH_BY_BOTH. Otherwise, it is ignored. |
| 3 | `versOption` | `std::uint32_t` | `in` | `4/4B` | Specifies how RpcMgmtEpEltInqNext uses the IfId parameter. This parameter is only used when InquiryType is either RPC_C_EP_MATCH_BY_IF or RPC_C_EP_MATCH_BY_BOTH. Otherwise, it is ignored. The following are valid values for this parameter. |
| 4 | `objectUuid` | `void*` | `in` | `8/4B` | The object UUID that RpcMgmtEpEltInqNext looks for in endpoint-map elements. This parameter is used only when InquiryType is either RPC_C_EP_MATCH_BY_OBJ or RPC_C_EP_MATCH_BY_BOTH. |
| 5 | `inquiryContext` | `void*` | `in` | `8/4B` | Returns an inquiry context for use with RpcMgmtEpEltInqNext and RpcMgmtEpEltInqDone . See RPC_EP_INQ_HANDLE . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEpEltInqBegin(nullptr, 0U, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEpEltInqDone`

**Kind:** `Function` | **Ordinal:** `1433` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtepeltinqdone)

The RpcMgmtEpEltInqDone function deletes the inquiry context for viewing the elements in an endpoint map.

- **Direct Callees:** `rpcrt4!RpcBindingFree`, `rpcrt4!FreeWrapper`, `rpcrt4!NdrClientCall3`, `rpcrt4!RpcSsDestroyClientContext`
- **Callers (1 across corpus):** `ntdsapi!DRSGetPartialRpcBindingByInstance`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEpEltInqDone(void* inquiryContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inquiryContext` | `void*` | `in` | `8/4B` | Inquiry context to delete and returns the value NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_CANCELLED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEpEltInqDone(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEpEltInqNextA`

**Kind:** `Function` | **Ordinal:** `1434` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtepeltinqnexta)

The RpcMgmtEpEltInqNext function returns one element from an endpoint map.

- **Direct Callees:** `ntdll!memset`, `rpcrt4!NdrClientCall3`, `rpcrt4!TowerExplode`, `rpcrt4!A2WAttachHelper`, `rpcrt4!FreeWrapper`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!RpcStringBindingComposeW`, `rpcrt4!RpcBindingFromStringBindingW`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcBindingToStringBindingW`
- **Callers (1 across corpus):** `rpcrt4!RpcMgmtEpEltInqNextW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEpEltInqNextA(void* inquiryContext, void* ifId, void* binding, void* objectUuid, void* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inquiryContext` | `void*` | `inout` | `8/4B` | Specifies an inquiry context. The inquiry context is returned from RpcMgmtEpEltInqBegin . |
| 1 | `ifId` | `void*` | `in` | `8/4B` | Returns the interface identifier of the endpoint-map element. |
| 2 | `binding` | `void*` | `in, opt` | `8/4B` | Optional. Returns the binding handle from the endpoint-map element. |
| 3 | `objectUuid` | `void*` | `in, opt` | `8/4B` | Optional. Returns the object UUID from the endpoint-map element. |
| 4 | `annotation` | `void*` | `out, opt` | `8/4B` | Optional. Returns the annotation string for the endpoint-map element. When there is no annotation string in the endpoint-map element, the empty string ("") is returned. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_STRING_UUID`, `ERROR_SUCCESS`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_STRING_TOO_LONG`, `RPC_S_INVALID_NET_ADDR`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEpEltInqNextA(nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEpEltInqNextW`

**Kind:** `Function` | **Ordinal:** `1435` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtepeltinqnextw)

The RpcMgmtEpEltInqNext function returns one element from an endpoint map.

- **Direct Callees:** `rpcrt4!RpcMgmtEpEltInqNextA`, `rpcrt4!A2WAttachHelper`, `rpcrt4!FreeWrapper`
- **Callers (1 across corpus):** `ntdsapi!DRSGetPartialRpcBindingByInstance`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEpEltInqNextW(void* inquiryContext, void* ifId, void* binding, void* objectUuid, void* annotation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inquiryContext` | `void*` | `inout` | `8/4B` | Specifies an inquiry context. The inquiry context is returned from RpcMgmtEpEltInqBegin . |
| 1 | `ifId` | `void*` | `in` | `8/4B` | Returns the interface identifier of the endpoint-map element. |
| 2 | `binding` | `void*` | `in, opt` | `8/4B` | Optional. Returns the binding handle from the endpoint-map element. |
| 3 | `objectUuid` | `void*` | `in, opt` | `8/4B` | Optional. Returns the object UUID from the endpoint-map element. |
| 4 | `annotation` | `void*` | `out, opt` | `8/4B` | Optional. Returns the annotation string for the endpoint-map element. When there is no annotation string in the endpoint-map element, the empty string ("") is returned. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_STRING_UUID`, `ERROR_SUCCESS`, `RPC_S_INVALID_STRING_BINDING`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEpEltInqNextW(nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtEpUnregister`

**Kind:** `Function` | **Ordinal:** `1436` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtepunregister)

[This function is supported only on Windows NT and Windows Me/98/95; it returns EP_S_CANT_PERFORM_OP on other versions of Windows.] The RpcMgmtEpUnregister function removes server address information from an endpoint map.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtEpUnregister(void* epBinding, void* ifId, void* binding, void* objectUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `epBinding` | `void*` | `in` | `8/4B` | Host whose endpoint-map elements are to be unregistered. To remove elements from the same host as the calling application, the application specifies a value of NULL . |
| 1 | `ifId` | `void*` | `in` | `8/4B` | Interface identifier to remove from the endpoint map. |
| 2 | `binding` | `void*` | `in` | `8/4B` | Binding handle to remove. |
| 3 | `objectUuid` | `void*` | `in, opt` | `8/4B` | Optional object UUID to remove. The value NULL indicates there is no object UUID to remove. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANT_PERFORM_OP`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtEpUnregister(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqComTimeout`

**Kind:** `Function` | **Ordinal:** `1437` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqcomtimeout)

The RpcMgmtInqComTimeout function returns the binding-communications time-out value in a binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`
- **Callers (2 across corpus):** `combase!Query@CRpcOptions`, `rpcrt4!RpcMgmtEpEltInqBegin`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqComTimeout(void* binding, std::uint32_t* timeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Specifies a binding. |
| 1 | `timeout` | `std::uint32_t*` | `in` | `8/4B` | Returns a pointer to the time-out value from the Binding parameter. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`
```cpp
std::uint32_t timeoutVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqComTimeout(nullptr, &timeoutVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqDefaultProtectLevel`

**Kind:** `Function` | **Ordinal:** `1438` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqdefaultprotectlevel)

The RpcMgmtInqDefaultProtectLevel function returns the default authentication level for an authentication service.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcGetSecurityProviderInfo`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqDefaultProtectLevel(std::uint32_t authnSvc, std::uint32_t* authnLevel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `authnSvc` | `std::uint32_t` | `in` | `4/4B` | Authentication service for which to return the default authentication level. Valid values are the constant for any valid security provider. |
| 1 | `authnLevel` | `std::uint32_t*` | `in` | `8/4B` | Returns the default authentication level for the specified authentication service. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UNKNOWN_AUTH_SERVICE`, `ERROR_SUCCESS`
```cpp
std::uint32_t authnLevelVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqDefaultProtectLevel(0U, &authnLevelVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqIfIds`

**Kind:** `Function` | **Ordinal:** `1439` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqifids)

The RpcMgmtInqIfIds function returns a vector containing the identifiers of the interfaces offered by the server.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InquireInterfaceIds@RPC_SERVER`, `rpcrt4!NdrClientCall3`, `rpcrt4!RpcIfIdVectorFree`
- **Callers (1 across corpus):** `rpcrt4!rpc_mgmt_inq_if_ids`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqIfIds(void* binding, void** ifIdVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To receive interface identifiers about a remote application, specify a server binding handle for that application. To receive interface information about your own application, specify a value of NULL . |
| 1 | `ifIdVector` | `void**` | `in` | `8/4B` | Returns the address of an interface identifier vector. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_PROTOCOL_ERROR`, `RPC_S_INVALID_ARG`, `ERROR_SUCCESS`
```cpp
void* ifIdVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqIfIds(nullptr, &ifIdVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqServerPrincNameA`

**Kind:** `Function` | **Ordinal:** `1440` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqserverprincnamea)

The RpcMgmtInqServerPrincName function returns a server's principal name.

- **Direct Callees:** `rpcrt4!RpcMgmtInqServerPrincNameW`, `rpcrt4!W2AAttachHelper`, `rpcrt4!FreeWrapper`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Callers (1 across corpus):** `rpcrt4!rpc_mgmt_inq_princ_name`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqServerPrincNameA(void* binding, std::uint32_t authnSvc, void* serverPrincName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To receive the principal name for a server, specify a server binding handle for that server. To receive the principal name for your own (local) application, specify a value of NULL . |
| 1 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service for which a principal name is returned. Valid values are the constant for any valid security provider. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a principal name that is registered for the authentication service in AuthnSvc by the server referenced in Binding . If multiple names are registered, only one name is returned. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqServerPrincNameA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqServerPrincNameW`

**Kind:** `Function` | **Ordinal:** `1441` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqserverprincnamew)

The RpcMgmtInqServerPrincName function returns a server's principal name.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!AllocWrapper`, `rpcrt4!NdrClientCall3`, `rpcrt4!A2WAttachHelper`, `rpcrt4!FreeWrapper`, `rpcrt4!InquirePrincipalName@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (22 across corpus):** `certcli!crSetRPCSecurity`, `dot3api!STRING_BINDING_HANDLE_bind`, `dusmsvc!STRING_HANDLE_bind`, `frameserverclient!FSRpcBindToServerByEndpointName`, `frameservermonitorclient!sub_180023958`, `luiapi!STRING_BINDING_HANDLE_bind`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqServerPrincNameW(void* binding, std::uint32_t authnSvc, void* serverPrincName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To receive the principal name for a server, specify a server binding handle for that server. To receive the principal name for your own (local) application, specify a value of NULL . |
| 1 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service for which a principal name is returned. Valid values are the constant for any valid security provider. |
| 2 | `serverPrincName` | `void*` | `out` | `8/4B` | Returns a principal name that is registered for the authentication service in AuthnSvc by the server referenced in Binding . If multiple names are registered, only one name is returned. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqServerPrincNameW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtInqStats`

**Kind:** `Function` | **Ordinal:** `1442` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtinqstats)

The RpcMgmtInqStats function returns RPC run-time statistics.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!AllocWrapper`, `rpcrt4!NdrClientCall3`
- **Callers (1 across corpus):** `rpcrt4!rpc_mgmt_inq_stats`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtInqStats(void* binding, void** statistics)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To receive statistics about a remote application, specify a server binding handle for that application. To receive statistics about your own (local) application, specify a value of NULL . |
| 1 | `statistics` | `void**` | `in` | `8/4B` | Returns a pointer to a pointer to the statistics about the server specified by the Binding parameter. Each statistic is an unsigned long value. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
void* statisticsOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtInqStats(nullptr, &statisticsOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtIsServerListening`

**Kind:** `Function` | **Ordinal:** `1443` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtisserverlistening)

The RpcMgmtIsServerListening function tells whether a server is listening for remote procedure calls.

- **Direct Callees:** `rpcrt4!NdrClientCall3`, `rpcrt4!PerformRpcInitialization`
- **Callers (5 across corpus):** `appvintegration!sub_180018EA4`, `rpcepmap!InitializeService`, `rpcrt4!rpc_mgmt_is_server_listening`, `rpcss!KernelServiceMain`, `rpcss!ScmServiceMain`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtIsServerListening(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To determine whether a remote application is listening for remote procedure calls, specify a server binding handle for that application. To determine whether your own (local) application is listening for remote procedure calls, specify a value of NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values . The RpcMgmtIsServerListening function returns correct results only for interfaces that are not auto-listening.
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NOT_LISTENING`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtIsServerListening(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtSetAuthorizationFn`

**Kind:** `Function` | **Ordinal:** `1444` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtsetauthorizationfn)

The RpcMgmtSetAuthorizationFn function establishes an authorization function for processing remote calls to a server's management functions.

- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtSetAuthorizationFn(void* authorizationFn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `authorizationFn` | `void*` | `inout` | `8/4B` | Specifies an authorization function. The RPC server run-time library automatically calls this function whenever the server run-time receives a client request to execute one of the remote management functions. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtSetAuthorizationFn(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtSetCancelTimeout`

**Kind:** `Function` | **Ordinal:** `1445` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtsetcanceltimeout)

The RpcMgmtSetCancelTimeout function sets the lower bound on the time to wait before timing out after forwarding a cancel.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (8 across corpus):** `appvintegration!sub_18001A390`, `combase!CanDispatch@CClientCall`, `combase!SendReceive2@CSyncClientCall`, `msdtcprx!sub_1800021FC`, `netlogon!NlStartApiClientSession`, `tapisrv!EventNotificationThread`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtSetCancelTimeout(std::int32_t timeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `timeout` | `std::int32_t` | `in` | `4/4B` | Seconds to wait for a server to acknowledge a cancel command. To specify that a client waits an indefinite amount of time, supply the value RPC_C_CANCEL_INFINITE_TIMEOUT. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtSetCancelTimeout(0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtSetComTimeout`

**Kind:** `Function` | **Ordinal:** `1446` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtsetcomtimeout)

The RpcMgmtSetComTimeout function sets the binding-communications time-out value in a binding handle.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Callers (5 across corpus):** `clusapi!ConnectRemoteClusterEx`, `combase!Set@CRpcOptions`, `rpcrt4!BindToEpMapper`, `wkssvc!BindToRpc@CClusterConnection`, `wkssvc!BindToRpc@CWitnessServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtSetComTimeout(void* binding, std::uint32_t timeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | Server binding handle whose time-out value is set. |
| 1 | `timeout` | `std::uint32_t` | `in` | `4/4B` | Communications time-out value, from zero to 10. These values are not seconds; they represent a relative amount of time on a scale of zero to 10. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_INVALID_TIMEOUT`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtSetComTimeout(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtSetServerStackSize`

**Kind:** `Function` | **Ordinal:** `1447` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtsetserverstacksize)

The RpcMgmtSetServerStackSize function specifies the stack size for server threads created by the RPC run time.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`).
- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!RtlImageNtHeader`, `rpcrt4!SetStackSize@RPC_THREAD_POOL`
- **Callers (3 across corpus):** `rpcepmap!ServiceMain`, `rpcss!CommonServiceMain`, `sens!DoRpcSetup`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtSetServerStackSize(std::uint32_t threadStackSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `threadStackSize` | `std::uint32_t` | `in` | `4/4B` | Stack size allocated for each thread created by the RPC run time, in bytes. This value is applied to all threads created for the server, but not to threads already created. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_OUTOFMEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_IMAGE_FORMAT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtSetServerStackSize(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtStatsVectorFree`

**Kind:** `Function` | **Ordinal:** `1448` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtstatsvectorfree)

The RpcMgmtStatsVectorFree function frees a statistics vector.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!FreeWrapper`
- **Callers (1 across corpus):** `rpcrt4!rpc_mgmt_inq_stats`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtStatsVectorFree(void** statsVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `statsVector` | `void**` | `in` | `8/4B` | Pointer to a pointer to a statistics vector. On return, the pointer is set to NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
void* statsVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtStatsVectorFree(&statsVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtStopServerListening`

**Kind:** `Function` | **Ordinal:** `1449` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtstopserverlistening)

The RpcMgmtStopServerListening function tells a server to stop listening for remote procedure calls. This function will not affect auto-listen interfaces. See RpcServerRegisterIfEx for more details.

- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `kernelbase!SetEvent`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!NdrClientCall3`
- **Syscall Reach:** `NtSetEvent`
- **Callers (13 across corpus):** `aidd!AiddRpcServer_Stop`, `chakra!ServerShutdown`, `d3d10warp!Run@JITServiceDispatcher`, `d3d10warp!Run@JITServiceServer`, `edgehtml!ShutdownRpcServer@RpcServer`, `inventorysvc!1WinRtHost@Service@Inventory@Compat@Windows`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtStopServerListening(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | To direct a remote application to stop listening for remote procedure calls, specify a server binding handle for that application. To direct your own (local) application to stop listening for remote procedure calls, specify a value of NULL . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_NOT_LISTENING`, `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtStopServerListening(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcMgmtWaitServerListen`

**Kind:** `Function` | **Ordinal:** `1450` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcmgmtwaitserverlisten)

The RpcMgmtWaitServerListen function performs the wait operation usually associated with RpcServerListen .

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!WaitServerListen@RPC_SERVER`
- **Callers (5 across corpus):** `aidd!AiddRpcServer_Stop`, `d3d10warp!Run@JITServiceDispatcher`, `d3d10warp!Run@JITServiceServer`, `inventorysvc!InitializeRpc@WinRtHost@Service@Inventory@Compat`, `sfapm!sub_1800228E8`
- **Signature:** `std::int32_t CBNT_WINAPI RpcMgmtWaitServerListen()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ALREADY_LISTENING`, `RPC_S_NOT_LISTENING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcMgmtWaitServerListen();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNetworkInqProtseqsA`

**Kind:** `Function` | **Ordinal:** `1451` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnetworkinqprotseqsa)

The RpcNetworkInqProtseqs function returns all protocol sequences supported by both the RPC run-time library and the operating system. Client applications often use RpcNetworkIsProtseqValid . For a list of Microsoft RPC's supported protocol sequences, see String Binding .

- **Direct Callees:** `rpcrt4!RpcNetworkInqProtseqsW`, `rpcrt4!W2AAttachHelper`, `rpcrt4!FreeWrapper`, `rpcrt4!RpcProtseqVectorFreeW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcNetworkInqProtseqsA(void** protseqVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseqVector` | `void**` | `in` | `8/4B` | Returns a pointer to a pointer to a protocol sequence vector. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`, `ERROR_SUCCESS`
```cpp
void* protseqVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNetworkInqProtseqsA(&protseqVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNetworkInqProtseqsW`

**Kind:** `Function` | **Ordinal:** `1452` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnetworkinqprotseqsw)

The RpcNetworkInqProtseqs function returns all protocol sequences supported by both the RPC run-time library and the operating system. Client applications often use RpcNetworkIsProtseqValid . For a list of Microsoft RPC's supported protocol sequences, see String Binding .

- **Direct Callees:** `rpcrt4!RpcConfigInquireProtocolSequences`, `rpcrt4!PerformRpcInitialization`
- **Callers (1 across corpus):** `rpcrt4!RpcNetworkInqProtseqsA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcNetworkInqProtseqsW(void** protseqVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseqVector` | `void**` | `in` | `8/4B` | Returns a pointer to a pointer to a protocol sequence vector. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`
```cpp
void* protseqVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNetworkInqProtseqsW(&protseqVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNetworkIsProtseqValidA`

**Kind:** `Function` | **Ordinal:** `1453` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnetworkisprotseqvalida)

The RpcNetworkIsProtseqValid function tells whether the specified protocol sequence is supported by both the RPC run-time library and the operating system. Server applications often use RpcNetworkInqProtseqs .

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!RpcNetworkIsProtseqValidW`, `rpcrt4!1CStackUnicode`
- **Signature:** `std::int32_t CBNT_WINAPI RpcNetworkIsProtseqValidA(std::uint8_t* protseq)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to be checked. If the Protseq parameter is not a valid protocol sequence string, RpcNetworkIsProtseqValid returns RPC_S_INVALID_RPC_PROTSEQ. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNetworkIsProtseqValidA(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNetworkIsProtseqValidW`

**Kind:** `Function` | **Ordinal:** `1454` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnetworkisprotseqvalidw)

The RpcNetworkIsProtseqValid function tells whether the specified protocol sequence is supported by both the RPC run-time library and the operating system. Server applications often use RpcNetworkInqProtseqs .

- **Direct Callees:** `rpcrt4!IsRpcProtocolSequenceSupported`, `rpcrt4!PerformRpcInitialization`
- **Callers (3 across corpus):** `certcli!crOpenRPCConnection`, `dpapisrv!BackupKey`, `rpcrt4!RpcNetworkIsProtseqValidA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcNetworkIsProtseqValidW(std::uint16_t* protseq)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to be checked. If the Protseq parameter is not a valid protocol sequence string, RpcNetworkIsProtseqValid returns RPC_S_INVALID_RPC_PROTSEQ. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNetworkIsProtseqValidW(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNsBindingInqEntryNameA`

**Kind:** `Function` | **Ordinal:** `1455` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnsbindinginqentrynamea)

The RpcNsBindingInqEntryName function returns the entry name from which the binding handle came. Note This function is not supported on Windows Vista and later operating systems.

- **Direct Callees:** `rpcrt4!I_RpcNsBindingSetEntryNameW`, `rpcrt4!Convert@CNlDelUnicodeAnsi`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Signature:** `std::int32_t CBNT_WINAPI RpcNsBindingInqEntryNameA(void* binding, std::uint32_t entryNameSyntax, void* entryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Binding handle whose name-service database entry name is returned. |
| 1 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Syntax used in EntryName . To use the syntax specified in the registry value entry HKEY_LOCAL_MACHINE\Software\Microsoft\Rpc\NameService\DefaultSyntax , provide a value of RPC_C_NS_SYNTAX_DEFAULT. |
| 2 | `entryName` | `void*` | `in` | `8/4B` | Returns the address of a pointer to the name of the name-service database entry in which Binding was found. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_ENTRY_NAME`, `RPC_S_INVALID_NAME_SYNTAX`, `RPC_S_UNSUPPORTED_NAME_SYNTAX`, `RPC_S_INCOMPLETE_NAME`, `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNsBindingInqEntryNameA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcNsBindingInqEntryNameW`

**Kind:** `Function` | **Ordinal:** `1456` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcnsbindinginqentrynamew)

The RpcNsBindingInqEntryName function returns the entry name from which the binding handle came. Note This function is not supported on Windows Vista and later operating systems.

- **Signature:** `std::int32_t CBNT_WINAPI RpcNsBindingInqEntryNameW(void* binding, std::uint32_t entryNameSyntax, void* entryName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | Binding handle whose name-service database entry name is returned. |
| 1 | `entryNameSyntax` | `std::uint32_t` | `in` | `4/4B` | Syntax used in EntryName . To use the syntax specified in the registry value entry HKEY_LOCAL_MACHINE\Software\Microsoft\Rpc\NameService\DefaultSyntax , provide a value of RPC_C_NS_SYNTAX_DEFAULT. |
| 2 | `entryName` | `void*` | `in` | `8/4B` | Returns the address of a pointer to the name of the name-service database entry in which Binding was found. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_ENTRY_NAME`, `RPC_S_INVALID_NAME_SYNTAX`, `RPC_S_UNSUPPORTED_NAME_SYNTAX`, `RPC_S_INCOMPLETE_NAME`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcNsBindingInqEntryNameW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcObjectInqType`

**Kind:** `Function` | **Ordinal:** `1457` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcobjectinqtype)

The RpcObjectInqType function returns the type of an object.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ObjectInqType`
- **Signature:** `std::int32_t CBNT_WINAPI RpcObjectInqType(void* objUuid, void* typeUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objUuid` | `void*` | `out` | `8/4B` | Pointer to the object UUID whose associated type UUID is returned. |
| 1 | `typeUuid` | `void*` | `out` | `8/4B` | Returns a pointer to the type UUID of the ObjUuid parameter. Specify a parameter value of NULL to prevent the return of a type UUID. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OBJECT_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcObjectInqType(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcObjectSetInqFn`

**Kind:** `Function` | **Ordinal:** `1458` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcobjectsetinqfn)

The RpcObjectSetInqFn function registers an object-inquiry function. A null value turns off a previously registered object-inquiry function.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`
- **Signature:** `std::int32_t CBNT_WINAPI RpcObjectSetInqFn(void* inquiryFn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inquiryFn` | `void*` | `in` | `8/4B` | Object-type inquiry function. See RPC_OBJECT_INQ_FN . When an application calls RpcObjectInqType and the RPC run-time library finds that the specified object is not registered, the run-time library automatically calls RpcObjectSetInqFn to determine the... |

- **Returns:** This function returns the following value. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcObjectSetInqFn(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcObjectSetType`

**Kind:** `Function` | **Ordinal:** `1459` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcobjectsettype)

The RpcObjectSetType function assigns the type of an object.

- **Direct Callees:** `rpcrt4!ObjectSetType`, `rpcrt4!PerformRpcInitialization`
- **Callers (7 across corpus):** `brokerlib!0RpcServerRegistration@Broker`, `smsroutersvc!sub_18000EF6C`, `sysntfy!DerefServerContext`, `sysntfy!SysNotifyStartServer`, `sysntfy!SysNotifyStopServer`, `systemeventsbrokerserver!0RpcServerRegistration@Broker`
- **Signature:** `std::int32_t CBNT_WINAPI RpcObjectSetType(void* objUuid, void* typeUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objUuid` | `void*` | `in` | `8/4B` | Pointer to an object UUID to associate with the type UUID in the TypeUuid parameter. |
| 1 | `typeUuid` | `void*` | `in` | `8/4B` | Pointer to the type UUID of the ObjUuid parameter. Specify a parameter value of NULL or a nil UUID to reset the object type to the default association of object UUID/nil-type UUID. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_OBJECT`, `RPC_S_ALREADY_REGISTERED`, `RPC_S_OUT_OF_MEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcObjectSetType(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcProtseqVectorFreeA`

**Kind:** `Function` | **Ordinal:** `1460` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcprotseqvectorfreea)

The RpcProtseqVectorFree function frees the protocol sequences contained in the vector and the vector itself.

- **Direct Callees:** `rpcrt4!RpcProtseqVectorFreeW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcProtseqVectorFreeA(void** protseqVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseqVector` | `void**` | `in` | `8/4B` | Pointer to a pointer to a vector of protocol sequences. On return, the pointer is set to NULL. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
void* protseqVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcProtseqVectorFreeA(&protseqVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcProtseqVectorFreeW`

**Kind:** `Function` | **Ordinal:** `1461` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcprotseqvectorfreew)

The RpcProtseqVectorFree function frees the protocol sequences contained in the vector and the vector itself.

- **Direct Callees:** `rpcrt4!FreeWrapper`, `rpcrt4!PerformRpcInitialization`
- **Callers (5 across corpus):** `rpcrt4!IsRpcProtocolSequenceSupported`, `rpcrt4!RpcConfigInquireProtocolSequences`, `rpcrt4!RpcNetworkInqProtseqsA`, `rpcrt4!RpcProtseqVectorFreeA`, `rpcrt4!RpcServerUseAllProtseqsEx`
- **Signature:** `std::int32_t CBNT_WINAPI RpcProtseqVectorFreeW(void** protseqVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseqVector` | `void**` | `in` | `8/4B` | Pointer to a pointer to a vector of protocol sequences. On return, the pointer is set to NULL. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
void* protseqVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcProtseqVectorFreeW(&protseqVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcRaiseException`

**Kind:** `Function` | **Ordinal:** `1462` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcraiseexception)

Use the RpcRaiseException function to raise an exception. The function does not return to the caller.

- **Direct Callees:** `rpcrt4!NukeStaleEEInfoIfNecessary`, `rpcrt4!RpcpRaiseException`
- **Callers (1,050 across corpus):** `actxprxy!_GetMarshalBufferSize`, `actxprxy!_ILUnmarshal`, `appmgmts!AllowLocalOnlyServerSecurityCallback@CRpcServerU`, `appxdeploymentserver!sub_18000F480`, `appxdeploymentserver!sub_180010E50`, `appxdeploymentserver!sub_180010F10`
- **Signature:** `void CBNT_WINAPI RpcRaiseException(std::int32_t exception)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `exception` | `std::int32_t` | `in` | `4/4B` | Exception code for the exception. |

- **Returns:** This function does not return a value. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcRaiseException(0); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcRevertContainerImpersonation`

**Kind:** `Function` | **Ordinal:** `1463` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcrevertcontainerimpersonation)

[RpcRevertContainerImpersonation is not supported and may be altered or unavailable in the future.] RpcRevertContainerImpersonation may be altered or unavailable.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcpGetThreadContext`
- **Signature:** `std::int32_t CBNT_WINAPI RpcRevertContainerImpersonation()`

- **Returns:** Reserved.
- **Possible Error / Status Codes:** `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcRevertContainerImpersonation();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcRevertToSelf`

**Kind:** `Function` | **Ordinal:** `1464` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcreverttoself)

After calling RpcImpersonateClient and completing any tasks that require client impersonation, the server calls RpcRevertToSelf to end impersonation and to reestablish its own security identity.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (1,061 across corpus):** `activationmanager!GetRPCClientUserContextToken@Shared@DevPlat`, `adhsvc!sub_180002840`, `adhsvc!sub_180003370`, `appidsvc!sub_180004FD4`, `appidsvc!sub_18000C010`, `appinfo!sub_18000ADF0`
- **Signature:** `std::int32_t CBNT_WINAPI RpcRevertToSelf()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcRevertToSelf();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcRevertToSelfEx`

**Kind:** `Function` | **Ordinal:** `1465` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcreverttoselfex)

The RpcRevertToSelfEx function allows a server to impersonate a client and then revert in a multithreaded operation where the call to impersonate a client can come from a thread other than the thread originally dispatched from the RPC.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!PerformRpcInitialization`
- **Callers (130 across corpus):** `appinfo!sub_180040260`, `appventsubsystemcontroller!OpenRPCClientToken@CAccessToken@ATL`, `clipsvc!sub_18001B43C`, `clipsvc!sub_18001B6B4`, `clipsvc!sub_1800266E8`, `clipsvc!sub_18002BD10`
- **Signature:** `std::int32_t CBNT_WINAPI RpcRevertToSelfEx(void* bindingHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `in` | `8/4B` | Binding handle on the server that represents a binding to the client that the server impersonated. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`, `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcRevertToSelfEx(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerCompleteSecurityCallback`

**Kind:** `Function` | **Ordinal:** `1466` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcservercompletesecuritycallback)

The RpcServerCompleteSecurityCallback function completes an asynchronous security callback. This function can cause the call either to be dispatched or fail.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InvalidHandle@GENERIC_OBJECT`, `rpcrt4!CompleteAsyncSecurityCallback@SCALL`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerCompleteSecurityCallback(void* bindingHandle, std::int32_t status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `in` | `8/4B` | The Server Call that this function dispatches or fails. |
| 1 | `status` | `std::int32_t` | `in` | `4/4B` | Specifies an RPC status. If this value is not RPC_S_OK , the Server Call is failed with a value of RPC_S_ACCESS_DENIED . Note For a list of valid error codes, see RPC Return Values . |

- **Returns:** This function returns RPC_STATUS.
- **Possible Error / Status Codes:** `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerCompleteSecurityCallback(nullptr, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqBindingHandle`

**Kind:** `Function` | **Ordinal:** `1467` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinqbindinghandle)

The RpcServerInqBindingHandle function obtains the binding handle for RPC calls serviced by the thread in which RpcServerInqBindingHandle is called.

- **Direct Callees:** `rpcrt4!ThreadSelf`
- **Callers (26 across corpus):** `browserbroker!MOTWCreateFileW@LocalFileBroker`, `combase!IsContainerCall`, `das!DasCreateAssociationSetMemberContext`, `edgehtml!VerifyCaller@RpcServer`, `frameserver!FSIsAdminOrLocalSystem`, `frameserver!SaveDeviceConfiguration@FSService`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqBindingHandle(void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `out` | `8/4B` | RPC_BINDING_HANDLE structure that, upon success, receives the binding handle for the call serviced by the thread on which RpcServerInqBindingHandle is also called. If the call fails, this parameter is undefined. |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. This function cannot fail unless it is called on a thread that is not currently servicing an RPC call. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqBindingHandle(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqBindings`

**Kind:** `Function` | **Ordinal:** `1468` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinqbindings)

The RpcServerInqBindings function returns the binding handles over which remote procedure calls can be received.

- **Direct Callees:** `rpcrt4!InquireBindings@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (183 across corpus):** `acpbackgroundmanagerpolicy!MVOIPpRegisterInterface`, `adhsvc!sub_180004890`, `aphostservice!CreateInterface@CommsSecureRpcServer`, `aphostservice!DeleteAllInterfaces@CommsSecureRpcServer`, `appidsvc!sub_18000BDBC`, `appinfo!AiDisableDesktopRpcInterface`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqBindings(void** bindingVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingVector` | `void**` | `in` | `8/4B` | Returns a pointer to a pointer to a vector of server binding handles. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`
```cpp
void* bindingVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqBindings(&bindingVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqBindingsEx`

**Kind:** `Function` | **Ordinal:** `1469` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Rpc Server Inq Bindings Ex`; delegates to `rpcrt4!PerformRpcInitialization`, `rpcrt4!InquireBindings@RPC_SERVER`; invoked by `edgehtml!StartServer@RpcServer`, `psmserviceexthost!RmpLaunchRpcServer`, `psmsrv!PsmpStartServer`.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InquireBindings@RPC_SERVER`
- **Callers (4 across corpus):** `edgehtml!StartServer@RpcServer`, `psmserviceexthost!RmpLaunchRpcServer`, `psmsrv!PsmpStartServer`, `winhttp!RpcServerStartEx`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqBindingsEx(void* securityDescriptor, void** bindingVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to a `SECURITY_DESCRIPTOR` controlling object access permissions. |
| 1 | `bindingVector` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned binding vector. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* bindingVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqBindingsEx(nullptr, &bindingVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqCallAttributesA`

**Kind:** `Function` | **Ordinal:** `1470` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcserverinqcallattributesa)

The RpcServerInqCallAttributes function is an RPC server call that obtains client security context attributes.

- **Direct Callees:** `rpcrt4!RpcServerInqCallAttributesW`, `rpcrt4!AllocWrapper`, `rpcrt4!FreeWrapper`, `rpcrt4!1CNlDelUnicodeAnsi`, `ntdll!RtlUnicodeToMultiByteN`
- **Callers (8 across corpus):** `d3d10warp!WARPJITOOPServerConnect`, `d3d10warp!WARPJITOOPServerGetConnectionUUID2`, `d3d10warp!WARPJITOOPServerPassMessage`, `dnsrslvr!GetRpcClientPid`, `eeprov!PtRpcSetProcessTag`, `eeprov!PtpRpcServerSecurityCallback`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqCallAttributesA(void* clientBinding, void* rpcCallAttributes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in, opt` | `8/4B` | Optional. For explicit binding within a server routine, ClientBinding is the binding handle with which the manager routine was called. See Remarks. |
| 1 | `rpcCallAttributes` | `void*` | `inout` | `8/4B` | RPC_CALL_ATTRIBUTES_V2 structure that receives call attributes. |

- **Returns:** Returns RPC_S_OK upon success, and RpcCallAttributes is filled. If ERROR_MORE_DATA is returned, one or more fields in RpcCallAttributes was of insufficient length and could not be filled.
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_MORE_DATA`, `RPC_S_CANNOT_SUPPORT`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqCallAttributesA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqCallAttributesW`

**Kind:** `Function` | **Ordinal:** `1471` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcserverinqcallattributesw)

The RpcServerInqCallAttributes function is an RPC server call that obtains client security context attributes.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `ntdll!memmove`, `rpcrt4!PerformRpcInitialization`, `ntdll!memset`
- **Callers (230 across corpus):** `activationmanager!GetRPCClientProcessId@Shared@DevPlat`, `activationmanager!GetViewActivationResult@CApplicationActivationBr`, `appidsvc!sub_18000BF20`, `appxdeploymentclient!CheckComObjectCallerHasCapabilitiesImpl`, `appxdeploymentserver!sub_1800DF628`, `appxdeploymentserver!sub_180170568`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqCallAttributesW(void* clientBinding, void* rpcCallAttributes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientBinding` | `void*` | `in, opt` | `8/4B` | Optional. For explicit binding within a server routine, ClientBinding is the binding handle with which the manager routine was called. See Remarks. |
| 1 | `rpcCallAttributes` | `void*` | `inout` | `8/4B` | RPC_CALL_ATTRIBUTES_V2 structure that receives call attributes. |

- **Returns:** Returns RPC_S_OK upon success, and RpcCallAttributes is filled. If ERROR_MORE_DATA is returned, one or more fields in RpcCallAttributes was of insufficient length and could not be filled.
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_MORE_DATA`, `RPC_S_CANNOT_SUPPORT`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqCallAttributesW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqDefaultPrincNameA`

**Kind:** `Function` | **Ordinal:** `1472` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinqdefaultprincnamea)

The RpcServerInqDefaultPrincName function obtains the default principal name for a given authentication service.

- **Direct Callees:** `rpcrt4!RpcServerInqDefaultPrincNameW`, `rpcrt4!Convert@CNlDelUnicodeAnsi`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqDefaultPrincNameA(std::uint32_t authnSvc, void* princName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service to use when the server receives a request for a remote procedure call. |
| 1 | `princName` | `void*` | `in` | `8/4B` | Upon success, contains the default principal name for the given authentication service as specified by the AuthnSvc parameter. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqDefaultPrincNameA(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqDefaultPrincNameW`

**Kind:** `Function` | **Ordinal:** `1473` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinqdefaultprincnamew)

The RpcServerInqDefaultPrincName function obtains the default principal name for a given authentication service.

- **Direct Callees:** `rpcrt4!FindServerCredentials`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!InquireDefaultPrincName@SECURITY_CREDENTIALS`, `rpcrt4!DuplicateString`, `rpcrt4!DereferenceCredentials@SECURITY_CREDENTIALS`
- **Callers (38 across corpus):** `adhsvc!sub_180006620`, `aphostservice!Initialize@CommsSecureRpcServer`, `authz!AuthzrInitializeRemoteAccessCheck`, `bthserv!BthServStartRPC`, `dot3svc!LanSvcStartRPCServer`, `dpapisrv!InitializeBackupKeyServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqDefaultPrincNameW(std::uint32_t authnSvc, void* princName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service to use when the server receives a request for a remote procedure call. |
| 1 | `princName` | `void*` | `in` | `8/4B` | Upon success, contains the default principal name for the given authentication service as specified by the AuthnSvc parameter. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqDefaultPrincNameW(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInqIf`

**Kind:** `Function` | **Ordinal:** `1474` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinqif)

The RpcServerInqIf function returns the manager entry-point vector (EPV) registered for an interface.

- **Synchronization / Locks:** `RtlEnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `ntdll!RtlEnterCriticalSection`, `rpcrt4!FindInterface@RPC_SERVER`, `ntdll!RtlLeaveCriticalSection`, `rpcrt4!InquireManagerEpv@RPC_INTERFACE`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInqIf(void* ifSpec, void* mgrTypeUuid, void** mgrEpv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `out` | `8/4B` | Interface whose manager EPV is returned. |
| 1 | `mgrTypeUuid` | `void*` | `out` | `8/4B` | Pointer to the manager type UUID whose manager EPV is returned. Specifying a parameter value of NULL (or a nil UUID) signifies to return the manager EPV registered with IfSpec and the nil manager type UUID. |
| 2 | `mgrEpv` | `void**` | `in` | `8/4B` | Returns a pointer to the manager EPV for the requested interface. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UNKNOWN_IF`, `RPC_S_UNKNOWN_MGR_TYPE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
void* mgrEpvOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInqIf(nullptr, nullptr, &mgrEpvOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupActivate`

**Kind:** `Function` | **Ordinal:** `1475` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupactivate)

The RpcServerInterfaceGroupActivate function tells the RPC server runtime to register the interface group’s interfaces and endpoints and begin listening for calls.

- **Direct Callees:** `rpcrt4!ActivateInterfaceGroup@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (23 across corpus):** `appmgmts!StartRPCServer@CGPRPCServerBase`, `clipsvc!sub_1800655D0`, `das!InitializeRpcServices`, `dcsvc!sub_18000F728`, `devquerybroker!InitializeRpc`, `dmpushroutercore!RegisterRPCInterface`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupActivate(void* ifGroup)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifGroup` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP from RpcServerInterfaceGroupCreate that defines the interface group to activate. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupActivate(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupClose`

**Kind:** `Function` | **Ordinal:** `1476` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupclose)

The RpcServerInterfaceGroupClose function is used to free an interface group.

- **Direct Callees:** `rpcrt4!CloseInterfaceGroup@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (32 across corpus):** `aphostservice!1CommsSecureRpcServer`, `appmgmts!ServiceHandler`, `clipsvc!sub_180066A80`, `das!std::_Func_impl_no_alloc<<lambda_23ab2ca480eefc2`, `dcsvc!sub_1800119D0`, `devquerybroker!DqbServiceStop`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupClose(void* ifGroup)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifGroup` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP from RpcServerInterfaceGroupCreate that defines the interface group to close. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupClose(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupCreateA`

**Kind:** `Function` | **Ordinal:** `1477` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupcreatea)

The RpcServerInterfaceGroupCreate function creates an RPC server interface group for the server application. This interface group fully specifies the interfaces, endpoints, and idle properties of an RPC server application. Once created, an interface group can be activated and deactivated as the application requires.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!AllocWrapper`, `rpcrt4!_H@YAXPEAX_K1P6APEAX0@Z@Z`, `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!CreateInterfaceGroup@RPC_SERVER`, `rpcrt4!FreeWrapper`, `rpcrt4!_ECHeapUnicode`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupCreateA(void* interfaces, std::uint32_t numIfs, void* endpoints, std::uint32_t numEndpoints, std::uint32_t idlePeriod, void* idleCallbackFn, void* idleCallbackContext, void** ifGroup)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaces` | `void*` | `in` | `8/4B` | A pointer to an array of RPC_INTERFACE_TEMPLATE structures that define the interfaces exposed by the interface group. |
| 1 | `numIfs` | `std::uint32_t` | `in` | `4/4B` | The number of elements in Interfaces . |
| 2 | `endpoints` | `void*` | `in` | `8/4B` | A pointer to an array of RPC_ENDPOINT_TEMPLATE structures that define the endpoints used by the interface group. |
| 3 | `numEndpoints` | `std::uint32_t` | `in` | `4/4B` | The number of elements in Endpoints . |
| 4 | `idlePeriod` | `std::uint32_t` | `in` | `4/4B` | The length of time in seconds after the interface group becomes idle that the RPC runtime should wait before invoking the idle callback. |
| 5 | `idleCallbackFn` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN callback that the RPC runtime will invoke once the interface group is idle for the length of time given in IdlePeriod . Can be NULL only if IdlePeriod is INFINITE . |
| 6 | `idleCallbackContext` | `void*` | `in` | `8/4B` | A user-defined pointer to be passed to the idle callback in IdleCallbackFn . |
| 7 | `ifGroup` | `void**` | `out` | `8/4B` | If successful, a pointer to an RPC_INTERFACE_GROUP buffer that receives the handle to the newly created interface group. If this function fails, IfGroup is undefined. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_OUTOFMEMORY`
```cpp
void* ifGroupOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupCreateA(nullptr, 0U, nullptr, 0U, 0U, nullptr, nullptr, &ifGroupOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupCreateW`

**Kind:** `Function` | **Ordinal:** `1478` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupcreatew)

The RpcServerInterfaceGroupCreate function creates an RPC server interface group for the server application. This interface group fully specifies the interfaces, endpoints, and idle properties of an RPC server application. Once created, an interface group can be activated and deactivated as the application requires.

- **Direct Callees:** `rpcrt4!CreateInterfaceGroup@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (23 across corpus):** `appmgmts!StartRPCServer@CGPRPCServerBase`, `clipsvc!sub_1800655D0`, `das!InitializeRpcServices`, `dcsvc!sub_18000F728`, `devquerybroker!InitializeRpc`, `dmpushroutercore!RegisterRPCInterface`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupCreateW(void* interfaces, std::uint32_t numIfs, void* endpoints, std::uint32_t numEndpoints, std::uint32_t idlePeriod, void* idleCallbackFn, void* idleCallbackContext, void** ifGroup)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `interfaces` | `void*` | `in` | `8/4B` | A pointer to an array of RPC_INTERFACE_TEMPLATE structures that define the interfaces exposed by the interface group. |
| 1 | `numIfs` | `std::uint32_t` | `in` | `4/4B` | The number of elements in Interfaces . |
| 2 | `endpoints` | `void*` | `in` | `8/4B` | A pointer to an array of RPC_ENDPOINT_TEMPLATE structures that define the endpoints used by the interface group. |
| 3 | `numEndpoints` | `std::uint32_t` | `in` | `4/4B` | The number of elements in Endpoints . |
| 4 | `idlePeriod` | `std::uint32_t` | `in` | `4/4B` | The length of time in seconds after the interface group becomes idle that the RPC runtime should wait before invoking the idle callback. |
| 5 | `idleCallbackFn` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP_IDLE_CALLBACK_FN callback that the RPC runtime will invoke once the interface group is idle for the length of time given in IdlePeriod . Can be NULL only if IdlePeriod is INFINITE . |
| 6 | `idleCallbackContext` | `void*` | `in` | `8/4B` | A user-defined pointer to be passed to the idle callback in IdleCallbackFn . |
| 7 | `ifGroup` | `void**` | `out` | `8/4B` | If successful, a pointer to an RPC_INTERFACE_GROUP buffer that receives the handle to the newly created interface group. If this function fails, IfGroup is undefined. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`
```cpp
void* ifGroupOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupCreateW(nullptr, 0U, nullptr, 0U, 0U, nullptr, nullptr, &ifGroupOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupDeactivate`

**Kind:** `Function` | **Ordinal:** `1479` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupdeactivate)

The RpcServerInterfaceGroupDeactivate function tells the RPC runtime to attempt to close the given interface group, optionally aborting the operation if there is outstanding client activity.

- **Direct Callees:** `rpcrt4!DeactivateInterfaceGroup@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (21 across corpus):** `das!DasStopTimerCallback`, `dcsvc!sub_1800119D0`, `devquerybroker!DqbIdleStopTimerCallback`, `dmpushroutercore!UnregisterRPCInterface`, `dssvc!`anonymous namespace'::DSSvcRpcInterfaceGroupIdl`, `fhsvc!ShutdownService@CFhService`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupDeactivate(void* ifGroup, std::uint32_t forceDeactivation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifGroup` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP from RpcServerInterfaceGroupCreate that defines the interface group to deactivate |
| 1 | `forceDeactivation` | `std::uint32_t` | `in` | `4/4B` | If TRUE , the RPC runtime should ignore client activity and unconditionally deactivate the interface group. If FALSE , the operation should be aborted if new activity takes place. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_SERVER_TOO_BUSY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupDeactivate(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerInterfaceGroupInqBindings`

**Kind:** `Function` | **Ordinal:** `1480` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverinterfacegroupinqbindings)

The RpcServerInterfaceGroupInqBindings function returns the binding handles over which remote procedure calls can be received for the given interface group.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!InquireBindings@RPC_SERVER`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerInterfaceGroupInqBindings(void* ifGroup, void** bindingVector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifGroup` | `void*` | `in` | `8/4B` | A RPC_INTERFACE_GROUP from RpcServerInterfaceGroupCreate that defines the interface group for which the bindings should be queried. |
| 1 | `bindingVector` | `void**` | `out` | `8/4B` | Returns a pointer to a pointer to a vector of server binding handles. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_BINDINGS`
```cpp
void* bindingVectorOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerInterfaceGroupInqBindings(nullptr, &bindingVectorOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerListen`

**Kind:** `Function` | **Ordinal:** `1481` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverlisten)

The RpcServerListen function signals the RPC run-time library to listen for remote procedure calls. This function will not affect auto-listen interfaces; use RpcServerRegisterIfEx if you need that functionality.

- **Direct Callees:** `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!ServerListen@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (45 across corpus):** `aidd!AiddRpcServer_Start`, `appventsubsystemcontroller!Start@SwRpcServer`, `appventsubsystems64!Start@SwRpcServer`, `bdesvc!BdeSvcRpcListen`, `certprop!RootRpcInitialize`, `chakra!JsInitializeJITServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerListen(std::uint32_t minimumCallThreads, std::uint32_t maxCalls, std::uint32_t dontWait)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `minimumCallThreads` | `std::uint32_t` | `in` | `4/4B` | Hint to the RPC run time that specifies the minimum number of call threads that should be created and maintained in the given server. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Recommended maximum number of concurrent remote procedure calls the server can execute. |
| 2 | `dontWait` | `std::uint32_t` | `in` | `4/4B` | Flag controlling the return from RpcServerListen . A value of nonzero indicates that RpcServerListen should return immediately after completing function processing. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ALREADY_LISTENING`, `RPC_S_NO_PROTSEQS_REGISTERED`, `RPC_S_MAX_CALLS_TOO_SMALL`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerListen(0U, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterAuthInfoA`

**Kind:** `Function` | **Ordinal:** `1482` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterauthinfoa)

The RpcServerRegisterAuthInfo function registers authentication information with the RPC run-time library.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!1CHeapUnicode`, `rpcrt4!RpcServerRegisterAuthInfoW`, `ntdll!RtlFreeAnsiString`
- **Callers (3 across corpus):** `ssdpsrv!RpcServerStart`, `sstpsvc!InitializeSstpSvcRpcServer`, `vpnike!InitializeVpnIkeRpcServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterAuthInfoA(std::uint8_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* arg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverPrincName` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the principal name to use for the server when authenticating remote procedure calls using the service specified by the AuthnSvc parameter. |
| 1 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service to use when the server receives a request for a remote procedure call. |
| 2 | `getKeyFn` | `void*` | `in` | `8/4B` | Address of a server-application-provided routine that returns encryption keys. See RPC_AUTH_KEY_RETRIEVAL_FN . |
| 3 | `arg` | `void*` | `in` | `8/4B` | Pointer to a parameter to pass to the GetKeyFn routine, if specified. This parameter can also be used to pass a pointer to an SCHANNEL_CRED structure to specify explicit credentials if the authentication service is set to SCHANNEL. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UNKNOWN_AUTHN_SERVICE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterAuthInfoA(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterAuthInfoW`

**Kind:** `Function` | **Ordinal:** `1483` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterauthinfow)

The RpcServerRegisterAuthInfo function registers authentication information with the RPC run-time library.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RegisterAuthInformation@RPC_SERVER`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`
- **Callers (66 across corpus):** `adhsvc!sub_180006620`, `aphostservice!Initialize@CommsSecureRpcServer`, `appventsubsystemcontroller!RegisterAuthInfo@SwRpcServer`, `appventsubsystems64!RegisterAuthInfo@SwRpcServer`, `authz!AuthzrInitializeRemoteAccessCheck`, `bdesvc!BdeSvcRpcRegisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterAuthInfoW(std::uint16_t* serverPrincName, std::uint32_t authnSvc, void* getKeyFn, void* arg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverPrincName` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the principal name to use for the server when authenticating remote procedure calls using the service specified by the AuthnSvc parameter. |
| 1 | `authnSvc` | `std::uint32_t` | `out` | `4/4B` | Authentication service to use when the server receives a request for a remote procedure call. |
| 2 | `getKeyFn` | `void*` | `in` | `8/4B` | Address of a server-application-provided routine that returns encryption keys. See RPC_AUTH_KEY_RETRIEVAL_FN . |
| 3 | `arg` | `void*` | `in` | `8/4B` | Pointer to a parameter to pass to the GetKeyFn routine, if specified. This parameter can also be used to pass a pointer to an SCHANNEL_CRED structure to specify explicit credentials if the authentication service is set to SCHANNEL. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UNKNOWN_AUTHN_SERVICE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterAuthInfoW(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterIf`

**Kind:** `Function` | **Ordinal:** `1484` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterif)

The RpcServerRegisterIf function registers an interface with the RPC run-time library.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RegisterInterface@RPC_SERVER`
- **Callers (2 across corpus):** `inventorysvc!InitializeRpc@WinRtHost@Service@Inventory@Compat`, `ttdrecord!BeginAcceptingConfigurationCallsViaRpc`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterIf(void* ifSpec, void* mgrTypeUuid, void* mgrEpv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | MIDL-generated structure indicating the interface to register. |
| 1 | `mgrTypeUuid` | `void*` | `in` | `8/4B` | Pointer to a type UUID to associate with the MgrEpv parameter. Specifying a null parameter value (or a nil UUID) registers IfSpec with a nil-type UUID. |
| 2 | `mgrEpv` | `void*` | `in` | `8/4B` | Manager routines' entry-point vector (EPV). To use the MIDL-generated default EPV, specify a null value. For more information, please see RPC_MGR_EPV . |

- **Returns:** Returns RPC_S_OK upon success. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterIf(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterIf2`

**Kind:** `Function` | **Ordinal:** `1485` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterif2)

The RpcServerRegisterIf2 function registers an interface with the RPC run-time library.

- **Direct Callees:** `rpcrt4!RegisterInterface@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (14 across corpus):** `aidd!AiddRpcServer_Start`, `appventsubsystemcontroller!register_interface@registered_interfaces@SwRpcSe`, `appventsubsystems64!register_interface@registered_interfaces@SwRpcSe`, `ias!sub_18000382C`, `isosessioncoreserver!ServiceMain`, `lsasrv!LsapRPCInit`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterIf2(void* ifSpec, void* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallbackFn)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | MIDL-generated structure indicating the interface to register. |
| 1 | `mgrTypeUuid` | `void*` | `in` | `8/4B` | Pointer to a type UUID to associate with the MgrEpv parameter. Specifying a null parameter value (or a nil UUID ) registers IfSpec with a nil-type UUID . |
| 2 | `mgrEpv` | `void*` | `in` | `8/4B` | Manager routines' entry-point vector (EPV). To use the MIDL-generated default EPV, specify a null value. For more information, please see RPC_MGR_EPV . |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags. For a list of flag values, see Interface Registration Flags . |
| 4 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Maximum number of concurrent remote procedure call requests the server can accept on an auto-listen interface. |
| 5 | `maxRpcSize` | `std::uint32_t` | `in` | `4/4B` | Maximum size of incoming data blocks, in bytes. This parameter may be used to help prevent malicious denial-of-service attacks. |
| 6 | `ifCallbackFn` | `void*` | `in` | `8/4B` | Security-callback function, or NULL for no callback. Each registered interface can have a different callback function. See Remarks. |

- **Returns:** Returns RPC_S_OK upon success. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterIf2(nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterIf3`

**Kind:** `Function` | **Ordinal:** `1486` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterif3)

The RpcServerRegisterIf3 function registers an interface with the RPC run-time library.

- **Direct Callees:** `rpcrt4!RegisterInterface@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (122 across corpus):** `acpbackgroundmanagerpolicy!MVOIPpRegisterInterface`, `aphostservice!CreateInterface@CommsSecureRpcServer`, `appidsvc!sub_18000BDBC`, `appinfo!ServiceMain`, `appxdeploymentserver!sub_1801F5E50`, `apxsvc!sub_180006F48`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterIf3(void* ifSpec, void* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, std::uint32_t maxRpcSize, void* ifCallback, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | MIDL-generated structure indicating the interface to register. |
| 1 | `mgrTypeUuid` | `void*` | `in, opt` | `8/4B` | Pointer to a type UUID to associate with the MgrEpv parameter. Specifying a null parameter value (or a nil UUID ) registers IfSpec with a nil-type UUID . |
| 2 | `mgrEpv` | `void*` | `in, opt` | `8/4B` | Manager routines' entry-point vector (EPV). To use the MIDL-generated default EPV, specify a null value. For more information, please see RPC_MGR_EPV . |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags. For a list of flag values, see Interface Registration Flags . |
| 4 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Maximum number of concurrent remote procedure call requests the server can accept on an auto-listen interface. |
| 5 | `maxRpcSize` | `std::uint32_t` | `in` | `4/4B` | Maximum size of incoming data blocks, in bytes. This parameter may be used to help prevent malicious denial-of-service attacks. |
| 6 | `ifCallback` | `void*` | `in, opt` | `8/4B` | Security-callback function, or NULL for no callback. Each registered interface can have a different callback function. See the Remarks on RpcServerRegisterIf2 . |
| 7 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Security descriptor for accessing the RPC interface. Each registered interface can have a different security descriptor. |

- **Returns:** Returns RPC_S_OK upon success. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterIf3(nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerRegisterIfEx`

**Kind:** `Function` | **Ordinal:** `1487` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverregisterifex)

The RpcServerRegisterIfEx function registers an interface with the RPC run-time library.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RegisterInterface@RPC_SERVER`
- **Callers (86 across corpus):** `adhsvc!sub_180004890`, `appinfo!AiEnableDesktopRpcInterface`, `appinfo!ServiceMain`, `appxdeploymentserver!sub_1801F5E50`, `bdesvc!BdeSvcRpcRegisterServer`, `bthserv!BthServStartRPC`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerRegisterIfEx(void* ifSpec, void* mgrTypeUuid, void* mgrEpv, std::uint32_t flags, std::uint32_t maxCalls, void* ifCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | MIDL-generated structure indicating the interface to register. |
| 1 | `mgrTypeUuid` | `void*` | `in` | `8/4B` | Pointer to a type UUID to associate with the MgrEpv parameter. Specifying a null parameter value (or a nil UUID) registers IfSpec with a nil-type UUID. |
| 2 | `mgrEpv` | `void*` | `in` | `8/4B` | Manager routines' entry-point vector (EPV). To use the MIDL-generated default EPV, specify a null value. For more information, please see RPC_MGR_EPV . |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Flags. For a list of flag values, see Interface Registration Flags . |
| 4 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Maximum number of concurrent remote procedure call requests the server can accept on an auto-listen interface. |
| 5 | `ifCallback` | `void*` | `in` | `8/4B` | Security-callback function, or NULL for no callback. Each registered interface can have a different callback function. See Remarks for more details. |

- **Returns:** Returns RPC_S_OK upon success. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerRegisterIfEx(nullptr, nullptr, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerSubscribeForNotification`

**Kind:** `Function` | **Ordinal:** `1488` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcserversubscribefornotification)

The RpcServerSubscribeForNotification function subscribes the server for RPC notifications.

- **Direct Callees:** `rpcrt4!SubscribeForNotification@SCALL`, `rpcrt4!RpcpGetThreadContext`
- **Callers (32 across corpus):** `combase!ServerSubscribeForCancelationNotification@CAsync`, `das!SubscribeForNotifications@CAssociationContext`, `das!SubscribeForNotifications@CChallengeContext`, `das!SubscribeForNotifications@CImportExportContext`, `dnsrslvr!R_ResolverQuery`, `gpsvc!RegisterForNotifyClientChanges@CGPRPCService`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerSubscribeForNotification(void* binding, std::uint32_t notification, std::uint32_t notificationType, void* notificationInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE structure that contains the binding handle for the current call. |
| 1 | `notification` | `std::uint32_t` | `in` | `4/4B` | Bitwise combination of the RPC_NOTIFICATIONS enumeration values that specifies the type of notification requested from RPC by the server. |
| 2 | `notificationType` | `std::uint32_t` | `in` | `4/4B` | RPC_NOTIFICATION_TYPES enumeration value that specifies the method by which RPC will notify the server. Windows Vista: RpcNotificationTypeNone is not supported. If this value is specified, the RPC_S_INVALID_ARG error code is returned. |
| 3 | `notificationInfo` | `void*` | `in` | `8/4B` | Pointer to an RPC_ASYNC_NOTIFICATION_INFO union that contains the specific information necessary for RPC to contact the server for notification. |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_PARAMETER`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_NO_CALL_ACTIVE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerSubscribeForNotification(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerTestCancel`

**Kind:** `Function` | **Ordinal:** `1489` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcservertestcancel)

The server calls RpcServerTestCancel to test for client cancel requests.

- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`
- **Callers (67 across corpus):** `appidsvc!sub_18000BFB0`, `appidsvc!sub_18000C010`, `appidsvc!sub_18000C170`, `appidsvc!sub_18000C230`, `combase!CaptureServerCancellationStateIfNeeded@CAsyncCal`, `combase!GetState@CAsyncCall`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerTestCancel(void* bindingHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bindingHandle` | `void*` | `in` | `8/4B` | Call to test for cancel commands. If a value of zero is specified, the server impersonates the client that is being served by this server thread. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_CALL_IN_PROGRESS`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerTestCancel(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUnregisterIf`

**Kind:** `Function` | **Ordinal:** `1490` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverunregisterif)

The RpcServerUnregisterIf function removes an interface from the RPC run-time library registry.

- **Direct Callees:** `rpcrt4!UnregisterIf@RPC_SERVER`, `rpcrt4!PerformRpcInitialization`
- **Callers (113 across corpus):** `acpbackgroundmanagerpolicy!MVOIPpRegisterInterface`, `acpbackgroundmanagerpolicy!UninitRpcServer`, `aidd!AiddRpcServer_Stop`, `aphostservice!1?$_UndoSolo@V<lambda_d2debb7377633dc98eed817587`, `appidsvc!sub_180002DE8`, `appidsvc!sub_18000BDBC`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUnregisterIf(void* ifSpec, void* mgrTypeUuid, std::uint32_t waitForCallsToComplete)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to remove from the registry. Specify a null value to remove all interfaces previously registered with the type UUID value specified in the MgrTypeUuid parameter. |
| 1 | `mgrTypeUuid` | `void*` | `in` | `8/4B` | Pointer to the type UUID of the manager entry-point vector (EPV) to remove from the registry. |
| 2 | `waitForCallsToComplete` | `std::uint32_t` | `in` | `4/4B` | Flag that indicates whether to remove the interface from the registry immediately or to wait until all current calls are complete. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UNKNOWN_MGR_TYPE`, `RPC_S_UNKNOWN_IF`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUnregisterIf(nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUnregisterIfEx`

**Kind:** `Function` | **Ordinal:** `1491` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserverunregisterifex)

The RpcServerUnregisterIfEx function removes an interface from the RPC run-time library registry. This function extends the functionality of the RpcServerUnregisterIf function.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!RpcServerUnregisterIf`, `rpcrt4!EnumerateAndCallEachAddress@RPC_SERVER`
- **Callers (155 across corpus):** `adhsvc!sub_18000AC94`, `aphostservice!DeleteAllInterfaces@CommsSecureRpcServer`, `apxsvc!sub_1800067E0`, `audiosrv!BeginTermination@CAudioSrv`, `audiosrv!VAD_AudiosrvServiceStop@CAudioSrv`, `authz!AuthzrShutdownRemoteAccessCheck`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUnregisterIfEx(void* ifSpec, void* mgrTypeUuid, std::int32_t rundownContextHandles)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ifSpec` | `void*` | `in` | `8/4B` | Interface to remove from the registry. Specify a null value to remove all interfaces previously registered with the type UUID value specified in the MgrTypeUuid parameter. |
| 1 | `mgrTypeUuid` | `void*` | `in` | `8/4B` | Pointer to the type UUID of the manager entry-point vector (EPV) to remove from the registry. |
| 2 | `rundownContextHandles` | `std::int32_t` | `in` | `4/4B` | Specifies whether rundown is called for active context handles. If non-zero, the rundown is called once all calls on the interface have completed. |

- **Returns:** Returns RPC status. RpcServerUnregisterIfEx does not fail unless supplied with invalid values. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `RPC_S_OK`, `RPC_S_UNKNOWN_MGR_TYPE`, `RPC_S_UNKNOWN_IF`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUnregisterIfEx(nullptr, nullptr, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUnsubscribeForNotification`

**Kind:** `Function` | **Ordinal:** `1492` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcserverunsubscribefornotification)

The RpcServerUnsubscribeForNotification function unsubscribes the server from RPC notifications.

- **Direct Callees:** `rpcrt4!UnsubscribeForNotification@SCALL`, `rpcrt4!RpcpGetThreadContext`
- **Callers (52 across corpus):** `combase!ServerUnsubscribeForCancelationNotification@CAsy`, `das!AsyncNotificationWaitCallback@CAssociationContex`, `das!DeviceStatusNotificationStub`, `das!OnAepExportCompleteStub`, `das!OnAepImportComplete`, `das!OnEnumCeremoniesCompleteStub`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUnsubscribeForNotification(void* binding, std::uint32_t notification, std::uint32_t* notificationsQueued)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `binding` | `void*` | `in` | `8/4B` | RPC_BINDING_HANDLE structure that contains the binding handle for the current RPC call specified in a previous call to RpcServerSubscribeForNotification . |
| 1 | `notification` | `std::uint32_t` | `in` | `4/4B` | A value from the RPC_NOTIFICATIONS enumeration that specifies the type of notification requested from RPC by the server. |
| 2 | `notificationsQueued` | `std::uint32_t*` | `out, opt` | `8/4B` | A required pointer to a value that receives the number of notifications that the RPC runtime queued for the specified RPC call. |

- **Returns:** This function returns RPC_S_OK on success; otherwise, an RPC_S_* error code is returned. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_NO_CALL_ACTIVE`
```cpp
std::uint32_t notificationsQueuedVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUnsubscribeForNotification(nullptr, 0U, &notificationsQueuedVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseAllProtseqs`

**Kind:** `Function` | **Ordinal:** `1493` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseallprotseqs)

The RpcServerUseAllProtseqs function tells the RPC run-time library to use all supported protocol sequences for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!RpcServerUseAllProtseqsEx`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseAllProtseqs(std::uint32_t maxCalls, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 1 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BOUND`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseAllProtseqs(0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseAllProtseqsEx`

**Kind:** `Function` | **Ordinal:** `1494` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseallprotseqsex)

The RpcServerUseAllProtseqsEx function tells the RPC run-time library to use all supported protocol sequences for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!RpcConfigInquireProtocolSequences`, `ntdll!_wcsnicmp`, `rpcrt4!UseRpcProtocolSequence@RPC_SERVER`, `rpcrt4!RpcProtseqVectorFreeW`
- **Callers (1 across corpus):** `rpcrt4!RpcServerUseAllProtseqs`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseAllProtseqsEx(std::uint32_t maxCalls, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 1 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 2 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which allows you to override the default policies for dynamic port allocation and binding to network interface cards (NICs) on multihomed computers (computers with multiple network cards). |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BOUND`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseAllProtseqsEx(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseAllProtseqsIf`

**Kind:** `Function` | **Ordinal:** `1495` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseallprotseqsif)

The RpcServerUseAllProtseqsIf function tells the RPC run-time library to use all specified protocol sequences and endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!RpcServerUseAllProtseqsIfEx`
- **Callers (1 across corpus):** `ttdrecord!BeginAcceptingConfigurationCallsViaRpc`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseAllProtseqsIf(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 1 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing the protocol sequences and corresponding endpoint information to use in creating binding handles. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseAllProtseqsIf(0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseAllProtseqsIfEx`

**Kind:** `Function` | **Ordinal:** `1496` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseallprotseqsifex)

The RpcServerUseAllProtseqsIfEx function tells the RPC run-time library to use all the specified protocol sequences and endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!I_RpcServerUseProtseqEp2A`
- **Callers (1 across corpus):** `rpcrt4!RpcServerUseAllProtseqsIf`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseAllProtseqsIfEx(std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 1 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing the protocol sequences and corresponding endpoint information to use in creating binding handles. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 3 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags to restrict port allocation for dynamic ports and allow multihomed computers to selectively bind to network interface cards. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_NO_PROTSEQS`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseAllProtseqsIfEx(0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqA`

**Kind:** `Function` | **Ordinal:** `1497` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqa)

The RpcServerUseProtseq function tells the RPC run-time library to use the specified protocol sequence for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseq2A`
- **Callers (2 across corpus):** `msdtcprx!sub_18000FB30`, `ssdpsrv!RpcServerStart`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqA(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `ERROR_OUTOFMEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqA(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqEpA`

**Kind:** `Function` | **Ordinal:** `1498` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqepa)

The RpcServerUseProtseqEp function tells the RPC run-time library to use the specified protocol sequence combined with the specified endpoint for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseqEp2A`
- **Callers (4 across corpus):** `msdtcprx!sub_18000FB30`, `penservice!Start@RpcServer`, `sstpsvc!InitializeSstpSvcRpcServer`, `vpnike!InitializeVpnIkeRpcServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqEpA(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `endpoint` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the endpoint-address information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqEpA(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqEpExA`

**Kind:** `Function` | **Ordinal:** `1499` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqepexa)

The RpcServerUseProtseqEpEx function tells the RPC run-time library to use the specified protocol sequence combined with the specified endpoint for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseqEp2A`
- **Callers (1 across corpus):** `netlogon!NlInitTcpRpc`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqEpExA(std::uint8_t* protseq, std::uint32_t maxCalls, std::uint8_t* endpoint, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `endpoint` | `std::uint8_t*` | `in` | `8/4B` | Pointer to the endpoint-address information to use in creating a binding for the protocol sequence specified by Protseq . |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags that set transport-specific attributes. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqEpExA(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqEpExW`

**Kind:** `Function` | **Ordinal:** `1500` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqepexw)

The RpcServerUseProtseqEpEx function tells the RPC run-time library to use the specified protocol sequence combined with the specified endpoint for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseqEp2W`
- **Callers (6 across corpus):** `combase!ProcessCustomEPIfNecessary`, `rpcepmap!UseProtseqIfNecessary`, `rpcss!StartActivationKernel`, `rpcss!UseProtseqIfNecessary`, `samsrv!SampStartListeningOnRpcTransport_RPC_STATUS`, `sfapm!sub_180022020`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqEpExW(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `endpoint` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the endpoint-address information to use in creating a binding for the protocol sequence specified by Protseq . |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags that set transport-specific attributes. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqEpExW(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqEpW`

**Kind:** `Function` | **Ordinal:** `1501` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqepw)

The RpcServerUseProtseqEp function tells the RPC run-time library to use the specified protocol sequence combined with the specified endpoint for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseqEp2W`
- **Callers (101 across corpus):** `aidd!AiddRpcServer_Start`, `appinfo!ServiceMain`, `appventsubsystemcontroller!RpcServerUseProtseqEpRetry@SwRpcServer`, `appventsubsystems64!RpcServerUseProtseqEpRetry@SwRpcServer`, `audioendpointbuilder!InitializeAEBSvc`, `audiosrv!StartRpcServer`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqEpW(std::uint16_t* protseq, std::uint32_t maxCalls, std::uint16_t* endpoint, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `endpoint` | `std::uint16_t*` | `in` | `8/4B` | Pointer to the endpoint-address information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_DUPLICATE_ENDPOINT`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqEpW(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqExA`

**Kind:** `Function` | **Ordinal:** `1502` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqexa)

The RpcServerUseProtseqEx function tells the RPC run-time library to use the specified protocol sequence for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseq2A`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqExA(std::uint8_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the Windows XP/2000/NT security subsystem. |
| 3 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags to restrict port allocation for dynamic ports and allow multihomed computers to selectively bind to network interface cards. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `ERROR_OUTOFMEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqExA(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqExW`

**Kind:** `Function` | **Ordinal:** `1503` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqexw)

The RpcServerUseProtseqEx function tells the RPC run-time library to use the specified protocol sequence for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!I_RpcServerUseProtseq2W`
- **Callers (6 across corpus):** `combase!DoNormalListen`, `combase!ProcessCustomEPIfNecessary`, `netlogon!NlInitTcpRpc`, `samsrv!SampStartListeningOnRpcTransport_RPC_STATUS`, `sessenv!sub_18003B7C4`, `wevtsvc!InitializeAndStartTpcIpRpcEndpoint`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqExW(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the Windows XP/2000/NT security subsystem. |
| 3 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags to restrict port allocation for dynamic ports and allow multihomed computers to selectively bind to network interface cards. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqExW(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqIfA`

**Kind:** `Function` | **Ordinal:** `1504` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqifa)

The RpcServerUseProtseqIf function tells the RPC run-time library to use the specified protocol sequence combined with the endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!RpcServerUseProtseqIfExA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqIfA(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing endpoint information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_FOUND`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqIfA(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqIfExA`

**Kind:** `Function` | **Ordinal:** `1505` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqifexa)

The RpcServerUseProtseqIfEx function tells the RPC run-time library to use the specified protocol sequence combined with the endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!RpcServerUseProtseqIfExW`, `rpcrt4!1CStackUnicode`
- **Callers (1 across corpus):** `rpcrt4!RpcServerUseProtseqIfA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqIfExA(std::uint8_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing endpoint information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags to restrict port allocation for dynamic ports and that allow multihomed computers to selectively bind to network interface cards. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_FOUND`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqIfExA(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqIfExW`

**Kind:** `Function` | **Ordinal:** `1506` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqifexw)

The RpcServerUseProtseqIfEx function tells the RPC run-time library to use the specified protocol sequence combined with the endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!AnsiToUnicodeString`, `ntdll!_wcsnicmp`, `ntdll!RtlFreeAnsiString`, `rpcrt4!I_RpcServerUseProtseqEp2A`
- **Callers (2 across corpus):** `rpcrt4!RpcServerUseProtseqIfExA`, `rpcrt4!RpcServerUseProtseqIfW`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqIfExW(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor, void* policy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing endpoint information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |
| 4 | `policy` | `void*` | `in` | `8/4B` | Pointer to the RPC_POLICY structure, which contains flags to restrict port allocation for dynamic ports and that allow multihomed computers to selectively bind to network interface cards. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_FOUND`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqIfExW(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqIfW`

**Kind:** `Function` | **Ordinal:** `1507` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqifw)

The RpcServerUseProtseqIf function tells the RPC run-time library to use the specified protocol sequence combined with the endpoints in the interface specification for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!RpcServerUseProtseqIfExW`
- **Callers (1 across corpus):** `iphlpsvc!InitializeTeredoRpcIf`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqIfW(std::uint16_t* protseq, std::uint32_t maxCalls, void* ifSpec, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `ifSpec` | `void*` | `in` | `8/4B` | Interface containing endpoint information to use in creating a binding for the protocol sequence specified in the Protseq parameter. |
| 3 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_FOUND`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_INVALID_ENDPOINT_FORMAT`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `RPC_S_INVALID_BOUND`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqIfW(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerUseProtseqW`

**Kind:** `Function` | **Ordinal:** `1508` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcserveruseprotseqw)

The RpcServerUseProtseq function tells the RPC run-time library to use the specified protocol sequence for receiving remote procedure calls.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ThreadSelf`, `rpcrt4!RpcpPurgeEEInfoFromThreadIfNecessary`, `rpcrt4!I_RpcServerUseProtseq2W`
- **Callers (101 across corpus):** `acpbackgroundmanagerpolicy!InitRpcServer`, `adhsvc!sub_180004890`, `aphostservice!Initialize@CommsSecureRpcServer`, `appidsvc!sub_18000BDBC`, `appinfo!ServiceMain`, `appxdeploymentserver!sub_1801F5E50`
- **Signature:** `std::int32_t CBNT_WINAPI RpcServerUseProtseqW(std::uint16_t* protseq, std::uint32_t maxCalls, void* securityDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `protseq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string identifier of the protocol sequence to register with the RPC run-time library. |
| 1 | `maxCalls` | `std::uint32_t` | `in` | `4/4B` | Backlog queue length for the ncacn_ip_tcp protocol sequence. All other protocol sequences ignore this parameter. Use RPC_C_PROTSEQ_MAX_REQS_DEFAULT to specify the default value. See Remarks. |
| 2 | `securityDescriptor` | `void*` | `in, opt` | `8/4B` | Pointer to an optional parameter provided for the security subsystem. Used only for ncacn_np and ncalrpc protocol sequences. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_PROTSEQ_NOT_SUPPORTED`, `RPC_S_INVALID_RPC_PROTSEQ`, `RPC_S_OUT_OF_MEMORY`, `RPC_S_INVALID_SECURITY_DESC`, `ERROR_OUTOFMEMORY`, `RPC_S_INVALID_BOUND`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcServerUseProtseqW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcServerYield`

**Kind:** `Function` | **Ordinal:** `1509` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `rpcrt4.dll` routine implementing `Rpc Server Yield`; delegates to `rpcrt4!RpcpGetThreadPointer`, `ntdll!NtDelayExecution`; reaches syscall(s) `NtDelayExecution`.

- **Direct Callees:** `rpcrt4!RpcpGetThreadPointer`, `ntdll!NtDelayExecution`
- **Syscall Reach:** `NtDelayExecution`
- **Signature:** `void CBNT_WINAPI RpcServerYield()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_ALERTED`, `STATUS_SUCCESS`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_USER_APC`, `STATUS_KERNEL_APC`, `STATUS_TIMEOUT`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcServerYield(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSmAllocate`

**Kind:** `Function` | **Ordinal:** `1510` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmallocate)

The RpcSmAllocate function allocates memory within the RPC stub memory management function and returns a pointer to the allocated memory or NULL .

- **Direct Callees:** `rpcrt4!RpcSsAllocate`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `void* CBNT_WINAPI RpcSmAllocate(std::size_t size, std::int32_t* pStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Size of memory to allocate, in bytes. |
| 1 | `pStatus` | `std::int32_t*` | `out` | `8/4B` | Pointer to the returned status. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::int32_t pStatusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmAllocate(0ULL, &pStatusVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!RpcSmClientFree`

**Kind:** `Function` | **Ordinal:** `1511` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmclientfree)

The RpcSmClientFree function frees memory returned from a client stub.

- **Direct Callees:** `rpcrt4!NdrRpcSmClientFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmClientFree(void* pNodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNodeToFree` | `void*` | `out` | `8/4B` | Pointer to memory returned from a client stub. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmClientFree(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmDestroyClientContext`

**Kind:** `Function` | **Ordinal:** `1512` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmdestroyclientcontext)

The RpcSmDestroyClientContext function reclaims the client memory resources for a context handle and makes the context handle NULL .

- **Direct Callees:** `rpcrt4!RpcSsDestroyClientContext`
- **Callers (45 across corpus):** `audioses!TerminateAudioServer@CAudioClient`, `audioses!TerminateAudioServer@CSpatialAudioRenderStreamBa`, `clusapi!CloseClusterGroupCommon`, `clusapi!CloseClusterGroupSetCommon`, `clusapi!CloseClusterNetInterfaceCommon`, `clusapi!CloseClusterNetworkCommon`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmDestroyClientContext(void** contextHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextHandle` | `void**` | `in` | `8/4B` | Context handle that can no longer be used. The handle is set to NULL before RpcSMDestroyClientContext returns. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_CANCELLED`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
void* contextHandleOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmDestroyClientContext(&contextHandleOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmDisableAllocate`

**Kind:** `Function` | **Ordinal:** `1513` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmdisableallocate)

The RpcSmDisableAllocate function frees resources and memory within the stub memory–management environment.

- **Direct Callees:** `rpcrt4!NdrpDisableAllocate`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmDisableAllocate()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmDisableAllocate();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmEnableAllocate`

**Kind:** `Function` | **Ordinal:** `1514` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmenableallocate)

The RpcSmEnableAllocate function establishes the stub memory–management environment.

- **Direct Callees:** `rpcrt4!NdrpEnableAllocate`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmEnableAllocate()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmEnableAllocate();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmFree`

**Kind:** `Function` | **Ordinal:** `1515` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmfree)

The RpcSmFree function releases memory allocated by RpcSmAllocate .

- **Direct Callees:** `rpcrt4!GetAllocContext`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmFree(void* nodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nodeToFree` | `void*` | `in` | `8/4B` | Pointer to memory allocated by RpcSmAllocate or RpcSsAllocate . |

- **Returns:** The function RpcSmFree returns the following value. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmFree(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmGetThreadHandle`

**Kind:** `Function` | **Ordinal:** `1516` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmgetthreadhandle)

The RpcSmGetThreadHandle function returns a thread handle, or NULL , for the stub memory–management environment.

- **Direct Callees:** `rpcrt4!RpcSsGetThreadHandle`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `void* CBNT_WINAPI RpcSmGetThreadHandle(std::int32_t* pStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStatus` | `std::int32_t*` | `out` | `8/4B` | Pointer to the returned status. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::int32_t pStatusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmGetThreadHandle(&pStatusVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!RpcSmSetClientAllocFree`

**Kind:** `Function` | **Ordinal:** `1517` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmsetclientallocfree)

The RpcSmSetClientAllocFree function enables the memory allocation and release mechanisms used by the client stubs.

- **Direct Callees:** `rpcrt4!RpcSsSetClientAllocFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmSetClientAllocFree(void* clientAlloc, void* clientFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientAlloc` | `void*` | `in` | `8/4B` | Function used to allocate memory. |
| 1 | `clientFree` | `void*` | `in` | `8/4B` | Function used to release memory and used with the function specified by pfnAllocate . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmSetClientAllocFree(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmSetThreadHandle`

**Kind:** `Function` | **Ordinal:** `1518` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmsetthreadhandle)

The RpcSmSetThreadHandle function sets a thread handle for the stub memory–management environment.

- **Direct Callees:** `rpcrt4!RpcSsSetThreadHandle`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmSetThreadHandle(void* id)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `id` | `void*` | `out` | `8/4B` | Thread handle returned by a call to RpcSmGetThreadHandle . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmSetThreadHandle(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSmSwapClientAllocFree`

**Kind:** `Function` | **Ordinal:** `1519` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsmswapclientallocfree)

The RpcSmSwapClientAllocFree function exchanges the client stub's memory-allocation and memory-freeing mechanisms with those supplied by the client.

- **Direct Callees:** `rpcrt4!RpcSsSwapClientAllocFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSmSwapClientAllocFree(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientAlloc` | `void*` | `in` | `8/4B` | New memory-allocation function. |
| 1 | `clientFree` | `void*` | `in` | `8/4B` | New memory-releasing function. |
| 2 | `oldClientAlloc` | `void**` | `in` | `8/4B` | Returns the previous memory-allocation function before the call to this function. |
| 3 | `oldClientFree` | `void**` | `in` | `8/4B` | Returns the previous memory-releasing function before the call to this function. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_SUCCESS`, `RPC_S_OUT_OF_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
void* oldClientAllocOut = nullptr;
void* oldClientFreeOut = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSmSwapClientAllocFree(nullptr, nullptr, &oldClientAllocOut, &oldClientFreeOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSsAllocate`

**Kind:** `Function` | **Ordinal:** `1520` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssallocate)

The RpcSsAllocate function allocates memory within the RPC stub memory-management function, and returns a pointer to the allocated memory or NULL .

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetAllocContext`, `rpcrt4!RpcRaiseException`, `ntdll!RtlEnterCriticalSection`, `rpcrt4!FindBlockForTheChunk`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmAllocate`
- **Signature:** `void* CBNT_WINAPI RpcSsAllocate(std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `size` | `std::size_t` | `in` | `8/4B` | Size of memory to allocate, in bytes. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSsAllocate(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!RpcSsContextLockExclusive`

**Kind:** `Function` | **Ordinal:** `1521` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcsscontextlockexclusive)

The RpcSsContextLockExclusive function enables an application to begin using a context handle in exclusive mode. The RpcSsContextLockExclusive function enables methods declared as nonserialized (shared) in the IDL or ACF file to be dynamically changed to access a context handle in serialized (exclusive) mode.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!NDRSConvertUserContextToContextHandle`, `rpcrt4!RpcpGetThreadContext`, `rpcrt4!Wait@SWMRLock`
- **Callers (10 across corpus):** `aphostservice!UnadviseNotifications@Snas@1@QEAAJPEAPEAX@Z`, `httpprxm!sub_180007460`, `httpprxm!sub_18000D690`, `ncbservice!RpcSrvDestroySession`, `nsisvc!RpcNsiDeregisterChangeNotification`, `ssdpsrv!_CloseSearchRpc`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSsContextLockExclusive(void* serverBindingHandle, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverBindingHandle` | `void*` | `in` | `8/4B` | Binding handle on the server that represents a binding to a client. The server impersonates the client indicated by this handle. If a value of zero is specified, the server impersonates the client that is being served by this server thread. |
| 1 | `userContext` | `void*` | `in` | `8/4B` | Pointer passed to the manager or server routine by RPC. See Remarks. For out-only context handles, the RpcSsContextLockExclusive function performs no operation. |

- **Returns:** Returns RPC_S_OK upon successful execution, indicating the thread now has access to the context handle in exclusive mode. Returns ERROR_MORE_WRITES when multiple threads attempt an exclusive lock on the context handle. See Remarks. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_MORE_WRITES`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSsContextLockExclusive(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSsContextLockShared`

**Kind:** `Function` | **Ordinal:** `1522` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcasync/nf-rpcasync-rpcsscontextlockshared)

The RpcSsContextLockShared function enables an application to begin using a context handle in shared mode.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!RpcpGetThreadContext`, `rpcrt4!NDRSConvertUserContextToContextHandle`, `rpcrt4!Wake@SWMRLock`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSsContextLockShared(void* serverBindingHandle, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverBindingHandle` | `void*` | `in` | `8/4B` | Binding handle on the server that represents a binding to a client. The server impersonates the client indicated by this handle. If a value of zero is specified, the server impersonates the client that is being served by this server thread. |
| 1 | `userContext` | `void*` | `in` | `8/4B` | Pointer passed to the manager or server routine by RPC. See Remarks for more information. For [out] only context handles, the RpcSsContextLockShared function performs no operation. |

- **Returns:** Returns RPC_S_OK upon successful execution, indicating the thread now has access to the context handle in shared mode. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_INVALID_HANDLE`, `RPC_S_CANNOT_SUPPORT`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSsContextLockShared(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSsDestroyClientContext`

**Kind:** `Function` | **Ordinal:** `1523` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssdestroyclientcontext)

The RpcSsDestroyClientContext function destroys a context handle no longer needed by the client, without contacting the server.

- **Direct Callees:** `rpcrt4!RpcpGetThreadPointer`, `rpcrt4!NDRCContextBinding`, `rpcrt4!RpcBindingSetOption`, `rpcrt4!RpcBindingFree`, `rpcrt4!FreeWrapper`
- **Callers (103 across corpus):** `accountaccessor!sub_18002CA6C`, `accountsrt!sub_180037D98`, `advapi32!LsapFreePrivateHandle`, `aphostclient!sub_180009B14`, `apx01000!RemoveDevice_Rpc@ApfRpc@Apx`, `authz!LsapFreePrivateHandle`
- **Signature:** `void CBNT_WINAPI RpcSsDestroyClientContext(void** contextHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextHandle` | `void**` | `in` | `8/4B` | Context handle to be destroyed. The handle is set to NULL before RpcSsDestroyClientContext returns. |

- **Returns:** RpcSsDestroyClientContext has no return value. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_CANNOT_SUPPORT`, `RPC_S_CALL_CANCELLED`, `ERROR_INVALID_PARAMETER`, `RPC_S_INVALID_BINDING`, `ERROR_SUCCESS`, `RPC_S_WRONG_KIND_OF_BINDING`
```cpp
    void* contextHandleOut = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsDestroyClientContext(&contextHandleOut); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsDisableAllocate`

**Kind:** `Function` | **Ordinal:** `1524` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssdisableallocate)

The RpcSsDisableAllocate function frees resources and memory within the stub memory–management environment.

- **Direct Callees:** `rpcrt4!NdrpDisableAllocate`
- **Signature:** `void CBNT_WINAPI RpcSsDisableAllocate()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsDisableAllocate(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsDontSerializeContext`

**Kind:** `Forwarded` | **Ordinal:** `1525` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `RPCRT4.I_RpcSsDontSerializeContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcssdontserializecontext)

PE export forwarder to `RPCRT4.I_RpcSsDontSerializeContext`. The RpcSsDontSerializeContext function disables run-time serialization of multiple calls dispatched to server-manager routines on the same context handle. Use of this function is not recommended. Developers should use mixed mode–content handle serialization instead. The See Also section provides links to more appropriate functions.

- **Direct Callees:** `rpcrt4!I_RpcSsDontSerializeContext`
- **Signature:** `void CBNT_WINAPI RpcSsDontSerializeContext()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsDontSerializeContext(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsEnableAllocate`

**Kind:** `Function` | **Ordinal:** `1526` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssenableallocate)

The RpcSsEnableAllocate function establishes the stub memory–management environment.

- **Direct Callees:** `rpcrt4!NdrpEnableAllocate`
- **Signature:** `void CBNT_WINAPI RpcSsEnableAllocate()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsEnableAllocate(); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsFree`

**Kind:** `Function` | **Ordinal:** `1527` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssfree)

The RpcSsFree function releases memory allocated by RpcSsAllocate .

- **Direct Callees:** `rpcrt4!GetAllocContext`
- **Signature:** `void CBNT_WINAPI RpcSsFree(void* nodeToFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nodeToFree` | `void*` | `in` | `8/4B` | Pointer to memory allocated by RpcSsAllocate or RpcSmAllocate . |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsGetContextBinding`

**Kind:** `Function` | **Ordinal:** `1528` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `rpcrt4.dll` routine implementing `Rpc Ss Get Context Binding`; invoked by `lsasrv!LsapRtlValidateControllerTrustedDomain`, `ntdsapi!DsBindingSetTimeout`, `rpcrt4!NDRCCopyContextHandle`.

- **Callers (6 across corpus):** `lsasrv!LsapRtlValidateControllerTrustedDomain`, `ntdsapi!DsBindingSetTimeout`, `rpcrt4!NDRCCopyContextHandle`, `rpcrt4!RpcBindingSetOption`, `rpcss!1CrossContainerOidSetContext`, `sechost!ScCheckProtocol`
- **Signature:** `std::int32_t CBNT_WINAPI RpcSsGetContextBinding(void* contextHandle, void* binding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context handle storage. |
| 1 | `binding` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving binding on output. |

- **Returns:** `std::int32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSsGetContextBinding(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcSsGetThreadHandle`

**Kind:** `Function` | **Ordinal:** `1529` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssgetthreadhandle)

The RpcSsGetThreadHandle function returns a thread handle for the stub memory–management environment.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetAllocContext`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmGetThreadHandle`
- **Signature:** `void* CBNT_WINAPI RpcSsGetThreadHandle()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcSsGetThreadHandle();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `rpcrt4!RpcSsSetClientAllocFree`

**Kind:** `Function` | **Ordinal:** `1530` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsssetclientallocfree)

The RpcSsSetClientAllocFree function enables the memory allocation and release mechanisms used by the client stubs.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetCreateAllocationContext`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmSetClientAllocFree`
- **Signature:** `void CBNT_WINAPI RpcSsSetClientAllocFree(void* clientAlloc, void* clientFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientAlloc` | `void*` | `in` | `8/4B` | Memory-allocation function. |
| 1 | `clientFree` | `void*` | `in` | `8/4B` | Memory-releasing function used with the memory-allocation function specified by pfnAllocate . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OUT_OF_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsSetClientAllocFree(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsSetThreadHandle`

**Kind:** `Function` | **Ordinal:** `1531` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcsssetthreadhandle)

The RpcSsSetThreadHandle function sets a thread handle for the stub memory–management environment.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetAllocContext`, `ntdll!RtlEnterCriticalSection`, `rpcrt4!NdrpReleaseMemory`, `rpcrt4!SetAllocContext`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlDeleteCriticalSection`, `rpcrt4!FreeWrapper`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmSetThreadHandle`
- **Signature:** `void CBNT_WINAPI RpcSsSetThreadHandle(void* id)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `id` | `void*` | `out` | `8/4B` | Thread handle returned by a call to RpcSsGetThreadHandle . |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsSetThreadHandle(nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcSsSwapClientAllocFree`

**Kind:** `Function` | **Ordinal:** `1532` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcssswapclientallocfree)

The RpcSsSwapClientAllocFree function exchanges the memory allocation and release mechanisms used by the client stubs with those supplied by the client.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `rpcrt4!GetCreateAllocationContext`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (1 across corpus):** `rpcrt4!RpcSmSwapClientAllocFree`
- **Signature:** `void CBNT_WINAPI RpcSsSwapClientAllocFree(void* clientAlloc, void* clientFree, void** oldClientAlloc, void** oldClientFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clientAlloc` | `void*` | `in` | `8/4B` | New function to allocate memory. |
| 1 | `clientFree` | `void*` | `in` | `8/4B` | New function to release memory. |
| 2 | `oldClientAlloc` | `void**` | `in` | `8/4B` | Returns the previous memory-allocation function. |
| 3 | `oldClientFree` | `void**` | `in` | `8/4B` | Returns the previous memory-freeing function. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
    void* oldClientAllocOut = nullptr;
    void* oldClientFreeOut = nullptr;
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcSsSwapClientAllocFree(nullptr, nullptr, &oldClientAllocOut, &oldClientFreeOut); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!RpcStringBindingComposeA`

**Kind:** `Function` | **Ordinal:** `1533` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringbindingcomposea)

The RpcStringBindingCompose function creates a string binding handle.

- **Direct Callees:** `rpcrt4!Attach@CHeapUnicode`, `kernelbase!lstrlenA`, `rpcrt4!VerifyStackAvailable`, `ntdll!RtlMultiByteToUnicodeN`, `rpcrt4!RpcStringBindingComposeW`, `rpcrt4!W2AAttachHelper`, `rpcrt4!FreeWrapper`, `ntdll!RtlFreeAnsiString`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!1CNlDelUnicodeAnsi`
- **Callers (9 across corpus):** `crypt32!CertBindA`, `edgehtml!PtpInitializeRpcClient`, `energyprov!SrumtelInitializeProcessTagRpcClient`, `iscsidsc!DllMain`, `netlogon!I_ISMBind`, `ssdpapi!RpcClientStart`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringBindingComposeA(std::uint8_t* objUuid, std::uint8_t* protSeq, std::uint8_t* networkAddr, std::uint8_t* endpoint, std::uint8_t* options, void* stringBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objUuid` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of an object UUID . For example, the string 6B29FC40-CA47-1067-B31D-00DD010662DA represents a valid UUID. |
| 1 | `protSeq` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a protocol sequence. See Note. |
| 2 | `networkAddr` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a network address. The network-address format is associated with the protocol sequence. See Note. |
| 3 | `endpoint` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of an endpoint. The endpoint format and content are associated with the protocol sequence. |
| 4 | `options` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of network options. The option string is associated with the protocol sequence. See Note. |
| 5 | `stringBinding` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_UUID`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringBindingComposeA(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcStringBindingComposeW`

**Kind:** `Function` | **Ordinal:** `1534` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringbindingcomposew)

The RpcStringBindingCompose function creates a string binding handle.

- **Direct Callees:** `rpcrt4!AllocWrapper`, `rpcrt4!DuplicateString`, `rpcrt4!StringBindingCompose@DCE_BINDING`, `rpcrt4!_GDCE_BINDING`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!ConvertFromString@RPC_UUID`
- **Callers (374 across corpus):** `accountaccessor!sub_18002DFD4`, `accountsrt!sub_180038C50`, `acgenral!AicpCreateBindingHandleEx`, `activationmanager!AicpCreateBindingHandleEx`, `adhapi!sub_1800030E8`, `advapi32!GetBindingHandle`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringBindingComposeW(std::uint16_t* objUuid, std::uint16_t* protSeq, std::uint16_t* networkAddr, std::uint16_t* endpoint, std::uint16_t* options, void* stringBinding)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objUuid` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of an object UUID . For example, the string 6B29FC40-CA47-1067-B31D-00DD010662DA represents a valid UUID. |
| 1 | `protSeq` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a protocol sequence. See Note. |
| 2 | `networkAddr` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a network address. The network-address format is associated with the protocol sequence. See Note. |
| 3 | `endpoint` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of an endpoint. The endpoint format and content are associated with the protocol sequence. |
| 4 | `options` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of network options. The option string is associated with the protocol sequence. See Note. |
| 5 | `stringBinding` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a binding handle. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_UUID`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringBindingComposeW(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcStringBindingParseA`

**Kind:** `Function` | **Ordinal:** `1535` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringbindingparsea)

The RpcStringBindingParse function returns the object UUID part and the address parts of a string binding as separate strings.

- **Direct Callees:** `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!RpcStringBindingParseW`, `rpcrt4!W2AAttachHelper`, `rpcrt4!FreeWrapper`, `ntdll!RtlFreeAnsiString`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!1CNlDelUnicodeAnsi`, `rpcrt4!1CHeapUnicode`, `rpcrt4!Convert@CNlDelUnicodeAnsi`
- **Callers (2 across corpus):** `rpcrt4!BindingAndIfToTower`, `samsrv!SampGetClientIpAddrA`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringBindingParseA(std::uint8_t* stringBinding, void* objUuid, void* protseq, void* networkAddr, void* endpoint, void* networkOptions)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringBinding` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a binding. |
| 1 | `objUuid` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of an object UUID . Specify a NULL value to prevent RpcStringBindingParse from returning the ObjectUuid parameter. In this case, the application does not call RpcStringFree . |
| 2 | `protseq` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a protocol sequence. |
| 3 | `networkAddr` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a network address. Specify a NULL value to prevent RpcStringBindingParse from returning the NetworkAddr parameter. In this case, the application does not call RpcStringFree . |
| 4 | `endpoint` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of an endpoint. Specify a NULL value to prevent RpcStringBindingParse from returning the EndPoint parameter. In this case, the application does not call RpcStringFree . |
| 5 | `networkOptions` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of network options. Specify a NULL value to prevent RpcStringBindingParse from returning the NetworkOptions parameter. In this case, the application does not call RpcStringFree . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringBindingParseA(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcStringBindingParseW`

**Kind:** `Function` | **Ordinal:** `1536` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringbindingparsew)

The RpcStringBindingParse function returns the object UUID part and the address parts of a string binding as separate strings.

- **Direct Callees:** `rpcrt4!VerifyStackAvailable`, `ntdll!memmove`, `rpcrt4!AllocWrapper`, `rpcrt4!0DCE_BINDING`, `rpcrt4!DuplicateString`, `rpcrt4!ObjectUuidCompose@DCE_BINDING`, `rpcrt4!AllocateEmptyString`, `rpcrt4!RpcStringFreeW`, `rpcrt4!_GDCE_BINDING`, `rpcrt4!PerformRpcInitialization`
- **Callers (100 across corpus):** `adhsvc!sub_180002F60`, `appmgmts!AllowLocalOnlyServerSecurityCallback@CRpcServerU`, `audiosrv!ServerEndpointIsStarted`, `combase!CheckAccess`, `combase!CreateFromBindingString@CFastBH`, `combase!GetClientNetworkAddress`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringBindingParseW(std::uint16_t* stringBinding, void* objUuid, void* protseq, void* networkAddr, void* endpoint, void* networkOptions)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringBinding` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a null -terminated string representation of a binding. |
| 1 | `objUuid` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of an object UUID . Specify a NULL value to prevent RpcStringBindingParse from returning the ObjectUuid parameter. In this case, the application does not call RpcStringFree . |
| 2 | `protseq` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a protocol sequence. |
| 3 | `networkAddr` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of a network address. Specify a NULL value to prevent RpcStringBindingParse from returning the NetworkAddr parameter. In this case, the application does not call RpcStringFree . |
| 4 | `endpoint` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of an endpoint. Specify a NULL value to prevent RpcStringBindingParse from returning the EndPoint parameter. In this case, the application does not call RpcStringFree . |
| 5 | `networkOptions` | `void*` | `in` | `8/4B` | Returns a pointer to a pointer to a null -terminated string representation of network options. Specify a NULL value to prevent RpcStringBindingParse from returning the NetworkOptions parameter. In this case, the application does not call RpcStringFree . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_BINDING`, `ERROR_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringBindingParseW(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcStringFreeA`

**Kind:** `Function` | **Ordinal:** `1537` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringfreea)

The RpcStringFree function frees a character string allocated by the RPC run-time library.

- **Direct Callees:** `rpcrt4!RpcStringFreeW`
- **Callers (62 across corpus):** `appcontracts!rpc_ansistring_deleter`, `azroles!sub_180050F04`, `comsvcs!DumpLogRecord@CRMClerkBase`, `crypt32!CertDiagPrvXmlFormatUuid`, `crypt32!CertBindA`, `cryptuiwizard!sub_180007AA0`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringFreeA(void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Pointer to a pointer to the character string to free. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringFreeA(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcStringFreeW`

**Kind:** `Function` | **Ordinal:** `1538` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpcstringfreew)

The RpcStringFree function frees a character string allocated by the RPC run-time library.

- **Direct Callees:** `rpcrt4!FreeWrapper`, `rpcrt4!PerformRpcInitialization`
- **Callers (1,047 across corpus):** `aadauthhelper!PopulateJoinInfo@DeviceRegistrationStateApi`, `aadcloudap!PopulateJoinInfo@DeviceRegistrationStateApi`, `aadcloudap!UpdateAik@AikController`, `accountaccessor!sub_18002DFD4`, `accountsrt!sub_1800397D4`, `acgenral!AicpCreateBindingHandleEx`
- **Signature:** `std::int32_t CBNT_WINAPI RpcStringFreeW(void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Pointer to a pointer to the character string to free. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcStringFreeW(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcTestCancel`

**Kind:** `Function` | **Ordinal:** `1539` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-rpctestcancel)

The RpcTestCancel function checks for a cancel indication.

- **Direct Callees:** `rpcrt4!RpcServerTestCancel`
- **Signature:** `std::int32_t CBNT_WINAPI RpcTestCancel()`

- **Returns:** Note For a list of valid error codes, see RPC Return Values . It is not unusual for the RpcTestCancel function to return the value ERROR_ACCESS_DENIED. This indicates that the remote procedure call has not been canceled.
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_ACCESS_DENIED`, `RPC_S_NO_CALL_ACTIVE`, `RPC_S_CALL_IN_PROGRESS`, `RPC_S_INVALID_BINDING`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeRpcTestCancel();
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!RpcUserFree`

**Kind:** `Function` | **Ordinal:** `1540` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcndr/nf-rpcndr-rpcuserfree)

[RpcUserFree is not supported and may be altered or unavailable in the future.] RpcUserFree may be altered or unavailable.

- **Direct Callees:** `rpcrt4!I_RpcGetNDRSlot`, `rpcrt4!NdrValidateBoth`, `rpcrt4!NdrFreeTypeMemory`
- **Callers (14 across corpus):** `lsasrv!LsapExLookupNames3`, `lsasrv!LsapExLookupSids2`, `lsasrv!NegpMakeVirtualAccountToken`, `lsasrv!SspiExLookupAccountSid`, `lsasrv!LsarLookupNames`, `lsasrv!LsarLookupNames2`
- **Signature:** `void CBNT_WINAPI RpcUserFree(void* asyncHandle, void* pBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `asyncHandle` | `void*` | `in` | `8/4B` | Reserved. |
| 1 | `pBuffer` | `void*` | `in` | `8/4B` | Reserved. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::RpcRt4::InvokeRpcUserFree(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `rpcrt4!SimpleTypeAlignment`

**Kind:** `DataExport` | **Ordinal:** `1541`

Exported data global `rpcrt4!SimpleTypeAlignment` (ordinal `#1541`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1541U);
```

### `rpcrt4!SimpleTypeBufferSize`

**Kind:** `DataExport` | **Ordinal:** `1542`

Exported data global `rpcrt4!SimpleTypeBufferSize` (ordinal `#1542`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1542U);
```

### `rpcrt4!SimpleTypeMemorySize`

**Kind:** `DataExport` | **Ordinal:** `1543`

Exported data global `rpcrt4!SimpleTypeMemorySize` (ordinal `#1543`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1543U);
```

### `rpcrt4!TowerConstruct`

**Kind:** `Function` | **Ordinal:** `1544` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `Tower Construct`; delegates to `ntdll!_wcsicmp`, `rpcrt4!AllocWrapper`, `ntdll!memmove`, `rpcrt4!FreeWrapper`; invoked by `rpcrt4!BindingAndIfToTower`, `rpcrt4!ResolveEndpoint@EP_LOOKUP_DATA`.

- **Direct Callees:** `ntdll!_wcsicmp`, `rpcrt4!AllocWrapper`, `ntdll!memset`, `ntdll!memmove`, `rpcrt4!FreeWrapper`, `ntdll!_wcsnicmp`, `rpcrt4!OsfTowerConstruct`
- **Callers (2 across corpus):** `rpcrt4!BindingAndIfToTower`, `rpcrt4!ResolveEndpoint@EP_LOOKUP_DATA`
- **Signature:** `std::uint32_t CBNT_WINAPI TowerConstruct(void* arg1, void* arg2, const wchar_t* str1, std::uint8_t* src, std::uint8_t* arg5, char** arg6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |
| 2 | `str1` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying str1. |
| 3 | `src` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing src storage. |
| 4 | `arg5` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg5 storage. |
| 5 | `arg6` | `char**` | `out` | `8/4B` | Address of a pointer variable (`char**`) that receives the returned arg6. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
char* arg6Out = nullptr;
const auto res = CbNt::Layers::RpcRt4::InvokeTowerConstruct(nullptr, nullptr, L"", nullptr, nullptr, &arg6Out);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!TowerExplode`

**Kind:** `Function` | **Ordinal:** `1545` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `rpcrt4.dll` routine implementing `Tower Explode`; delegates to `rpcrt4!AllocWrapper`, `ntdll!memmove`, `rpcrt4!FreeWrapper`, `rpcrt4!OsfTowerExplode`; invoked by `rpcepmap!ept_delete_ex`, `rpcepmap!ept_insert_ex`, `rpcepmap!ept_map_auth_sd`.

- **Direct Callees:** `rpcrt4!AllocWrapper`, `ntdll!memmove`, `rpcrt4!FreeWrapper`, `rpcrt4!OsfTowerExplode`
- **Callers (5 across corpus):** `rpcepmap!ept_delete_ex`, `rpcepmap!ept_insert_ex`, `rpcepmap!ept_map_auth_sd`, `rpcrt4!ProcessNextChunk@EP_LOOKUP_DATA`, `rpcrt4!RpcMgmtEpEltInqNextA`
- **Signature:** `std::uint32_t CBNT_WINAPI TowerExplode(std::uint32_t* arg1, void* ifId, void* arg3, void** arg4, void** arg5, std::uint64_t* arg6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `ifId` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing if id storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg4. |
| 4 | `arg5` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg5. |
| 5 | `arg6` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg6 storage. |

- **Returns:** `std::uint32_t`: Win32/RPC/DNS status code (`0` = `ERROR_SUCCESS`) or boolean/count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
void* arg4Out = nullptr;
void* arg5Out = nullptr;
std::uint64_t arg6Val{};
const auto res = CbNt::Layers::RpcRt4::InvokeTowerExplode(&arg1Val, nullptr, nullptr, &arg4Out, &arg5Out, &arg6Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!UuidCompare`

**Kind:** `Function` | **Ordinal:** `1546` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidcompare)

An application calls the UuidCompare function to compare two UUID s and determine their order. The returned value gives the order.

- **Direct Callees:** `rpcrt4!IsNullUuid@RPC_UUID`, `ntdll!memcmp`
- **Callers (45 across corpus):** `appidpolicyengineapi!sub_180010FB4`, `applockercsp!$_Insert_hint@AEAU?$pair@$$CBU_GUID`, `applockercsp!$_Insert_hint@AEAU?$pair@QEBVCId@PolicyModel`, `applockercsp!$_Insert_nohint@AEAU?$pair@$$CBU_GUID`
- **Signature:** `std::int32_t CBNT_WINAPI UuidCompare(void* uuid1, void* uuid2, std::int32_t* status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid1` | `void*` | `in` | `8/4B` | Pointer to a UUID . This UUID is compared with the UUID specified in the Uuid2 parameter. |
| 1 | `uuid2` | `void*` | `in` | `8/4B` | Pointer to a UUID . This UUID is compared with the UUID specified in the Uuid1 parameter. |
| 2 | `status` | `std::int32_t*` | `in` | `8/4B` | Returns any errors that may occur, and will typically be set by the function to RPC_S_OK upon return. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t statusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeUuidCompare(nullptr, nullptr, &statusVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidCreate`

**Kind:** `Function` | **Ordinal:** `1547` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidcreate)

The UuidCreate function creates a new UUID .

- **Direct Callees:** `bcryptprimitives!ProcessPrng`
- **Callers (888 across corpus):** `aadauthhelper!CreateGuid@StringUtility`, `aadcloudap!0CorrelationId`, `aadcloudap!ConstructCredentialKey`, `aadcloudap!CreateGuid`, `aadcloudap!CreateGuid@StringUtility`, `aadwamextension!CreateGuid@StringUtility`
- **Signature:** `std::int32_t CBNT_WINAPI UuidCreate(void* uuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `void*` | `in` | `8/4B` | Returns a pointer to the created UUID . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidCreate(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidCreateNil`

**Kind:** `Function` | **Ordinal:** `1548` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidcreatenil)

The UuidCreateNil function creates a nil-valued UUID .

- **Callers (11 across corpus):** `edputil!sub_180016D00`, `efswrt!GetRevocationInfo`, `localspl!0INIJOB`, `netsetupengine!NetSetupGetOrCreateIdFromProperties`, `nshipsec!sub_1800120F0`, `nshipsec!sub_18003F598`
- **Signature:** `std::int32_t CBNT_WINAPI UuidCreateNil(void* nilUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nilUuid` | `void*` | `in` | `8/4B` | Returns a nil-valued UUID . |

- **Returns:** Returns RPC_S_OK. Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidCreateNil(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidCreateSequential`

**Kind:** `Function` | **Ordinal:** `1549` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidcreatesequential)

The UuidCreateSequential function creates a new UUID .

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!UuidGetValues`
- **Callers (25 across corpus):** `comsvcs!GetPtrToLocalMachineGuid@CSecurity`, `comsvcs!MarshalEnvoy@CSecurity`, `correngine!Create@CEventWriter`, `dcsvc!sub_1800DFF80`, `dnsapi!Dns_CreateSecurityContext`, `dnsapi!Dns_InitializeSecurityPackage`
- **Signature:** `std::int32_t CBNT_WINAPI UuidCreateSequential(void* uuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `void*` | `in` | `8/4B` | Returns a pointer to the created UUID . |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidCreateSequential(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidEqual`

**Kind:** `Function` | **Ordinal:** `1550` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidequal)

An application calls the UuidEqual function to compare two UUID s and determine whether they are equal.

- **Direct Callees:** `rpcrt4!IsNullUuid@RPC_UUID`
- **Callers (89 across corpus):** `audiosrv!PowerSettingChanged@CAudioSrv`, `certpoleng!FindProvFromGUID@CProviderRegistrationCache`, `certpoleng!IntGetCertificateForCaller@CProviderRegistration`, `certpoleng!IntGetTrustAnchors@CProviderRegistrationCache`, `certpoleng!IntMapUserCredsToProvider@CProviderRegistrationC`, `certpoleng!IntValidateCertificate@CProviderRegistrationCach`
- **Signature:** `std::int32_t CBNT_WINAPI UuidEqual(void* uuid1, void* uuid2, std::int32_t* status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid1` | `void*` | `in` | `8/4B` | Pointer to a UUID . This UUID is compared with the UUID specified in the Uuid2 parameter. |
| 1 | `uuid2` | `void*` | `in` | `8/4B` | Pointer to a UUID . This UUID is compared with the UUID specified in the Uuid1 parameter. |
| 2 | `status` | `std::int32_t*` | `in` | `8/4B` | Returns RPC_S_OK. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t statusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeUuidEqual(nullptr, nullptr, &statusVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidFromStringA`

**Kind:** `Function` | **Ordinal:** `1551` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidfromstringa)

The UuidFromString function converts a string to a UUID .

- **Direct Callees:** `rpcrt4!Attach@CHeapUnicode`, `rpcrt4!ConvertFromString@RPC_UUID`, `ntdll!RtlFreeAnsiString`, `rpcrt4!PerformRpcInitialization`, `rpcrt4!1CHeapUnicode`
- **Callers (47 across corpus):** `cdpsvc!0BinaryCallback@CDPComBinaryHost`, `doclient!StringToGuid`, `domiprov!StringToGuid`, `mprddm!sub_180048E90`, `msdtcprx!sub_180008970`, `msdtcprx!sub_180013DE0`
- **Signature:** `std::int32_t CBNT_WINAPI UuidFromStringA(std::uint8_t* stringUuid, void* uuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringUuid` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a string representation of a UUID . |
| 1 | `uuid` | `void*` | `in` | `8/4B` | Returns a pointer to a UUID in binary form. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_UUID`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidFromStringA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidFromStringW`

**Kind:** `Function` | **Ordinal:** `1552` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidfromstringw)

The UuidFromString function converts a string to a UUID .

- **Direct Callees:** `rpcrt4!ConvertFromString@RPC_UUID`
- **Callers (441 across corpus):** `aadauthhelper!0CorrelationId`, `aadauthhelper!Discover@DiscoverApi`, `aadauthhelper!GetUserIdPrefix@FidoSessionHelper`, `aadauthhelper!Load@NgcStatusStorage`, `aadcloudap!0CorrelationId`, `aadcloudap!Discover@DiscoverApi`
- **Signature:** `std::int32_t CBNT_WINAPI UuidFromStringW(std::uint16_t* stringUuid, void* uuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stringUuid` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a string representation of a UUID . |
| 1 | `uuid` | `void*` | `in` | `8/4B` | Returns a pointer to a UUID in binary form. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_INVALID_STRING_UUID`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidFromStringW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidHash`

**Kind:** `Function` | **Ordinal:** `1553` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidhash)

An application calls the UuidHash function to generate a hash value for a specified UUID .

- **Callers (32 across corpus):** `energy!$?RU_GUID`, `lsasrv!$?RU_GUID`, `microsoft.bluetooth.service!sub_180295624`, `mitigationclient!BuildLatestMitigationIdToLogMap@?$MitigationLog@`, `mitigationclient!ConvertMitigationToFlightIdHash@StringUtils`
- **Signature:** `std::uint16_t CBNT_WINAPI UuidHash(void* uuid, std::int32_t* status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `void*` | `in` | `8/4B` | UUID for which a hash value is created. |
| 1 | `status` | `std::int32_t*` | `in` | `8/4B` | Returns RPC_S_OK. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t statusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeUuidHash(nullptr, &statusVal);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `rpcrt4!UuidIsNil`

**Kind:** `Function` | **Ordinal:** `1554` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidisnil)

An application calls the UuidIsNil function to determine whether the specified UUID is a nil-valued UUID .

- **Callers (53 across corpus):** `aadauthhelper!IsKeyIdEmpty@NgcStatusStorage`, `aadcloudap!IsKeyIdEmpty@NgcStatusStorage`, `brokerlib!Insert@BrokeredEventTable@Broker`, `certenroll!IsKeyIdEmpty@NgcStatusStorage`, `credprovs!IsKeyIdEmpty@NgcStatusStorage`, `crypt32!CertDiagPrvFormatAttr`
- **Signature:** `std::int32_t CBNT_WINAPI UuidIsNil(void* uuid, std::int32_t* status)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `void*` | `in` | `8/4B` | UUID to test for nil value. |
| 1 | `status` | `std::int32_t*` | `in` | `8/4B` | Returns RPC_S_OK. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t statusVal{};
const auto res = CbNt::Layers::RpcRt4::InvokeUuidIsNil(nullptr, &statusVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidToStringA`

**Kind:** `Function` | **Ordinal:** `1555` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidtostringa)

The UuidToString function converts a UUID to a string.

- **Direct Callees:** `rpcrt4!PerformRpcInitialization`, `rpcrt4!ConvertToString@RPC_UUID`, `rpcrt4!W2AAttachHelper`
- **Callers (51 across corpus):** `appcontracts!BeginLaunch@RemoteApplicationContractExecutable`, `azroles!sub_180050F04`, `comsvcs!DumpLogRecord@CRMClerkBase`, `crypt32!CertDiagPrvXmlFormatUuid`, `cryptuiwizard!sub_180007AA0`, `logoncli!NetpDcBuildRelativeDnsName`
- **Signature:** `std::int32_t CBNT_WINAPI UuidToStringA(const void* uuid, void* stringUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `const void*` | `in` | `8/4B` | Pointer to a binary UUID . |
| 1 | `stringUuid` | `void*` | `out` | `8/4B` | Pointer to the null-terminated string into which the UUID specified in the Uuid parameter will be placed. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidToStringA(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!UuidToStringW`

**Kind:** `Function` | **Ordinal:** `1556` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcdce/nf-rpcdce-uuidtostringw)

The UuidToString function converts a UUID to a string.

- **Direct Callees:** `rpcrt4!AllocWrapper`, `rpcrt4!ConvertToString@RPC_UUID`, `rpcrt4!PerformRpcInitialization`
- **Callers (468 across corpus):** `aadauthhelper!PopulateJoinInfo@DeviceRegistrationStateApi`, `aadcloudap!PopulateJoinInfo@DeviceRegistrationStateApi`, `aadcloudap!UpdateAik@AikController`, `advapi32!SddlpUuidToString`, `apmon!CreateWFDControl@NWsdUtil@Ncd`, `apmon!GeneratePortName@IppMon`
- **Signature:** `std::int32_t CBNT_WINAPI UuidToStringW(const void* uuid, void* stringUuid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uuid` | `const void*` | `in` | `8/4B` | Pointer to a binary UUID . |
| 1 | `stringUuid` | `void*` | `out` | `8/4B` | Pointer to the null-terminated string into which the UUID specified in the Uuid parameter will be placed. |

- **Returns:** Note For a list of valid error codes, see RPC Return Values .
- **Possible Error / Status Codes:** `RPC_S_OK`, `RPC_S_OUT_OF_MEMORY`, `ERROR_SUCCESS`, `ERROR_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::RpcRt4::InvokeUuidToStringW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `rpcrt4!pfnFreeRoutines`

**Kind:** `DataExport` | **Ordinal:** `1018`

Exported data global `rpcrt4!pfnFreeRoutines` (ordinal `#1018`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1018U);
```

### `rpcrt4!pfnMarshallRoutines`

**Kind:** `DataExport` | **Ordinal:** `1019`

Exported data global `rpcrt4!pfnMarshallRoutines` (ordinal `#1019`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1019U);
```

### `rpcrt4!pfnSizeRoutines`

**Kind:** `DataExport` | **Ordinal:** `1020`

Exported data global `rpcrt4!pfnSizeRoutines` (ordinal `#1020`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1020U);
```

### `rpcrt4!pfnUnmarshallRoutines`

**Kind:** `DataExport` | **Ordinal:** `1021`

Exported data global `rpcrt4!pfnUnmarshallRoutines` (ordinal `#1021`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::RpcRt4::kExports, 1021U);
```
