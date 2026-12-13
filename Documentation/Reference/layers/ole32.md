# CBNT Tier 3 `ole32.dll` Reference (`Ole32Exports.h` — `557` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `ole32.dll` (`CbNt::Layers::Ole32`).

**Total Documented Entries:** `557` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `ole32!Ordinal_800`

**Kind:** `OrdinalOnly` | **Ordinal:** `800` | **RVA:** `0x37CC0` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves clipboard broker within the OLE compound/automation (exported by ordinal `#800`; PDB symbol `OleGetClipboardBroker`); delegates to `ole32!ClipboardBrokerFactory::GetInstance`, `ole32!OleClipboardTracing::CClipboardBroker_OleGetClipboardBro`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ole32!ClipboardBrokerFactory::GetInstance`, `ole32!OleClipboardTracing::CClipboardBroker_OleGetClipboardBro`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_800(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_800(&outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_801`

**Kind:** `OrdinalOnly` | **Ordinal:** `801` | **RVA:** `0x42B20` | **CC:** `stdcall` | **x86 stack:** `0B`

Executes OLE compound/automation `rundown clipboard broker` operation in `ole32.dll` (exported by ordinal `#801`; PDB symbol `OleRundownClipboardBroker`); delegates to `ole32!ClipboardBrokerFactory::Shutdown`, `ole32!OleClipboardTracing::CClipboardBroker_OleRundownClipboar`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ole32!ClipboardBrokerFactory::Shutdown`, `ole32!OleClipboardTracing::CClipboardBroker_OleRundownClipboar`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_801()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_801();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_803`

**Kind:** `OrdinalOnly` | **Ordinal:** `803` | **RVA:** `0x37840` | **CC:** `stdcall` | **x86 stack:** `0B`

Initializes clipboard broker within the OLE compound/automation (exported by ordinal `#803`; PDB symbol `OleInitClipboardBroker`); delegates to `ole32!OleClipboardTracing::CClipboardBroker_OleInitClipboardBr`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ole32!OleClipboardTracing::CClipboardBroker_OleInitClipboardBr`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_803()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_803();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_804`

**Kind:** `OrdinalOnly` | **Ordinal:** `804` | **RVA:** `0x89070` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves session clipboard broker within the OLE compound/automation (exported by ordinal `#804`; PDB symbol `OleGetSessionClipboardBroker`); delegates to `ole32!GetSessionClipboardBroker`, `ole32!OleClipboardTracing::CClipboardBroker_OleGetSessionClipb`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ole32!GetSessionClipboardBroker`, `ole32!OleClipboardTracing::CClipboardBroker_OleGetSessionClipb`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_804(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_804(&outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_820`

**Kind:** `OrdinalOnly` | **Ordinal:** `820` | **RVA:** `0x93A40` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers drop target internal within the OLE compound/automation (exported by ordinal `#820`; PDB symbol `OleRegisterDropTargetInternal`); delegates to `ole32!McGenEventWrite_EventWriteTransfer`, `combase!InternalIsApartmentInitialized`, `combase!CoVrfShouldCallOleInit`, `ole32!RegisterOLEAtoms`.

- **Internal Behavior / Modes:** Executes 6 conditional branch(es) and 0 loop(s) across ~54 decompiled lines.
- **Direct Callees:** `ole32!McGenEventWrite_EventWriteTransfer`, `combase!InternalIsApartmentInitialized`, `combase!CoVrfShouldCallOleInit`, `ole32!RegisterOLEAtoms`, `ole32!InitializeAndReadIsAppContainer`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `ole32!OleCreateHostedDragDropBroker`, `ole32!RegisterDragDropImpl`, `ole32!McTemplateU0d_EventWriteTransfer`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_820(HWND window, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `window` | `HWND` | `in` | `8/4B` | Handle (`HWND`) identifying the target window. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_820(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_821`

**Kind:** `OrdinalOnly` | **Ordinal:** `821` | **RVA:** `0x93B70` | **CC:** `stdcall` | **x86 stack:** `4B`

Revokes drop target internal within the OLE compound/automation (exported by ordinal `#821`; PDB symbol `OleRevokeDropTargetInternal`); delegates to `ole32!McGenEventWrite_EventWriteTransfer`, `combase!InternalIsApartmentInitialized`, `combase!CoVrfShouldCallOleInit`, `ole32!RegisterOLEAtoms`.

- **Internal Behavior / Modes:** Executes 6 conditional branch(es) and 0 loop(s) across ~49 decompiled lines.
- **Direct Callees:** `ole32!McGenEventWrite_EventWriteTransfer`, `combase!InternalIsApartmentInitialized`, `combase!CoVrfShouldCallOleInit`, `ole32!RegisterOLEAtoms`, `ole32!InitializeAndReadIsAppContainer`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `ole32!OleCreateHostedDragDropBroker`, `ole32!RevokeDragDropImpl`, `ole32!McTemplateU0d_EventWriteTransfer`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_821(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_821(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_822`

**Kind:** `OrdinalOnly` | **Ordinal:** `822` | **RVA:** `0x93A10` | **CC:** `stdcall` | **x86 stack:** `12B`

Creates drag operation internal within the OLE compound/automation (exported by ordinal `#822`; PDB symbol `OleCreateDragOperationInternal`); delegates to `ole32!OleStartDragOperationInternal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!OleStartDragOperationInternal`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_822(void* context, std::uint32_t flags, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_822(nullptr, 0U, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!Ordinal_823`

**Kind:** `OrdinalOnly` | **Ordinal:** `823` | **RVA:** `0x93C90` | **CC:** `stdcall` | **x86 stack:** `20B`

Starts drag operation internal within the OLE compound/automation (exported by ordinal `#823`; PDB symbol `OleStartDragOperationInternal`); delegates to `ole32!McGenEventWrite_EventWriteTransfer`, `ole32!RegisterOLEAtoms`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `combase!CoGetCallContext`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!McGenEventWrite_EventWriteTransfer`, `ole32!RegisterOLEAtoms`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `combase!CoGetCallContext`, `kernelbase!OpenProcessToken`, `kernelbase!DuplicateToken`, `kernelbase!GetLastError`, `kernelbase!CloseHandle`, `ole32!IsContainerDragOperation`, `ole32!Microsoft::WRL::Details::MakeAndInitialize<...>`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (2 across corpus):** `dataexchange!DragDropContainerProxy::OnHostDragEnter`, `ole32!OleCreateDragOperationInternal`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_823(void* context, std::int32_t value, const void* inputBuffer, void** outPointer, std::uintptr_t param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 4 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOrdinal_823(nullptr, 0, nullptr, &outPointerOut, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!BindMoniker`

**Kind:** `Function` | **Ordinal:** `836` | **RVA:** `0x38DE0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-bindmoniker)

Locates an object by means of its moniker, activates the object if it is inactive, and retrieves a pointer to the specified interface on that object.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidInterface`, `ole32!CBindCtx::Create`
- **Callers (7 across corpus):** `jscript!GetObjectFromMoniker`, `jscript9!ScriptSite::GetObjectFromMoniker`, `jscript9legacy!ScriptSite::GetObjectFromMoniker`, `ole32!wCreateFromFileEx`, `ole32!wCreateLinkEx`, `ole32!OleCreateLinkFromDataEx`
- **Signature:** `std::int32_t CBNT_WINAPI BindMoniker(void* pmk, std::uint32_t grfOpt, const GUID* iidResult, void** ppvResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmk` | `void*` | `in` | `8/4B` | A pointer to the object's moniker. See IMoniker . |
| 1 | `grfOpt` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use and must be 0. |
| 2 | `iidResult` | `const GUID*` | `in` | `8/4B` | The interface identifier to be used to communicate with the object. |
| 3 | `ppvResult` | `void**` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in iidResult . |

- **Returns:** This function can return the following error codes, or any of the error values returned by the IMoniker::BindToObject method.
- **Possible Error / Status Codes:** `S_OK`, `MK_E_NOOBJECT`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
void* ppvResultOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeBindMoniker(nullptr, 0U, nullptr, &ppvResultOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `837` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.CLIPFORMAT_UserFree` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_userfree)

Frees resources on the server side when called by RPC stub files. (Forwarded directly from `ole32!CLIPFORMAT_UserFree` to `COMBASE.CLIPFORMAT_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserFree`; Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Direct Callees:** `combase!CLIPFORMAT_UserFree`
- **Signature:** `void CBNT_WINAPI CLIPFORMAT_UserFree(std::uint32_t* rpcFlags, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CLIPFORMAT_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `838` | **CC:** `stdcall` | **Forwards to:** `COMBASE.CLIPFORMAT_UserFree64` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_userfree64)

Frees resources on the server side when called by RPC stub files. (Forwarded directly from `ole32!CLIPFORMAT_UserFree64` to `COMBASE.CLIPFORMAT_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserFree64`; Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Direct Callees:** `combase!CLIPFORMAT_UserFree64`
- **Signature:** `void CBNT_WINAPI CLIPFORMAT_UserFree64(std::uint32_t* rpcFlags, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CLIPFORMAT_UserFreeExt`

**Kind:** `Function` | **Ordinal:** `805` | **RVA:** `0xC6650` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `CLIPFORMAT` handle/value (extended wire marshaling entry); delegates to `combase!CLIPFORMAT_UserFree` (frees resources on the server side when called by RPC stub files).

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!CLIPFORMAT_UserFree`
- **Callers (1 across corpus):** `oleaut32!CLIPFORMAT_UserFree`
- **Signature:** `void CBNT_WINAPI CLIPFORMAT_UserFreeExt(std::uint32_t* rpcFlags, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserFreeExt(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CLIPFORMAT_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `839` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.CLIPFORMAT_UserMarshal` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_usermarshal)

Marshals a CLIPFORMAT object into the RPC buffer. (Forwarded directly from `ole32!CLIPFORMAT_UserMarshal` to `COMBASE.CLIPFORMAT_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserMarshal`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `840` | **CC:** `stdcall` | **Forwards to:** `COMBASE.CLIPFORMAT_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `CLIPFORMAT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `combase!REMOTE_CALL`, `user32!GetClipboardFormatNameW`; reaches syscall(s) `NtUserGetClipboardFormatName`. (Forwarded directly from `ole32!CLIPFORMAT_UserMarshal64` to `COMBASE.CLIPFORMAT_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserMarshal64`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserMarshalExt`

**Kind:** `Function` | **Ordinal:** `806` | **RVA:** `0xC6670` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `CLIPFORMAT` handle/value (extended wire marshaling entry); delegates to `combase!CLIPFORMAT_UserMarshal` (marshals a CLIPFORMAT object into the RPC buffer); reaches syscall(s) `NtUserGetClipboardFormatName`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CLIPFORMAT_UserMarshal`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (1 across corpus):** `oleaut32!CLIPFORMAT_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserMarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `841` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.CLIPFORMAT_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `CLIPFORMAT` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserGetClipboardFormatName`. (Forwarded directly from `ole32!CLIPFORMAT_UserSize` to `COMBASE.CLIPFORMAT_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserSize`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Signature:** `std::uint32_t CBNT_WINAPI CLIPFORMAT_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `842` | **CC:** `stdcall` | **Forwards to:** `COMBASE.CLIPFORMAT_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `CLIPFORMAT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `combase!REMOTE_CALL`, `rpcrt4!RpcRaiseException`; reaches syscall(s) `NtUserGetClipboardFormatName`. (Forwarded directly from `ole32!CLIPFORMAT_UserSize64` to `COMBASE.CLIPFORMAT_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserSize64`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Signature:** `std::uint32_t CBNT_WINAPI CLIPFORMAT_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserSizeExt`

**Kind:** `Function` | **Ordinal:** `807` | **RVA:** `0xC6690` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `CLIPFORMAT` handle/value (extended wire marshaling entry); delegates to `combase!CLIPFORMAT_UserSize`; reaches syscall(s) `NtUserGetClipboardFormatName`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CLIPFORMAT_UserSize`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (1 across corpus):** `oleaut32!CLIPFORMAT_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI CLIPFORMAT_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserSizeExt(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `843` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.CLIPFORMAT_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `CLIPFORMAT` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserRegisterWindowMessage`. (Forwarded directly from `ole32!CLIPFORMAT_UserUnmarshal` to `COMBASE.CLIPFORMAT_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserUnmarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserUnmarshal`
- **Syscall Reach:** `NtUserRegisterWindowMessage`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `844` | **CC:** `stdcall` | **Forwards to:** `COMBASE.CLIPFORMAT_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `CLIPFORMAT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserRegisterWindowMessage`. (Forwarded directly from `ole32!CLIPFORMAT_UserUnmarshal64` to `COMBASE.CLIPFORMAT_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLIPFORMAT_UserUnmarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLIPFORMAT_UserUnmarshal64`
- **Syscall Reach:** `NtUserRegisterWindowMessage`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLIPFORMAT_UserUnmarshalExt`

**Kind:** `Function` | **Ordinal:** `808` | **RVA:** `0xC66B0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `CLIPFORMAT` handle/value (extended wire marshaling entry); delegates to `combase!CLIPFORMAT_UserUnmarshal`; reaches syscall(s) `NtUserRegisterWindowMessage`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CLIPFORMAT_UserUnmarshal`
- **Syscall Reach:** `NtUserRegisterWindowMessage`
- **Callers (1 across corpus):** `oleaut32!CLIPFORMAT_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeCLIPFORMAT_UserUnmarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CLSIDFromOle1Class`

**Kind:** `Forwarded` | **Ordinal:** `845` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CLSIDFromOle1Class`

Executes Modern COM/WinRT runtime `clsid from ole1 class` operation in `combase.dll`; delegates to `combase!wCLSIDFromOle1Class`. (Forwarded directly from `ole32!CLSIDFromOle1Class` to `api-ms-win-core-com-private-l1-1-1.CLSIDFromOle1Class`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLSIDFromOle1Class`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLSIDFromOle1Class`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromOle1Class(wchar_t* str, void* clsid, std::int32_t fForceAssign)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for str. |
| 1 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 2 | `fForceAssign` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying force assign. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_CLASSSTRING`
```cpp
wchar_t strBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCLSIDFromOle1Class(strBuf, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CLSIDFromProgID`

**Kind:** `Forwarded` | **Ordinal:** `846` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CLSIDFromProgID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromprogid)

Looks up a CLSID in the registry, given a ProgID. (Forwarded directly from `ole32!CLSIDFromProgID` to `api-ms-win-core-com-l1-1-0.CLSIDFromProgID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLSIDFromProgID`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLSIDFromProgID`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromProgID(const wchar_t* progID, GUID* clsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `progID` | `const wchar_t*` | `in` | `8/4B` | A pointer to the ProgID whose CLSID is requested. |
| 1 | `clsid` | `GUID*` | `out` | `8/4B` | Receives a pointer to the retrieved CLSID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_CLASSSTRING`, `REGDB_E_WRITEREGDB`, `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCLSIDFromProgID(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CLSIDFromProgIDEx`

**Kind:** `Forwarded` | **Ordinal:** `847` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-2.CLSIDFromProgIDEx` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromprogidex)

Triggers automatic installation if the COMClassStore policy is enabled. This is analogous to the behavior of CoCreateInstance when neither CLSCTX_ENABLE_CODE_DOWNLOAD nor CLSCTX_NO_CODE_DOWNLOAD are specified. (Forwarded directly from `ole32!CLSIDFromProgIDEx` to `api-ms-win-core-com-l1-1-2.CLSIDFromProgIDEx`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLSIDFromProgIDEx`; Executes 1 conditional branch(es) and 0 loop(s) across ~20 decompiled lines.
- **Direct Callees:** `combase!CLSIDFromProgIDEx`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromProgIDEx(const wchar_t* progID, GUID* clsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `progID` | `const wchar_t*` | `in` | `8/4B` | A pointer to the ProgID whose CLSID is requested. |
| 1 | `clsid` | `GUID*` | `out` | `8/4B` | Receives a pointer to the retrieved CLSID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_CLASSSTRING`, `REGDB_E_WRITEREGDB`, `E_INVALIDARG`, `E_UNEXPECTED`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCLSIDFromProgIDEx(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CLSIDFromString`

**Kind:** `Forwarded` | **Ordinal:** `848` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CLSIDFromString` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromstring)

Converts a string generated by the StringFromCLSID function back into the original CLSID. (Forwarded directly from `ole32!CLSIDFromString` to `api-ms-win-core-com-l1-1-0.CLSIDFromString`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CLSIDFromString`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CLSIDFromString`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromString(const wchar_t* str, GUID* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str` | `const wchar_t*` | `in` | `8/4B` | The zero terminated string representation of the CLSID or the ProgID or NULL . |
| 1 | `pclsid` | `GUID*` | `out` | `8/4B` | A pointer to the CLSID. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_CLASSSTRING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCLSIDFromString(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer2_Connect`

**Kind:** `Forwarded` | **Ordinal:** `849` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Connect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_connect)

[CStdAsyncStubBuffer2_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub. (Forwarded directly from `ole32!CStdAsyncStubBuffer2_Connect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Connect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer2_Connect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer2_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer2_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer2_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer2_Disconnect`

**Kind:** `Forwarded` | **Ordinal:** `850` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Disconnect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_disconnect)

[CStdAsyncStubBuffer2_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub. (Forwarded directly from `ole32!CStdAsyncStubBuffer2_Disconnect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Disconnect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer2_Disconnect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer2_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdAsyncStubBuffer2_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer2_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CStdAsyncStubBuffer2_Release`

**Kind:** `Forwarded` | **Ordinal:** `851` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Release` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_release)

[CStdAsyncStubBuffer2_Release is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Release method. (Forwarded directly from `ole32!CStdAsyncStubBuffer2_Release` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer2_Release`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer2_Release`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer2_Release`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer2_Release(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer2_Release(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer_AddRef`

**Kind:** `Forwarded` | **Ordinal:** `852` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_AddRef` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_addref)

[CStdAsyncStubBuffer_AddRef is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::AddRef method. (Forwarded directly from `ole32!CStdAsyncStubBuffer_AddRef` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_AddRef`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_AddRef`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_AddRef`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer_AddRef(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_AddRef(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer_Connect`

**Kind:** `Forwarded` | **Ordinal:** `853` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Connect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_connect)

[CStdAsyncStubBuffer_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub. (Forwarded directly from `ole32!CStdAsyncStubBuffer_Connect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Connect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_Connect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer_Disconnect`

**Kind:** `Forwarded` | **Ordinal:** `854` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Disconnect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_disconnect)

[CStdAsyncStubBuffer_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub. (Forwarded directly from `ole32!CStdAsyncStubBuffer_Disconnect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Disconnect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_Disconnect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdAsyncStubBuffer_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CStdAsyncStubBuffer_Invoke`

**Kind:** `Forwarded` | **Ordinal:** `855` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Invoke` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_invoke)

[CStdAsyncStubBuffer_Invoke is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Invoke method. (Forwarded directly from `ole32!CStdAsyncStubBuffer_Invoke` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Invoke`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_Invoke`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_Invoke`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer_Invoke(void* pthis, void* prpcmsg, void* pRpcChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `prpcmsg` | `void*` | `in` | `8/4B` | Pointer to the RPCOLEMESSAGE structure. On input, the structure contains the marshalled input parameters. On output, the structure contains the marshalled output and return values. |
| 2 | `pRpcChannelBuffer` | `void*` | `in` | `8/4B` | Interface pointer to an IRpcChannelBuffer object. Channel used for communication between the client and server. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`, `RPC_S_UNSUPPORTED_TRANS_SYN`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_Invoke(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer_QueryInterface`

**Kind:** `Forwarded` | **Ordinal:** `856` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_QueryInterface` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_queryinterface)

[CStdAsyncStubBuffer_QueryInterface is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::QueryInterface method. (Forwarded directly from `ole32!CStdAsyncStubBuffer_QueryInterface` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_QueryInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_QueryInterface`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_QueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer_QueryInterface(void* pthis, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or NULL when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdAsyncStubBuffer_Release`

**Kind:** `Forwarded` | **Ordinal:** `857` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Release` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_release)

[CStdAsyncStubBuffer_Release is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Release method. (Forwarded directly from `ole32!CStdAsyncStubBuffer_Release` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdAsyncStubBuffer_Release`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdAsyncStubBuffer_Release`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdAsyncStubBuffer_Release`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer_Release(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdAsyncStubBuffer_Release(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CStdStubBuffer2_Connect`

**Kind:** `Forwarded` | **Ordinal:** `858` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Connect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_connect)

[CStdStubBuffer2_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub. (Forwarded directly from `ole32!CStdStubBuffer2_Connect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Connect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdStubBuffer2_Connect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdStubBuffer2_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer2_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdStubBuffer2_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CStdStubBuffer2_CountRefs`

**Kind:** `Forwarded` | **Ordinal:** `859` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_CountRefs` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_countrefs)

[CStdStubBuffer2_CountRefs is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::CountRefs method. (Forwarded directly from `ole32!CStdStubBuffer2_CountRefs` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_CountRefs`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdStubBuffer2_CountRefs`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdStubBuffer2_CountRefs`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer2_CountRefs(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns the number of server objects connected to the stub.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCStdStubBuffer2_CountRefs(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CStdStubBuffer2_Disconnect`

**Kind:** `Forwarded` | **Ordinal:** `860` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Disconnect` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_disconnect)

[CStdStubBuffer2_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub. (Forwarded directly from `ole32!CStdStubBuffer2_Disconnect` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_Disconnect`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdStubBuffer2_Disconnect`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CStdStubBuffer2_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdStubBuffer2_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCStdStubBuffer2_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CStdStubBuffer2_QueryInterface`

**Kind:** `Forwarded` | **Ordinal:** `861` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_QueryInterface` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_queryinterface)

[CStdStubBuffer2_QueryInterface is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::QueryInterface method. (Forwarded directly from `ole32!CStdStubBuffer2_QueryInterface` to `api-ms-win-core-com-midlproxystub-l1-1-0.CStdStubBuffer2_QueryInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CStdStubBuffer2_QueryInterface`; Executes 2 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `combase!CStdStubBuffer2_QueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer2_QueryInterface(void* objectContext, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or NULL when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCStdStubBuffer2_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CheckInitDde`

**Kind:** `Function` | **Ordinal:** `862` | **RVA:** `0x1B810` | **CC:** `stdcall` | **x86 stack:** `4B`

Checks init dde within the OLE/COM runtime; delegates to `ole32!COleStaticMutexSem::Request`, `ole32!DDELibMain`, `ole32!COleStaticMutexSem::Release`, `combase!InternalTlsAllocData`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!COleStaticMutexSem::Request`, `ole32!DDELibMain`, `ole32!COleStaticMutexSem::Release`, `combase!InternalTlsAllocData`, `ole32!CreateCommonDdeWindow`
- **Callers (3 across corpus):** `combase!EnsureObjServerCreated`, `ole32!CRunningObjectTable::Register`, `ole32!OleInitializeEx`
- **Signature:** `std::int32_t CBNT_WINAPI CheckInitDde(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OLE1DDE_DISABLED`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCheckInitDde(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CleanROTForApartment`

**Kind:** `Function` | **Ordinal:** `863` | **RVA:** `0xECF0` | **CC:** `stdcall` | **x86 stack:** `0B`

Cleans rot for apartment within the OLE/COM runtime; delegates to `ole32!GetCurrentApartmentId`, `ole32!CRunningObjectTable::CleanupApartment`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!GetCurrentApartmentId`, `ole32!CRunningObjectTable::CleanupApartment`
- **Callers (1 across corpus):** `combase!ObjectMethodExceptionHandlingAction<<lambda_db4e5aaa`
- **Signature:** `void CBNT_WINAPI CleanROTForApartment()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCleanROTForApartment(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ClipboardProcessUninitialize`

**Kind:** `Function` | **Ordinal:** `809` | **RVA:** `0x89E0` | **CC:** `stdcall` | **x86 stack:** `0B`

Executes OLE/COM runtime `clipboard process uninitialize` operation in `ole32.dll`; delegates to `ole32!COleStaticMutexSem::Request`, `ole32!OleClipboardTracing::ClipboardProcessUninitializeEtw`, `ole32!COleStaticMutexSem::Release`, `user32!UnregisterClassW`; reaches syscall(s) `NtUserUnregisterClass`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ole32!COleStaticMutexSem::Request`, `ole32!OleClipboardTracing::ClipboardProcessUninitializeEtw`, `ole32!COleStaticMutexSem::Release`, `user32!UnregisterClassW`
- **Syscall Reach:** `NtUserUnregisterClass`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (1 across corpus):** `combase!ProcessUninitialize`
- **Signature:** `void CBNT_WINAPI ClipboardProcessUninitialize()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeClipboardProcessUninitialize(); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoAddRefServerProcess`

**Kind:** `Forwarded` | **Ordinal:** `864` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoAddRefServerProcess` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coaddrefserverprocess)

Increments a global per-process reference count. (Forwarded directly from `ole32!CoAddRefServerProcess` to `api-ms-win-core-com-l1-1-0.CoAddRefServerProcess`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoAddRefServerProcess`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoAddRefServerProcess`
- **Signature:** `std::uint32_t CBNT_WINAPI CoAddRefServerProcess()`

- **Returns:** The current reference count.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoAddRefServerProcess();
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoAicGetTokenForCOM`

**Kind:** `Function` | **Ordinal:** `865` | **RVA:** `0x4AFE0` | **CC:** `stdcall` | **x86 stack:** `48B`

Executes COM runtime `aic get token for com` operation in `ole32.dll`; delegates to `ole32!AicGetTokenForCOM`.

- **Internal Behavior / Modes:** Straight-line execution (~31 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!AicGetTokenForCOM`
- **Callers (1 across corpus):** `rpcss!ActivateFromPropertiesPreamble`
- **Signature:** `std::uintptr_t CBNT_WINAPI CoAicGetTokenForCOM(void* hwndParent, const wchar_t* desktop, void* guid, const wchar_t* friendlyName, const wchar_t* serverBinary, const wchar_t* iconReference, const wchar_t* requestorPath, std::uint32_t dwRunLevel, std::uint32_t dwClientFlags, std::int32_t fAdjustTokenSD, HANDLE hTokenIn, void** phNewToken)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hwndParent` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing hwnd parent storage. |
| 1 | `desktop` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying desktop. |
| 2 | `guid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing guid storage. |
| 3 | `friendlyName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying friendly name. |
| 4 | `serverBinary` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying server binary. |
| 5 | `iconReference` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying icon reference. |
| 6 | `requestorPath` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying requestor path. |
| 7 | `dwRunLevel` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying run level. |
| 8 | `dwClientFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling client flags behavior. |
| 9 | `fAdjustTokenSD` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying adjust token sd. |
| 10 | `hTokenIn` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target token in. |
| 11 | `phNewToken` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ph new token. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* phNewTokenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoAicGetTokenForCOM(nullptr, L"", nullptr, L"", L"", L"", L"", 0U, 0U, 0, nullptr, &phNewTokenOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoAllowSetForegroundWindow`

**Kind:** `Function` | **Ordinal:** `866` | **RVA:** `0x34AC0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coallowsetforegroundwindow)

This function passes the foreground privilege (the privilege to set the foreground window) from one process to another. The process that has the foreground privilege can call this function to pass that privilege on to a local COM server process.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~20 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (168 across corpus):** `apisethost.appexecutionalias!<lambda_8f68228c3417552bad88c133b8d028f2>::operator(`, `apisethost.appexecutionalias!<lambda_d633dd4a9a49a84a3c9428bd0b0a3282>::operator(`, `appinstallerprompt.desktop!sub_18000691C`, `appresolver!sub_180030C20`, `appresolver!sub_180083C34`, `appresolver!sub_180085AB8`
- **Signature:** `std::int32_t CBNT_WINAPI CoAllowSetForegroundWindow(void* pUnk, void* reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the proxy of the target COM server. |
| 1 | `reserved` | `void*` | `in` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_NOINTERFACE`, `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoAllowSetForegroundWindow(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoAllowUnmarshalerCLSID`

**Kind:** `Forwarded` | **Ordinal:** `867` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoAllowUnmarshalerCLSID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coallowunmarshalerclsid)

Adds an unmarshaler CLSID to the allowed list for the calling process only. (Forwarded directly from `ole32!CoAllowUnmarshalerCLSID` to `api-ms-win-core-com-l1-1-0.CoAllowUnmarshalerCLSID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoAllowUnmarshalerCLSID`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoAllowUnmarshalerCLSID`
- **Signature:** `std::int32_t CBNT_WINAPI CoAllowUnmarshalerCLSID(const GUID* clsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID of the unmarshaler to be added to the per-process allowed list. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOTINITIALIZED`, `E_OUTOFMEMORY`, `E_FAIL`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoAllowUnmarshalerCLSID(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoBuildVersion`

**Kind:** `Function` | **Ordinal:** `868` | **RVA:** `0x57BF0` | **CC:** `stdcall` | **x86 stack:** `0B`

Constructs version within the COM runtime; operates directly in `ole32.dll` with `0` parameter(s).

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI CoBuildVersion()`

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoBuildVersion();
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoCancelCall`

**Kind:** `Forwarded` | **Ordinal:** `869` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCancelCall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocancelcall)

Requests cancellation of an outbound DCOM method call pending on a specified thread. (Forwarded directly from `ole32!CoCancelCall` to `api-ms-win-core-com-l1-1-0.CoCancelCall`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCancelCall`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoCancelCall`
- **Signature:** `std::int32_t CBNT_WINAPI CoCancelCall(std::uint32_t dwThreadId, std::uint32_t ulTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwThreadId` | `std::uint32_t` | `in` | `4/4B` | The identifier of the thread on which the pending DCOM call is to be canceled. If this parameter is 0, the call is on the current thread. |
| 1 | `ulTimeout` | `std::uint32_t` | `in` | `4/4B` | The number of seconds CoCancelCall waits for the server to complete the outbound call after the client requests cancellation. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_CANCEL_DISABLED`, `RPC_E_CALL_COMPLETE`, `RPC_E_CALL_CANCELED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCancelCall(0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCheckElevationEnabled`

**Kind:** `Function` | **Ordinal:** `870` | **RVA:** `0x4B060` | **CC:** `stdcall` | **x86 stack:** `4B`

Checks elevation enabled within the COM runtime; delegates to `kernel32!CheckElevationEnabled`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernel32!CheckElevationEnabled`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI CoCheckElevationEnabled(std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
std::int32_t outIntVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoCheckElevationEnabled(&outIntVal);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoCopyProxy`

**Kind:** `Forwarded` | **Ordinal:** `871` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCopyProxy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocopyproxy)

Makes a private copy of the specified proxy. (Forwarded directly from `ole32!CoCopyProxy` to `api-ms-win-core-com-l1-1-0.CoCopyProxy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCopyProxy`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoCopyProxy`
- **Signature:** `std::int32_t CBNT_WINAPI CoCopyProxy(void* pProxy, void** ppCopy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxy` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the proxy to be copied. This parameter cannot be NULL . |
| 1 | `ppCopy` | `void**` | `out` | `8/4B` | Address of the pointer variable that receives the interface pointer to the copy of the proxy. This parameter cannot be NULL . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_NOINTERFACE`
```cpp
void* ppCopyOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoCopyProxy(nullptr, &ppCopyOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateFreeThreadedMarshaler`

**Kind:** `Forwarded` | **Ordinal:** `872` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCreateFreeThreadedMarshaler` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreatefreethreadedmarshaler)

Creates an aggregatable object capable of context-dependent marshaling. (Forwarded directly from `ole32!CoCreateFreeThreadedMarshaler` to `api-ms-win-core-com-l1-1-0.CoCreateFreeThreadedMarshaler`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateFreeThreadedMarshaler`; Checks flag/bitmask branch(es): `g_GLBOPT_RoFlags & 0x200`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoCreateFreeThreadedMarshaler`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateFreeThreadedMarshaler(void* punkOuter, void* ppunkMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `punkOuter` | `void*` | `in` | `8/4B` | A pointer to the aggregating object's controlling IUnknown . |
| 1 | `ppunkMarshal` | `void*` | `out` | `8/4B` | Address of the pointer variable that receives the interface pointer to the aggregatable marshaler. |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following value.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `RPC_E_WRONG_THREAD`, `E_INVALIDARG`, `E_NOINTERFACE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCreateFreeThreadedMarshaler(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateGuid`

**Kind:** `Forwarded` | **Ordinal:** `873` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCreateGuid` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateguid)

Creates a GUID, a unique 128-bit integer used for CLSIDs and interface identifiers. (Forwarded directly from `ole32!CoCreateGuid` to `api-ms-win-core-com-l1-1-0.CoCreateGuid`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateGuid`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoCreateGuid`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateGuid(GUID* pguid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pguid` | `GUID*` | `out` | `8/4B` | A pointer to the requested GUID. |

- **Returns:** Errors returned by UuidCreate are wrapped as an HRESULT .
- **Possible Error / Status Codes:** `S_OK`, `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `E_INVALIDARG`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCreateGuid(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateInstance`

**Kind:** `Forwarded` | **Ordinal:** `874` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCreateInstance` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstance)

Creates and default-initializes a single object of the class associated with a specified CLSID. (Forwarded directly from `ole32!CoCreateInstance` to `api-ms-win-core-com-l1-1-0.CoCreateInstance`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateInstance`; Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoCreateInstance`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstance(const void* rclsid, void* pUnkOuter, std::uint32_t dwClsContext, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID associated with the data and code that will be used to create the object. |
| 1 | `pUnkOuter` | `void*` | `in` | `8/4B` | If NULL , indicates that the object is not being created as part of an aggregate. If non- NULL , pointer to the aggregate object's IUnknown interface (the controlling IUnknown ). |
| 2 | `dwClsContext` | `std::uint32_t` | `in` | `4/4B` | Context in which the code that manages the newly created object will run. The values are taken from the enumeration CLSCTX . |
| 3 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface to be used to communicate with the object. |
| 4 | `ppv` | `void*` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid . Upon successful return, * ppv contains the requested interface pointer. Upon failure, * ppv contains NULL . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `E_POINTER`, `E_ACCESSDENIED`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCreateInstance(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateInstanceEx`

**Kind:** `Forwarded` | **Ordinal:** `875` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCreateInstanceEx` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstanceex)

Creates an instance of a specific class on a specific computer. (Forwarded directly from `ole32!CoCreateInstanceEx` to `api-ms-win-core-com-l1-1-0.CoCreateInstanceEx`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateInstanceEx`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `combase!CoCreateInstanceEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceEx(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* pServerInfo, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID of the object to be created. |
| 1 | `punkOuter` | `void*` | `in` | `8/4B` | If this parameter non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the new instance's controlling IUnknown . |
| 2 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | A value from the CLSCTX enumeration. |
| 3 | `pServerInfo` | `void*` | `in` | `8/4B` | Information about the computer on which to instantiate the object. See COSERVERINFO . |
| 4 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This value must be greater than 0. |
| 5 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `CO_E_NOT_SUPPORTED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCreateInstanceEx(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateInstanceFromApp`

**Kind:** `Forwarded` | **Ordinal:** `876` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoCreateInstanceFromApp` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstancefromapp)

Creates an instance of a specific class on a specific computer from within an app container. (Forwarded directly from `ole32!CoCreateInstanceFromApp` to `api-ms-win-core-com-l1-1-0.CoCreateInstanceFromApp`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateInstanceFromApp`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `combase!CoCreateInstanceFromApp`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceFromApp(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* reserved, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID of the object to be created. |
| 1 | `punkOuter` | `void*` | `in, opt` | `8/4B` | If this parameter non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the new instance's controlling IUnknown . |
| 2 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | A value from the CLSCTX enumeration. |
| 3 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use. |
| 4 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This value must be greater than 0. |
| 5 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoCreateInstanceFromApp(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoCreateObjectInContext`

**Kind:** `Forwarded` | **Ordinal:** `877` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoCreateObjectInContext`

Creates object in context within the COM runtime; delegates to `combase!CStdWrapper::IsNotImplInterface`, `combase!InitChannelIfNecessary`, `combase!GetCurrentContext`, `combase!PerformCallback`. (Forwarded directly from `ole32!CoCreateObjectInContext` to `api-ms-win-core-com-private-l1-1-1.CoCreateObjectInContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateObjectInContext`; Executes 5 conditional branch(es) and 0 loop(s) across ~58 decompiled lines.
- **Direct Callees:** `combase!CoCreateObjectInContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateObjectInContext(void* context, std::uintptr_t contextValue, const void* riid, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`, `E_INVALIDARG`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoCreateObjectInContext(nullptr, 0ULL, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDeactivateObject`

**Kind:** `Forwarded` | **Ordinal:** `878` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoDeactivateObject`

Deactivates object within the COM runtime; delegates to `combase!COleStaticMutexSem::Request`, `combase!GetCurrentContext`, `combase!CPIDTable::Lookup`, `combase!CIDObject::Deactivate`. (Forwarded directly from `ole32!CoDeactivateObject` to `api-ms-win-core-com-private-l1-1-1.CoDeactivateObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDeactivateObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoDeactivateObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoDeactivateObject(void* context, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `CO_E_OBJNOTCONNECTED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoDeactivateObject(nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDecodeProxy`

**Kind:** `Forwarded` | **Ordinal:** `879` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoDecodeProxy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codecodeproxy)

Locates the implementation of a Component Object Model (COM) interface in a server process given an interface to a proxied object. (Forwarded directly from `ole32!CoDecodeProxy` to `api-ms-win-core-com-l1-1-0.CoDecodeProxy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDecodeProxy`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoDecodeProxy`
- **Signature:** `std::int32_t CBNT_WINAPI CoDecodeProxy(std::uint32_t dwClientPid, std::uint64_t ui64ProxyAddress, void* pServerInformation)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwClientPid` | `std::uint32_t` | `in` | `4/4B` | The process ID of the process that contains the proxy. |
| 1 | `ui64ProxyAddress` | `std::uint64_t` | `in` | `8/8B` | The address of an interface on a proxy to the object. ui64ProxyAddress is considered a 64-bit value type, rather than a pointer to a 64-bit value, and isn't a pointer to an object in the debugger process. |
| 2 | `pServerInformation` | `void*` | `out` | `8/4B` | A structure that contains the process ID, the thread ID, and the address of the server. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_ACCESSDENIED`, `RPC_E_INVALID_IPID`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDecodeProxy(0U, 0ULL, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDecrementMTAUsage`

**Kind:** `Forwarded` | **Ordinal:** `880` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoDecrementMTAUsage` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codecrementmtausage)

Releases the increment made by a previous call to the CoIncrementMTAUsage function. (Forwarded directly from `ole32!CoDecrementMTAUsage` to `api-ms-win-core-com-l1-1-0.CoDecrementMTAUsage`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDecrementMTAUsage`; Executes 2 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `combase!CoDecrementMTAUsage`
- **Signature:** `std::int32_t CBNT_WINAPI CoDecrementMTAUsage(void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cookie` | `void*` | `in` | `8/4B` | A PVOID variable that was set by a previous call to the CoIncrementMTAUsage function. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDecrementMTAUsage(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDisableCallCancellation`

**Kind:** `Forwarded` | **Ordinal:** `881` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoDisableCallCancellation` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisablecallcancellation)

Undoes the action of a call to CoEnableCallCancellation . Disables cancellation of synchronous calls on the calling thread when all calls to CoEnableCallCancellation are balanced by calls to CoDisableCallCancellation . (Forwarded directly from `ole32!CoDisableCallCancellation` to `api-ms-win-core-com-l1-1-0.CoDisableCallCancellation`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDisableCallCancellation`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoDisableCallCancellation`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisableCallCancellation(void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_CANCEL_DISABLED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDisableCallCancellation(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDisconnectContext`

**Kind:** `Forwarded` | **Ordinal:** `882` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoDisconnectContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisconnectcontext)

Disconnects all proxy connections that are being maintained on behalf of all interface pointers that point to objects in the current context. This function blocks connections until all objects are successfully disconnected or the time-out expires. Only the context that actually manages the objects should call CoDisconnectContext . (Forwarded directly from `ole32!CoDisconnectContext` to `api-ms-win-core-com-l1-1-0.CoDisconnectContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDisconnectContext`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoDisconnectContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisconnectContext(std::uint32_t dwTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The time in milliseconds after which CoDisconnectContext returns even if the proxy connections for all objects have not been disconnected. INFINITE is an acceptable value for this parameter. |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, and E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `RPC_E_TIMEOUT`, `CO_E_NOTSUPPORTED`, `RPC_E_NO_CONTEXT`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDisconnectContext(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDisconnectObject`

**Kind:** `Forwarded` | **Ordinal:** `883` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoDisconnectObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisconnectobject)

Disconnects all remote process connections being maintained on behalf of all the interface pointers that point to a specified object. Only the process that actually manages the object should call CoDisconnectObject . (Forwarded directly from `ole32!CoDisconnectObject` to `api-ms-win-core-com-l1-1-0.CoDisconnectObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoDisconnectObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoDisconnectObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisconnectObject(void* pUnk, std::uint32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to any interface derived from IUnknown on the object to be disconnected. |
| 1 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |

- **Returns:** This function returns S_OK to indicate that all connections to remote processes were successfully deleted.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OBJNOTCONNECTED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDisconnectObject(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoDosDateTimeToFileTime`

**Kind:** `Function` | **Ordinal:** `884` | **RVA:** `0x57C00` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-codosdatetimetofiletime)

Converts the MS-DOS representation of the time and date to a FILETIME structure used by Windows. Note This function is provided for compatibility with 16-bit Windows.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `ole32!IsValidPtrOut`, `kernel32!DosDateTimeToFileTime`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CoDosDateTimeToFileTime(std::uint16_t nDosDate, std::uint16_t nDosTime, FILETIME* fileTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nDosDate` | `std::uint16_t` | `in` | `2/2B` | The MS-DOS date. |
| 1 | `nDosTime` | `std::uint16_t` | `in` | `2/2B` | The MS-DOS time. |
| 2 | `fileTime` | `FILETIME*` | `out` | `8/4B` | A pointer to the FILETIME structure. |

- **Returns:** If the function succeeds, the return value is TRUE ; otherwise, it is FALSE , probably because of invalid arguments.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoDosDateTimeToFileTime(0U, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoEnableCallCancellation`

**Kind:** `Forwarded` | **Ordinal:** `885` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoEnableCallCancellation` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coenablecallcancellation)

Enables cancellation of synchronous calls on the calling thread. (Forwarded directly from `ole32!CoEnableCallCancellation` to `api-ms-win-core-com-l1-1-0.CoEnableCallCancellation`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoEnableCallCancellation`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoEnableCallCancellation`
- **Signature:** `std::int32_t CBNT_WINAPI CoEnableCallCancellation(void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return values S_OK, E_FAIL, E_INVALIDARG, and E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoEnableCallCancellation(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoFileTimeNow`

**Kind:** `Forwarded` | **Ordinal:** `886` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-2.CoFileTimeNow` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofiletimenow)

Returns the current time as a FILETIME structure. Note This function is provided for compatibility with 16-bit Windows. (Forwarded directly from `ole32!CoFileTimeNow` to `api-ms-win-core-com-l1-1-2.CoFileTimeNow`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoFileTimeNow`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoFileTimeNow`
- **Signature:** `std::int32_t CBNT_WINAPI CoFileTimeNow(FILETIME* fileTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileTime` | `FILETIME*` | `out` | `8/4B` | A pointer to the FILETIME structure that receives the current time. |

- **Returns:** This function returns S_OK to indicate success.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoFileTimeNow(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoFileTimeToDosDateTime`

**Kind:** `Function` | **Ordinal:** `887` | **RVA:** `0x57C50` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cofiletimetodosdatetime)

Converts a FILETIME into MS-DOS date and time values. Note This function is provided for compatibility with 16-bit Windows.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `kernel32!FileTimeToDosDateTime`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CoFileTimeToDosDateTime(FILETIME* fileTime, std::uint16_t* dosDate, std::uint16_t* dosTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileTime` | `FILETIME*` | `in` | `8/4B` | A pointer to the FILETIME structure. |
| 1 | `dosDate` | `std::uint16_t*` | `out` | `8/4B` | Receives the MS-DOS date. |
| 2 | `dosTime` | `std::uint16_t*` | `out` | `8/4B` | Receives the MS-DOS time. |

- **Returns:** If the function succeeds, the return value is TRUE ; otherwise, it is FALSE .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_IO_PENDING`, `ERROR_MORE_DATA`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_PENDING`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoFileTimeToDosDateTime(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoFreeAllLibraries`

**Kind:** `Function` | **Ordinal:** `888` | **RVA:** `0x42D00` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cofreealllibraries)

Frees all the DLLs that have been loaded with the CoLoadLibrary function (called internally by CoGetClassObject ), regardless of whether they are currently in use.

- **Internal Behavior / Modes:** Straight-line execution (~9 decompiled lines, zero internal branches).
- **Callers (21 across corpus):** `ole32!CAntiMoniker::`vector deleting destructor'`, `ole32!CBaseMoniker::`vector deleting destructor'`, `ole32!CDefLink::`vector deleting destructor'`, `ole32!CFileMoniker::`vector deleting destructor'`, `ole32!CFrameFilter::`vector deleting destructor'`, `ole32!CItemMoniker::`vector deleting destructor'`
- **Signature:** `void CBNT_WINAPI CoFreeAllLibraries()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoFreeAllLibraries(); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoFreeLibrary`

**Kind:** `Function` | **Ordinal:** `889` | **RVA:** `0x57CB0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cofreelibrary)

Frees a library that, when loaded, was specified to be freed explicitly. Note This function is provided for compatibility with 16-bit Windows.

- **Internal Behavior / Modes:** Straight-line execution (~9 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!FreeLibraryWithLogging`
- **Callers (5 across corpus):** `odbcconf!Action_ConfigDSN`, `odbcconf!Action_InstallDriver`, `odbcconf!Action_RegSvr`, `odbcconf!ExecuteAction`, `odbcconf!GetCPFunction`
- **Signature:** `void CBNT_WINAPI CoFreeLibrary(HINSTANCE hInst)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInst` | `HINSTANCE` | `in` | `8/4B` | A handle to the library module to be freed, as returned by the CoLoadLibrary function. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoFreeLibrary(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoFreeUnusedLibraries`

**Kind:** `Forwarded` | **Ordinal:** `890` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoFreeUnusedLibraries` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofreeunusedlibraries)

Unloads any DLLs that are no longer in use, probably because the DLL no longer has any instantiated COM objects outstanding. Note This function is provided for compatibility with 16-bit Windows. (Forwarded directly from `ole32!CoFreeUnusedLibraries` to `api-ms-win-core-com-l1-1-0.CoFreeUnusedLibraries`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoFreeUnusedLibraries`; Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!CoFreeUnusedLibraries`
- **Signature:** `void CBNT_WINAPI CoFreeUnusedLibraries()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `S_OK`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoFreeUnusedLibraries(); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoFreeUnusedLibrariesEx`

**Kind:** `Forwarded` | **Ordinal:** `891` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoFreeUnusedLibrariesEx` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofreeunusedlibrariesex)

Unloads any DLLs that are no longer in use and whose unload delay has expired. (Forwarded directly from `ole32!CoFreeUnusedLibrariesEx` to `api-ms-win-core-com-l1-1-0.CoFreeUnusedLibrariesEx`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoFreeUnusedLibrariesEx`; Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!CoFreeUnusedLibrariesEx`
- **Signature:** `void CBNT_WINAPI CoFreeUnusedLibrariesEx(std::uint32_t dwUnloadDelay, std::uint32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwUnloadDelay` | `std::uint32_t` | `in` | `4/4B` | The delay in milliseconds between the time that the DLL has stated it can be unloaded until it becomes a candidate to unload. |
| 1 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `S_OK`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoFreeUnusedLibrariesEx(0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoGetActivationState`

**Kind:** `Forwarded` | **Ordinal:** `892` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetActivationState`

Retrieves activation state within the COM runtime; delegates to `combase!CRpcResolver::QueryPIDForActivation`. (Forwarded directly from `ole32!CoGetActivationState` to `api-ms-win-core-com-private-l1-1-1.CoGetActivationState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetActivationState`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetActivationState`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetActivationState(GUID gUID, std::uint32_t flags, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `g uid`, 16 bytes). |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetActivationState(GUID{}, 0U, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetApartmentID`

**Kind:** `Forwarded` | **Ordinal:** `893` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetApartmentID`

Retrieves apartment id within the COM runtime; delegates to `combase!IsApartmentInitialized`, `combase!GetCurrentContext`, `combase!GetEmptyContext`, `combase!CApartmentHashTable::GetOrCreateCOMActivatorForCurrentAp`. (Forwarded directly from `ole32!CoGetApartmentID` to `api-ms-win-core-com-private-l1-1-1.CoGetApartmentID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetApartmentID`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetApartmentID`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetApartmentID(std::int32_t value, std::uint32_t* hCOMActivator)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `hCOMActivator` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing com activator storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_NOTIMPL`, `CO_E_NOTINITIALIZED`
```cpp
std::uint32_t hCOMActivatorVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetApartmentID(0, &hCOMActivatorVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetApartmentType`

**Kind:** `Forwarded` | **Ordinal:** `894` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetApartmentType` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetapartmenttype)

Returns the current apartment type and type qualifier. (Forwarded directly from `ole32!CoGetApartmentType` to `api-ms-win-core-com-l1-1-0.CoGetApartmentType`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetApartmentType`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetApartmentType`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetApartmentType(void* pAptType, void* pAptQualifier)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAptType` | `void*` | `out` | `8/4B` | APTTYPE enumeration value that specifies the type of the current apartment. |
| 1 | `pAptQualifier` | `void*` | `out` | `8/4B` | APTTYPEQUALIFIER enumeration value that specifies the type qualifier of the current apartment. |

- **Returns:** Returns S_OK if the call succeeded. Otherwise, one of the following error codes is returned.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetApartmentType(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCallContext`

**Kind:** `Forwarded` | **Ordinal:** `895` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetCallContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcallcontext)

Retrieves the context of the current call on the current thread. (Forwarded directly from `ole32!CoGetCallContext` to `api-ms-win-core-com-l1-1-0.CoGetCallContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCallContext`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCallContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallContext(const GUID* riid, void** ppInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | Interface identifier (IID) of the call context that is being requested. If you are using the default call context supported by standard marshaling, IID_IServerSecurity is available. |
| 1 | `ppInterface` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppInterface contains the requested interface pointer. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
void* ppInterfaceOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetCallContext(nullptr, &ppInterfaceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCallState`

**Kind:** `Forwarded` | **Ordinal:** `896` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetCallState`

Retrieves call state within the COM runtime; operates directly in `combase.dll` with `2` parameter(s). (Forwarded directly from `ole32!CoGetCallState` to `api-ms-win-core-com-private-l1-1-1.CoGetCallState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCallState`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCallState`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallState(std::uint32_t flags, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetCallState(0U, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCallerTID`

**Kind:** `Forwarded` | **Ordinal:** `897` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetCallerTID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcallertid)

Returns a pointer to a DWORD that contains the apartment ID of the caller's thread. (Forwarded directly from `ole32!CoGetCallerTID` to `api-ms-win-core-com-l1-1-0.CoGetCallerTID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCallerTID`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCallerTID`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallerTID(std::uint32_t* tid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tid` | `std::uint32_t*` | `out` | `8/4B` | Receives the apartment ID of the caller's thread. For a single threaded apartment (STA), this is the current thread ID. For a multithreaded apartment (MTA), the value is 0. For a neutral apartment (NA), the value is -1. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_FALSE`, `E_OUTOFMEMORY`, `E_INVALIDARG`
```cpp
std::uint32_t tidVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetCallerTID(&tidVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCancelObject`

**Kind:** `Forwarded` | **Ordinal:** `898` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetCancelObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcancelobject)

Obtains a pointer to a call control interface, normally ICancelMethodCalls , on the cancel object corresponding to an outbound COM method call pending on the same or another client thread. (Forwarded directly from `ole32!CoGetCancelObject` to `api-ms-win-core-com-l1-1-0.CoGetCancelObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCancelObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCancelObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCancelObject(std::uint32_t dwThreadId, const GUID* iid, void** ppUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwThreadId` | `std::uint32_t` | `in` | `4/4B` | The identifier of the thread on which the pending COM call is to be canceled. If this parameter is 0, the call is on the current thread. |
| 1 | `iid` | `const GUID*` | `in` | `8/4B` | The globally unique identifier of an interface on the cancel object for the call to be canceled. This argument is usually IID_ICancelMethodCalls. |
| 2 | `ppUnk` | `void**` | `out` | `8/4B` | Receives the address of a pointer to the interface specified by riid . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_CANCEL_DISABLED`, `RPC_E_NO_CONTEXT`
```cpp
void* ppUnkOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetCancelObject(0U, nullptr, &ppUnkOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetClassObject`

**Kind:** `Forwarded` | **Ordinal:** `899` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetClassObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetclassobject)

Provides a pointer to an interface on a class object associated with a specified CLSID. (Forwarded directly from `ole32!CoGetClassObject` to `api-ms-win-core-com-l1-1-0.CoGetClassObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetClassObject`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `combase!CoGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetClassObject(const GUID* rclsid, std::uint32_t dwClsContext, void* pvReserved, const GUID* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID associated with the data and code that you will use to create the objects. |
| 1 | `dwClsContext` | `std::uint32_t` | `in` | `4/4B` | The context in which the executable code is to be run. To enable a remote activation, include CLSCTX_REMOTE_SERVER. For more information on the context values and their use, see the CLSCTX enumeration. |
| 2 | `pvReserved` | `void*` | `in, opt` | `8/4B` | A pointer to computer on which to instantiate the class object. If this parameter is NULL , the class object is instantiated on the current computer or at the computer specified under the class's RemoteServerName key, according to the interpretation of the... |
| 3 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface, which will be supplied in _ppv_ on successful return. |
| 4 | `ppv` | `void**` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid . Upon successful return, * ppv contains the requested interface pointer. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`, `REGDB_E_READREGDB`, `CO_E_DLLNOTFOUND`, `CO_E_APPNOTFOUND`, `E_ACCESSDENIED`, `CO_E_ERRORINDLL`, `CO_E_APPDIDNTREG`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetClassObject(nullptr, 0U, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetClassVersion`

**Kind:** `Forwarded` | **Ordinal:** `900` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetClassVersion`

Retrieves class version within the COM runtime; delegates to `combase!GetComCatalogObject`. (Forwarded directly from `ole32!CoGetClassVersion` to `api-ms-win-core-com-private-l1-1-1.CoGetClassVersion`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetClassVersion`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetClassVersion`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetClassVersion(void* objectContext, std::uint32_t* outValue, std::uint32_t* outValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetClassVersion(nullptr, &outValueVal, &outValue2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetComCatalog`

**Kind:** `Forwarded` | **Ordinal:** `901` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.GetCatalogHelper`

Retrieves catalog helper within the Modern COM/WinRT runtime; delegates to `combase!CComCatalog::InitializeCatalogIfNecessary`, `combase!CComCatalog::QueryInterface`, `combase!wil::details::in1diag3::Return_Hr`. (Forwarded directly from `ole32!CoGetComCatalog` to `api-ms-win-core-com-private-l1-1-1.GetCatalogHelper`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!GetCatalogHelper`; Executes 2 conditional branch(es) and 0 loop(s) across ~26 decompiled lines.
- **Direct Callees:** `combase!GetCatalogHelper`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetComCatalog(void* objectContext, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetComCatalog(nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetContextToken`

**Kind:** `Forwarded` | **Ordinal:** `902` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetContextToken` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcontexttoken)

Returns a pointer to an implementation of IObjContext for the current context. (Forwarded directly from `ole32!CoGetContextToken` to `api-ms-win-core-com-l1-1-0.CoGetContextToken`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetContextToken`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetContextToken`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetContextToken(std::uintptr_t* pToken)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pToken` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to an implementation of IObjContext for the current context. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `CO_E_NOTINITIALIZED`
```cpp
std::uintptr_t pTokenVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetContextToken(&pTokenVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCurrentLogicalThreadId`

**Kind:** `Forwarded` | **Ordinal:** `903` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetCurrentLogicalThreadId` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcurrentlogicalthreadid)

Returns the logical thread identifier of the current physical thread. (Forwarded directly from `ole32!CoGetCurrentLogicalThreadId` to `api-ms-win-core-com-l1-1-0.CoGetCurrentLogicalThreadId`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCurrentLogicalThreadId`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCurrentLogicalThreadId`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCurrentLogicalThreadId(GUID* pguid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pguid` | `GUID*` | `out` | `8/4B` | A pointer to a GUID that contains the logical thread ID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetCurrentLogicalThreadId(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetCurrentProcess`

**Kind:** `Forwarded` | **Ordinal:** `904` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetCurrentProcess` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcurrentprocess)

Returns a value that is unique to the current thread. CoGetCurrentProcess can be used to avoid thread ID reuse problems. (Forwarded directly from `ole32!CoGetCurrentProcess` to `api-ms-win-core-com-l1-1-0.CoGetCurrentProcess`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetCurrentProcess`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetCurrentProcess`
- **Signature:** `std::uint32_t CBNT_WINAPI CoGetCurrentProcess()`

- **Returns:** The function returns the unique identifier of the current thread.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetCurrentProcess();
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoGetDefaultContext`

**Kind:** `Forwarded` | **Ordinal:** `905` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetDefaultContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetdefaultcontext)

Retrieves a reference to the default context of the specified apartment. (Forwarded directly from `ole32!CoGetDefaultContext` to `api-ms-win-core-com-l1-1-0.CoGetDefaultContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetDefaultContext`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dispatches `switch (aptType)` across 4 case(s) (incl. `APTTYPE_STA`, `APTTYPE_MTA`, `APTTYPE_NA`, `APTTYPE_MAINSTA`).
- **Direct Callees:** `combase!CoGetDefaultContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetDefaultContext(std::int32_t aptType, const GUID* gUID, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `aptType` | `std::int32_t` | `in` | `4/4B` | The apartment type of the default context that is being requested. This parameter can be one of the following values. |
| 1 | `gUID` | `const GUID*` | `in` | `8/4B` | The interface identifier (IID) of the interface that is being requested on the default context. Typically, the caller requests IID_IObjectContext. The default context does not support all of the normal object context interfaces. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | A reference to the interface specified by riid on the default context. If the object's component is non-configured, (that is, the object's component has not been imported into a COM+ application), or if the CoGetDefaultContext function is called from a... |

- **Returns:** This method can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`, `E_NOINTERFACE`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetDefaultContext(0, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInstanceFromFile`

**Kind:** `Forwarded` | **Ordinal:** `906` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromFile` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetinstancefromfile)

Creates a new object and initializes it from a file using IPersistFile::Load . (Forwarded directly from `ole32!CoGetInstanceFromFile` to `api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromFile`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetInstanceFromFile`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetInstanceFromFile`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInstanceFromFile(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, std::uint32_t grfMode, wchar_t* pwszName, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a COSERVERINFO structure that specifies the computer on which to instantiate the object and the authentication setting to be used. |
| 1 | `pClsid` | `GUID*` | `in, opt` | `8/4B` | A pointer to the class identifier of the object to be created. This parameter can be NULL , in which case there is a call to GetClassFile , using pwszName as its parameter to get the class of the object to be instantiated. |
| 2 | `punkOuter` | `void*` | `in, opt` | `8/4B` | When non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the pointer to the new instance's controlling IUnknown . |
| 3 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | Values from the CLSCTX enumeration. |
| 4 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | Specifies how the file is to be opened. See STGM Constants . |
| 5 | `pwszName` | `wchar_t*` | `in` | `8/4B` | The file used to initialize the object with IPersistFile::Load . This parameter cannot be NULL . |
| 6 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This parameter must be greater than 0. |
| 7 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
wchar_t pwszNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetInstanceFromFile(nullptr, nullptr, nullptr, 0U, 0U, pwszNameBuf, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInstanceFromIStorage`

**Kind:** `Forwarded` | **Ordinal:** `907` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromIStorage` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetinstancefromistorage)

Creates a new object and initializes it from a storage object through an internal call to IPersistFile::Load . (Forwarded directly from `ole32!CoGetInstanceFromIStorage` to `api-ms-win-core-com-private-l1-1-1.CoGetInstanceFromIStorage`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetInstanceFromIStorage`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetInstanceFromIStorage`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInstanceFromIStorage(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, void* pstg, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a COSERVERINFO structure that specifies the computer on which to instantiate the object and the authentication setting to be used. |
| 1 | `pClsid` | `GUID*` | `in, opt` | `8/4B` | A pointer to the class identifier of the object to be created. This parameter can be NULL , in which case there is a call to IStorage::Stat to find the class of the object. |
| 2 | `punkOuter` | `void*` | `in, opt` | `8/4B` | When non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the pointer to the new instance's controlling IUnknown . |
| 3 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | Values from the CLSCTX enumeration. |
| 4 | `pstg` | `void*` | `in` | `8/4B` | A pointer to the storage object used to initialize the object with IPersistFile::Load . This parameter cannot be NULL . |
| 5 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This parameter must be greater than 0. |
| 6 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetInstanceFromIStorage(nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInterceptor`

**Kind:** `Function` | **Ordinal:** `908` | **RVA:** `0x3DF40` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/callobj/nf-callobj-cogetinterceptor)

Instantiates the appropriate interceptor for the specified interface to be intercepted and returns the newly created interceptor.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `kernelbase!InitOnceExecuteOnce`, `ole32!Interceptor::TryInterfaceHelper`, `ole32!Interceptor::TryTypeLib`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInterceptor(const GUID* iidIntercepted, void* punkOuter, const GUID* iid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iidIntercepted` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface for which an interceptor is to be returned. |
| 1 | `punkOuter` | `void*` | `in` | `8/4B` | If this parameter is NULL , the object is not being created as part of an aggregate. Otherwise, this parameter is a pointer to the aggregate object's IUnknown interface (the controlling IUnknown ). |
| 2 | `iid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface desired on the interceptor. |
| 3 | `ppv` | `void**` | `out` | `8/4B` | The address of a pointer variable that receives the interface pointer requested in iid . Upon successful return, ppv contains the requested interceptor pointer. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `E_INVALIDARG`, `ERROR_SERVICE_DISABLED`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetInterceptor(nullptr, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInterceptorForOle32`

**Kind:** `Function` | **Ordinal:** `909` | **RVA:** `0x16140` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves interceptor for ole32 within the COM runtime; delegates to `kernelbase!InitOnceExecuteOnce`, `ole32!GetInterfaceHelperClsid`, `ole32!Interceptor::TryCreateFromTypeInfo`, `ole32!GenericInstantiator<...>::CreateInstance`; reaches syscall(s) `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `kernelbase!InitOnceExecuteOnce`, `ole32!GetInterfaceHelperClsid`, `ole32!Interceptor::TryCreateFromTypeInfo`, `ole32!GenericInstantiator<...>::CreateInstance`, `kernelbase!GetLastError`, `combase!CoGetClassObject`, `ole32!wil::details::in1diag3::Return_Hr`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (1 across corpus):** `combase!CStdWrapper::CreateLightPS`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInterceptorForOle32(void* iidIntercepted, void* punkOuter, void* iid, char** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iidIntercepted` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iid intercepted storage. |
| 1 | `punkOuter` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving punk outer on output. |
| 2 | `iid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iid storage. |
| 3 | `ppv` | `char**` | `out` | `8/4B` | Address of a pointer variable (`char**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SERVICE_DISABLED`, `S_OK`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`, `REGDB_E_READREGDB`, `CO_E_DLLNOTFOUND`, `CO_E_APPNOTFOUND`, `E_ACCESSDENIED`, `CO_E_ERRORINDLL`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
char* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetInterceptorForOle32(nullptr, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInterceptorFromTypeInfo`

**Kind:** `Function` | **Ordinal:** `910` | **RVA:** `0x3C1F0` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves interceptor from type info within the COM runtime; delegates to `kernelbase!InitOnceExecuteOnce`, `ole32!Interceptor::TryInterfaceHelper`, `ole32!Interceptor::CreateFromTypeInfo`, `kernelbase!GetLastError`; reaches syscall(s) `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `kernelbase!InitOnceExecuteOnce`, `ole32!Interceptor::TryInterfaceHelper`, `ole32!Interceptor::CreateFromTypeInfo`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInterceptorFromTypeInfo(const GUID* iidIntercepted, void* punkOuter, void* typeInfo, const GUID* iid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iidIntercepted` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying iid intercepted input data. |
| 1 | `punkOuter` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving punk outer on output. |
| 2 | `typeInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing type info storage. |
| 3 | `iid` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying iid input data. |
| 4 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_SERVICE_DISABLED`, `S_OK`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetInterceptorFromTypeInfo(nullptr, nullptr, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetInterfaceAndReleaseStream`

**Kind:** `Forwarded` | **Ordinal:** `911` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetInterfaceAndReleaseStream` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetinterfaceandreleasestream)

Unmarshals a buffer containing an interface pointer and releases the stream when an interface pointer has been marshaled from another thread to the calling thread. (Forwarded directly from `ole32!CoGetInterfaceAndReleaseStream` to `api-ms-win-core-com-l1-1-0.CoGetInterfaceAndReleaseStream`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetInterfaceAndReleaseStream`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetInterfaceAndReleaseStream`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInterfaceAndReleaseStream(void* pStm, const GUID* iid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the IStream interface on the stream to be unmarshaled. |
| 1 | `iid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface requested from the unmarshaled object. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer to the unmarshaled interface. |

- **Returns:** This function can return the standard return values S_OK and E_INVALIDARG, as well as any of the values returned by CoUnmarshalInterface .
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `ERROR_POSSIBLE_DEADLOCK`, `E_FAIL`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTCONNECTED`, `REGDB_E_CLASSNOTREG`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetInterfaceAndReleaseStream(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetMalloc`

**Kind:** `Forwarded` | **Ordinal:** `912` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetMalloc` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetmalloc)

Retrieves a pointer to the default OLE task memory allocator (which supports the system implementation of the IMalloc interface) so applications can call its methods to manage memory. (Forwarded directly from `ole32!CoGetMalloc` to `api-ms-win-core-com-l1-1-0.CoGetMalloc`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetMalloc`; Executes 1 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Direct Callees:** `combase!CoGetMalloc`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetMalloc(std::uint32_t dwMemContext, void* ppMalloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMemContext` | `std::uint32_t` | `in` | `4/4B` | This parameter must be 1. |
| 1 | `ppMalloc` | `void*` | `out` | `8/4B` | The address of an IMalloc* pointer variable that receives the interface pointer to the memory allocator. |

- **Returns:** This function can return the standard return values S_OK, E_INVALIDARG, and E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetMalloc(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetMarshalSizeMax`

**Kind:** `Forwarded` | **Ordinal:** `913` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetMarshalSizeMax` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetmarshalsizemax)

Returns an upper bound on the number of bytes needed to marshal the specified interface pointer to the specified object. (Forwarded directly from `ole32!CoGetMarshalSizeMax` to `api-ms-win-core-com-l1-1-0.CoGetMarshalSizeMax`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetMarshalSizeMax`; Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!CoGetMarshalSizeMax`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetMarshalSizeMax(std::uint32_t* pulSize, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the upper-bound value on the size, in bytes, of the data packet to be written to the marshaling stream. If this parameter is 0, the size of the packet is unknown. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface whose pointer is to be marshaled. This interface must be derived from the IUnknown interface. |
| 2 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 3 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. Values for dwDestContext come from the enumeration MSHCTX . |
| 4 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 5 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether the data to be marshaled is to be transmitted back to the client process the normal case or written to a global table, where it can be retrieved by multiple clients. Values come from the enumeration MSHLFLAGS . |

- **Returns:** This function can return the standard return value E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetMarshalSizeMax(&pulSizeVal, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetModuleType`

**Kind:** `Forwarded` | **Ordinal:** `914` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetModuleType`

Retrieves module type within the COM runtime; delegates to `combase!CoGetModuleArchitecture`, `combase!IsWppLevelEnabled`, `combase!ComTraceMessageT<unsigned short * __ptr64,long>`; reaches syscall(s) `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`. (Forwarded directly from `ole32!CoGetModuleType` to `api-ms-win-core-com-private-l1-1-1.CoGetModuleType`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetModuleType`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetModuleType`
- **Syscall Reach:** `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetModuleType(wchar_t* fileName, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for file name. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_BAD_EXE_FORMAT`, `S_OK`, `E_OUTOFMEMORY`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
wchar_t fileNameBuf[64]{};
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetModuleType(fileNameBuf, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetObject`

**Kind:** `Function` | **Ordinal:** `915` | **RVA:** `0xB0F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetobject)

Converts a display name into a moniker that identifies the object named, and then binds to the object identified by the moniker.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CBindCtx::Create`, `ole32!MkParseDisplayName`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (77 across corpus):** `accessibilitycpl!CoCreateInstanceAsAdmin`, `acgenral!CoCreateInstanceAsAdmin`, `acppage!ElevateCompatibilityTab`, `bdeui!BuisCreateElevatedProxyObject`, `cdp!shared::ComObjectCreator::DesktopGetHandlerInternal`, `certenroll!CertEnroll::CX509MachineEnrollmentFactory::CertEnrol`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetObject(const wchar_t* pszName, void* pBindOptions, const GUID* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszName` | `const wchar_t*` | `in` | `8/4B` | The display name of the object to be created. |
| 1 | `pBindOptions` | `void*` | `in, opt` | `8/4B` | The binding options used to create a moniker that creates the actual object. For details, see BIND_OPTS . This parameter can be NULL . |
| 2 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of an interface that is implemented on the object to be created. |
| 3 | `ppv` | `void**` | `out` | `8/4B` | The address of a pointer to the interface specified by riid on the object that is created. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `MK_E_SYNTAX`, `MK_E_NOOBJECT`, `MK_E_EXCEEDEDDEADLINE`, `MK_E_CONNECTMANUALLY`, `MK_E_INTERMEDIATEINTERFACENOTSUPPORTED`, `E_INVALIDARG`, `MK_E_UNAVAILABLE`, `EINVAL`, `ERANGE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetObject(L"", nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetObjectContext`

**Kind:** `Forwarded` | **Ordinal:** `916` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetObjectContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetobjectcontext)

Returns the context for the current object. (Forwarded directly from `ole32!CoGetObjectContext` to `api-ms-win-core-com-l1-1-0.CoGetObjectContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetObjectContext`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetObjectContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetObjectContext(const GUID* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the ID of an interface that is implemented on the context object. For objects running within COM applications, IID_IComThreadingInfo, IID_IContext, and IID_IContextCallback are available. |
| 1 | `ppv` | `void**` | `out` | `8/4B` | The address of a pointer to the interface specified by riid on the context object. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_NOTINITIALIZED`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetObjectContext(nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetPSClsid`

**Kind:** `Forwarded` | **Ordinal:** `917` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetPSClsid` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetpsclsid)

Returns the CLSID of the DLL that implements the proxy and stub for the specified interface. (Forwarded directly from `ole32!CoGetPSClsid` to `api-ms-win-core-com-l1-1-0.CoGetPSClsid`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetPSClsid`; Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetPSClsid`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetPSClsid(const GUID* riid, GUID* pClsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | The interface whose proxy/stub CLSID is to be returned. |
| 1 | `pClsid` | `GUID*` | `out` | `8/4B` | Specifies where to store the proxy/stub CLSID for the interface specified by riid . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `REGDB_E_IIDNOTREG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetPSClsid(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetProcessIdentifier`

**Kind:** `Forwarded` | **Ordinal:** `918` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetProcessIdentifier`

Retrieves process identifier within the COM runtime; invoked by `comsvcs!CMTSPackage::HandleTrackingInitialization`. (Forwarded directly from `ole32!CoGetProcessIdentifier` to `api-ms-win-core-com-private-l1-1-1.CoGetProcessIdentifier`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetProcessIdentifier`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetProcessIdentifier`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetProcessIdentifier(void* objectContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetProcessIdentifier(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetStandardMarshal`

**Kind:** `Forwarded` | **Ordinal:** `919` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetStandardMarshal` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetstandardmarshal)

Creates a default, or standard, marshaling object in either the client process or the server process, depending on the caller, and returns a pointer to that object's IMarshal implementation. (Forwarded directly from `ole32!CoGetStandardMarshal` to `api-ms-win-core-com-l1-1-0.CoGetStandardMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetStandardMarshal`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Checks flag/bitmask branch(es): `mshlflags & 0x7FF8FFC0`.
- **Direct Callees:** `combase!CoGetStandardMarshal`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetStandardMarshal(const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags, void* ppMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface whose pointer is to be marshaled. This interface must be derived from the IUnknown interface. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. |
| 2 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. Values come from the enumeration MSHCTX . |
| 3 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 4 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether the data to be marshaled is to be transmitted back to the client process (the normal case) or written to a global table where it can be retrieved by multiple clients. Values come from the MSHLFLAGS enumeration. |
| 5 | `ppMarshal` | `void*` | `out` | `8/4B` | The address of IMarshal* pointer variable that receives the interface pointer to the standard marshaler. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_STACK`, `STATUS_UNWIND`, `STATUS_INVALID_DISPOSITION`, `STATUS_UNWIND_CONSOLIDATE`, `STATUS_LONGJUMP`, `STATUS_BAD_FUNCTION_TABLE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetStandardMarshal(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetStdMarshalEx`

**Kind:** `Forwarded` | **Ordinal:** `920` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetStdMarshalEx` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetstdmarshalex)

Creates an aggregated standard marshaler for use with lightweight client-side handlers. (Forwarded directly from `ole32!CoGetStdMarshalEx` to `api-ms-win-core-com-l1-1-0.CoGetStdMarshalEx`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetStdMarshalEx`; Executes 8 conditional branch(es) and 0 loop(s) across ~68 decompiled lines.
- **Direct Callees:** `combase!CoGetStdMarshalEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetStdMarshalEx(void* pUnkOuter, std::uint32_t smexflags, void* ppUnkInner)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnkOuter` | `void*` | `in` | `8/4B` | A pointer to the controlling IUnknown . |
| 1 | `smexflags` | `std::uint32_t` | `in` | `4/4B` | One of two values indicating whether the aggregated standard marshaler is on the client side or the server side. These flags are defined in the STDMSHLFLAGS enumeration. |
| 2 | `ppUnkInner` | `void*` | `out` | `8/4B` | On successful return, address of pointer to the IUnknown interface on the newly-created aggregated standard marshaler. If an error occurs, this value is NULL . |

- **Returns:** This function returns S_OK.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetStdMarshalEx(nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetSystemSecurityPermissions`

**Kind:** `Forwarded` | **Ordinal:** `921` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetSystemSecurityPermissions` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetsystemsecuritypermissions)

Returns the default values of the Security Descriptors of the machine-wide launch and access permissions, as well as launch and access limits. (Forwarded directly from `ole32!CoGetSystemSecurityPermissions` to `api-ms-win-core-com-private-l1-1-1.CoGetSystemSecurityPermissions`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetSystemSecurityPermissions`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetSystemSecurityPermissions`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetSystemSecurityPermissions(std::int32_t comSDType, void** ppSD)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `comSDType` | `std::int32_t` | `in` | `4/4B` | A value from the COMSD enumeration. Specifies the type of the requested system security permissions, such as launch permissions, access permissions, launch restrictions, and access restrictions. |
| 1 | `ppSD` | `void**` | `out` | `8/4B` | Pointer to a caller-supplied variable that this routine sets to the address of a buffer containing the SECURITY_DESCRIPTOR for the system security permissions. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_FAIL`, `E_OUTOFMEMORY`
```cpp
void* ppSDOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoGetSystemSecurityPermissions(0, &ppSDOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoGetSystemWow64DirectoryW`

**Kind:** `Function` | **Ordinal:** `922` | **RVA:** `0x4B080` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wow64apiset/nf-wow64apiset-getsystemwow64directoryw)

Retrieves the path of the system directory used by WOW64. This directory is not present on 32-bit Windows.

- **Internal Behavior / Modes:** Contains WoW64 / 32-bit compatibility path; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `kernelbase!GetSystemWow64DirectoryW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::uint32_t CBNT_WINAPI CoGetSystemWow64DirectoryW(wchar_t* buffer, std::uint32_t uSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `wchar_t*` | `out` | `8/4B` | A pointer to the buffer to receive the path. This path does not end with a backslash. |
| 1 | `uSize` | `std::uint32_t` | `in` | `4/4B` | The maximum size of the buffer, in TCHARs . |

- **Returns:** If the function succeeds, the return value is the length, in TCHARs , of the string copied to the buffer, not including the terminating null character.
- **Possible Error / Status Codes:** `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_BAD_ARGUMENTS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoGetSystemWow64DirectoryW(bufferBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoGetTreatAsClass`

**Kind:** `Forwarded` | **Ordinal:** `923` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoGetTreatAsClass` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogettreatasclass)

Returns the CLSID of an object that can emulate the specified object. (Forwarded directly from `ole32!CoGetTreatAsClass` to `api-ms-win-core-com-l1-1-0.CoGetTreatAsClass`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetTreatAsClass`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetTreatAsClass`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetTreatAsClass(const GUID* clsidOld, GUID* pClsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const GUID*` | `in` | `8/4B` | The CLSID of the object that can be emulated (treated as) an object with a different CLSID. |
| 1 | `pClsidNew` | `GUID*` | `out` | `8/4B` | A pointer to where the CLSID that can emulate clsidOld objects is retrieved. This parameter cannot be NULL . If there is no emulation information for clsidOld objects, the clsidOld parameter is supplied. |

- **Returns:** This function can return the following values, as well as any error values returned by the CLSIDFromString function.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `REGDB_E_READREGDB`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoGetTreatAsClass(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoHandlePriorityEventsFromMessagePump`

**Kind:** `Forwarded` | **Ordinal:** `924` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `COMBASE.#111` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/messagedispatcherapi/nf-messagedispatcherapi-cohandlepriorityeventsfrommessagepump)

Called by message dispatchers on an ASTA thread after dispatching a windows message to provide an opportunity for short-running infrastructural COM calls and other high-priority or short-running COM work to be dispatched between messages. (Forwarded directly from `ole32!CoHandlePriorityEventsFromMessagePump` to `COMBASE.#111`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!#111`.
- **Direct Callees:** `combase!#111`
- **Signature:** `void CBNT_WINAPI CoHandlePriorityEventsFromMessagePump()`

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoHandlePriorityEventsFromMessagePump(); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoImpersonateClient`

**Kind:** `Forwarded` | **Ordinal:** `925` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoImpersonateClient` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coimpersonateclient)

Enables the server to impersonate the client of the current call for the duration of the call. (Forwarded directly from `ole32!CoImpersonateClient` to `api-ms-win-core-com-l1-1-0.CoImpersonateClient`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoImpersonateClient`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoImpersonateClient`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoImpersonateClient()`

- **Returns:** This function supports the standard return values, including S_OK.
- **Possible Error / Status Codes:** `S_OK`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoImpersonateClient();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoIncrementMTAUsage`

**Kind:** `Forwarded` | **Ordinal:** `926` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoIncrementMTAUsage` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coincrementmtausage)

Keeps MTA support active when no MTA threads are running. (Forwarded directly from `ole32!CoIncrementMTAUsage` to `api-ms-win-core-com-l1-1-0.CoIncrementMTAUsage`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoIncrementMTAUsage`; Executes 3 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `combase!CoIncrementMTAUsage`
- **Signature:** `std::int32_t CBNT_WINAPI CoIncrementMTAUsage(void* pCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCookie` | `void*` | `out` | `8/4B` | Address of a PVOID variable that receives the cookie for the CoDecrementMTAUsage function, or NULL if the call fails. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoIncrementMTAUsage(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInitialize`

**Kind:** `Function` | **Ordinal:** `927` | **RVA:** `0x2FE70` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coinitialize)

Initializes the COM library on the current thread and identifies the concurrency model as single-thread apartment (STA). New applications should call CoInitializeEx instead of CoInitialize. If you want to use the Windows Runtime, you must call RoInitialize or Windows::Foundation::Initialize instead.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoInitializeEx`
- **Callers (306 across corpus):** `aclui!EditConditionInternal`, `aclui!EditSecurityEx2`, `aclui!CSidCache::GetGroupCommonNameFromFQDN`, `aclui!CSidCache::InternalLookupNames`, `aclui!CSecurityDialogData::SqmStartSession`, `aclui!CSecurityPage::_DlgProc`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitialize(void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoInitialize(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInitializeEx`

**Kind:** `Forwarded` | **Ordinal:** `928` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoInitializeEx` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinitializeex)

Initializes the COM library for use by the calling thread, sets the thread's concurrency model, and creates a new apartment for the thread if one is required. (Forwarded directly from `ole32!CoInitializeEx` to `api-ms-win-core-com-l1-1-0.CoInitializeEx`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoInitializeEx`; Checks flag/bitmask branch(es): `dwCoInit & 0xE`, `dwCoInit & 0xA`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoInitializeEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitializeEx(void* pvReserved, std::uint32_t dwCoInit)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 1 | `dwCoInit` | `std::uint32_t` | `in` | `4/4B` | The concurrency model and initialization options for the thread. Values for this parameter are taken from the COINIT enumeration. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoInitializeEx(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInitializeSecurity`

**Kind:** `Forwarded` | **Ordinal:** `929` | **CC:** `stdcall` | **x86 stack:** `36B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoInitializeSecurity` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinitializesecurity)

Registers security and sets the default security values for the process. (Forwarded directly from `ole32!CoInitializeSecurity` to `api-ms-win-core-com-l1-1-0.CoInitializeSecurity`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoInitializeSecurity`; Checks flag/bitmask branch(es): `dwCapabilities & 0x4000`, `g_GLBOPT_RoFlags & 0x40`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoInitializeSecurity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitializeSecurity(void* pSecDesc, std::int32_t cAuthSvc, void* asAuthSvc, void* pReserved1, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthList, std::uint32_t dwCapabilities, void* pReserved3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSecDesc` | `void*` | `in, opt` | `8/4B` | The access permissions that a server will use to receive calls. This parameter is used by COM only when a server calls CoInitializeSecurity . |
| 1 | `cAuthSvc` | `std::int32_t` | `in` | `4/4B` | The count of entries in the asAuthSvc parameter. This parameter is used by COM only when a server calls CoInitializeSecurity . |
| 2 | `asAuthSvc` | `void*` | `in, opt` | `8/4B` | An array of authentication services that a server is willing to use to receive a call. This parameter is used by COM only when a server calls CoInitializeSecurity . For more information, see SOLE_AUTHENTICATION_SERVICE . |
| 3 | `pReserved1` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 4 | `dwAuthnLevel` | `std::uint32_t` | `in` | `4/4B` | The default authentication level for the process. Both servers and clients use this parameter when they call CoInitializeSecurity . |
| 5 | `dwImpLevel` | `std::uint32_t` | `in` | `4/4B` | The default impersonation level for proxies. The value of this parameter is used only when the process is a client. |
| 6 | `pAuthList` | `void*` | `in, opt` | `8/4B` | A pointer to SOLE_AUTHENTICATION_LIST , which is an array of SOLE_AUTHENTICATION_INFO structures. |
| 7 | `dwCapabilities` | `std::uint32_t` | `in` | `4/4B` | Additional capabilities of the client or server, specified by setting one or more EOLE_AUTHENTICATION_CAPABILITIES values. |
| 8 | `pReserved3` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `RPC_E_TOO_LATE`, `RPC_E_NO_GOOD_SECURITY_PACKAGES`, `E_OUT_OF_MEMORY`, `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `CO_E_NOTINITIALIZED`, `E_UNEXPECTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoInitializeSecurity(nullptr, 0, nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInitializeWOW`

**Kind:** `Function` | **Ordinal:** `930` | **RVA:** `0x47840` | **CC:** `stdcall` | **x86 stack:** `8B`

Initializes wow within the COM runtime; delegates to `combase!CoInitializeWOW`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoInitializeWOW`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitializeWOW(void* mallocInterface, void* wowThunk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mallocInterface` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing malloc interface storage. |
| 1 | `wowThunk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wow thunk storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_INIT_TLS`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoInitializeWOW(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInstall`

**Kind:** `Function` | **Ordinal:** `931` | **RVA:** `0x57CC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coinstall)

[This function is not supported and may be altered or unavailable in the future.] Installs the requested COM server application.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `advapi32!InstallApplication`, `ole32!IsWppLevelEnabled`, `ole32!ComTraceMessage`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoInstall(void* pbc, std::uint32_t dwFlags, void* pClassSpec, void* pQuery, wchar_t* pszCodeBase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbc` | `void*` | `in` | `8/4B` | Reserved for future use; this value must be NULL . |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; this value must be 0. |
| 2 | `pClassSpec` | `void*` | `in` | `8/4B` | A pointer to a uCLSSPEC union. The tyspec member must be set to TYSPEC_CLSID and the clsid member must be set to the CLSID to be installed. For more information, see TYSPEC . |
| 3 | `pQuery` | `void*` | `in` | `8/4B` | A pointer to a QUERYCONTEXT structure. The dwContext field must be set to the desired CLSCTX value. For more information, see QUERYCONTEXT . |
| 4 | `pszCodeBase` | `wchar_t*` | `in` | `8/4B` | Reserved for future use; this value must be NULL . |

- **Returns:** This function supports the standard return value E_INVALIDARG, as well as the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t pszCodeBaseBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoInstall(nullptr, 0U, nullptr, nullptr, pszCodeBaseBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoInvalidateRemoteMachineBindings`

**Kind:** `Forwarded` | **Ordinal:** `932` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoInvalidateRemoteMachineBindings` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinvalidateremotemachinebindings)

Tells the service control manager to flush any cached RPC binding handles for the specified computer. Only administrators may call this function. (Forwarded directly from `ole32!CoInvalidateRemoteMachineBindings` to `api-ms-win-core-com-l1-1-0.CoInvalidateRemoteMachineBindings`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoInvalidateRemoteMachineBindings`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoInvalidateRemoteMachineBindings`
- **Signature:** `std::int32_t CBNT_WINAPI CoInvalidateRemoteMachineBindings(wchar_t* pszMachineName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszMachineName` | `wchar_t*` | `in` | `8/4B` | The computer name for which binding handles should be flushed, or an empty string to signify that all handles in the cache should be flushed. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_ACCESSDENIED`, `E_INVALIDARG`
```cpp
wchar_t pszMachineNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoInvalidateRemoteMachineBindings(pszMachineNameBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoIsHandlerConnected`

**Kind:** `Forwarded` | **Ordinal:** `933` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoIsHandlerConnected` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coishandlerconnected)

Determines whether a remote object is connected to the corresponding in-process object. (Forwarded directly from `ole32!CoIsHandlerConnected` to `api-ms-win-core-com-l1-1-0.CoIsHandlerConnected`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoIsHandlerConnected`; Executes 2 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Direct Callees:** `combase!CoIsHandlerConnected`
- **Signature:** `std::int32_t CBNT_WINAPI CoIsHandlerConnected(void* pUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the controlling IUnknown interface on the remote object. |

- **Returns:** If the object is not remote or if it is remote and still connected, the return value is TRUE ; otherwise, it is FALSE .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoIsHandlerConnected(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoIsOle1Class`

**Kind:** `Forwarded` | **Ordinal:** `934` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-3-1.CoIsOle1Class` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coisole1class)

Determines whether the specified CLSID represents an OLE 1 object. (Forwarded directly from `ole32!CoIsOle1Class` to `api-ms-win-core-com-private-l1-3-1.CoIsOle1Class`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoIsOle1Class`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoIsOle1Class`
- **Signature:** `std::int32_t CBNT_WINAPI CoIsOle1Class(const GUID* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID to be checked. |

- **Returns:** If the CLSID refers to an OLE 1 object, the return value is TRUE ; otherwise, it is FALSE .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoIsOle1Class(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoLoadLibrary`

**Kind:** `Function` | **Ordinal:** `935` | **RVA:** `0x57DD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coloadlibrary)

Loads a specific DLL into the caller's process. CoLoadLibrary is equivalent to LoadLibraryEx . CoLoadLibrary does not affect the lifetime of the library.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!LoadLibraryWithLogging`
- **Callers (3 across corpus):** `odbcconf!Action_RegSvr`, `scansetting!sub_1800124F4`, `windows.ui.creddialogcontroller!ConsentUXContext::OnPublisherCertificateLinkClicked_`
- **Signature:** `HINSTANCE CBNT_WINAPI CoLoadLibrary(wchar_t* libName, std::int32_t bAutoFree)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `libName` | `wchar_t*` | `in` | `8/4B` | The name of the library to be loaded. |
| 1 | `bAutoFree` | `std::int32_t` | `in` | `4/4B` | This parameter is maintained for compatibility with 16-bit applications, but is ignored. |

- **Returns:** If the function succeeds, the return value is a handle to the loaded library; otherwise, it is NULL .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t libNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoLoadLibrary(libNameBuf, 0);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoLockObjectExternal`

**Kind:** `Forwarded` | **Ordinal:** `936` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoLockObjectExternal` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-colockobjectexternal)

Called either to lock an object to ensure that it stays in memory, or to release such a lock. (Forwarded directly from `ole32!CoLockObjectExternal` to `api-ms-win-core-com-l1-1-0.CoLockObjectExternal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoLockObjectExternal`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoLockObjectExternal`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Signature:** `std::int32_t CBNT_WINAPI CoLockObjectExternal(void* pUnk, std::int32_t fLock, std::int32_t fLastUnlockReleases)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the object to be locked or unlocked. |
| 1 | `fLock` | `std::int32_t` | `in` | `4/4B` | Indicates whether the object is to be locked or released. If this parameter is TRUE , the object is kept in memory, independent of AddRef / Release operations, registrations, or revocations. |
| 2 | `fLastUnlockReleases` | `std::int32_t` | `in` | `4/4B` | If the lock is the last reference that is supposed to keep an object alive, specify TRUE to release all pointers to the object (there may be other references that are not supposed to keep it alive). |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, E_UNEXPECTED, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_OBJNOTREG`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_STACK`, `STATUS_UNWIND`, `STATUS_INVALID_DISPOSITION`, `STATUS_UNWIND_CONSOLIDATE`, `STATUS_LONGJUMP`, `STATUS_BAD_FUNCTION_TABLE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoLockObjectExternal(nullptr, 0, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoMarshalHresult`

**Kind:** `Forwarded` | **Ordinal:** `937` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoMarshalHresult` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalhresult)

Marshals an HRESULT to the specified stream, from which it can be unmarshaled using the CoUnmarshalHresult function. (Forwarded directly from `ole32!CoMarshalHresult` to `api-ms-win-core-com-l1-1-0.CoMarshalHresult`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoMarshalHresult`; Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `combase!CoMarshalHresult`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalHresult(void* pstm, std::int32_t hresult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | A pointer to the marshaling stream. See IStream . |
| 1 | `hresult` | `std::int32_t` | `in` | `4/4B` | The HRESULT in the originating process. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `STG_E_MEDIUMFULL`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoMarshalHresult(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoMarshalInterThreadInterfaceInStream`

**Kind:** `Forwarded` | **Ordinal:** `938` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoMarshalInterThreadInterfaceInStream` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalinterthreadinterfaceinstream)

Marshals an interface pointer from one thread to another thread in the same process. (Forwarded directly from `ole32!CoMarshalInterThreadInterfaceInStream` to `api-ms-win-core-com-l1-1-0.CoMarshalInterThreadInterfaceInStream`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoMarshalInterThreadInterfaceInStream`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoMarshalInterThreadInterfaceInStream`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalInterThreadInterfaceInStream(const GUID* riid, void* pUnk, void* ppStm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface to be marshaled. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled, which must be derived from IUnknown . This parameter can be NULL . |
| 2 | `ppStm` | `void*` | `out` | `8/4B` | The address of the IStream * pointer variable that receives the interface pointer to the stream that contains the marshaled interface. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoMarshalInterThreadInterfaceInStream(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoMarshalInterface`

**Kind:** `Forwarded` | **Ordinal:** `939` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoMarshalInterface` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalinterface)

Writes into a stream the data required to initialize a proxy object in some client process. (Forwarded directly from `ole32!CoMarshalInterface` to `api-ms-win-core-com-l1-1-0.CoMarshalInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoMarshalInterface`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Checks flag/bitmask branch(es): `mshlflags & 0x7FF8FFC0`.
- **Direct Callees:** `combase!CoMarshalInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalInterface(void* pStm, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream to be used during marshaling. See IStream . |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 2 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 3 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. The possible values come from the enumeration MSHCTX . |
| 4 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 5 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | The flags that specify whether the data to be marshaled is to be transmitted back to the client process (the typical case) or written to a global table, where it can be retrieved by multiple clients. The possible values come from the MSHLFLAGS enumeration. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, the stream-access error values returned by IStream , as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoMarshalInterface(nullptr, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoPopServiceDomain`

**Kind:** `Forwarded` | **Ordinal:** `940` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoPopServiceDomain`

Pops service domain within the COM runtime; delegates to `combase!LeaveServiceDomain`. (Forwarded directly from `ole32!CoPopServiceDomain` to `api-ms-win-core-com-private-l1-1-1.CoPopServiceDomain`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoPopServiceDomain`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoPopServiceDomain`
- **Signature:** `std::int32_t CBNT_WINAPI CoPopServiceDomain(void** ppObjContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppObjContext` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned obj context. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* ppObjContextOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoPopServiceDomain(&ppObjContextOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoPushServiceDomain`

**Kind:** `Forwarded` | **Ordinal:** `941` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoPushServiceDomain`

Pushes service domain within the COM runtime; delegates to `combase!IsValidInterface`, `combase!IsApartmentInitialized`, `combase!CoVrfNotifyEnterServiceDomain`. (Forwarded directly from `ole32!CoPushServiceDomain` to `api-ms-win-core-com-private-l1-1-1.CoPushServiceDomain`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoPushServiceDomain`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoPushServiceDomain`
- **Signature:** `std::int32_t CBNT_WINAPI CoPushServiceDomain(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoPushServiceDomain(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoQueryAuthenticationServices`

**Kind:** `Forwarded` | **Ordinal:** `942` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoQueryAuthenticationServices` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryauthenticationservices)

Retrieves a list of the authentication services registered when the process called CoInitializeSecurity . (Forwarded directly from `ole32!CoQueryAuthenticationServices` to `api-ms-win-core-com-l1-1-0.CoQueryAuthenticationServices`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoQueryAuthenticationServices`; Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoQueryAuthenticationServices`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoQueryAuthenticationServices(std::uint32_t* pcAuthSvc, void** asAuthSvc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pcAuthSvc` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the number of entries returned in the asAuthSvc array. |
| 1 | `asAuthSvc` | `void**` | `out` | `8/4B` | A pointer to an array of SOLE_AUTHENTICATION_SERVICE structures. The list is allocated through a call to the CoTaskMemAlloc function. The caller must free the list when finished with it by calling the CoTaskMemFree function. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pcAuthSvcVal{};
void* asAuthSvcOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoQueryAuthenticationServices(&pcAuthSvcVal, &asAuthSvcOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoQueryClientBlanket`

**Kind:** `Forwarded` | **Ordinal:** `943` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoQueryClientBlanket` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryclientblanket)

Called by the server to find out about the client that invoked the method executing on the current thread. This is a helper function for IServerSecurity::QueryBlanket . (Forwarded directly from `ole32!CoQueryClientBlanket` to `api-ms-win-core-com-l1-1-0.CoQueryClientBlanket`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoQueryClientBlanket`; Executes 3 conditional branch(es) and 0 loop(s) across ~48 decompiled lines.
- **Direct Callees:** `combase!CoQueryClientBlanket`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoQueryClientBlanket(std::uint32_t* pAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pPrivs, std::uint32_t* pCapabilities)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAuthnSvc` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authentication service. This will be a single value taken from the authentication service constants . If the caller specifies NULL , the current authentication service is not retrieved. |
| 1 | `pAuthzSvc` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authorization service. This will be a single value taken from the authorization constants . If the caller specifies NULL , the current authorization service is not retrieved. |
| 2 | `pServerPrincName` | `void*` | `out, opt` | `8/4B` | The current principal name. The string will be allocated by the callee using CoTaskMemAlloc , and must be freed by the caller using CoTaskMemFree . |
| 3 | `pAuthnLevel` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authentication level. This will be a single value taken from the authentication level constants . If the caller specifies NULL , the current authentication level is not retrieved. |
| 4 | `pImpLevel` | `std::uint32_t*` | `out, opt` | `8/4B` | This parameter must be NULL . |
| 5 | `pPrivs` | `void*` | `out, opt` | `8/4B` | A pointer to a handle that receives the privilege information for the client application. |
| 6 | `pCapabilities` | `std::uint32_t*` | `inout, opt` | `8/4B` | A pointer to return flags indicating capabilities of the call. To request that the principal name be returned in fullsic form if Schannel is the authentication service, the caller can set the EOAC_MAKE_FULLSIC flag in this parameter. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t pAuthnSvcVal{};
std::uint32_t pAuthzSvcVal{};
std::uint32_t pAuthnLevelVal{};
std::uint32_t pImpLevelVal{};
std::uint32_t pCapabilitiesVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoQueryClientBlanket(std::uint32_t* pAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pPrivs, std::uint32_t* pCapabilities);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoQueryProxyBlanket`

**Kind:** `Forwarded` | **Ordinal:** `944` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoQueryProxyBlanket` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryproxyblanket)

Retrieves the authentication information the client uses to make calls on the specified proxy. This is a helper function for IClientSecurity::QueryBlanket . (Forwarded directly from `ole32!CoQueryProxyBlanket` to `api-ms-win-core-com-l1-1-0.CoQueryProxyBlanket`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoQueryProxyBlanket`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoQueryProxyBlanket`
- **Signature:** `std::int32_t CBNT_WINAPI CoQueryProxyBlanket(void* pProxy, std::uint32_t* pwAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pAuthInfo, std::uint32_t* pCapabilites)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxy` | `void*` | `in` | `8/4B` | A pointer indicating the proxy to query. This parameter cannot be NULL . For more information, see the Remarks section. |
| 1 | `pwAuthnSvc` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authentication service. This will be a single value taken from the authentication service constants . This parameter cannot be NULL . |
| 2 | `pAuthzSvc` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authorization service. This will be a single value taken from the authorization constants . If the caller specifies NULL , the current authorization service is not retrieved. |
| 3 | `pServerPrincName` | `void*` | `out, opt` | `8/4B` | The current principal name. The string will be allocated by the callee using CoTaskMemAlloc , and must be freed by the caller using CoTaskMemFree . |
| 4 | `pAuthnLevel` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current authentication level. This will be a single value taken from the authentication level constants . If the caller specifies NULL , the current authentication level is not retrieved. |
| 5 | `pImpLevel` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the current impersonation level. This will be a single value taken from the impersonation level constants . If the caller specifies NULL , the current impersonation level is not retrieved. |
| 6 | `pAuthInfo` | `void*` | `out, opt` | `8/4B` | A pointer to a handle that receives the identity of the client that was passed to the last IClientSecurity::SetBlanket call (or the default value). |
| 7 | `pCapabilites` | `std::uint32_t*` | `out, opt` | `8/4B` | A pointer to a variable that receives the capabilities of the proxy. If the caller specifies NULL , the current capability flags are not retrieved. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `E_NOINTERFACE`
```cpp
std::uint32_t pwAuthnSvcVal{};
std::uint32_t pAuthzSvcVal{};
std::uint32_t pAuthnLevelVal{};
std::uint32_t pImpLevelVal{};
std::uint32_t pCapabilitesVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoQueryProxyBlanket(void* pProxy, std::uint32_t* pwAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pAuthInfo, std::uint32_t* pCapabilites);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoQueryReleaseObject`

**Kind:** `Function` | **Ordinal:** `945` | **RVA:** `0x3B360` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `COM runtime` constant-return stub for `query release object` in `ole32.dll` (accepts `1` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Callers (2 across corpus):** `ole32!CDdeServerCallMgr::AddRef`, `ole32!CMonikerFactory::AddRef`
- **Signature:** `std::uintptr_t CBNT_WINAPI CoQueryReleaseObject(void* targetObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing target object storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoQueryReleaseObject(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoReactivateObject`

**Kind:** `Forwarded` | **Ordinal:** `946` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoReactivateObject`

Executes COM runtime `reactivate object` operation in `combase.dll`; delegates to `combase!CIDObject::Reactivate`, `combase!CIDObject::Release`. (Forwarded directly from `ole32!CoReactivateObject` to `api-ms-win-core-com-private-l1-1-1.CoReactivateObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoReactivateObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoReactivateObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoReactivateObject(void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoReactivateObject(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterActivationFilter`

**Kind:** `Forwarded` | **Ordinal:** `947` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRegisterActivationFilter` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisteractivationfilter)

Registers a process-wide filter to process activation requests. (Forwarded directly from `ole32!CoRegisterActivationFilter` to `api-ms-win-core-com-l1-1-0.CoRegisterActivationFilter`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterActivationFilter`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRegisterActivationFilter`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterActivationFilter(void* pActivationFilter)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pActivationFilter` | `void*` | `in` | `8/4B` | Pointer to the filter to register. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOT_SUPPORTED`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterActivationFilter(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterChannelHook`

**Kind:** `Forwarded` | **Ordinal:** `948` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.#112` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregisterchannelhook)

Registers a channel hook. (Forwarded directly from `ole32!CoRegisterChannelHook` to `COMBASE.#112`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!#112`.
- **Direct Callees:** `combase!#112`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterChannelHook(const GUID* extensionUuid, void* pChannelHook)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `extensionUuid` | `const GUID*` | `in` | `8/4B` | The extension to register. |
| 1 | `pChannelHook` | `void*` | `in` | `8/4B` | The channel hook to register. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterChannelHook(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterClassObject`

**Kind:** `Forwarded` | **Ordinal:** `949` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRegisterClassObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisterclassobject)

Registers an EXE class object with OLE so other applications can connect to it. (Forwarded directly from `ole32!CoRegisterClassObject` to `api-ms-win-core-com-l1-1-0.CoRegisterClassObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterClassObject`; Checks flag/bitmask branch(es): `dwClsContext & 0xFFFFFFE2`, `flags & 0xFFFFFFE0`, `flags & 0xF`, `flags & 0x10`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `combase!CoRegisterClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterClassObject(const GUID* rclsid, void* pUnk, std::uint32_t dwClsContext, std::uint32_t flags, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID to be registered. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the class object whose availability is being published. |
| 2 | `dwClsContext` | `std::uint32_t` | `in` | `4/4B` | The context in which the executable code is to be run. For information on these context values, see the CLSCTX enumeration. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Indicates how connections are made to the class object. For information on these flags, see the REGCLS enumeration. |
| 4 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a value that identifies the class object registered; later used by the CoRevokeClassObject function to revoke the registration. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `REGDB_E_CLASSNOTREG`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterClassObject(nullptr, nullptr, 0U, 0U, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterInitializeSpy`

**Kind:** `Forwarded` | **Ordinal:** `950` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoRegisterInitializeSpy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregisterinitializespy)

Registers an implementation of the IInitializeSpy interface. The IInitializeSpy interface is defined to allow developers to perform initialization and cleanup on COM apartments. (Forwarded directly from `ole32!CoRegisterInitializeSpy` to `api-ms-win-core-com-private-l1-1-1.CoRegisterInitializeSpy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterInitializeSpy`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoRegisterInitializeSpy`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterInitializeSpy(void* pSpy, ULARGE_INTEGER* puliCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSpy` | `void*` | `in` | `8/4B` | A pointer to an instance of the IInitializeSpy implementation. |
| 1 | `puliCookie` | `ULARGE_INTEGER*` | `out` | `8/4B` | The address at which to store a cookie that identifies this registration. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_NOINTERFACE`, `E_OUTOFMEMORY`, `CO_E_INIT_TLS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterInitializeSpy(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterMallocSpy`

**Kind:** `Forwarded` | **Ordinal:** `951` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoRegisterMallocSpy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregistermallocspy)

Registers an implementation of the IMallocSpy interface, thereafter requiring OLE to call its wrapper methods around every call to the corresponding IMalloc method. (Forwarded directly from `ole32!CoRegisterMallocSpy` to `api-ms-win-core-com-private-l1-1-1.CoRegisterMallocSpy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterMallocSpy`; Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRegisterMallocSpy`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterMallocSpy(void* pMallocSpy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMallocSpy` | `void*` | `in` | `8/4B` | A pointer to an instance of the IMallocSpy implementation. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `CO_E_OBJISREG`, `E_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterMallocSpy(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterMessageFilter`

**Kind:** `Function` | **Ordinal:** `952` | **RVA:** `0x478E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregistermessagefilter)

Registers with OLE the instance of an IMessageFilter interface, which is to be used for handling concurrency issues on the current thread. Only one message filter can be registered for each thread. Threads in multithreaded apartments cannot have message filters.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoRegisterMessageFilter`
- **Callers (14 across corpus):** `mfc140!COleMessageFilter::Register`, `mfc140!COleMessageFilter::Revoke`, `mfc140d!COleMessageFilter::Register`, `mfc140d!COleMessageFilter::Revoke`, `mfc140u!COleMessageFilter::Register`, `mfc140u!COleMessageFilter::Revoke`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterMessageFilter(void* messageFilter, void* messageFilter2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `messageFilter` | `void*` | `in, opt` | `8/4B` | A pointer to the IMessageFilter interface on the message filter. This message filter should be registered on the current thread, replacing the previous message filter (if any). |
| 1 | `messageFilter2` | `void*` | `out, opt` | `8/4B` | Address of the IMessageFilter * pointer variable that receives the interface pointer to the previously registered message filter. If there was no previously registered message filter for the current thread, the value of * lplpMessageFilter is NULL . |

- **Returns:** If the instance was registered or revoked successfully, the return value is S_OK; otherwise, it is S_FALSE.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterMessageFilter(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterPSClsid`

**Kind:** `Forwarded` | **Ordinal:** `953` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRegisterPSClsid` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisterpsclsid)

Enables a downloaded DLL to register its custom interfaces within its running process so that the marshaling code will be able to marshal those interfaces. (Forwarded directly from `ole32!CoRegisterPSClsid` to `api-ms-win-core-com-l1-1-0.CoRegisterPSClsid`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterPSClsid`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRegisterPSClsid`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterPSClsid(const GUID* riid, const GUID* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const GUID*` | `in` | `8/4B` | A pointer to the IID of the interface to be registered. |
| 1 | `rclsid` | `const GUID*` | `in` | `8/4B` | A pointer to the CLSID of the DLL that contains the proxy/stub code for the custom interface specified by riid . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterPSClsid(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterSurrogate`

**Kind:** `Forwarded` | **Ordinal:** `954` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRegisterSurrogate` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregistersurrogate)

Registers the surrogate process through its ISurrogate interface pointer. (Forwarded directly from `ole32!CoRegisterSurrogate` to `api-ms-win-core-com-l1-1-0.CoRegisterSurrogate`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRegisterSurrogate`; Executes 2 conditional branch(es) and 0 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `combase!CoRegisterSurrogate`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterSurrogate(void* pSurrogate)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSurrogate` | `void*` | `in` | `8/4B` | A pointer to the ISurrogate interface on the surrogate process to be registered. |

- **Returns:** This function returns S_OK to indicate that the surrogate process was registered successfully.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOTINITIALIZED`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterSurrogate(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRegisterSurrogateEx`

**Kind:** `Function` | **Ordinal:** `955` | **RVA:** `0x47900` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers surrogate ex within the COM runtime; delegates to `combase!CoRegisterSurrogateEx`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoRegisterSurrogateEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterSurrogateEx(void* rguidProcessID, void* pISurrogate)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguidProcessID` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rguid process id storage. |
| 1 | `pISurrogate` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing i surrogate storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_ALREADYINITIALIZED`, `CO_E_NOTINITIALIZED`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRegisterSurrogateEx(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoReleaseMarshalData`

**Kind:** `Forwarded` | **Ordinal:** `956` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoReleaseMarshalData` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreleasemarshaldata)

Destroys a previously marshaled data packet. (Forwarded directly from `ole32!CoReleaseMarshalData` to `api-ms-win-core-com-l1-1-0.CoReleaseMarshalData`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoReleaseMarshalData`; Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoReleaseMarshalData`
- **Signature:** `std::int32_t CBNT_WINAPI CoReleaseMarshalData(void* pStm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream that contains the data packet to be destroyed. See IStream . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoReleaseMarshalData(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoReleaseServerProcess`

**Kind:** `Forwarded` | **Ordinal:** `957` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoReleaseServerProcess` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreleaseserverprocess)

Decrements the global per-process reference count. (Forwarded directly from `ole32!CoReleaseServerProcess` to `api-ms-win-core-com-l1-1-0.CoReleaseServerProcess`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoReleaseServerProcess`; Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.
- **Direct Callees:** `combase!CoReleaseServerProcess`
- **Signature:** `std::uint32_t CBNT_WINAPI CoReleaseServerProcess()`

- **Returns:** If the server application should initiate its cleanup, the function returns 0; otherwise, the function returns a nonzero value.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoReleaseServerProcess();
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CoResumeClassObjects`

**Kind:** `Forwarded` | **Ordinal:** `958` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoResumeClassObjects` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coresumeclassobjects)

Called by a server that can register multiple class objects to inform the SCM about all registered classes, and permits activation requests for those class objects. (Forwarded directly from `ole32!CoResumeClassObjects` to `api-ms-win-core-com-l1-1-0.CoResumeClassObjects`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoResumeClassObjects`; Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.
- **Direct Callees:** `combase!CoResumeClassObjects`
- **Signature:** `std::int32_t CBNT_WINAPI CoResumeClassObjects()`

- **Returns:** This function returns S_OK to indicate that the CLSID was retrieved successfully.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoResumeClassObjects();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRetireServer`

**Kind:** `Forwarded` | **Ordinal:** `959` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoRetireServer`

Executes COM runtime `retire server` operation in `combase.dll`; delegates to `combase!CRpcResolver::RetireServer`. (Forwarded directly from `ole32!CoRetireServer` to `api-ms-win-core-com-private-l1-1-1.CoRetireServer`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRetireServer`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRetireServer`
- **Signature:** `std::int32_t CBNT_WINAPI CoRetireServer(void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing g uid storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRetireServer(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRevertToSelf`

**Kind:** `Forwarded` | **Ordinal:** `960` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRevertToSelf` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreverttoself)

Restores the authentication information on a thread of execution. (Forwarded directly from `ole32!CoRevertToSelf` to `api-ms-win-core-com-l1-1-0.CoRevertToSelf`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRevertToSelf`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRevertToSelf`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevertToSelf()`

- **Returns:** This function supports the standard return values, including S_OK to indicate success.
- **Possible Error / Status Codes:** `S_OK`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRevertToSelf();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRevokeClassObject`

**Kind:** `Forwarded` | **Ordinal:** `961` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoRevokeClassObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-corevokeclassobject)

Informs OLE that a class object, previously registered with the CoRegisterClassObject function, is no longer available for use. (Forwarded directly from `ole32!CoRevokeClassObject` to `api-ms-win-core-com-l1-1-0.CoRevokeClassObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRevokeClassObject`; Executes 2 conditional branch(es) and 0 loop(s) across ~20 decompiled lines.
- **Direct Callees:** `combase!CoRevokeClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeClassObject(std::uint32_t dwRegister)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwRegister` | `std::uint32_t` | `in` | `4/4B` | A token previously returned from the CoRegisterClassObject function. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTREG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRevokeClassObject(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRevokeInitializeSpy`

**Kind:** `Forwarded` | **Ordinal:** `962` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoRevokeInitializeSpy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-corevokeinitializespy)

Revokes a registered implementation of the IInitializeSpy interface. (Forwarded directly from `ole32!CoRevokeInitializeSpy` to `api-ms-win-core-com-private-l1-1-1.CoRevokeInitializeSpy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRevokeInitializeSpy`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRevokeInitializeSpy`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeInitializeSpy(ULARGE_INTEGER uliCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uliCookie` | `ULARGE_INTEGER` | `in` | `8/8B` | A ULARGE_INTEGER cookie identifying the registration. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as S_OK to indicate success.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `CO_E_INIT_TLS`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRevokeInitializeSpy(ULARGE_INTEGER{});
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoRevokeMallocSpy`

**Kind:** `Forwarded` | **Ordinal:** `963` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoRevokeMallocSpy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-corevokemallocspy)

Revokes a registered IMallocSpy object. (Forwarded directly from `ole32!CoRevokeMallocSpy` to `api-ms-win-core-com-private-l1-1-1.CoRevokeMallocSpy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoRevokeMallocSpy`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoRevokeMallocSpy`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeMallocSpy()`

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OBJNOTREG`, `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoRevokeMallocSpy();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoSetCancelObject`

**Kind:** `Forwarded` | **Ordinal:** `964` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoSetCancelObject` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosetcancelobject)

Sets (registers) or resets (unregisters) a cancel object for use during subsequent cancel operations on the current thread. (Forwarded directly from `ole32!CoSetCancelObject` to `api-ms-win-core-com-l1-1-0.CoSetCancelObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoSetCancelObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoSetCancelObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetCancelObject(void* pUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in, opt` | `8/4B` | Pointer to the IUnknown interface on the cancel object to be set or reset on the current thread. If this parameter is NULL , the topmost cancel object is reset. |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_ACCESSDENIED`, `E_NOINTERFACE`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoSetCancelObject(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoSetMessageDispatcher`

**Kind:** `Forwarded` | **Ordinal:** `965` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `COMBASE.#110` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/messagedispatcherapi/nf-messagedispatcherapi-cosetmessagedispatcher)

Registers or unregisters the per-thread message dispatcher that is to be invoked when there are window messages available to dispatch within COM wait APIs on an ASTA thread. (Forwarded directly from `ole32!CoSetMessageDispatcher` to `COMBASE.#110`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!#110`.
- **Direct Callees:** `combase!#110`
- **Signature:** `void CBNT_WINAPI CoSetMessageDispatcher(void* iMessageDispatcher)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iMessageDispatcher` | `void*` | `in, opt` | `8/4B` | If non-null, message dispatcher object to register. This object must also implement IWeakReferenceSource . If null, unregisters the current message dispatcher. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoSetMessageDispatcher(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoSetProxyBlanket`

**Kind:** `Forwarded` | **Ordinal:** `966` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoSetProxyBlanket` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosetproxyblanket)

Sets the authentication information that will be used to make calls on the specified proxy. This is a helper function for IClientSecurity::SetBlanket . (Forwarded directly from `ole32!CoSetProxyBlanket` to `api-ms-win-core-com-l1-1-0.CoSetProxyBlanket`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoSetProxyBlanket`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoSetProxyBlanket`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetProxyBlanket(void* pProxy, std::uint32_t dwAuthnSvc, std::uint32_t dwAuthzSvc, wchar_t* pServerPrincName, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthInfo, std::uint32_t dwCapabilities)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxy` | `void*` | `in` | `8/4B` | The proxy to be set. |
| 1 | `dwAuthnSvc` | `std::uint32_t` | `in` | `4/4B` | The authentication service to be used. For a list of possible values, see Authentication Service Constants . |
| 2 | `dwAuthzSvc` | `std::uint32_t` | `in` | `4/4B` | The authorization service to be used. For a list of possible values, see Authorization Constants . |
| 3 | `pServerPrincName` | `wchar_t*` | `in, opt` | `8/4B` | The server principal name to be used with the authentication service. If COLE_DEFAULT_PRINCIPAL is specified, DCOM will pick a principal name using its security blanket negotiation algorithm. |
| 4 | `dwAuthnLevel` | `std::uint32_t` | `in` | `4/4B` | The authentication level to be used. For a list of possible values, see Authentication Level Constants . |
| 5 | `dwImpLevel` | `std::uint32_t` | `in` | `4/4B` | The impersonation level to be used. For a list of possible values, see Impersonation Level Constants . |
| 6 | `pAuthInfo` | `void*` | `in, opt` | `8/4B` | A pointer to an RPC_AUTH_IDENTITY_HANDLE value that establishes the identity of the client. |
| 7 | `dwCapabilities` | `std::uint32_t` | `in` | `4/4B` | The capabilities of this proxy. For a list of possible values, see the EOLE_AUTHENTICATION_CAPABILITIES enumeration. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_NOINTERFACE`
```cpp
wchar_t pServerPrincNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, pServerPrincNameBuf, 0U, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoSetState`

**Kind:** `Function` | **Ordinal:** `967` | **RVA:** `0x45610` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `COM runtime` constant-return stub for `set state` in `ole32.dll` (accepts `1` ABI parameter(s)): returns `S_OK` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `S_OK`.
- **Callers (1 across corpus):** `ole32!CDdeServerCallMgr::GetProtocolVersion`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetState(void* stateObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stateObject` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing state object storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoSetState(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoSuspendClassObjects`

**Kind:** `Forwarded` | **Ordinal:** `968` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoSuspendClassObjects` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosuspendclassobjects)

Prevents any new activation requests from the SCM on all class objects registered within the process. (Forwarded directly from `ole32!CoSuspendClassObjects` to `api-ms-win-core-com-l1-1-0.CoSuspendClassObjects`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoSuspendClassObjects`; Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.
- **Direct Callees:** `combase!CoSuspendClassObjects`
- **Signature:** `std::int32_t CBNT_WINAPI CoSuspendClassObjects()`

- **Returns:** This function returns S_OK to indicate that the activation of class objects was successfully suspended.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoSuspendClassObjects();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoSwitchCallContext`

**Kind:** `Forwarded` | **Ordinal:** `969` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoSwitchCallContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coswitchcallcontext)

Switches the call context object used by CoGetCallContext . (Forwarded directly from `ole32!CoSwitchCallContext` to `api-ms-win-core-com-l1-1-0.CoSwitchCallContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoSwitchCallContext`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoSwitchCallContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoSwitchCallContext(void* pNewObject, void** ppOldObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNewObject` | `void*` | `in, opt` | `8/4B` | A pointer to an interface on the new call context object. COM stores this pointer without adding a reference to the pointer until CoSwitchCallContext is called with another object. |
| 1 | `ppOldObject` | `void**` | `out` | `8/4B` | The address of pointer variable that receives a pointer to the call context object of the call currently in progress. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_OUT_OF_MEMORY`
```cpp
void* ppOldObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoSwitchCallContext(nullptr, &ppOldObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoTaskMemAlloc`

**Kind:** `Forwarded` | **Ordinal:** `970` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoTaskMemAlloc` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemalloc)

Allocates a block of task memory in the same way that IMalloc::Alloc does. (Forwarded directly from `ole32!CoTaskMemAlloc` to `api-ms-win-core-com-l1-1-0.CoTaskMemAlloc`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoTaskMemAlloc`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoTaskMemAlloc`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `void* CBNT_WINAPI CoTaskMemAlloc(std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cb` | `std::size_t` | `in` | `8/4B` | The size of the memory block to be allocated, in bytes. |

- **Returns:** If the function succeeds, it returns the allocated memory block. Otherwise, it returns NULL .
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoTaskMemAlloc(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CoTaskMemFree`

**Kind:** `Forwarded` | **Ordinal:** `971` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoTaskMemFree` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemfree)

Frees a block of task memory previously allocated through a call to the CoTaskMemAlloc or CoTaskMemRealloc function. (Forwarded directly from `ole32!CoTaskMemFree` to `api-ms-win-core-com-l1-1-0.CoTaskMemFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoTaskMemFree`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI CoTaskMemFree(void* pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in, opt` | `8/4B` | A pointer to the memory block to be freed. If this parameter is NULL , the function has no effect. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoTaskMemFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoTaskMemRealloc`

**Kind:** `Forwarded` | **Ordinal:** `972` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoTaskMemRealloc` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemrealloc)

Changes the size of a previously allocated block of task memory. (Forwarded directly from `ole32!CoTaskMemRealloc` to `api-ms-win-core-com-l1-1-0.CoTaskMemRealloc`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoTaskMemRealloc`; Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!CoTaskMemRealloc`
- **Signature:** `void* CBNT_WINAPI CoTaskMemRealloc(void* pv, std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in, opt` | `8/4B` | A pointer to the memory block to be reallocated. This parameter can be NULL , as discussed in Remarks. |
| 1 | `cb` | `std::size_t` | `in` | `8/4B` | The size of the memory block to be reallocated, in bytes. This parameter can be 0, as discussed in Remarks. |

- **Returns:** If the function succeeds, it returns the reallocated memory block. Otherwise, it returns NULL .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoTaskMemRealloc(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!CoTestCancel`

**Kind:** `Forwarded` | **Ordinal:** `973` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoTestCancel` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotestcancel)

Determines whether the call being executed on the server has been canceled by the client. (Forwarded directly from `ole32!CoTestCancel` to `api-ms-win-core-com-l1-1-0.CoTestCancel`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoTestCancel`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `combase!CoTestCancel`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoTestCancel()`

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `RPC_S_CALLPENDING`, `RPC_E_CALL_CANCELED`, `S_OK`, `E_NOINTERFACE`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoTestCancel();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoTreatAsClass`

**Kind:** `Forwarded` | **Ordinal:** `974` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-3-1.CoTreatAsClass` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cotreatasclass)

Establishes or removes an emulation, in which objects of one class are treated as objects of a different class. (Forwarded directly from `ole32!CoTreatAsClass` to `api-ms-win-core-com-private-l1-3-1.CoTreatAsClass`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoTreatAsClass`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoTreatAsClass`
- **Signature:** `std::int32_t CBNT_WINAPI CoTreatAsClass(const GUID* clsidOld, const GUID* clsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const GUID*` | `in` | `8/4B` | The CLSID of the object to be emulated. |
| 1 | `clsidNew` | `const GUID*` | `in` | `8/4B` | The CLSID of the object that should emulate the original object. This replaces any existing emulation for clsidOld . This parameter can be CLSID_NULL, in which case any existing emulation for clsidOld is removed. |

- **Returns:** This function can return the standard return values E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `REGDB_E_WRITEREGDB`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoTreatAsClass(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoTryGetInterceptorForAppModelVirtualization`

**Kind:** `Function` | **Ordinal:** `975` | **RVA:** `0x5AB00` | **CC:** `stdcall` | **x86 stack:** `16B`

Attempts to get interceptor for app model virtualization within the COM runtime; delegates to `ole32!wil::details::in1diag3::Return_Hr`, `ole32!GenericInstantiator<...>::CreateInstance`, `ole32!wil::details::in1diag3::_FailFast_Hr`, `ole32!wil::com_ptr_t<...>::~com_ptr_t<...>`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!wil::details::in1diag3::Return_Hr`, `ole32!GenericInstantiator<...>::CreateInstance`, `ole32!wil::details::in1diag3::_FailFast_Hr`, `ole32!wil::com_ptr_t<...>::~com_ptr_t<...>`, `ole32!Interceptor::TryCreateFromTypeInfo`, `ole32!TryGetAdHocInterceptor`
- **Signature:** `std::int32_t CBNT_WINAPI CoTryGetInterceptorForAppModelVirtualization(void* iidIntercepted, void* punkOuter, const void* iid, char** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iidIntercepted` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iid intercepted storage. |
| 1 | `punkOuter` | `void*` | `out, opt` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving punk outer on output. |
| 2 | `iid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying iid input data. |
| 3 | `ppv` | `char**` | `out` | `8/4B` | Address of a pointer variable (`char**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
char* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoTryGetInterceptorForAppModelVirtualization(nullptr, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoUninitialize`

**Kind:** `Forwarded` | **Ordinal:** `976` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoUninitialize` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-couninitialize)

Closes the COM library on the current thread, unloads all DLLs loaded by the thread, frees any other resources that the thread maintains, and forces all RPC connections on the thread to close. (Forwarded directly from `ole32!CoUninitialize` to `api-ms-win-core-com-l1-1-0.CoUninitialize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoUninitialize`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoUninitialize`
- **Syscall Reach:** `NtQuerySystemInformation`, `NtRaiseHardError`, `NtRaiseException`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Signature:** `void CBNT_WINAPI CoUninitialize()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_POSSIBLE_DEADLOCK`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_FAIL_FAST_EXCEPTION`, `STATUS_TIMEOUT`, `STATUS_SUCCESS`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoUninitialize(); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoUnloadingWOW`

**Kind:** `Function` | **Ordinal:** `977` | **RVA:** `0x47920` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes COM runtime `unloading wow` operation in `ole32.dll`; delegates to `combase!CNdrStream::Commit`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CNdrStream::Commit`
- **Signature:** `std::int32_t CBNT_WINAPI CoUnloadingWOW(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoUnloadingWOW(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoUnmarshalHresult`

**Kind:** `Forwarded` | **Ordinal:** `978` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoUnmarshalHresult` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-counmarshalhresult)

Unmarshals an HRESULT type from the specified stream. (Forwarded directly from `ole32!CoUnmarshalHresult` to `api-ms-win-core-com-l1-1-0.CoUnmarshalHresult`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoUnmarshalHresult`; Executes 2 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `combase!CoUnmarshalHresult`
- **Signature:** `std::int32_t CBNT_WINAPI CoUnmarshalHresult(void* pstm, std::int32_t* phresult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | A pointer to the stream from which the HRESULT is to be unmarshaled. |
| 1 | `phresult` | `std::int32_t*` | `out` | `8/4B` | A pointer to the unmarshaled HRESULT . |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `E_INVALIDARG`
```cpp
std::int32_t phresultVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoUnmarshalHresult(nullptr, &phresultVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoUnmarshalInterface`

**Kind:** `Forwarded` | **Ordinal:** `979` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoUnmarshalInterface` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-counmarshalinterface)

Initializes a newly created proxy using data written into the stream by a previous call to the CoMarshalInterface function, and returns an interface pointer to that proxy. (Forwarded directly from `ole32!CoUnmarshalInterface` to `api-ms-win-core-com-l1-1-0.CoUnmarshalInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoUnmarshalInterface`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoUnmarshalInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CoUnmarshalInterface(void* pStm, const GUID* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream from which the interface is to be unmarshaled. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | A reference to the identifier of the interface to be unmarshaled. For IID_NULL , the returned interface is the one defined by the stream, objref.iid. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer for the unmarshaled interface. |

- **Returns:** This function can return the standard return value E_FAIL, errors returned by CoCreateInstance , and the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `S_OK`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTCONNECTED`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCoUnmarshalInterface(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoVrfCheckThreadState`

**Kind:** `Forwarded` | **Ordinal:** `980` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoVrfCheckThreadState`

Executes COM runtime `vrf check thread state` operation in `combase.dll`; delegates to `combase!ComVerifierSettings::VerifyThreadStateEnabled`, `combase!StringCchCopyA`, `combase!CoVrfFormatInitUninitMessagesWithStacks`, `ntdll!RtlApplicationVerifierStop`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`. (Forwarded directly from `ole32!CoVrfCheckThreadState` to `api-ms-win-core-com-private-l1-1-1.CoVrfCheckThreadState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoVrfCheckThreadState`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoVrfCheckThreadState`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoVrfCheckThreadState(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCoVrfCheckThreadState(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoVrfGetThreadState`

**Kind:** `Forwarded` | **Ordinal:** `981` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoVrfGetThreadState`

Executes COM runtime `vrf get thread state` operation in `combase.dll`; delegates to `combase!ComVerifierSettings::VerifyThreadStateEnabled`, `combase!COleTls::TLSAllocData`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`. (Forwarded directly from `ole32!CoVrfGetThreadState` to `api-ms-win-core-com-private-l1-1-1.CoVrfGetThreadState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoVrfGetThreadState`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!CoVrfGetThreadState`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoVrfGetThreadState(std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoVrfGetThreadState(&outQwordVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoVrfReleaseThreadState`

**Kind:** `Forwarded` | **Ordinal:** `982` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoVrfReleaseThreadState`

Executes COM runtime `vrf release thread state` operation in `combase.dll`; delegates to `combase!operator delete`. (Forwarded directly from `ole32!CoVrfReleaseThreadState` to `api-ms-win-core-com-private-l1-1-1.CoVrfReleaseThreadState`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoVrfReleaseThreadState`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoVrfReleaseThreadState`
- **Signature:** `void CBNT_WINAPI CoVrfReleaseThreadState(void* block)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `block` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing block storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeCoVrfReleaseThreadState(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!CoWaitForMultipleHandles`

**Kind:** `Forwarded` | **Ordinal:** `983` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoWaitForMultipleHandles` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cowaitformultiplehandles)

Waits for specified handles to be signaled or for a specified timeout period to elapse. (Forwarded directly from `ole32!CoWaitForMultipleHandles` to `api-ms-win-core-com-l1-1-0.CoWaitForMultipleHandles`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoWaitForMultipleHandles`; Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFE0`, `dwFlags & 0x18`, `dwFlags & 0x10`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoWaitForMultipleHandles`
- **Signature:** `std::int32_t CBNT_WINAPI CoWaitForMultipleHandles(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, HANDLE* pHandles, std::uint32_t* dwindex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The wait options. Possible values are taken from the COWAIT_FLAGS enumeration. |
| 1 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The timeout period, in milliseconds. |
| 2 | `cHandles` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pHandles array. |
| 3 | `pHandles` | `HANDLE*` | `in` | `8/4B` | An array of handles. |
| 4 | `dwindex` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that, when the returned status is S_OK, receives a value indicating the event that caused the function to return. |

- **Returns:** This function can return the following values. Note The return value of CoWaitForMultipleHandles can be nondeterministic if the COWAIT_ALERTABLE flag is set in dwFlags , or if pHandles includes one or more handles to mutex objects.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `S_OK`, `E_INVALIDARG`, `RPC_E_NO_SYNC`, `RPC_S_CALLPENDING`, `CO_E_NOT_SUPPORTED`
```cpp
HANDLE pHandlesVal{};
std::uint32_t dwindexVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoWaitForMultipleHandles(0U, 0U, 0U, &pHandlesVal, &dwindexVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CoWaitForMultipleObjects`

**Kind:** `Forwarded` | **Ordinal:** `984` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CoWaitForMultipleObjects` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cowaitformultipleobjects)

A replacement for CoWaitForMultipleHandles . This replacement API hides the options for CoWaitForMultipleHandles that are not supported in ASTA. (Forwarded directly from `ole32!CoWaitForMultipleObjects` to `api-ms-win-core-com-l1-1-0.CoWaitForMultipleObjects`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoWaitForMultipleObjects`; Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFFC`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `combase!CoWaitForMultipleObjects`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoWaitForMultipleObjects(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, const HANDLE* pHandles, std::uint32_t* dwindex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CWMO_FLAGS flag controlling whether call/window message reentrancy is enabled from this wait. By default, neither COM calls nor window messages are dispatched from CoWaitForMultipleObjects in ASTA. |
| 1 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The timeout in milliseconds of the wait. |
| 2 | `cHandles` | `std::uint32_t` | `in` | `4/4B` | The length of the pHandles array. Must be &lt;= 56. |
| 3 | `pHandles` | `const HANDLE*` | `in` | `8/4B` | An array of handles to waitable kernel objects. |
| 4 | `dwindex` | `std::uint32_t*` | `out` | `8/4B` | Receives the index of the handle that satisfied the wait. |

- **Returns:** Same return values as CoWaitForMultipleHandles , except the ASTA-specific CO_E_NOTSUPPORTED cases instead return E_INVALIDARG from all apartment types.
- **Possible Error / Status Codes:** `CO_E_NOTSUPPORTED`, `E_INVALIDARG`, `ERROR_SUCCESS`, `S_OK`, `RPC_E_NO_SYNC`, `RPC_S_CALLPENDING`, `CO_E_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t dwindexVal{};
const auto res = CbNt::Layers::Ole32::InvokeCoWaitForMultipleObjects(0U, 0U, 0U, nullptr, &dwindexVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ComPs_NdrDllCanUnloadNow`

**Kind:** `Function` | **Ordinal:** `985` | **RVA:** `0x3B360` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `COM runtime` constant-return stub for `m ps ndr dll can unload now` in `ole32.dll` (accepts `1` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Callers (2 across corpus):** `ole32!CDdeServerCallMgr::AddRef`, `ole32!CMonikerFactory::AddRef`
- **Signature:** `std::uintptr_t CBNT_WINAPI ComPs_NdrDllCanUnloadNow(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeComPs_NdrDllCanUnloadNow(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!ComPs_NdrDllGetClassObject`

**Kind:** `Function` | **Ordinal:** `986` | **RVA:** `0x5AD20` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes COM runtime `m ps ndr dll get class object` operation in `ole32.dll`; delegates to `combase!NdrOleDllGetClassObject`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!NdrOleDllGetClassObject`, `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `msdtctm!CDtcTmManager::InitUIServer`, `msdtctm!DllGetClassObject`, `msdtctm!MapGwTxDllGetClassObject`, `msdtctm!MapTxDllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI ComPs_NdrDllGetClassObject(const void* buf2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer, std::uint64_t* outQword, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buf2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buf2 input data. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 4 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 5 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `CLASS_E_CLASSNOTAVAILABLE`, `E_NOINTERFACE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* outPointerOut = nullptr;
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::Ole32::InvokeComPs_NdrDllGetClassObject(nullptr, 0ULL, 0ULL, &outPointerOut, &outQwordVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ComPs_NdrDllRegisterProxy`

**Kind:** `Function` | **Ordinal:** `987` | **RVA:** `0x5B400` | **CC:** `stdcall` | **x86 stack:** `20B`

Executes COM runtime `m ps ndr dll register proxy` operation in `ole32.dll`; delegates to `ole32!RegisterUnregisterProxy`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!RegisterUnregisterProxy`
- **Signature:** `std::uintptr_t CBNT_WINAPI ComPs_NdrDllRegisterProxy(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDll` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dll storage. |
| 1 | `pProxyFileList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned proxy file list. |
| 2 | `pclsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pclsid storage. |
| 3 | `rgiidNoCallFrame` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned rgiid no call frame. |
| 4 | `rgiidNoMarshal` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned rgiid no marshal. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* pProxyFileListOut = nullptr;
void* rgiidNoCallFrameOut = nullptr;
void* rgiidNoMarshalOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeComPs_NdrDllRegisterProxy(nullptr, &pProxyFileListOut, nullptr, &rgiidNoCallFrameOut, &rgiidNoMarshalOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!ComPs_NdrDllUnregisterProxy`

**Kind:** `Function` | **Ordinal:** `988` | **RVA:** `0x5B440` | **CC:** `stdcall` | **x86 stack:** `20B`

Executes COM runtime `m ps ndr dll unregister proxy` operation in `ole32.dll`; delegates to `ole32!RegisterUnregisterProxy`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!RegisterUnregisterProxy`
- **Signature:** `std::uintptr_t CBNT_WINAPI ComPs_NdrDllUnregisterProxy(void* hDll, void** pProxyFileList, void* pclsid, void** rgiidNoCallFrame, void** rgiidNoMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDll` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing dll storage. |
| 1 | `pProxyFileList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned proxy file list. |
| 2 | `pclsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pclsid storage. |
| 3 | `rgiidNoCallFrame` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned rgiid no call frame. |
| 4 | `rgiidNoMarshal` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned rgiid no marshal. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* pProxyFileListOut = nullptr;
void* rgiidNoCallFrameOut = nullptr;
void* rgiidNoMarshalOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeComPs_NdrDllUnregisterProxy(nullptr, &pProxyFileListOut, nullptr, &rgiidNoCallFrameOut, &rgiidNoMarshalOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!CreateAntiMoniker`

**Kind:** `Function` | **Ordinal:** `989` | **RVA:** `0x4CC60` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createantimoniker)

Creates and returns a new anti-moniker. In `ole32.dll`, it accepts 1 parameter(s) (`ppmk`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ntdll!RtlAllocateHeap`, `ole32!CAntiMoniker::CAntiMoniker`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `comsvcs!CNewMoniker::Inverse`, `devenum!sub_18000AB80`, `hlink!HrParseAntiMonikerString`, `ole32!CAntiMonikerCF_CreateInstance`, `ole32!CFileMoniker::Inverse`, `ole32!CItemMoniker::Inverse`
- **Signature:** `std::int32_t CBNT_WINAPI CreateAntiMoniker(void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppmk` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the new anti-moniker. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateAntiMoniker(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateBindCtx`

**Kind:** `Function` | **Ordinal:** `990` | **RVA:** `0x1A9B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createbindctx)

Returns a pointer to an implementation of IBindCtx (a bind context object). This object stores information about a particular moniker-binding operation.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `reserved & 0xFFFFFFFE`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ole32!CBindCtx::CBindCtx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (496 across corpus):** `activeds!CPathname::AllocatePathnameObject`, `activeds!GetObjectW`, `activeds!CPathname::Set`, `activeds!ADsGetObject`, `appresolver!sub_180029B90`, `appresolver!sub_18002F670`
- **Signature:** `std::int32_t CBNT_WINAPI CreateBindCtx(std::uint32_t reserved, void* ppbc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |
| 1 | `ppbc` | `void*` | `out` | `8/4B` | Address of an IBindCtx * pointer variable that receives the interface pointer to the new bind context object. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateBindCtx(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateClassMoniker`

**Kind:** `Function` | **Ordinal:** `991` | **RVA:** `0x33B20` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createclassmoniker)

Creates a class moniker that refers to the specified class. In `ole32.dll`, it accepts 2 parameter(s) (`rclsid`, `ppmk`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (18 across corpus):** `bdehdcfglib!sub_18000F3DC`, `developeroptionssettingshandlers!SystemSettings::DataModel::ExecuteAdminComObject`, `newdev!RegisterForIQueryCancelAutoplay`, `secureassessmenthandlers!SystemSettings::DataModel::ExecuteAdminComObject`, `settingshandlers_language!CLanguageFeaturesOnDemandSingleton::CheckForLanguage`, `settingshandlers_language!SystemSettings::DataModel::ExecuteAdminComObject`
- **Signature:** `std::int32_t CBNT_WINAPI CreateClassMoniker(const GUID* rclsid, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | A reference to the CLSID of the object type to which this moniker binds. |
| 1 | `ppmk` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the new class moniker. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateClassMoniker(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateDataAdviseHolder`

**Kind:** `Function` | **Ordinal:** `992` | **RVA:** `0x37750` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createdataadviseholder)

Retrieves a pointer to the OLE implementation of IDataAdviseHolder on the data advise holder object.

- **Internal Behavior / Modes:** Uses SEH (`__try`/`__except`) around user-mode memory access; Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (31 across corpus):** `cic!ATL::IDataObjectImpl<CSysColorCtrl>::DAdvise`, `comsnap!sub_18000DFE0`, `edgehtml!CServer::DAdvise`, `ieframe!CShellEmbedding::DAdvise`, `inked!sub_180005520`, `mfc140!COleControl::XDataObject::DAdvise`
- **Signature:** `std::int32_t CBNT_WINAPI CreateDataAdviseHolder(void* ppDAHolder)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppDAHolder` | `void*` | `out` | `8/4B` | Address of an IDataAdviseHolder pointer variable that receives the interface pointer to the new advise holder object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateDataAdviseHolder(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateDataCache`

**Kind:** `Function` | **Ordinal:** `993` | **RVA:** `0x814A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createdatacache)

Retrieves a pointer to a new instance of an OLE-provided implementation of a data cache.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidInterface`, `ole32!IsValidPtrOut`, `ntdll!RtlAllocateHeap`, `ole32!COleCache::COleCache`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (9 across corpus):** `edgehtml!CServer::EnsureCache`, `mfc140!COleControl::QueryDefHandler`, `mfc140d!COleControl::QueryDefHandler`, `mfc140u!COleControl::QueryDefHandler`, `mfc140ud!COleControl::QueryDefHandler`, `mfc42!COleControl::QueryDefHandler`
- **Signature:** `std::int32_t CBNT_WINAPI CreateDataCache(void* pUnkOuter, const GUID* rclsid, const GUID* iid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnkOuter` | `void*` | `in` | `8/4B` | If the cache is to be created as part of an aggregate, pointer to the controlling IUnknown of the aggregate. If not, the parameter should be NULL . |
| 1 | `rclsid` | `const GUID*` | `in` | `8/4B` | CLSID used to generate icon labels. This value is typically CLSID_NULL. |
| 2 | `iid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface the caller wants to use to communicate with the cache. This value is typically IID_IOleCache (defined in the OLE headers to equal the interface identifier for IOleCache ). |
| 3 | `ppv` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer to the supplied cache object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCreateDataCache(nullptr, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateErrorInfo`

**Kind:** `Forwarded` | **Ordinal:** `994` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoCreateErrorInfo` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-createerrorinfo)

Creates an instance of a generic error object. (Forwarded directly from `ole32!CreateErrorInfo` to `api-ms-win-core-com-private-l1-1-1.CoCreateErrorInfo`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoCreateErrorInfo`; Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoCreateErrorInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CreateErrorInfo(void** pperrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pperrinfo` | `void**` | `out` | `8/4B` | A system-implemented generic error object. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* pperrinfoOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCreateErrorInfo(&pperrinfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateFileMoniker`

**Kind:** `Function` | **Ordinal:** `995` | **RVA:** `0x8F70` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createfilemoniker)

Creates a file moniker based on the specified path. In `ole32.dll`, it accepts 2 parameter(s) (`pathName`, `ppmk`); transitions via `NtAlertThreadByThreadIdEx`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ole32!IsAbsoluteNonUNCPath`, `ole32!FindUNCEndServer`, `ole32!InternalGetLongPathNameW`, `ole32!CFileMoniker::Create`, `kernelbase!GetFullPathNameW`, `ole32!VerifyStackAvailable`, `ole32!ExpandUNCName`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
- **Callers (48 across corpus):** `appventsubsystems64!com_hooks::CoGetInstanceFromFile`, `dxtrans!sub_18001CA30`, `hlink!HrComposeHlinkMonikers`, `hlink!HrConvertRelStartUrlMkToFileMk`, `hlink!HrGetRelativePathHlinkMonikers`, `hlink!HrGetRootDirFileMk`
- **Signature:** `std::int32_t CBNT_WINAPI CreateFileMoniker(const wchar_t* pathName, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pathName` | `const wchar_t*` | `in` | `8/4B` | The path on which this moniker is to be based. This parameter can specify a relative path, a UNC path, or a drive-letter-based path. If based on a relative path, the resulting moniker must be composed onto another file moniker before it can be bound. |
| 1 | `ppmk` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the new file moniker. |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `MK_E_SYNTAX`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_INVALID_NAME`, `STATUS_NAME_TOO_LONG`, `STATUS_OBJECT_NAME_INVALID`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateFileMoniker(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateGenericComposite`

**Kind:** `Function` | **Ordinal:** `996` | **RVA:** `0xD660` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-creategenericcomposite)

Performs a generic composition of two monikers and supplies a pointer to the resulting composite moniker.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsCompositeMoniker`, `ole32!CCompositeMoniker::Create`, `ole32!CCompositeMoniker::First`, `ole32!CCompositeMoniker::AllButFirst`, `ole32!Concatenate`, `ole32!CCompositeMoniker::AllButLast`, `ole32!CCompositeMoniker::Last`, `ole32!CreateGenericComposite`
- **Callers (46 across corpus):** `comsvcs!CPartitionMoniker::ComposeWith`, `comsvcs!CQueueMoniker::ComposeWith`, `comsvcs!CQCComClassInfo::GetCompositeMonikerStreamSize`, `comsvcs!CQueueMoniker::ParseDisplayName`, `hlink!HrMkParseDisplayNameLoop`, `hlink!HLBC::HrNormalizeMoniker`
- **Signature:** `std::int32_t CBNT_WINAPI CreateGenericComposite(void* pmkFirst, void* pmkRest, void* ppmkComposite)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkFirst` | `void*` | `in, opt` | `8/4B` | A pointer to the moniker to be composed to the left of the moniker that pmkRest points to. Can point to any kind of moniker, including a generic composite. |
| 1 | `pmkRest` | `void*` | `in, opt` | `8/4B` | A pointer to the moniker to be composed to the right of the moniker to which pmkFirst points. Can point to any kind of moniker compatible with the type of the pmkRest moniker, including a generic composite. |
| 2 | `ppmkComposite` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the composite moniker object that is the result of composing pmkFirst and pmkRest . |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `MK_E_SYNTAX`, `MK_E_NEEDGENERIC`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateGenericComposite(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateILockBytesOnHGlobal`

**Kind:** `Function` | **Ordinal:** `997` | **RVA:** `0x4B600` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-createilockbytesonhglobal)

The CreateILockBytesOnHGlobal function creates a byte array object that uses an HGLOBAL memory handle to store the bytes intended for in-memory storage of a compound file.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!CreateILockBytesOnHGlobal`
- **Callers (40 across corpus):** `ieframe!COleControlHost::_PersistInit`, `inked!sub_1800151A0`, `mfc140!COleControlSite::CreateOrLoad`, `mfc140!COleServerItem::GetEmbedSourceData`, `mfc140!COleClientItem::GetEmbeddedItemData`, `mfc140!COleClientItem::GetItemStorageFlat`
- **Signature:** `std::int32_t CBNT_WINAPI CreateILockBytesOnHGlobal(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* pplkbyt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hGlobal` | `HGLOBAL` | `in` | `8/4B` | A memory handle allocated by the GlobalAlloc function, or if NULL a new handle is to be allocated instead. The handle must be allocated as moveable and nondiscardable. |
| 1 | `fDeleteOnRelease` | `std::int32_t` | `in` | `4/4B` | A flag that specifies whether the underlying handle for this byte array object should be automatically freed when the object is released. |
| 2 | `pplkbyt` | `void*` | `out` | `8/4B` | The address of ILockBytes pointer variable that receives the interface pointer to the new byte array object. |

- **Returns:** This function supports the standard return values E_INVALIDARG and E_OUTOFMEMORY , as well as the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateILockBytesOnHGlobal(nullptr, 0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateItemMoniker`

**Kind:** `Function` | **Ordinal:** `998` | **RVA:** `0xB0A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createitemmoniker)

Creates an item moniker that identifies an object within a containing object (typically a compound document).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CItemMoniker::Create`
- **Callers (39 across corpus):** `hlink!HLBC::HrGetMonikerForThisContext`, `hlink!HrParseItemMonikerString`, `mfc140!COleClientItem::XOleClientSite::GetMoniker`, `mfc140!COleServerItem::XOleObject::GetMoniker`, `mfc140!COleLinkingDoc::XOleItemContainer::ParseDisplayName`, `mfc140!COleUILinkInfo::SetLinkSource`
- **Signature:** `std::int32_t CBNT_WINAPI CreateItemMoniker(const wchar_t* delim, const wchar_t* item, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `delim` | `const wchar_t*` | `in` | `8/4B` | A pointer to a wide character string (two bytes per character) zero-terminated string containing the delimiter (typically "!") used to separate this item's display name from the display name of its containing object. |
| 1 | `item` | `const wchar_t*` | `in` | `8/4B` | A pointer to a zero-terminated string indicating the containing object's name for the object being identified. This name can later be used to retrieve a pointer to the object in a call to IOleItemContainer::GetObject . |
| 2 | `ppmk` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the item moniker. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateItemMoniker(L"", L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateObjrefMoniker`

**Kind:** `Function` | **Ordinal:** `999` | **RVA:** `0x4CCD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createobjrefmoniker)

Creates an OBJREF moniker based on a pointer to an object. In `ole32.dll`, it accepts 2 parameter(s) (`punk`, `ppmk`); delegates to `ole32!IsValidPtrOut`, `ole32!IsValidInterface`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!CObjrefMoniker::Create`
- **Signature:** `std::int32_t CBNT_WINAPI CreateObjrefMoniker(void* punk, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `punk` | `void*` | `in, opt` | `8/4B` | A pointer to the IUnknown interface on the object that the moniker is to represent. |
| 1 | `ppmk` | `void*` | `out` | `8/4B` | Address of a pointer to the IMoniker interface on the OBJREF moniker that was created. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY, E_UNEXPECTED, and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateObjrefMoniker(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateOleAdviseHolder`

**Kind:** `Function` | **Ordinal:** `1000` | **RVA:** `0x36420` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-createoleadviseholder)

Creates an advise holder object for managing compound document notifications. It returns a pointer to the object's OLE implementation of the IOleAdviseHolder interface.

- **Internal Behavior / Modes:** Uses SEH (`__try`/`__except`) around user-mode memory access; Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (37 across corpus):** `cic!ATL::CComControlBase::IOleObject_Advise`, `comsnap!sub_18000B160`, `edgehtml!CServer::Advise`, `ieframe!ATL::IOleObjectImpl<CNscTree>::Advise`, `ieframe!CShellEmbedding::Advise`, `inked!sub_180003FB0`
- **Signature:** `std::int32_t CBNT_WINAPI CreateOleAdviseHolder(void* ppOAHolder)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppOAHolder` | `void*` | `out` | `8/4B` | Address of IOleAdviseHolder pointer variable that receives the interface pointer to the new advise holder object. |

- **Returns:** This function returns S_OK on success and supports the standard return value E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateOleAdviseHolder(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreatePointerMoniker`

**Kind:** `Function` | **Ordinal:** `1001` | **RVA:** `0x3C240` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-createpointermoniker)

Creates a pointer moniker based on a pointer to an object. In `ole32.dll`, it accepts 2 parameter(s) (`punk`, `ppmk`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidInterface`, `ntdll!RtlAllocateHeap`, `ole32!CPointerMoniker::CPointerMoniker`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (4 across corpus):** `activeds!CADsProvider::ResolvePathName`, `adsldp!sub_180004940`, `adsnt!sub_18002F680`, `ole32!CPointerMonikerCF_CreateInstance`
- **Signature:** `std::int32_t CBNT_WINAPI CreatePointerMoniker(void* punk, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `punk` | `void*` | `in, opt` | `8/4B` | A pointer to an IUnknown interface on the object to be identified by the resulting moniker. |
| 1 | `ppmk` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the new pointer moniker. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY, E_UNEXPECTED, and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_INVALIDARG`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreatePointerMoniker(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateStdProgressIndicator`

**Kind:** `Function` | **Ordinal:** `1002` | **RVA:** `0x32DE0` | **CC:** `stdcall` | **x86 stack:** `16B`

Creates std progress indicator within the OLE/COM runtime; delegates to `ntdll!RtlAllocateHeap`, `ole32!DefaultIBindStatusCallback::DefaultIBindStatusCallback`, `ole32!DefaultIBindStatusCallback::Init`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ole32!DefaultIBindStatusCallback::DefaultIBindStatusCallback`, `ole32!DefaultIBindStatusCallback::Init`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `ole32!CUrlMonWrapper::AsyncGetClassBits`
- **Signature:** `std::int32_t CBNT_WINAPI CreateStdProgressIndicator(HWND hwndParent, const wchar_t* pszTitle, void* pIbscCaller, void** ppIbsc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hwndParent` | `HWND` | `in` | `8/4B` | Handle (`HWND`) identifying the target hwnd parent. |
| 1 | `pszTitle` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying title. |
| 2 | `pIbscCaller` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ibsc caller storage. |
| 3 | `ppIbsc` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ibsc. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_UNEXPECTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* ppIbscOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeCreateStdProgressIndicator(nullptr, L"", nullptr, &ppIbscOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!CreateStreamOnHGlobal`

**Kind:** `Forwarded` | **Ordinal:** `1003` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.CreateStreamOnHGlobal` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-createstreamonhglobal)

The CreateStreamOnHGlobal function creates a stream object that uses an HGLOBAL memory handle to store the stream contents. (Forwarded directly from `ole32!CreateStreamOnHGlobal` to `api-ms-win-core-com-l1-1-0.CreateStreamOnHGlobal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CreateStreamOnHGlobal`; Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CreateStreamOnHGlobal`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CreateStreamOnHGlobal(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* ppstm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hGlobal` | `HGLOBAL` | `in` | `8/4B` | A memory handle allocated by the GlobalAlloc function, or if NULL a new handle is to be allocated instead. The handle must be allocated as moveable and nondiscardable. |
| 1 | `fDeleteOnRelease` | `std::int32_t` | `in` | `4/4B` | A value that indicates whether the underlying handle for this stream object should be automatically freed when the stream object is released. |
| 2 | `ppstm` | `void*` | `out` | `8/4B` | The address of IStream * pointer variable that receives the interface pointer to the new stream object. Its value cannot be NULL . |

- **Returns:** This function supports the standard return values E_INVALIDARG and E_OUTOFMEMORY, as well as the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeCreateStreamOnHGlobal(nullptr, 0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DcomChannelSetHResult`

**Kind:** `Forwarded` | **Ordinal:** `1004` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.DcomChannelSetHResult`

Executes Modern COM/WinRT runtime `dcom channel set h result` operation in `combase.dll`; delegates to `combase!ObjectLibrary::PolymorphicType<ObjectLibrary::OneOf<...>`, `combase!ObjectLibrary::PolymorphicType<ObjectLibrary::OneOf<...>`. (Forwarded directly from `ole32!DcomChannelSetHResult` to `COMBASE.DcomChannelSetHResult`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!DcomChannelSetHResult`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!DcomChannelSetHResult`
- **Signature:** `std::int32_t CBNT_WINAPI DcomChannelSetHResult(void* pvReserved, std::uint32_t* pulReserved, std::int32_t appsHR)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv reserved storage. |
| 1 | `pulReserved` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reserved storage. |
| 2 | `appsHR` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying apps hr. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_UNEXPECTED`, `RPC_E_CALL_COMPLETE`, `CO_E_NOTINITIALIZED`
```cpp
std::uint32_t pulReservedVal{};
const auto res = CbNt::Layers::Ole32::InvokeDcomChannelSetHResult(nullptr, &pulReservedVal, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DdeBindToObject`

**Kind:** `Function` | **Ordinal:** `1005` | **RVA:** `0x69690` | **CC:** `stdcall` | **x86 stack:** `20B`

Executes OLE/COM runtime `dde bind to object` operation in `ole32.dll`; delegates to `ole32!safe_lstrlenW`, `kernelbase!GetShortPathNameW`, `ole32!StringCbCopyW`, `ole32!wGlobalAddAtom`; reaches syscall(s) `NtQueryInformationProcess`, `NtSetInformationProcess`, `NtAlertThreadByThreadIdEx`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!safe_lstrlenW`, `kernelbase!GetShortPathNameW`, `ole32!StringCbCopyW`, `ole32!wGlobalAddAtom`, `ole32!CDdeObject::Create`, `ole32!CDdeObject::DocumentLevelConnect`, `ole32!CDdeObject::AllocDdeChannel`, `ole32!StringCbCatW`, `ole32!CDdeObject::SetTopic`, `ole32!CDdeObject::InitSysConv`
- **Syscall Reach:** `NtQueryInformationProcess`, `NtSetInformationProcess`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`
- **Callers (3 across corpus):** `combase!GetInstanceHelper`, `ole32!CFileMoniker::BindToObject`, `ole32!CPackagerMoniker::BindToObject`
- **Signature:** `std::int32_t CBNT_WINAPI DdeBindToObject(wchar_t* pszSrc, void* clsid, std::int32_t value, void* tempPath, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszSrc` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for src. |
| 1 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `tempPath` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing temp path storage. |
| 4 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `CO_E_APPDIDNTREG`, `CO_E_APPNOTFOUND`, `CO_E_OLE1DDE_DISABLED`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_ACCESS_DENIED`
```cpp
wchar_t pszSrcBuf[64]{};
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeDdeBindToObject(pszSrcBuf, nullptr, 0, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DeletePatternAndExtensionTables`

**Kind:** `Function` | **Ordinal:** `1006` | **RVA:** `0x4B0A0` | **CC:** `stdcall` | **x86 stack:** `0B`

Deletes pattern and extension tables within the OLE/COM runtime; delegates to `ole32!COleStaticMutexSem::Request`, `combase!ClearCleanupFlag`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `ole32!COleStaticMutexSem::Release`.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!COleStaticMutexSem::Request`, `combase!ClearCleanupFlag`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `ole32!COleStaticMutexSem::Release`
- **Callers (1 across corpus):** `combase!ProcessUninitialize`
- **Signature:** `void CBNT_WINAPI DeletePatternAndExtensionTables()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeDeletePatternAndExtensionTables(); !res.has_value()) { /* handle load error */ }
```

### `ole32!DestroyRunningObjectTable`

**Kind:** `Function` | **Ordinal:** `1007` | **RVA:** `0x3AF70` | **CC:** `stdcall` | **x86 stack:** `0B`

Destroys running object table within the OLE/COM runtime; delegates to `combase!ClearCleanupFlag`, `ole32!COleStaticMutexSem::Request`, `ole32!CRunningObjectTable::~CRunningObjectTable`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!ClearCleanupFlag`, `ole32!COleStaticMutexSem::Request`, `ole32!CRunningObjectTable::~CRunningObjectTable`, `ntdll!RtlFreeHeap`, `ole32!COleStaticMutexSem::Release`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `combase!ProcessUninitialize`
- **Signature:** `void CBNT_WINAPI DestroyRunningObjectTable()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeDestroyRunningObjectTable(); !res.has_value()) { /* handle load error */ }
```

### `ole32!DllDebugObjectRPCHook`

**Kind:** `Forwarded` | **Ordinal:** `1008` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.DllDebugObjectRPCHook`

Executes Modern COM/WinRT runtime `dll debug object rpc hook` operation in `combase.dll`; operates directly in `combase.dll` with `2` parameter(s). (Forwarded directly from `ole32!DllDebugObjectRPCHook` to `api-ms-win-core-com-private-l1-1-1.DllDebugObjectRPCHook`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!DllDebugObjectRPCHook`; Straight-line execution (~9 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!DllDebugObjectRPCHook`
- **Signature:** `std::uintptr_t CBNT_WINAPI DllDebugObjectRPCHook(std::int32_t value, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeDllDebugObjectRPCHook(0, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!DllGetClassObject`

**Kind:** `Function` | **Ordinal:** `1009` | **RVA:** `0x1F200` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-dllgetclassobject)

Retrieves the class object from a DLL object handler or object application. OLE does not provide this function. DLLs that support the OLE Component Object Model (COM) must implement DllGetClassObject in OLE object handlers or DLL applications.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `ole32!InternalDllGetClassObject`, `ole32!MonikerDllGetClassObject`, `ole32!Ole232DllGetClassObject`
- **Callers (1 across corpus):** `ole32!Ole32DllGetClassObject`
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
const auto res = CbNt::Layers::Ole32::InvokeDllGetClassObject(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DllGetClassObjectWOW`

**Kind:** `Function` | **Ordinal:** `1010` | **RVA:** `0x1F200` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes OLE/COM runtime `dll get class object wow` operation in `ole32.dll`; delegates to `ole32!InternalDllGetClassObject`, `ole32!MonikerDllGetClassObject`, `ole32!Ole232DllGetClassObject`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `ole32!InternalDllGetClassObject`, `ole32!MonikerDllGetClassObject`, `ole32!Ole232DllGetClassObject`
- **Callers (1 across corpus):** `ole32!Ole32DllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI DllGetClassObjectWOW(const void* rclsid, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying rclsid input data. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 2 | `ppv` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ppv storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeDllGetClassObjectWOW(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DllRegisterServer`

**Kind:** `Function` | **Ordinal:** `1011` | **RVA:** `0x45610` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/olectl/nf-olectl-dllregisterserver)

Instructs an in-process server to create its registry entries for all classes supported in this server module.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `S_OK`.
- **Callers (1 across corpus):** `ole32!CDdeServerCallMgr::GetProtocolVersion`
- **Signature:** `std::int32_t CBNT_WINAPI DllRegisterServer()`

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeDllRegisterServer();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DoDragDrop`

**Kind:** `Function` | **Ordinal:** `1012` | **RVA:** `0xF110` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-dodragdrop)

Carries out an OLE drag and drop operation. Note You must call OleInitialize before calling this function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsOleInitialized`, `combase!InternalNotifyDDStartOrStop`, `ole32!CDragOperation::CDragOperation`, `ole32!CDragOperation::RuntimeClassInitialize`, `ole32!CDragOperation::UpdateTarget`, `ole32!CDragOperation::DragOver`, `ole32!CDragOperation::HandleMessages`, `ole32!CDragOperation::IsDropAllowed`, `ole32!CDragOperation::CompleteDrop`, `ole32!CDragOperation::~CDragOperation`
- **Callers (13 across corpus):** `cryptui!CertMgrUIStartDragDrop`, `dskquoui!DetailsView::OnLVN_BeginDrag`, `ieframe!CreateShortcutAndDoDragDrop`, `ieframe!CShdocvwBroker::PerformDoDragDropThreadProc`, `mfc140!COleDataSource::DoDragDrop`, `mfc140d!COleDataSource::DoDragDrop`
- **Signature:** `std::int32_t CBNT_WINAPI DoDragDrop(void* pDataObj, void* pDropSource, std::uint32_t dwOKEffects, std::uint32_t* pdwEffect)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on a data object that contains the data being dragged. |
| 1 | `pDropSource` | `void*` | `in` | `8/4B` | Pointer to an implementation of the IDropSource interface, which is used to communicate with the source during the drag operation. |
| 2 | `dwOKEffects` | `std::uint32_t` | `in` | `4/4B` | Effects the source allows in the OLE drag-and-drop operation. Most significant is whether it permits a move. The dwOKEffects and pdwEffect parameters obtain values from the DROPEFFECT enumeration. For a list of values, see DROPEFFECT . |
| 3 | `pdwEffect` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a value that indicates how the OLE drag-and-drop operation affected the source data. The pdwEffect parameter is set only if the operation is not canceled. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_UNSPEC`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`, `OLE_E_ADVISENOTSUPPORTED`, `E_FAIL`
```cpp
std::uint32_t pdwEffectVal{};
const auto res = CbNt::Layers::Ole32::InvokeDoDragDrop(nullptr, nullptr, 0U, &pdwEffectVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!DragDropSetFDT`

**Kind:** `Function` | **Ordinal:** `1013` | **RVA:** `0x93980` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes OLE/COM runtime `drag drop set fdt` operation in `ole32.dll`; invoked by `combase!_NotifyFDT`, `dataexchange!DragDropContainerProxy::OnHostDragEnter`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `combase!_NotifyFDT`, `dataexchange!DragDropContainerProxy::OnHostDragEnter`
- **Signature:** `std::uintptr_t CBNT_WINAPI DragDropSetFDT(void* objectContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeDragDropSetFDT(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!EnableHookObject`

**Kind:** `Forwarded` | **Ordinal:** `1014` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.EnableHookObject`

Enables hook object within the Modern COM/WinRT runtime; delegates to `combase!HkFindAndLoadDll`. (Forwarded directly from `ole32!EnableHookObject` to `api-ms-win-core-com-private-l1-1-1.EnableHookObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!EnableHookObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!EnableHookObject`
- **Signature:** `std::int32_t CBNT_WINAPI EnableHookObject(std::int32_t value, std::int32_t* outInt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`
```cpp
std::int32_t outIntVal{};
const auto res = CbNt::Layers::Ole32::InvokeEnableHookObject(0, &outIntVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!FindExt`

**Kind:** `Function` | **Ordinal:** `1015` | **RVA:** `0x52E10` | **CC:** `stdcall` | **x86 stack:** `4B`

Searches for ext within the OLE/COM runtime; delegates to `kernelbase!lstrlenW`, `kernelbase!CharPrevW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!lstrlenW`, `kernelbase!CharPrevW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `combase!DownloadClass`, `ole32!GetClassFileEx`
- **Signature:** `wchar_t* CBNT_WINAPI FindExt(const wchar_t* start)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `start` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying start. |

- **Returns:** `wchar_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeFindExt(L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!FmtIdToPropStgName`

**Kind:** `Function` | **Ordinal:** `1016` | **RVA:** `0x4B620` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-fmtidtopropstgname)

The FmtIdToPropStgName function converts a property set format identifier (FMTID) to its storage or stream name.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!FmtIdToPropStgName`
- **Signature:** `std::int32_t CBNT_WINAPI FmtIdToPropStgName(const void* pfmtid, wchar_t* oszName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pfmtid` | `const void*` | `in` | `8/4B` | A pointer to the FMTID of the property set. |
| 1 | `oszName` | `wchar_t*` | `out` | `8/4B` | A pointer to a null-terminated string that receives the storage or stream name of the property set identified by pfmtid . The array allocated for this string must be at least CCH_MAX_PROPSTG_NAME (32) characters in length. |

- **Returns:** This function supports the standard return value E_INVALIDARG as well as the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
wchar_t oszNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeFmtIdToPropStgName(nullptr, oszNameBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!FreePropVariantArray`

**Kind:** `Forwarded` | **Ordinal:** `1017` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.FreePropVariantArray` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-freepropvariantarray)

The FreePropVariantArray function calls PropVariantClear on each of the PROPVARIANT structures in the rgvars array to make the value zero for each of the members of the array. (Forwarded directly from `ole32!FreePropVariantArray` to `api-ms-win-core-com-l1-1-0.FreePropVariantArray`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!FreePropVariantArray`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!FreePropVariantArray`
- **Signature:** `std::int32_t CBNT_WINAPI FreePropVariantArray(std::uint32_t cVariants, void* rgvars)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cVariants` | `std::uint32_t` | `in` | `4/4B` | Count of elements in the PROPVARIANT array ( rgvars ). |
| 1 | `rgvars` | `void*` | `in` | `8/4B` | Pointer to an initialized array of PROPVARIANT structures for which any deallocatable elements are to be freed. On exit, all zeroes are written to the PROPVARIANT structure (thus tagging them as VT_EMPTY). |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `STG_E_INVALIDPARAMETER`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeFreePropVariantArray(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetActiveObjectExt`

**Kind:** `Function` | **Ordinal:** `1018` | **RVA:** `0xC6A00` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves active object ext within the OLE/COM runtime; delegates to `ole32!CreateActiveObjectMoniker`, `ole32!GetRunningObjectTable`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~33 decompiled lines.
- **Direct Callees:** `ole32!CreateActiveObjectMoniker`, `ole32!GetRunningObjectTable`
- **Callers (1 across corpus):** `oleaut32!GetActiveObject`
- **Signature:** `std::int32_t CBNT_WINAPI GetActiveObjectExt(const void* rclsid, std::uintptr_t contextValue, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying rclsid input data. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetActiveObjectExt(nullptr, 0ULL, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetClassFile`

**Kind:** `Function` | **Ordinal:** `1019` | **RVA:** `0x52EB0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-getclassfile)

Returns the CLSID associated with the specified file name. In `ole32.dll`, it accepts 2 parameter(s) (`szFilename`, `pclsid`); delegates to `ole32!GetClassFileEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!GetClassFileEx`
- **Callers (17 across corpus):** `appventsubsystems64!com_hooks::CoGetInstanceFromFile`, `combase!GetInstanceHelper`, `mfc140!COleInsertDialog::DoModal`, `mfc140d!COleInsertDialog::DoModal`, `mfc140u!COleInsertDialog::DoModal`, `mfc140ud!COleInsertDialog::DoModal`
- **Signature:** `std::int32_t CBNT_WINAPI GetClassFile(const wchar_t* szFilename, GUID* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `szFilename` | `const wchar_t*` | `in` | `8/4B` | A pointer to the filename for which you are requesting the associated CLSID. |
| 1 | `pclsid` | `GUID*` | `out` | `8/4B` | A pointer to the location where the associated CLSID is written on return. |

- **Returns:** This function can return any of the file system errors, as well as the following values.
- **Possible Error / Status Codes:** `S_OK`, `MK_E_CANTOPENFILE`, `MK_E_INVALIDEXTENSION`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetClassFile(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetConvertStg`

**Kind:** `Function` | **Ordinal:** `1020` | **RVA:** `0x4B640` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-getconvertstg)

The GetConvertStg function returns the current value of the convert bit for the specified storage object.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!GetConvertStg`
- **Signature:** `std::int32_t CBNT_WINAPI GetConvertStg(void* pStg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | IStorage pointer to the storage object from which the convert bit is to be retrieved. |

- **Returns:** IStorage::OpenStream , IStorage::OpenStorage , and ISequentialStream::Read storage and stream access errors.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetConvertStg(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetDocumentBitStg`

**Kind:** `Function` | **Ordinal:** `1021` | **RVA:** `0x4B660` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves document bit stg within the OLE/COM runtime; delegates to `coml2!GetDocumentBitStg`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!GetDocumentBitStg`
- **Signature:** `std::int32_t CBNT_WINAPI GetDocumentBitStg(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetDocumentBitStg(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetErrorInfo`

**Kind:** `Forwarded` | **Ordinal:** `1022` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoGetErrorInfo` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-geterrorinfo)

Obtains the error information pointer set by the previous call to SetErrorInfo in the current logical thread. (Forwarded directly from `ole32!GetErrorInfo` to `api-ms-win-core-com-private-l1-1-1.CoGetErrorInfo`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoGetErrorInfo`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoGetErrorInfo`
- **Signature:** `std::int32_t CBNT_WINAPI GetErrorInfo(std::uint32_t dwReserved, void** pperrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. Must be zero. |
| 1 | `pperrinfo` | `void**` | `out` | `8/4B` | An error object. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_INVALIDARG`
```cpp
void* pperrinfoOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeGetErrorInfo(0U, &pperrinfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetHGlobalFromILockBytes`

**Kind:** `Function` | **Ordinal:** `1023` | **RVA:** `0x4B680` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-gethglobalfromilockbytes)

The GetHGlobalFromILockBytes function retrieves a global memory handle to a byte array object created using the CreateILockBytesOnHGlobal function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!GetHGlobalFromILockBytes`
- **Callers (5 across corpus):** `mfc140!COleClientItem::WriteItemFlat`, `mfc140d!COleClientItem::WriteItemFlat`, `mfc140u!COleClientItem::WriteItemFlat`, `mfc140ud!COleClientItem::WriteItemFlat`, `mmcndmgr!CXML_IStorage::Persist`
- **Signature:** `std::int32_t CBNT_WINAPI GetHGlobalFromILockBytes(void* plkbyt, HGLOBAL* phglobal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plkbyt` | `void*` | `in` | `8/4B` | Pointer to the ILockBytes interface on the byte-array object previously created by a call to the CreateILockBytesOnHGlobal function. |
| 1 | `phglobal` | `HGLOBAL*` | `out` | `8/4B` | Pointer to the current memory handle used by the specified byte-array object. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetHGlobalFromILockBytes(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetHGlobalFromStream`

**Kind:** `Forwarded` | **Ordinal:** `1024` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.GetHGlobalFromStream` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-gethglobalfromstream)

The GetHGlobalFromStream function retrieves the global memory handle to a stream that was created through a call to the CreateStreamOnHGlobal function. (Forwarded directly from `ole32!GetHGlobalFromStream` to `api-ms-win-core-com-l1-1-0.GetHGlobalFromStream`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!GetHGlobalFromStream`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!GetHGlobalFromStream`
- **Signature:** `std::int32_t CBNT_WINAPI GetHGlobalFromStream(void* pstm, HGLOBAL* phglobal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | IStream pointer to the stream object previously created by a call to the CreateStreamOnHGlobal function. |
| 1 | `phglobal` | `HGLOBAL*` | `out` | `8/4B` | Pointer to the current memory handle used by the specified stream object. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetHGlobalFromStream(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetHookInterface`

**Kind:** `Forwarded` | **Ordinal:** `1025` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.GetHookInterface`

Retrieves hook interface within the Modern COM/WinRT runtime; operates directly in `combase.dll` with `1` parameter(s). (Forwarded directly from `ole32!GetHookInterface` to `api-ms-win-core-com-private-l1-1-1.GetHookInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!GetHookInterface`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!GetHookInterface`
- **Signature:** `std::int32_t CBNT_WINAPI GetHookInterface(void** outHookInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outHookInterface` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out hook interface. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`
```cpp
void* outHookInterfaceOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeGetHookInterface(&outHookInterfaceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetObjectFromRotByPath`

**Kind:** `Function` | **Ordinal:** `1026` | **RVA:** `0x68DE0` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves object from rot by path within the OLE/COM runtime; delegates to `ole32!GetRunningObjectTable`, `ole32!CRunningObjectTable::IGetObjectByPath`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!GetRunningObjectTable`, `ole32!CRunningObjectTable::IGetObjectByPath`
- **Callers (1 across corpus):** `combase!GetInstanceHelper`
- **Signature:** `std::int32_t CBNT_WINAPI GetObjectFromRotByPath(void* path, void* ppunkObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `path` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing path storage. |
| 1 | `ppunkObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ppunk object storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_FALSE`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetObjectFromRotByPath(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!GetRunningObjectTable`

**Kind:** `Function` | **Ordinal:** `1027` | **RVA:** `0x23D10` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-getrunningobjecttable)

Returns a pointer to the IRunningObjectTable interface on the local running object table (ROT).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalIsApartmentInitialized`, `combase!InternalIsProcessInitialized`, `ole32!CRunningObjectTable::Create`
- **Callers (59 across corpus):** `appventsubsystems64!com_hooks::CoGetInstanceFromFile`, `bdehdcfglib!sub_18000F3DC`, `bdehdcfglib!sub_18000F760`, `developeroptionssettingshandlers!SystemSettings::DataModel::ExecuteAdminComObject`, `edgecontent!BCW::Create`, `hlink!BCW::Create`
- **Signature:** `std::int32_t CBNT_WINAPI GetRunningObjectTable(std::uint32_t reserved, void* pprot)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |
| 1 | `pprot` | `void*` | `out` | `8/4B` | The address of an IRunningObjectTable * pointer variable that receives the interface pointer to the local ROT. When the function is successful, the caller is responsible for calling Release on the interface pointer. If an error occurs, * pprot is undefined. |

- **Returns:** This function can return the standard return values E_UNEXPECTED and S_OK.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeGetRunningObjectTable(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!HACCEL_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1028` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HACCEL_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HACCEL` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HACCEL_UserFree` to `COMBASE.HACCEL_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HACCEL_UserFree`
- **Signature:** `void CBNT_WINAPI HACCEL_UserFree(std::uint32_t* rpcFlags, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HACCEL_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1029` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HACCEL_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HACCEL` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HACCEL_UserFree64` to `COMBASE.HACCEL_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HACCEL_UserFree64`
- **Signature:** `void CBNT_WINAPI HACCEL_UserFree64(std::uint32_t* rpcFlags, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HACCEL_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1030` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HACCEL_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HACCEL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HACCEL_UserMarshal` to `COMBASE.HACCEL_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HACCEL_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HACCEL_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1031` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HACCEL_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HACCEL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HACCEL_UserMarshal64` to `COMBASE.HACCEL_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HACCEL_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HACCEL_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1032` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HACCEL_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HACCEL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HACCEL_UserSize` to `COMBASE.HACCEL_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HACCEL_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HACCEL_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HACCEL_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1033` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HACCEL_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HACCEL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HACCEL_UserSize64` to `COMBASE.HACCEL_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HACCEL_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HACCEL_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HACCEL_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1034` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HACCEL_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HACCEL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HACCEL_UserUnmarshal` to `COMBASE.HACCEL_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HACCEL_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HACCEL_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1035` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HACCEL_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HACCEL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HACCEL_UserUnmarshal64` to `COMBASE.HACCEL_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HACCEL_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HACCEL_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HACCEL*` | `in` | `8/4B` | Pointer (`HACCEL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHACCEL_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBITMAP_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1036` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HBITMAP_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HBITMAP` handle/value; delegates to `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBITMAP_UserFree` to `COMBASE.HBITMAP_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserFree`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserFree`
- **Signature:** `void CBNT_WINAPI HBITMAP_UserFree(std::uint32_t* rpcFlags, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HBITMAP_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1037` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBITMAP_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HBITMAP` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBITMAP_UserFree64` to `COMBASE.HBITMAP_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserFree64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserFree64`
- **Signature:** `void CBNT_WINAPI HBITMAP_UserFree64(std::uint32_t* rpcFlags, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HBITMAP_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1038` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBITMAP_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HBITMAP` handle/value; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`. (Forwarded directly from `ole32!HBITMAP_UserMarshal` to `COMBASE.HBITMAP_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserMarshal`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBITMAP_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1039` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBITMAP_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HBITMAP` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`. (Forwarded directly from `ole32!HBITMAP_UserMarshal64` to `COMBASE.HBITMAP_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserMarshal64`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBITMAP_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1040` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBITMAP_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HBITMAP` handle/value; delegates to `combase!IsGetObjectWPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`. (Forwarded directly from `ole32!HBITMAP_UserSize` to `COMBASE.HBITMAP_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserSize`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`
- **Signature:** `std::uint32_t CBNT_WINAPI HBITMAP_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HBITMAP_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1041` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBITMAP_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HBITMAP` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsGetObjectWPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`. (Forwarded directly from `ole32!HBITMAP_UserSize64` to `COMBASE.HBITMAP_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBITMAP_UserSize64`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`
- **Signature:** `std::uint32_t CBNT_WINAPI HBITMAP_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HBITMAP_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1042` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBITMAP_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HBITMAP` handle/value; delegates to `combase!IsCreateBitmapPresent`, `rpcrt4!RpcRaiseException`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker`. (Forwarded directly from `ole32!HBITMAP_UserUnmarshal` to `COMBASE.HBITMAP_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserUnmarshal`; Executes 2 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `combase!HBITMAP_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBITMAP_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1043` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBITMAP_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HBITMAP` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsCreateBitmapPresent`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker64`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBITMAP_UserUnmarshal64` to `COMBASE.HBITMAP_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBITMAP_UserUnmarshal64`; Executes 2 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `combase!HBITMAP_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HBITMAP*` | `in` | `8/4B` | Pointer (`HBITMAP*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBITMAP_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBRUSH_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1044` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HBRUSH_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HBRUSH` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HBRUSH_UserFree` to `COMBASE.HBRUSH_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HBRUSH_UserFree`
- **Signature:** `void CBNT_WINAPI HBRUSH_UserFree(std::uint32_t* rpcFlags, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hBRUSHOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserFree(&rpcFlagsVal, &hBRUSHOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HBRUSH_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1045` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBRUSH_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HBRUSH` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HBRUSH_UserFree64` to `COMBASE.HBRUSH_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HBRUSH_UserFree64`
- **Signature:** `void CBNT_WINAPI HBRUSH_UserFree64(std::uint32_t* rpcFlags, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hBRUSHOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserFree64(&rpcFlagsVal, &hBRUSHOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HBRUSH_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1046` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBRUSH_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HBRUSH` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HBRUSH_UserMarshal` to `COMBASE.HBRUSH_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBRUSH_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBRUSH_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1047` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBRUSH_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HBRUSH` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HBRUSH_UserMarshal64` to `COMBASE.HBRUSH_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBRUSH_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserMarshal64(&rpcFlagsVal, nullptr, &hBRUSHOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBRUSH_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1048` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBRUSH_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HBRUSH` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBRUSH_UserSize` to `COMBASE.HBRUSH_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBRUSH_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HBRUSH_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HBRUSH_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1049` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBRUSH_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HBRUSH` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBRUSH_UserSize64` to `COMBASE.HBRUSH_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HBRUSH_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HBRUSH_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserSize64(&rpcFlagsVal, 0U, &hBRUSHOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HBRUSH_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1050` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HBRUSH_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HBRUSH` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBRUSH_UserUnmarshal` to `COMBASE.HBRUSH_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HBRUSH_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HBRUSH_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1051` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HBRUSH_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HBRUSH` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HBRUSH_UserUnmarshal64` to `COMBASE.HBRUSH_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HBRUSH_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HBRUSH_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHBRUSH_UserUnmarshal64(&rpcFlagsVal, nullptr, &hBRUSHOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HDC_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1052` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HDC_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HDC` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HDC_UserFree` to `COMBASE.HDC_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserFree`; Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Direct Callees:** `combase!HDC_UserFree`
- **Signature:** `void CBNT_WINAPI HDC_UserFree(std::uint32_t* rpcFlags, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHDC_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HDC_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1053` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HDC_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HDC` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HDC_UserFree64` to `COMBASE.HDC_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HDC_UserFree64`
- **Signature:** `void CBNT_WINAPI HDC_UserFree64(std::uint32_t* rpcFlags, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHDC_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HDC_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1054` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HDC_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HDC` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HDC_UserMarshal` to `COMBASE.HDC_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HDC_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HDC_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1055` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HDC_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HDC` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HDC_UserMarshal64` to `COMBASE.HDC_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HDC_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HDC_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1056` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HDC_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HDC` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HDC_UserSize` to `COMBASE.HDC_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HDC_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HDC_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HDC_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1057` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HDC_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HDC` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HDC_UserSize64` to `COMBASE.HDC_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HDC_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HDC_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HDC_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1058` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HDC_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HDC` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HDC_UserUnmarshal` to `COMBASE.HDC_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HDC_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HDC_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1059` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HDC_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HDC` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HDC_UserUnmarshal64` to `COMBASE.HDC_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HDC_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HDC_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HDC*` | `in` | `8/4B` | Pointer (`HDC*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHDC_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserFree`

**Kind:** `Function` | **Ordinal:** `1060` | **RVA:** `0x48520` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HENHMETAFILE` handle/value; delegates to `combase!Ordinal_188`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_188`
- **Signature:** `void CBNT_WINAPI HENHMETAFILE_UserFree(std::uint32_t* rpcFlags, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hENHMETAFILEOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserFree(&rpcFlagsVal, &hENHMETAFILEOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HENHMETAFILE_UserFree64`

**Kind:** `Function` | **Ordinal:** `1061` | **RVA:** `0x48530` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HENHMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_208`, `combase!HENHMETAFILE_UserFree64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_208`, `combase!HENHMETAFILE_UserFree64`
- **Signature:** `void CBNT_WINAPI HENHMETAFILE_UserFree64(std::uint32_t* rpcFlags, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hENHMETAFILEOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserFree64(&rpcFlagsVal, &hENHMETAFILEOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HENHMETAFILE_UserMarshal`

**Kind:** `Function` | **Ordinal:** `1062` | **RVA:** `0x48540` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HENHMETAFILE` handle/value; delegates to `combase!Ordinal_186`, `combase!HENHMETAFILE_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_186`, `combase!HENHMETAFILE_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HENHMETAFILE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserMarshal(&rpcFlagsVal, nullptr, &hENHMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `1063` | **RVA:** `0x48550` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HENHMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_206`, `combase!HENHMETAFILE_UserMarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_206`, `combase!HENHMETAFILE_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HENHMETAFILE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserMarshal64(&rpcFlagsVal, nullptr, &hENHMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserSize`

**Kind:** `Function` | **Ordinal:** `1064` | **RVA:** `0x48560` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HENHMETAFILE` handle/value; delegates to `combase!Ordinal_185`, `combase!HENHMETAFILE_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_185`, `combase!HENHMETAFILE_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HENHMETAFILE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserSize(&rpcFlagsVal, 0U, &hENHMETAFILEOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserSize64`

**Kind:** `Function` | **Ordinal:** `1065` | **RVA:** `0x48570` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HENHMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_205`, `combase!HENHMETAFILE_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_205`, `combase!HENHMETAFILE_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HENHMETAFILE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserSize64(&rpcFlagsVal, 0U, &hENHMETAFILEOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `1066` | **RVA:** `0x48580` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HENHMETAFILE` handle/value; delegates to `combase!Ordinal_187`, `combase!HENHMETAFILE_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_187`, `combase!HENHMETAFILE_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HENHMETAFILE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserUnmarshal(&rpcFlagsVal, nullptr, &hENHMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HENHMETAFILE_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `1067` | **RVA:** `0x48590` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HENHMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_207`, `combase!HENHMETAFILE_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_207`, `combase!HENHMETAFILE_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HENHMETAFILE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hENHMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hENHMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned enhmetafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hENHMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHENHMETAFILE_UserUnmarshal64(&rpcFlagsVal, nullptr, &hENHMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1068` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HGLOBAL_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HGLOBAL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `kernelbase!GlobalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`. (Forwarded directly from `ole32!HGLOBAL_UserFree` to `COMBASE.HGLOBAL_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserFree`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI HGLOBAL_UserFree(std::uint32_t* rpcFlags, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HGLOBAL_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1069` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HGLOBAL_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HGLOBAL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `kernelbase!GlobalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`. (Forwarded directly from `ole32!HGLOBAL_UserFree64` to `COMBASE.HGLOBAL_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserFree64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserFree64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI HGLOBAL_UserFree64(std::uint32_t* rpcFlags, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HGLOBAL_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1070` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HGLOBAL_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HGLOBAL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`. (Forwarded directly from `ole32!HGLOBAL_UserMarshal` to `COMBASE.HGLOBAL_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserMarshal`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1071` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HGLOBAL_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HGLOBAL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`, `kernelbase!GlobalLock`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`. (Forwarded directly from `ole32!HGLOBAL_UserMarshal64` to `COMBASE.HGLOBAL_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserMarshal64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1072` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HGLOBAL_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HGLOBAL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`, `combase!SafeInt<unsigned long,SafeIntExceptionHandler<...> >::op`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`. (Forwarded directly from `ole32!HGLOBAL_UserSize` to `COMBASE.HGLOBAL_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserSize`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI HGLOBAL_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1073` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HGLOBAL_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HGLOBAL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `kernelbase!GlobalSize`, `rpcrt4!RpcRaiseException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`. (Forwarded directly from `ole32!HGLOBAL_UserSize64` to `COMBASE.HGLOBAL_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HGLOBAL_UserSize64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::uint32_t CBNT_WINAPI HGLOBAL_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1074` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HGLOBAL_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HGLOBAL` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!CUserMarshalInfo::GetBufferSize`. (Forwarded directly from `ole32!HGLOBAL_UserUnmarshal` to `COMBASE.HGLOBAL_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserUnmarshal`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `combase!HGLOBAL_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HGLOBAL_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1075` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HGLOBAL_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HGLOBAL` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!CUserMarshalInfo::GetBufferSize`. (Forwarded directly from `ole32!HGLOBAL_UserUnmarshal64` to `COMBASE.HGLOBAL_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HGLOBAL_UserUnmarshal64`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `combase!HGLOBAL_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HGLOBAL*` | `in` | `8/4B` | Pointer (`HGLOBAL*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHGLOBAL_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HICON_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1076` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HICON_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HICON` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HICON_UserFree` to `COMBASE.HICON_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HICON_UserFree`
- **Signature:** `void CBNT_WINAPI HICON_UserFree(std::uint32_t* rpcFlags, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHICON_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HICON_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1077` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HICON_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HICON` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HICON_UserFree64` to `COMBASE.HICON_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HICON_UserFree64`
- **Signature:** `void CBNT_WINAPI HICON_UserFree64(std::uint32_t* rpcFlags, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHICON_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HICON_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1078` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HICON_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HICON` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HICON_UserMarshal` to `COMBASE.HICON_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HICON_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HICON_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1079` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HICON_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HICON` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HICON_UserMarshal64` to `COMBASE.HICON_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HICON_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HICON_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1080` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HICON_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HICON` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HICON_UserSize` to `COMBASE.HICON_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HICON_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HICON_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HICON_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1081` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HICON_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HICON` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HICON_UserSize64` to `COMBASE.HICON_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HICON_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HICON_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HICON_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1082` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HICON_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HICON` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HICON_UserUnmarshal` to `COMBASE.HICON_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HICON_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HICON_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1083` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HICON_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HICON` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HICON_UserUnmarshal64` to `COMBASE.HICON_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HICON_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HICON_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HICON*` | `in` | `8/4B` | Pointer (`HICON*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHICON_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMENU_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1084` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HMENU_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HMENU` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HMENU_UserFree` to `COMBASE.HMENU_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HMENU_UserFree`
- **Signature:** `void CBNT_WINAPI HMENU_UserFree(std::uint32_t* rpcFlags, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHMENU_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMENU_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1085` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMENU_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HMENU` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HMENU_UserFree64` to `COMBASE.HMENU_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HMENU_UserFree64`
- **Signature:** `void CBNT_WINAPI HMENU_UserFree64(std::uint32_t* rpcFlags, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHMENU_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMENU_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1086` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMENU_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HMENU` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HMENU_UserMarshal` to `COMBASE.HMENU_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMENU_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMENU_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1087` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMENU_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HMENU` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HMENU_UserMarshal64` to `COMBASE.HMENU_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMENU_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMENU_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1088` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMENU_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HMENU` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMENU_UserSize` to `COMBASE.HMENU_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMENU_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HMENU_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMENU_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1089` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMENU_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HMENU` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMENU_UserSize64` to `COMBASE.HMENU_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMENU_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HMENU_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMENU_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1090` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMENU_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HMENU` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMENU_UserUnmarshal` to `COMBASE.HMENU_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HMENU_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMENU_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1091` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMENU_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HMENU` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMENU_UserUnmarshal64` to `COMBASE.HMENU_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMENU_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HMENU_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMENU*` | `in` | `8/4B` | Pointer (`HMENU*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMENU_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserFree`

**Kind:** `Function` | **Ordinal:** `1092` | **RVA:** `0x485A0` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HMETAFILEPICT` handle/value; delegates to `combase!Ordinal_192`, `combase!HMETAFILEPICT_UserFree`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_192`, `combase!HMETAFILEPICT_UserFree`
- **Signature:** `void CBNT_WINAPI HMETAFILEPICT_UserFree(std::uint32_t* rpcFlags, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* userObjectOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserFree(&rpcFlagsVal, &userObjectOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMETAFILEPICT_UserFree64`

**Kind:** `Function` | **Ordinal:** `1093` | **RVA:** `0x485B0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HMETAFILEPICT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_212`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_212`
- **Signature:** `void CBNT_WINAPI HMETAFILEPICT_UserFree64(std::uint32_t* rpcFlags, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* userObjectOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserFree64(&rpcFlagsVal, &userObjectOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMETAFILEPICT_UserMarshal`

**Kind:** `Function` | **Ordinal:** `1094` | **RVA:** `0x485C0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HMETAFILEPICT` handle/value; delegates to `combase!Ordinal_190`, `combase!HMETAFILEPICT_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_190`, `combase!HMETAFILEPICT_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILEPICT_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserMarshal(&rpcFlagsVal, nullptr, &userObjectOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `1095` | **RVA:** `0x485D0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HMETAFILEPICT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_210`, `combase!HMETAFILEPICT_UserMarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_210`, `combase!HMETAFILEPICT_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILEPICT_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserMarshal64(&rpcFlagsVal, nullptr, &userObjectOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserSize`

**Kind:** `Function` | **Ordinal:** `1096` | **RVA:** `0x485E0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HMETAFILEPICT` handle/value; delegates to `combase!Ordinal_189`, `combase!HMETAFILEPICT_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_189`, `combase!HMETAFILEPICT_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HMETAFILEPICT_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserSize(&rpcFlagsVal, 0U, &userObjectOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserSize64`

**Kind:** `Function` | **Ordinal:** `1097` | **RVA:** `0x485F0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HMETAFILEPICT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_209`, `combase!HMETAFILEPICT_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_209`, `combase!HMETAFILEPICT_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HMETAFILEPICT_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserSize64(&rpcFlagsVal, 0U, &userObjectOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `1098` | **RVA:** `0x48600` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HMETAFILEPICT` handle/value; delegates to `combase!Ordinal_191`, `combase!HMETAFILEPICT_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_191`, `combase!HMETAFILEPICT_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILEPICT_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserUnmarshal(&rpcFlagsVal, nullptr, &userObjectOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILEPICT_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `1099` | **RVA:** `0x48610` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HMETAFILEPICT` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_211`, `combase!HMETAFILEPICT_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_211`, `combase!HMETAFILEPICT_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILEPICT_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned user object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* userObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILEPICT_UserUnmarshal64(&rpcFlagsVal, nullptr, &userObjectOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserFree`

**Kind:** `Function` | **Ordinal:** `1100` | **RVA:** `0x48620` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HMETAFILE` handle/value; delegates to `combase!Ordinal_196`, `combase!HMETAFILE_UserFree`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_196`, `combase!HMETAFILE_UserFree`
- **Signature:** `void CBNT_WINAPI HMETAFILE_UserFree(std::uint32_t* rpcFlags, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hMETAFILEOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserFree(&rpcFlagsVal, &hMETAFILEOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMETAFILE_UserFree64`

**Kind:** `Function` | **Ordinal:** `1101` | **RVA:** `0x48630` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_216`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_216`
- **Signature:** `void CBNT_WINAPI HMETAFILE_UserFree64(std::uint32_t* rpcFlags, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hMETAFILEOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserFree64(&rpcFlagsVal, &hMETAFILEOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMETAFILE_UserMarshal`

**Kind:** `Function` | **Ordinal:** `1102` | **RVA:** `0x48640` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HMETAFILE` handle/value; delegates to `combase!Ordinal_194`, `combase!HMETAFILE_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_194`, `combase!HMETAFILE_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserMarshal(&rpcFlagsVal, nullptr, &hMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `1103` | **RVA:** `0x48650` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_214`, `combase!HMETAFILE_UserMarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_214`, `combase!HMETAFILE_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserMarshal64(&rpcFlagsVal, nullptr, &hMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserSize`

**Kind:** `Function` | **Ordinal:** `1104` | **RVA:** `0x48660` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HMETAFILE` handle/value; delegates to `combase!Ordinal_193`, `combase!HMETAFILE_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_193`, `combase!HMETAFILE_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HMETAFILE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserSize(&rpcFlagsVal, 0U, &hMETAFILEOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserSize64`

**Kind:** `Function` | **Ordinal:** `1105` | **RVA:** `0x48670` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_213`, `combase!HMETAFILE_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_213`, `combase!HMETAFILE_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HMETAFILE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserSize64(&rpcFlagsVal, 0U, &hMETAFILEOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `1106` | **RVA:** `0x48680` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HMETAFILE` handle/value; delegates to `combase!Ordinal_195`, `combase!HMETAFILE_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_195`, `combase!HMETAFILE_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserUnmarshal(&rpcFlagsVal, nullptr, &hMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMETAFILE_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `1107` | **RVA:** `0x48690` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HMETAFILE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_215`, `combase!HMETAFILE_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_215`, `combase!HMETAFILE_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMETAFILE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hMETAFILE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hMETAFILE` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned metafile. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
void* hMETAFILEOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHMETAFILE_UserUnmarshal64(&rpcFlagsVal, nullptr, &hMETAFILEOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMONITOR_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1108` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HMONITOR_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HMONITOR` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HMONITOR_UserFree` to `COMBASE.HMONITOR_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HMONITOR_UserFree`
- **Signature:** `void CBNT_WINAPI HMONITOR_UserFree(std::uint32_t* rpcFlags, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMONITOR_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1109` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMONITOR_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HMONITOR` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HMONITOR_UserFree64` to `COMBASE.HMONITOR_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HMONITOR_UserFree64`
- **Signature:** `void CBNT_WINAPI HMONITOR_UserFree64(std::uint32_t* rpcFlags, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HMONITOR_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1110` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMONITOR_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HMONITOR` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HMONITOR_UserMarshal` to `COMBASE.HMONITOR_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMONITOR_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMONITOR_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1111` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMONITOR_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HMONITOR` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HMONITOR_UserMarshal64` to `COMBASE.HMONITOR_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMONITOR_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMONITOR_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1112` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMONITOR_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HMONITOR` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMONITOR_UserSize` to `COMBASE.HMONITOR_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMONITOR_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HMONITOR_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMONITOR_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1113` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMONITOR_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HMONITOR` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMONITOR_UserSize64` to `COMBASE.HMONITOR_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HMONITOR_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HMONITOR_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HMONITOR_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1114` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HMONITOR_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HMONITOR` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMONITOR_UserUnmarshal` to `COMBASE.HMONITOR_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HMONITOR_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HMONITOR_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1115` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HMONITOR_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HMONITOR` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HMONITOR_UserUnmarshal64` to `COMBASE.HMONITOR_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HMONITOR_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HMONITOR_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HMONITOR*` | `in` | `8/4B` | Pointer (`HMONITOR*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHMONITOR_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1116` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HPALETTE_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HPALETTE` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `gdi32!DeleteObject`. (Forwarded directly from `ole32!HPALETTE_UserFree` to `COMBASE.HPALETTE_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserFree`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserFree`
- **Signature:** `void CBNT_WINAPI HPALETTE_UserFree(std::uint32_t* rpcFlags, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HPALETTE_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1117` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HPALETTE_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HPALETTE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `gdi32!DeleteObject`. (Forwarded directly from `ole32!HPALETTE_UserFree64` to `COMBASE.HPALETTE_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserFree64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserFree64`
- **Signature:** `void CBNT_WINAPI HPALETTE_UserFree64(std::uint32_t* rpcFlags, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HPALETTE_UserFreeExt`

**Kind:** `Function` | **Ordinal:** `810` | **RVA:** `0xC66D0` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HPALETTE` handle/value (extended wire marshaling entry); delegates to `combase!HPALETTE_UserFree64`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HPALETTE_UserFree64`
- **Callers (1 across corpus):** `oleaut32!HPALETTE_UserFree`
- **Signature:** `void CBNT_WINAPI HPALETTE_UserFreeExt(std::uint32_t* rpcFlags, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserFreeExt(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HPALETTE_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1118` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HPALETTE_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HPALETTE` handle/value; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`; reaches syscall(s) `NtGdiDoPalette`. (Forwarded directly from `ole32!HPALETTE_UserMarshal` to `COMBASE.HPALETTE_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserMarshal`
- **Syscall Reach:** `NtGdiDoPalette`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1119` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HPALETTE_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HPALETTE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`; reaches syscall(s) `NtGdiDoPalette`. (Forwarded directly from `ole32!HPALETTE_UserMarshal64` to `COMBASE.HPALETTE_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserMarshal64`
- **Syscall Reach:** `NtGdiDoPalette`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserMarshalExt`

**Kind:** `Function` | **Ordinal:** `811` | **RVA:** `0xC66F0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HPALETTE` handle/value (extended wire marshaling entry); delegates to `combase!HPALETTE_UserMarshal`; reaches syscall(s) `NtGdiDoPalette`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HPALETTE_UserMarshal`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (1 across corpus):** `oleaut32!HPALETTE_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserMarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1120` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HPALETTE_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HPALETTE` handle/value; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!SafeInt<unsigned long,SafeIntExceptionHandler<...> >::op`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`; reaches syscall(s) `NtGdiDoPalette`. (Forwarded directly from `ole32!HPALETTE_UserSize` to `COMBASE.HPALETTE_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserSize`
- **Syscall Reach:** `NtGdiDoPalette`
- **Signature:** `std::uint32_t CBNT_WINAPI HPALETTE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HPALETTE_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1121` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HPALETTE_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HPALETTE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!SafeInt<unsigned long,SafeIntExceptionHandler<...> >::op`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`; reaches syscall(s) `NtGdiDoPalette`. (Forwarded directly from `ole32!HPALETTE_UserSize64` to `COMBASE.HPALETTE_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HPALETTE_UserSize64`
- **Syscall Reach:** `NtGdiDoPalette`
- **Signature:** `std::uint32_t CBNT_WINAPI HPALETTE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HPALETTE_UserSizeExt`

**Kind:** `Function` | **Ordinal:** `812` | **RVA:** `0xC6710` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HPALETTE` handle/value (extended wire marshaling entry); delegates to `combase!HPALETTE_UserSize`; reaches syscall(s) `NtGdiDoPalette`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HPALETTE_UserSize`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (1 across corpus):** `oleaut32!HPALETTE_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HPALETTE_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserSizeExt(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HPALETTE_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1122` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HPALETTE_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HPALETTE` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!CUserMarshalInfo::GetBufferSize`. (Forwarded directly from `ole32!HPALETTE_UserUnmarshal` to `COMBASE.HPALETTE_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserUnmarshal`; Executes 1 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Direct Callees:** `combase!HPALETTE_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1123` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HPALETTE_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HPALETTE` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!CUserMarshalInfo::GetBufferSize`. (Forwarded directly from `ole32!HPALETTE_UserUnmarshal64` to `COMBASE.HPALETTE_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HPALETTE_UserUnmarshal64`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `combase!HPALETTE_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HPALETTE*` | `in` | `8/4B` | Pointer (`HPALETTE*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HPALETTE_UserUnmarshalExt`

**Kind:** `Function` | **Ordinal:** `813` | **RVA:** `0xC6730` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HPALETTE` handle/value (extended wire marshaling entry); delegates to `combase!HPALETTE_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HPALETTE_UserUnmarshal`
- **Callers (1 across corpus):** `oleaut32!HPALETTE_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHPALETTE_UserUnmarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HRGN_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1124` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HRGN_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HRGN` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HRGN_UserFree` to `COMBASE.HRGN_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HRGN_UserFree`; Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Direct Callees:** `combase!HRGN_UserFree`
- **Signature:** `void CBNT_WINAPI HRGN_UserFree(std::uint32_t* rpcFlags, HRGN* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HRGN*` | `in` | `8/4B` | Pointer (`HRGN*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHRGN_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HRGN_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1125` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HRGN_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HRGN` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HRGN_UserMarshal` to `COMBASE.HRGN_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HRGN_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HRGN_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HRGN*` | `in` | `8/4B` | Pointer (`HRGN*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHRGN_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HRGN_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1126` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HRGN_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HRGN` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HRGN_UserSize` to `COMBASE.HRGN_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HRGN_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HRGN_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HRGN_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HRGN* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HRGN*` | `in` | `8/4B` | Pointer (`HRGN*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHRGN_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HRGN_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1127` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HRGN_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HRGN` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HRGN_UserUnmarshal` to `COMBASE.HRGN_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HRGN_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HRGN_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HRGN*` | `in` | `8/4B` | Pointer (`HRGN*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHRGN_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1128` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `COMBASE.HWND_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HWND` handle/value; invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HWND_UserFree` to `COMBASE.HWND_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserFree`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HWND_UserFree`
- **Signature:** `void CBNT_WINAPI HWND_UserFree(std::uint32_t* rpcFlags, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHWND_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HWND_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1129` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HWND_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `HWND` handle/value (64-bit NDR64 transfer syntax); invoked by `acppage!HWND_UserFree64_0`, `acppage!HWND_UserFree_0`, `actioncenter!HWND_UserFree64_0`. (Forwarded directly from `ole32!HWND_UserFree64` to `COMBASE.HWND_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserFree64`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!HWND_UserFree64`
- **Signature:** `void CBNT_WINAPI HWND_UserFree64(std::uint32_t* rpcFlags, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHWND_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HWND_UserFree64Ext`

**Kind:** `Function` | **Ordinal:** `814` | **RVA:** `0xC6750` | **CC:** `stdcall`

Executes OLE/COM runtime `hwnd user free64 ext` operation in `ole32.dll`; delegates to `combase!AsyncComClientCall::OnCancelRequestRequiringAcknowledgme`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!AsyncComClientCall::OnCancelRequestRequiringAcknowledgme`
- **Signature:** `void CBNT_WINAPI HWND_UserFree64Ext(std::uint32_t* rpcFlags, void** hWND)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `hWND` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned wnd. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
    void* hWNDOut = nullptr;
if (auto res = CbNt::Layers::Ole32::InvokeHWND_UserFree64Ext(&rpcFlagsVal, &hWNDOut); !res.has_value()) { /* handle load error */ }
```

### `ole32!HWND_UserFreeExt`

**Kind:** `Function` | **Ordinal:** `815` | **RVA:** `0xC6770` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `HWND` handle/value (extended wire marshaling entry); delegates to `combase!AsyncComClientCall::OnCancelRequestRequiringAcknowledgme`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!AsyncComClientCall::OnCancelRequestRequiringAcknowledgme`
- **Callers (1 across corpus):** `oleaut32!HWND_UserFree_0`
- **Signature:** `void CBNT_WINAPI HWND_UserFreeExt(std::uint32_t* rpcFlags, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeHWND_UserFreeExt(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!HWND_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1130` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HWND_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HWND` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HWND_UserMarshal` to `COMBASE.HWND_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HWND_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1131` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HWND_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `HWND` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`. (Forwarded directly from `ole32!HWND_UserMarshal64` to `COMBASE.HWND_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserMarshal64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HWND_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserMarshal64Ext`

**Kind:** `Function` | **Ordinal:** `816` | **RVA:** `0xC6790` | **CC:** `stdcall`

Executes OLE/COM runtime `hwnd user marshal64 ext` operation in `ole32.dll`; delegates to `combase!HWND_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HWND_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshal64Ext(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hWND` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned wnd. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
void* hWNDOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserMarshal64Ext(&rpcFlagsVal, nullptr, &hWNDOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserMarshalExt`

**Kind:** `Function` | **Ordinal:** `817` | **RVA:** `0xC67B0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `HWND` handle/value (extended wire marshaling entry); delegates to `combase!HWND_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HWND_UserMarshal`
- **Callers (1 across corpus):** `oleaut32!HWND_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserMarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1132` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HWND_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HWND` handle/value; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HWND_UserSize` to `COMBASE.HWND_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HWND_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HWND_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1133` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HWND_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `HWND` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HWND_UserSize64` to `COMBASE.HWND_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HWND_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HWND_UserSize64Ext`

**Kind:** `Function` | **Ordinal:** `818` | **RVA:** `0xC67D0` | **CC:** `stdcall`

Executes OLE/COM runtime `hwnd user size64 ext` operation in `ole32.dll`; delegates to `combase!HICON_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HICON_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSize64Ext(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hWND)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `hWND` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned wnd. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
void* hWNDOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserSize64Ext(&rpcFlagsVal, 0U, &hWNDOut);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HWND_UserSizeExt`

**Kind:** `Function` | **Ordinal:** `819` | **RVA:** `0xC67F0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `HWND` handle/value (extended wire marshaling entry); delegates to `combase!HICON_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HICON_UserSize64`
- **Callers (1 across corpus):** `oleaut32!HWND_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSizeExt(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserSizeExt(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!HWND_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1134` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `COMBASE.HWND_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HWND` handle/value; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HWND_UserUnmarshal` to `COMBASE.HWND_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserUnmarshal`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HWND_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1135` | **CC:** `stdcall` | **Forwards to:** `COMBASE.HWND_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `HWND` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!HWND_UserUnmarshal64` to `COMBASE.HWND_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HWND_UserUnmarshal64`; Executes 6 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `combase!HWND_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserUnmarshal64Ext`

**Kind:** `Function` | **Ordinal:** `824` | **RVA:** `0xC6810` | **CC:** `stdcall`

Executes OLE/COM runtime `hwnd user unmarshal64 ext` operation in `ole32.dll`; delegates to `combase!HWND_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HWND_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshal64Ext(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hWND)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `hWND` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned wnd. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
void* hWNDOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserUnmarshal64Ext(&rpcFlagsVal, nullptr, &hWNDOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HWND_UserUnmarshalExt`

**Kind:** `Function` | **Ordinal:** `825` | **RVA:** `0xC6830` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `HWND` handle/value (extended wire marshaling entry); delegates to `combase!HWND_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!HWND_UserUnmarshal64`
- **Callers (1 across corpus):** `oleaut32!HWND_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshalExt(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeHWND_UserUnmarshalExt(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!HkOleRegisterObject`

**Kind:** `Forwarded` | **Ordinal:** `1136` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.HkOleRegisterObject`

Executes Modern COM/WinRT runtime `hk ole register object` operation in `combase.dll`; operates directly in `combase.dll` with `4` parameter(s). (Forwarded directly from `ole32!HkOleRegisterObject` to `api-ms-win-core-com-private-l1-1-1.HkOleRegisterObject`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!HkOleRegisterObject`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!HkOleRegisterObject`
- **Signature:** `std::int32_t CBNT_WINAPI HkOleRegisterObject(const void* inputBuffer, const void* inputBuffer2, void* context, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |
| 1 | `inputBuffer2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer2 input data. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IIDFromString`

**Kind:** `Forwarded` | **Ordinal:** `1137` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.IIDFromString` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-iidfromstring)

Converts a string generated by the StringFromIID function back into the original interface identifier (IID). (Forwarded directly from `ole32!IIDFromString` to `api-ms-win-core-com-l1-1-0.IIDFromString`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!IIDFromString`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!IIDFromString`
- **Signature:** `std::int32_t CBNT_WINAPI IIDFromString(const wchar_t* str, GUID* iid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str` | `const wchar_t*` | `in` | `8/4B` | A pointer to the string representation of the IID or NULL . |
| 1 | `iid` | `GUID*` | `out` | `8/4B` | A pointer to the requested IID on return. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `CO_E_IIDSTRING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIIDFromString(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsAccelerator`

**Kind:** `Function` | **Ordinal:** `1138` | **RVA:** `0x950A0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-isaccelerator)

Determines whether the specified keystroke maps to an accelerator in the specified accelerator table.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!wSysKeyToKey`, `ole32!ULongLongMult`, `ntdll!RtlAllocateHeap`, `user32!NtUserCopyAcceleratorTable_0`, `user32!GetKeyState`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (8 across corpus):** `mfc140!COleIPFrameWnd::PreTranslateMessage`, `mfc140d!COleIPFrameWnd::PreTranslateMessage`, `mfc140u!COleIPFrameWnd::PreTranslateMessage`, `mfc140ud!COleIPFrameWnd::PreTranslateMessage`, `mfc42!COleIPFrameWnd::PreTranslateMessage`, `mfc42u!COleIPFrameWnd::PreTranslateMessage`
- **Signature:** `std::int32_t CBNT_WINAPI IsAccelerator(HACCEL hAccel, std::int32_t cAccelEntries, MSG* msg, std::uint16_t* cmd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAccel` | `HACCEL` | `in` | `8/4B` | A handle to the accelerator table. |
| 1 | `cAccelEntries` | `std::int32_t` | `in` | `4/4B` | The number of entries in the accelerator table. |
| 2 | `msg` | `MSG*` | `in` | `8/4B` | A pointer to the keystroke message to be translated. |
| 3 | `cmd` | `std::uint16_t*` | `out` | `8/4B` | A pointer to a variable to receive the corresponding command identifier if there is an accelerator for the keystroke. This parameter may be NULL . |

- **Returns:** If the message is for the object application, the return value is TRUE . If the message is not for the object and should be forwarded to the container, the return value is FALSE .
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIsAccelerator(nullptr, 0, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsEqualGUID`

**Kind:** `Function` | **Ordinal:** `1139` | **RVA:** `0x1E6D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-isequalguid)

Determines whether two GUIDs are equal. In `ole32.dll`, it accepts 2 parameter(s) (`rguid1`, `rguid2`); returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Signature:** `std::int32_t CBNT_WINAPI IsEqualGUID(std::uint64_t* rguid1, std::uint64_t* rguid2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguid1` | `std::uint64_t*` | `in` | `8/4B` | The first GUID. |
| 1 | `rguid2` | `std::uint64_t*` | `in` | `8/4B` | The second GUID. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
std::uint64_t rguid1Val{};
std::uint64_t rguid2Val{};
const auto res = CbNt::Layers::Ole32::InvokeIsEqualGUID(&rguid1Val, &rguid2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsRoInitializeASTAAllowedInDesktop`

**Kind:** `Function` | **Ordinal:** `1140` | **RVA:** `0x57E00` | **CC:** `stdcall` | **x86 stack:** `4B`

Tests whether ro initialize asta allowed in desktop within the OLE/COM runtime; delegates to `user32!GetShellWindow`, `user32!GetWindowThreadProcessId`, `kernel32!GetCurrentProcessId`; reaches syscall(s) `NtUserGetThreadState`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `user32!GetShellWindow`, `user32!GetWindowThreadProcessId`, `kernel32!GetCurrentProcessId`
- **Syscall Reach:** `NtUserGetThreadState`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (1 across corpus):** `combase!RoInitializeASTA`
- **Signature:** `std::int32_t CBNT_WINAPI IsRoInitializeASTAAllowedInDesktop(std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_INVALID_WINDOW_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeIsRoInitializeASTAAllowedInDesktop(&outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsValidIid`

**Kind:** `Function` | **Ordinal:** `1141` | **RVA:** `0x3B360` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `OLE/COM runtime` constant-return stub for `is valid iid` in `ole32.dll` (accepts `1` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Callers (2 across corpus):** `ole32!CDdeServerCallMgr::AddRef`, `ole32!CMonikerFactory::AddRef`
- **Signature:** `std::uintptr_t CBNT_WINAPI IsValidIid(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIsValidIid(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!IsValidInterface`

**Kind:** `Function` | **Ordinal:** `1142` | **RVA:** `0xC8D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Tests whether valid interface within the OLE/COM runtime; invoked by `ole32!CDAHolder::Advise`, `ole32!CDefObject::Advise`, `ole32!COAHolder::Advise`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (152 across corpus):** `ole32!CDAHolder::Advise`, `ole32!CDefObject::Advise`, `ole32!COAHolder::Advise`, `ole32!CCompositeMoniker::BindToObject`, `ole32!CFileMoniker::BindToObject`, `ole32!CItemMoniker::BindToObject`
- **Signature:** `std::int32_t CBNT_WINAPI IsValidInterface(std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIsValidInterface(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsValidPtrIn`

**Kind:** `Function` | **Ordinal:** `1143` | **RVA:** `0x3B360` | **CC:** `stdcall` | **x86 stack:** `8B`

Build 26340 `OLE/COM runtime` constant-return stub for `is valid ptr in` in `ole32.dll` (accepts `2` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Callers (2 across corpus):** `ole32!CDdeServerCallMgr::AddRef`, `ole32!CMonikerFactory::AddRef`
- **Signature:** `std::int32_t CBNT_WINAPI IsValidPtrIn(const void* ptr, std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ptr` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying ptr input data. |
| 1 | `cb` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of cb. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIsValidPtrIn(nullptr, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!IsValidPtrOut`

**Kind:** `Function` | **Ordinal:** `1144` | **RVA:** `0x3B360` | **CC:** `stdcall` | **x86 stack:** `8B`

Build 26340 `OLE/COM runtime` constant-return stub for `is valid ptr out` in `ole32.dll` (accepts `2` ABI parameter(s)): returns `1` (`TRUE` / `S_FALSE`) directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `1`.
- **Callers (2 across corpus):** `ole32!CDdeServerCallMgr::AddRef`, `ole32!CMonikerFactory::AddRef`
- **Signature:** `std::int32_t CBNT_WINAPI IsValidPtrOut(void* ptr, std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ptr` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ptr storage. |
| 1 | `cb` | `std::size_t` | `in` | `8/4B` | Count or size value (`std::size_t`) specifying the extent of cb. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeIsValidPtrOut(nullptr, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!MkParseDisplayName`

**Kind:** `Function` | **Ordinal:** `1145` | **RVA:** `0xBA30` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-mkparsedisplayname)

Converts a string into a moniker that identifies the object named by the string. This function is the inverse of the IMoniker::GetDisplayName operation, which retrieves the display name associated with a moniker.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidInterface`, `ucrtbase!_o__wcsnicmp`, `ucrtbase!_o_wcstoul`, `ole32!FindClassMoniker`, `ole32!safe_lstrlenW`, `ntdll!RtlAllocateHeap`, `ole32!CSessionMoniker::CSessionMoniker`, `ole32!FindProgIdMoniker`, `ole32!FindFileMoniker`, `ole32!CLUAMoniker::CLUAMoniker`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (33 across corpus):** `activeds!CPathname::AllocatePathnameObject`, `activeds!GetObjectW`, `activeds!CPathname::Set`, `activeds!ADsGetObject`, `appxdeploymentextensions.onecore!Common::Deployment::CoCreateInstanceInSession`, `appxdeploymentserver!sub_180245A44`
- **Signature:** `std::int32_t CBNT_WINAPI MkParseDisplayName(void* pbc, const wchar_t* szUserName, std::uint32_t* pchEaten, void* ppmk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pbc` | `void*` | `in` | `8/4B` | A pointer to the IBindCtx interface on the bind context object to be used in this binding operation. |
| 1 | `szUserName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the display name to be parsed. |
| 2 | `pchEaten` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the number of characters of szUserName that were consumed. If the function is successful, * pchEaten is the length of szUserName ; otherwise, it is the number of characters successfully parsed. |
| 3 | `ppmk` | `void*` | `out` | `8/4B` | The address of the IMoniker * pointer variable that receives the interface pointer to the moniker that was built from szUserName . |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following values. This function can also return any of the error values returned by IMoniker::BindToObject , IOleItemContainer::GetObject , or IParseDisplayName::ParseDisplayName .
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `MK_E_SYNTAX`, `E_INVALIDARG`, `MK_E_UNAVAILABLE`, `EINVAL`, `ERANGE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t pchEatenVal{};
const auto res = CbNt::Layers::Ole32::InvokeMkParseDisplayName(nullptr, L"", &pchEatenVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!MonikerCommonPrefixWith`

**Kind:** `Function` | **Ordinal:** `1146` | **RVA:** `0x50290` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-monikercommonprefixwith)

Creates a new moniker based on the common prefix that this moniker (the one comprising the data of this moniker object) shares with another moniker. This function is intended to be called only in implementations of IMoniker::CommonPrefixWith .

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~34 decompiled lines.
- **Direct Callees:** `ole32!IsCompositeMoniker`
- **Callers (9 across corpus):** `comsvcs!CPartitionMoniker::CommonPrefixWith`, `ole32!CAntiMoniker::CommonPrefixWith`, `ole32!CBaseMoniker::CommonPrefixWith`, `ole32!CClassMoniker::CommonPrefixWith`, `ole32!CItemMoniker::CommonPrefixWith`, `ole32!CLUAMoniker::CommonPrefixWith`
- **Signature:** `std::int32_t CBNT_WINAPI MonikerCommonPrefixWith(void* pmkThis, void* pmkOther, void* ppmkCommon)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkThis` | `void*` | `in` | `8/4B` | A pointer to the IMoniker interface on one of the monikers for which a common prefix is sought; usually the moniker in which this call is used to implement IMoniker::CommonPrefixWith . |
| 1 | `pmkOther` | `void*` | `in` | `8/4B` | A pointer to the IMoniker interface on the moniker to be compared with the first moniker. |
| 2 | `ppmkCommon` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the moniker based on the common prefix of pmkThis and pmkOther . |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `MK_E_NOPREFIX`, `MK_E_NOTBINDABLE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeMonikerCommonPrefixWith(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!MonikerLoadTypeLib`

**Kind:** `Function` | **Ordinal:** `826` | **RVA:** `0xC6850` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes OLE/COM runtime `moniker load type lib` operation in `ole32.dll`; delegates to `ole32!CreateBindCtx`, `oleaut32!SysAllocString`, `ole32!MkParseDisplayName`, `oleaut32!SysFreeString`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CreateBindCtx`, `oleaut32!SysAllocString`, `ole32!MkParseDisplayName`, `oleaut32!SysFreeString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `oleaut32!LoadTypeLibEx`
- **Signature:** `std::int32_t CBNT_WINAPI MonikerLoadTypeLib(const wchar_t* filename, void** typelib)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `filename` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying filename. |
| 1 | `typelib` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned typelib. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `MK_E_SYNTAX`, `MK_E_UNAVAILABLE`, `EINVAL`, `ERANGE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* typelibOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeMonikerLoadTypeLib(L"", &typelibOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!MonikerRelativePathTo`

**Kind:** `Function` | **Ordinal:** `1147` | **RVA:** `0x50330` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-monikerrelativepathto)

Provides a moniker that, when composed onto the end of the first specified moniker (or one with a similar structure), yields the second specified moniker. This function is intended for use only by IMoniker::RelativePathTo implementations.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!IsCompositeMoniker`, `ole32!CCompositeMoniker::First`, `ole32!CCompositeMoniker::AllButFirst`, `ole32!CreateGenericComposite`
- **Callers (5 across corpus):** `comsvcs!CSoapMoniker::RelativePathTo`, `ole32!CBaseMoniker::RelativePathTo`, `ole32!CClassMoniker::RelativePathTo`, `ole32!CFileMoniker::RelativePathTo`, `urlmon!CUrlMon::RelativePathTo`
- **Signature:** `std::int32_t CBNT_WINAPI MonikerRelativePathTo(void* pmkSrc, void* pmkDest, void* ppmkRelPath, std::int32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkSrc` | `void*` | `in` | `8/4B` | A pointer to the IMoniker interface on the moniker that, when composed with the relative moniker to be created, produces pmkDest . This moniker identifies the "source" of the relative moniker to be created. |
| 1 | `pmkDest` | `void*` | `in` | `8/4B` | A pointer to the IMoniker interface on the moniker to be expressed relative to pmkSrc . This moniker identifies the destination of the relative moniker to be created. |
| 2 | `ppmkRelPath` | `void*` | `out` | `8/4B` | The address of an IMoniker * pointer variable that receives the interface pointer to the new relative moniker. |
| 3 | `dwReserved` | `std::int32_t` | `in` | `4/4B` | This parameter is reserved and must be nonzero. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `MK_E_NOTBINDABLE`, `MK_E_SYNTAX`, `MK_E_NEEDGENERIC`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeMonikerRelativePathTo(nullptr, nullptr, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!NdrOleInitializeExtension`

**Kind:** `Forwarded` | **Ordinal:** `1148` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.NdrOleInitializeExtension`

Executes RPC/NDR marshaling `ole initialize extension` operation in `combase.dll`; delegates to `combase!NdrLoadOleRoutines`, `combase!NdrOleInitializeImports`. (Forwarded directly from `ole32!NdrOleInitializeExtension` to `api-ms-win-core-com-private-l1-1-1.NdrOleInitializeExtension`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrOleInitializeExtension`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!NdrOleInitializeExtension`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrOleInitializeExtension(void** outPointer, void** outPointer2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `outPointer2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer2. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* outPointerOut = nullptr;
void* outPointer2Out = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeNdrOleInitializeExtension(&outPointerOut, &outPointer2Out);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!NdrProxyForwardingFunction10`

**Kind:** `Forwarded` | **Ordinal:** `1149` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction10`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `10` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction10` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction10`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction10`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction10`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction10()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction10(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction11`

**Kind:** `Forwarded` | **Ordinal:** `1150` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction11`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `11` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction11` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction11`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction11`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction11`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction11()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction11(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction12`

**Kind:** `Forwarded` | **Ordinal:** `1151` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction12`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `12` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction12` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction12`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction12`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction12`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction12()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction12(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction13`

**Kind:** `Forwarded` | **Ordinal:** `1152` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction13`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `13` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction13` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction13`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction13`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction13`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction13()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction13(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction14`

**Kind:** `Forwarded` | **Ordinal:** `1153` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction14`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `14` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction14` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction14`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction14`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction14`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction14()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction14(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction15`

**Kind:** `Forwarded` | **Ordinal:** `1154` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction15`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `15` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction15` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction15`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction15`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction15`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction15()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction15(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction16`

**Kind:** `Forwarded` | **Ordinal:** `1155` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction16`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `16` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction16` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction16`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction16`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction16`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction16()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction16(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction17`

**Kind:** `Forwarded` | **Ordinal:** `1156` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction17`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `17` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction17` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction17`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction17`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction17`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction17()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction17(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction18`

**Kind:** `Forwarded` | **Ordinal:** `1157` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction18`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `18` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction18` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction18`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction18`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction18`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction18()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction18(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction19`

**Kind:** `Forwarded` | **Ordinal:** `1158` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction19`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `19` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction19` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction19`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction19`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction19`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction19()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction19(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction20`

**Kind:** `Forwarded` | **Ordinal:** `1159` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction20`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `20` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction20` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction20`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction20`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction20`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction20()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction20(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction21`

**Kind:** `Forwarded` | **Ordinal:** `1160` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction21`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `21` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction21` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction21`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction21`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction21`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction21()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction21(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction22`

**Kind:** `Forwarded` | **Ordinal:** `1161` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction22`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `22` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction22` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction22`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction22`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction22`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction22()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction22(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction23`

**Kind:** `Forwarded` | **Ordinal:** `1162` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction23`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `23` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction23` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction23`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction23`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction23`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction23()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction23(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction24`

**Kind:** `Forwarded` | **Ordinal:** `1163` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction24`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `24` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction24` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction24`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction24`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction24`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction24()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction24(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction25`

**Kind:** `Forwarded` | **Ordinal:** `1164` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction25`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `25` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction25` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction25`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction25`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction25`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction25()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction25(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction26`

**Kind:** `Forwarded` | **Ordinal:** `1165` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction26`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `26` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction26` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction26`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction26`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction26`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction26()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction26(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction27`

**Kind:** `Forwarded` | **Ordinal:** `1166` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction27`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `27` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction27` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction27`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction27`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction27`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction27()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction27(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction28`

**Kind:** `Forwarded` | **Ordinal:** `1167` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction28`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `28` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction28` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction28`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction28`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction28`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction28()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction28(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction29`

**Kind:** `Forwarded` | **Ordinal:** `1168` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction29`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `29` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction29` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction29`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction29`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction29`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction29()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction29(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction3`

**Kind:** `Forwarded` | **Ordinal:** `1169` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction3`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `3` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction3` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction3`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction3`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction3`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction3()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction3(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction30`

**Kind:** `Forwarded` | **Ordinal:** `1170` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction30`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `30` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction30` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction30`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction30`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction30`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction30()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction30(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction31`

**Kind:** `Forwarded` | **Ordinal:** `1171` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction31`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `31` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction31` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction31`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction31`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction31`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction31()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction31(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction32`

**Kind:** `Forwarded` | **Ordinal:** `1172` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction32`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `32` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction32` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction32`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction32`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction32`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction32()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction32(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction4`

**Kind:** `Forwarded` | **Ordinal:** `1173` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction4`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `4` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction4` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction4`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction4`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction4`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction4()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction4(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction5`

**Kind:** `Forwarded` | **Ordinal:** `1174` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction5`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `5` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction5` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction5`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction5`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction5`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction5()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction5(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction6`

**Kind:** `Forwarded` | **Ordinal:** `1175` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction6`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `6` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction6` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction6`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction6`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction6`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction6()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction6(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction7`

**Kind:** `Forwarded` | **Ordinal:** `1176` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction7`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `7` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction7` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction7`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction7`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction7`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction7()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction7(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction8`

**Kind:** `Forwarded` | **Ordinal:** `1177` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction8`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `8` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction8` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction8`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction8`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction8`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction8()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction8(); !res.has_value()) { /* handle load error */ }
```

### `ole32!NdrProxyForwardingFunction9`

**Kind:** `Forwarded` | **Ordinal:** `1178` | **CC:** `stdcall` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction9`

COM/NDR proxy forwarding vtable thunk in `combase.dll` forwarding interface method slot `9` to the delegated base proxy; delegates to `combase!_guard_check_icall_nop`. (Forwarded directly from `ole32!NdrProxyForwardingFunction9` to `api-ms-win-core-com-midlproxystub-l1-1-0.NdrProxyForwardingFunction9`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!NdrProxyForwardingFunction9`; Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!NdrProxyForwardingFunction9`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction9()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeNdrProxyForwardingFunction9(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient10`

**Kind:** `Forwarded` | **Ordinal:** `1179` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient10`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `10` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient10` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient10`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient10`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient10`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient10()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient10(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient11`

**Kind:** `Forwarded` | **Ordinal:** `1180` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient11`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `11` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient11` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient11`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient11`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient11`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient11()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient11(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient12`

**Kind:** `Forwarded` | **Ordinal:** `1181` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient12`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `12` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient12` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient12`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient12`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient12`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient12()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient12(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient13`

**Kind:** `Forwarded` | **Ordinal:** `1182` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient13`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `13` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient13` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient13`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient13`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient13`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient13()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient13(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient14`

**Kind:** `Forwarded` | **Ordinal:** `1183` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient14`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `14` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient14` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient14`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient14`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient14`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient14()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient14(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient15`

**Kind:** `Forwarded` | **Ordinal:** `1184` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient15`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `15` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient15` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient15`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient15`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient15`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient15()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient15(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient16`

**Kind:** `Forwarded` | **Ordinal:** `1185` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient16`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `16` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient16` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient16`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient16`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient16`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient16()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient16(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient17`

**Kind:** `Forwarded` | **Ordinal:** `1186` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient17`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `17` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient17` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient17`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient17`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient17`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient17()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient17(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient18`

**Kind:** `Forwarded` | **Ordinal:** `1187` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient18`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `18` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient18` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient18`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient18`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient18`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient18()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient18(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient19`

**Kind:** `Forwarded` | **Ordinal:** `1188` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient19`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `19` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient19` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient19`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient19`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient19`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient19()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient19(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient20`

**Kind:** `Forwarded` | **Ordinal:** `1189` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient20`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `20` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient20` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient20`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient20`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient20`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient20()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient20(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient21`

**Kind:** `Forwarded` | **Ordinal:** `1190` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient21`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `21` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient21` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient21`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient21`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient21`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient21()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient21(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient22`

**Kind:** `Forwarded` | **Ordinal:** `1191` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient22`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `22` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient22` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient22`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient22`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient22`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient22()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient22(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient23`

**Kind:** `Forwarded` | **Ordinal:** `1192` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient23`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `23` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient23` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient23`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient23`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient23`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient23()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient23(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient24`

**Kind:** `Forwarded` | **Ordinal:** `1193` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient24`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `24` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient24` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient24`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient24`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient24`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient24()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient24(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient25`

**Kind:** `Forwarded` | **Ordinal:** `1194` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient25`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `25` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient25` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient25`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient25`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient25`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient25()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient25(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient26`

**Kind:** `Forwarded` | **Ordinal:** `1195` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient26`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `26` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient26` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient26`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient26`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient26`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient26()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient26(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient27`

**Kind:** `Forwarded` | **Ordinal:** `1196` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient27`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `27` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient27` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient27`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient27`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient27`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient27()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient27(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient28`

**Kind:** `Forwarded` | **Ordinal:** `1197` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient28`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `28` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient28` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient28`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient28`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient28`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient28()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient28(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient29`

**Kind:** `Forwarded` | **Ordinal:** `1198` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient29`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `29` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient29` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient29`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient29`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient29`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient29()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient29(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient3`

**Kind:** `Forwarded` | **Ordinal:** `1199` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient3`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `3` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient3` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient3`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient3`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient3`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient3()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient3(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient30`

**Kind:** `Forwarded` | **Ordinal:** `1200` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient30`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `30` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient30` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient30`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient30`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient30`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient30()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient30(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient31`

**Kind:** `Forwarded` | **Ordinal:** `1201` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient31`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `31` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient31` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient31`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient31`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient31`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient31()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient31(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient32`

**Kind:** `Forwarded` | **Ordinal:** `1202` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient32`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `32` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient32` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient32`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient32`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient32`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient32()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient32(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient4`

**Kind:** `Forwarded` | **Ordinal:** `1203` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient4`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `4` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient4` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient4`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient4`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient4`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient4()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient4(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient5`

**Kind:** `Forwarded` | **Ordinal:** `1204` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient5`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `5` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient5` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient5`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient5`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient5`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient5()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient5(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient6`

**Kind:** `Forwarded` | **Ordinal:** `1205` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient6`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `6` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient6` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient6`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient6`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient6`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient6()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient6(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient7`

**Kind:** `Forwarded` | **Ordinal:** `1206` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient7`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `7` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient7` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient7`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient7`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient7`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient7()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient7(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient8`

**Kind:** `Forwarded` | **Ordinal:** `1207` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient8`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `8` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient8` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient8`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient8`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient8`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient8()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient8(); !res.has_value()) { /* handle load error */ }
```

### `ole32!ObjectStublessClient9`

**Kind:** `Forwarded` | **Ordinal:** `1208` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient9`

COM stubless client proxy vtable thunk in `combase.dll` dispatching virtual method slot `9` through `NdrClientCall` / `NdrStubCall`; delegates to `combase!ObjectStubless`. (Forwarded directly from `ole32!ObjectStublessClient9` to `api-ms-win-core-com-midlproxystub-l1-1-0.ObjectStublessClient9`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ObjectStublessClient9`; Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!ObjectStublessClient9`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient9()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeObjectStublessClient9(); !res.has_value()) { /* handle load error */ }
```

### `ole32!Ole32DllGetClassObject`

**Kind:** `Function` | **Ordinal:** `1209` | **RVA:** `0x39FD0` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes OLE compound/automation `32 dll get class object` operation in `ole32.dll`; delegates to `ole32!InternalDllGetClassObject`, `ole32!MonikerDllGetClassObject`, `ole32!Ole232DllGetClassObject`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `ole32!InternalDllGetClassObject`, `ole32!MonikerDllGetClassObject`, `ole32!Ole232DllGetClassObject`
- **Callers (1 across corpus):** `ole32!Ole32DllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI Ole32DllGetClassObject(const void* rclsid, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying rclsid input data. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 2 | `ppv` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ppv storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOle32DllGetClassObject(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleBuildVersion`

**Kind:** `Function` | **Ordinal:** `1210` | **RVA:** `0x57BF0` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olebuildversion)

This function is obsolete. In `ole32.dll`, it takes no parameters; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Signature:** `std::uint32_t CBNT_WINAPI OleBuildVersion()`

- **Returns:** Obsolete.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleBuildVersion();
if (res.has_value()) { /* consume *res */ }
```

### `ole32!OleConvertIStorageToOLESTREAM`

**Kind:** `Function` | **Ordinal:** `1211` | **RVA:** `0xAA2A0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleconvertistoragetoolestream)

The OleConvertIStorageToOLESTREAM function converts the specified storage object from OLE 2 structured storage to the OLE 1 storage object model but does not include the presentation data. This is one of several compatibility functions.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Direct Callees:** `ole32!CGenericObject::CGenericObject`, `ole32!wConvertIStorageToOLESTREAM`, `ole32!GenericObjectToOLESTREAM`, `ole32!CGenericObject::~CGenericObject`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertIStorageToOLESTREAM(void* pstg, void* olestream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object to be converted to an OLE 1 storage. |
| 1 | `olestream` | `void*` | `out` | `8/4B` | Pointer to an OLE 1 stream structure where the persistent representation of the object is saved using the OLE 1 storage model. |

- **Returns:** This function supports the standard return value E_INVALIDARG, in addition to the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleConvertIStorageToOLESTREAM(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleConvertIStorageToOLESTREAMEx`

**Kind:** `Function` | **Ordinal:** `1212` | **RVA:** `0xAA330` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleconvertistoragetoolestreamex)

The OleConvertIStorageToOLESTREAMEx function converts the specified storage object from OLE 2 structured storage to the OLE 1 storage object model, including the presentation data. This is one of several functions included in Structured Storage to ensure compatibility between OLE1 and OLE2.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CGenericObject::CGenericObject`, `ole32!IsValidInterface`, `ole32!UtGetHGLOBALFromStm`, `ole32!wConvertIStorageToOLESTREAM`, `ole32!CPres::`scalar deleting destructor'`, `ntdll!RtlAllocateHeap`, `kernelbase!GlobalLock`, `kernelbase!GlobalFree`, `ole32!CGenericObject::~CGenericObject`, `ole32!GenericObjectToOLESTREAM`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertIStorageToOLESTREAMEx(void* pstg, std::uint16_t cfFormat, std::int32_t lWidth, std::int32_t lHeight, std::uint32_t dwSize, void* pmedium, void* polestm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object to be converted to an OLE 1 storage. |
| 1 | `cfFormat` | `std::uint16_t` | `in` | `2/2B` | Format of the presentation data. May be NULL , in which case the lWidth , lHeight , dwSize , and pmedium parameters are ignored. |
| 2 | `lWidth` | `std::int32_t` | `in` | `4/4B` | Width of the object presentation data in HIMETRIC units. |
| 3 | `lHeight` | `std::int32_t` | `in` | `4/4B` | Height of the object presentation data in HIMETRIC units. |
| 4 | `dwSize` | `std::uint32_t` | `in` | `4/4B` | Size of the data, in bytes, to be converted. |
| 5 | `pmedium` | `void*` | `in` | `8/4B` | Pointer to the STGMEDIUM structure for the serialized data to be converted. |
| 6 | `polestm` | `void*` | `out` | `8/4B` | Pointer to a stream where the persistent representation of the object is saved using the OLE 1 storage model. |

- **Returns:** This function supports the standard return value E_INVALIDARG, in addition to the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `OLE_E_NOCACHE`, `OLE_E_CANT_GETMONIKER`, `S_OK`, `E_OUTOFMEMORY`, `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleConvertIStorageToOLESTREAMEx(nullptr, 0U, 0, 0, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleConvertOLESTREAMToIStorage`

**Kind:** `Function` | **Ordinal:** `1213` | **RVA:** `0xAA540` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleconvertolestreamtoistorage)

The OleConvertOLESTREAMToIStorage function converts the specified object from the OLE 1 storage model to an OLE 2 structured storage object without specifying presentation data. Note This is one of several compatibility functions.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!OleConvertOLESTREAMToIStorage2`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertOLESTREAMToIStorage(void* olestream, void* pstg, const void* ptd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `olestream` | `void*` | `in` | `8/4B` | A pointer to a stream that contains the persistent representation of the object in the OLE 1 storage format. |
| 1 | `pstg` | `void*` | `out` | `8/4B` | A pointer to the IStorage interface on the OLE 2 structured storage object. |
| 2 | `ptd` | `const void*` | `in` | `8/4B` | A pointer to the DVTARGETDEVICE structure that specifies the target device for which the OLE 1 object is rendered. |

- **Returns:** This function supports the standard return value E_INVALIDARG , in addition to the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `OLE_E_NOTRUNNING`, `OLE_E_PROMPTSAVECANCELLED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleConvertOLESTREAMToIStorage(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleConvertOLESTREAMToIStorage2`

**Kind:** `Function` | **Ordinal:** `1214` | **RVA:** `0xAA570` | **CC:** `stdcall` | **x86 stack:** `24B`

Converts olestream to i storage2 within the OLE compound/automation; delegates to `ole32!CGenericObject::CGenericObject`, `ole32!IsValidReadPtrIn`, `ole32!wConvertOLESTREAMToIStorage`, `ole32!GenericObjectToIStorage`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CGenericObject::CGenericObject`, `ole32!IsValidReadPtrIn`, `ole32!wConvertOLESTREAMToIStorage`, `ole32!GenericObjectToIStorage`, `ole32!CGenericObject::~CGenericObject`
- **Callers (1 across corpus):** `ole32!OleConvertOLESTREAMToIStorage`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertOLESTREAMToIStorage2(void* olestream, void* pstg, const void* ptd, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `olestream` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing olestream storage. |
| 1 | `pstg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pstg storage. |
| 2 | `ptd` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying ptd input data. |
| 3 | `opt` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying opt. |
| 4 | `pvCallbackContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv callback context storage. |
| 5 | `pQueryConvertOLELinkCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing query convert ole link callback storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `OLE_E_NOTRUNNING`, `OLE_E_PROMPTSAVECANCELLED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleConvertOLESTREAMToIStorage2(nullptr, nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleConvertOLESTREAMToIStorageEx`

**Kind:** `Function` | **Ordinal:** `1215` | **RVA:** `0xAA640` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleconvertolestreamtoistorageex)

The OleConvertOLESTREAMToIStorageEx function converts the specified object from the OLE 1 storage model to an OLE 2 structured storage object including presentation data. This is one of several compatibility functions.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleConvertOLESTREAMToIStorageEx2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertOLESTREAMToIStorageEx(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `polestm` | `void*` | `in` | `8/4B` | Pointer to the stream that contains the persistent representation of the object in the OLE 1 storage format. |
| 1 | `pstg` | `void*` | `out` | `8/4B` | Pointer to the OLE 2 structured storage object. |
| 2 | `pcfFormat` | `std::uint16_t*` | `out` | `8/4B` | Pointer to where the format of the presentation data is returned. May be NULL , indicating the absence of presentation data. |
| 3 | `plwWidth` | `std::int32_t*` | `out` | `8/4B` | Pointer to where the width value (in HIMETRIC) of the presentation data is returned. |
| 4 | `plHeight` | `std::int32_t*` | `out` | `8/4B` | Pointer to where the height value (in HIMETRIC) of the presentation data is returned. |
| 5 | `pdwSize` | `std::uint32_t*` | `out` | `8/4B` | Pointer to where the size in bytes of the converted data is returned. |
| 6 | `pmedium` | `void*` | `out` | `8/4B` | Pointer to where the STGMEDIUM structure for the converted serialized data is returned. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `OLE_E_CANT_GETMONIKER`, `S_OK`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::int32_t plwWidthVal{};
std::int32_t plHeightVal{};
std::uint32_t pdwSizeVal{};
const auto res = CbNt::Layers::Ole32::InvokeOleConvertOLESTREAMToIStorageEx(nullptr, nullptr, nullptr, &plwWidthVal, &plHeightVal, &pdwSizeVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleConvertOLESTREAMToIStorageEx2`

**Kind:** `Function` | **Ordinal:** `1216` | **RVA:** `0xAA690` | **CC:** `stdcall` | **x86 stack:** `40B`

Converts olestream to i storage ex2 within the OLE compound/automation; delegates to `ole32!CGenericObject::CGenericObject`, `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wConvertOLESTREAMToIStorage`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CGenericObject::CGenericObject`, `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wConvertOLESTREAMToIStorage`, `ole32!GenericObjectToIStorage`, `user32!RegisterWindowMessageA`, `kernelbase!GlobalUnlock`, `ole32!CPres::`scalar deleting destructor'`, `ole32!CGenericObject::~CGenericObject`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `ole32!OleConvertOLESTREAMToIStorageEx`
- **Signature:** `std::int32_t CBNT_WINAPI OleConvertOLESTREAMToIStorageEx2(void* polestm, void* pstg, std::uint16_t* pcfFormat, std::int32_t* plwWidth, std::int32_t* plHeight, std::uint32_t* pdwSize, void* pmedium, std::uint32_t opt, void* pvCallbackContext, void* pQueryConvertOLELinkCallback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `polestm` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing polestm storage. |
| 1 | `pstg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pstg storage. |
| 2 | `pcfFormat` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for pcf format. |
| 3 | `plwWidth` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving plw width on output. |
| 4 | `plHeight` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing pl height storage. |
| 5 | `pdwSize` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving size on output. |
| 6 | `pmedium` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pmedium storage. |
| 7 | `opt` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying opt. |
| 8 | `pvCallbackContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv callback context storage. |
| 9 | `pQueryConvertOLELinkCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing query convert ole link callback storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `OLE_E_CANT_GETMONIKER`, `S_OK`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::int32_t plwWidthVal{};
std::int32_t plHeightVal{};
std::uint32_t pdwSizeVal{};
const auto res = CbNt::Layers::Ole32::InvokeOleConvertOLESTREAMToIStorageEx2(nullptr, nullptr, nullptr, &plwWidthVal, &plHeightVal, &pdwSizeVal, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreate`

**Kind:** `Function` | **Ordinal:** `1217` | **RVA:** `0x7A7E0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole/nf-ole-olecreate)

Creates an embedded object identified by a CLSID. You use it typically to implement the menu item that allows the end user to insert a new object.

- **Internal Behavior / Modes:** Straight-line execution (~30 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `mfc140!COleClientItem::CreateNewItem`, `mfc140d!COleClientItem::CreateNewItem`, `mfc140u!COleClientItem::CreateNewItem`, `mfc140ud!COleClientItem::CreateNewItem`, `mfc42!COleClientItem::CreateNewItem`, `mfc42u!COleClientItem::CreateNewItem`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreate(const void* gUID, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 1 | `gUID2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid2 input data. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `iOleClientSite` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ole client site storage. |
| 5 | `iStorage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing storage storage. |
| 6 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** This function returns S_OK on success and supports the standard return value E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_NOINTERFACE`, `E_INVALIDARG`, `OLE_E_NOCONNECTION`, `OLE_E_CLASSDIFF`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreate(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateDefaultHandler`

**Kind:** `Function` | **Ordinal:** `1218` | **RVA:** `0x99130` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatedefaulthandler)

Creates a new instance of the default embedding handler. This instance is initialized so it creates a local server when the embedded object enters the running state.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateEmbeddingHelper`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateDefaultHandler(const GUID* clsid, void* pUnkOuter, const GUID* riid, void** obj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | CLSID identifying the OLE server to be loaded when the embedded object enters the running state. |
| 1 | `pUnkOuter` | `void*` | `in` | `8/4B` | Pointer to the controlling IUnknown interface if the handler is to be aggregated; NULL if it is not to be aggregated. |
| 2 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface, usually IID_IOleObject, through which the caller will communicate with the handler. |
| 3 | `obj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created handler. |

- **Returns:** This function returns NOERROR on success and supports the standard return value E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `E_UNEXPECTED`, `E_NOINTERFACE`
```cpp
void* objOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateDefaultHandler(nullptr, nullptr, nullptr, &objOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateEmbeddingHelper`

**Kind:** `Function` | **Ordinal:** `1219` | **RVA:** `0x99160` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreateembeddinghelper)

Creates an OLE embedding helper object using application-supplied code aggregated with pieces of the OLE default object handler. This helper object can be created and used in a specific context and role, as determined by the caller.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `flags & 0x10000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!CDefObject::Create`
- **Callers (2 across corpus):** `ole32!wCreateObject`, `ole32!OleCreateDefaultHandler`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateEmbeddingHelper(const GUID* clsid, void* pUnkOuter, std::uint32_t flags, const void* pCF, const GUID* riid, void** obj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | CLSID of the class to be helped. |
| 1 | `pUnkOuter` | `void*` | `in` | `8/4B` | If the embedding helper is to be aggregated, pointer to the outer object's controlling IUnknown interface. If it is not to be aggregated, although this is rare, the value should be NULL . |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | DWORD containing flags that specify the role and creation context for the embedding helper. For legal values, see the following Remarks section. |
| 3 | `pCF` | `const void*` | `in` | `8/4B` | Pointer to the IClassFactory interface on the class object the function uses to create the secondary object. In some situations, this value may be NULL . For more information, see the following Remarks section. |
| 4 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface desired by the caller. |
| 5 | `obj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created embedding helper. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_UNEXPECTED`, `E_NOINTERFACE`
```cpp
void* objOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateEmbeddingHelper(nullptr, nullptr, 0U, nullptr, nullptr, &objOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateEx`

**Kind:** `Function` | **Ordinal:** `1220` | **RVA:** `0x7A870` | **CC:** `stdcall` | **x86 stack:** `48B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreateex)

Extends OleCreate functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple presentation formats or data, instead of the single format supported by OleCreate .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!wValidateCreateParams`, `ole32!wValidateFormatEtcEx`, `ole32!wCreateObject`, `ole32!OleRun`, `ole32!wInitializeCacheEx`, `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `ole32!OleCreate`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateEx(const GUID* rclsid, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | Identifies the class of the object to create. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This value can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 3 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 4 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 5 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of cFormats DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 6 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of cFormats FORMATETC structures. |
| 7 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. In all other cases, this parameter must be NULL . |
| 8 | `rgdwConnection` | `std::uint32_t*` | `out` | `8/4B` | Location to return the array of dwConnection values returned when the pAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 9 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter may be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 10 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. This parameter may not be NULL . |
| 11 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `OLE_E_NOCONNECTION`, `OLE_E_CLASSDIFF`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateEx(nullptr, nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateFontIndirectExt`

**Kind:** `Function` | **Ordinal:** `1221` | **RVA:** `0xBBA80` | **CC:** `stdcall` | **x86 stack:** `12B`

Creates font indirect ext within the OLE compound/automation; delegates to `ntdll!RtlAllocateHeap`, `ole32!CFont::CFont`, `ole32!CFont::ChkName`, `ucrtbase!_o_wcsncpy_s`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ole32!CFont::CFont`, `ole32!CFont::ChkName`, `ucrtbase!_o_wcsncpy_s`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `oleaut32!OleCreateFontIndirect`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateFontIndirectExt(void* context, std::uintptr_t contextValue, std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_POINTER`, `E_OUTOFMEMORY`, `S_OK`, `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::Ole32::InvokeOleCreateFontIndirectExt(nullptr, 0ULL, &outQwordVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateFromData`

**Kind:** `Function` | **Ordinal:** `1222` | **RVA:** `0x7AAB0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatefromdata)

Creates an embedded object from a data transfer object retrieved either from the clipboard or as part of an OLE drag-and-drop operation. It is intended to be used to implement a paste from an OLE drag-and-drop operation.

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateFromDataEx`
- **Callers (9 across corpus):** `edgehtml!BinaryControlHolder::CreateControlFromDataObject`, `ieframe!CDocObjectHost::_AppHackForExcel95`, `mfc140!COleClientItem::CreateFromData`, `mfc140d!COleClientItem::CreateFromData`, `mfc140u!COleClientItem::CreateFromData`, `mfc140ud!COleClientItem::CreateFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateFromData(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data transfer object that holds the data from which the object is created. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface the caller later uses to communicate with the new object (usually IID_IOleObject, defined in the OLE headers as the interface identifier for IOleObject ). |
| 2 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. Additional considerations are described in the following Remarks section. |
| 3 | `pFormatEtc` | `void*` | `in` | `8/4B` | Pointer to a value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. The OLERENDER value chosen affects the possible values for the pFormatEtc parameter. |
| 4 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to an instance of IOleClientSite , the primary interface through which the object will request services from its container. This parameter can be NULL . |
| 5 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object. This parameter may not be NULL . |
| 6 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `OLE_E_STATIC`, `DV_E_FORMATETC`, `E_NOINTERFACE`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateFromData(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateFromDataEx`

**Kind:** `Function` | **Ordinal:** `1223` | **RVA:** `0x7AB40` | **CC:** `stdcall` | **x86 stack:** `48B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatefromdataex)

Extends OleCreateFromData functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple formats of presentation or data, instead of the single format supported by OleCreateFromData .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalTlsAllocData`, `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wValidateCreateParams`, `ole32!wQueryEmbedFormats`, `ole32!wCreateFromDataEx`, `ole32!wCreatePackageEx`, `ole32!COleTls::IsNULL`
- **Callers (1 across corpus):** `ole32!OleCreateFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateFromDataEx(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObj` | `void*` | `in` | `8/4B` | Pointer to the data transfer object holding the new data used to create the new object. (see OleCreateFromData ). |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 3 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 4 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 5 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 6 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of FORMATETC structures. When pAdviseSink is NULL , each element of this array is passed as the pFormatEtc parameter to a call to the object's IOleCache::Cache . |
| 7 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. |
| 8 | `rgdwConnection` | `std::uint32_t*` | `out` | `8/4B` | Location to return the array of dwConnection values returned when the IAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 9 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter may be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 10 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. |
| 11 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateFromDataEx(nullptr, nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateFromFile`

**Kind:** `Function` | **Ordinal:** `1224` | **RVA:** `0x7ADB0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole/nf-ole-olecreatefromfile)

Creates an embedded object from the contents of a named file. In `ole32.dll`, it accepts 8 parameter(s) (`gUID`, `str`, `gUID2`, `flags` (+4 more)); delegates to `ole32!OleCreateFromFileEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~32 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateFromFileEx`
- **Callers (7 across corpus):** `mfc140!COleClientItem::CreateFromFile`, `mfc140d!COleClientItem::CreateFromFile`, `mfc140u!COleClientItem::CreateFromFile`, `mfc140ud!COleClientItem::CreateFromFile`, `mfc42!COleClientItem::CreateFromFile`, `mfc42u!COleClientItem::CreateFromFile`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateFromFile(const void* gUID, const wchar_t* str, const void* gUID2, std::uint32_t flags, void* context, void* iOleClientSite, void* iStorage, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 1 | `str` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying str. |
| 2 | `gUID2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid2 input data. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 5 | `iOleClientSite` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ole client site storage. |
| 6 | `iStorage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing storage storage. |
| 7 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `STG_E_FILENOTFOUND`, `OLE_E_CANT_BINDTOSOURCE`, `STG_E_MEDIUMFULL`, `DV_E_TYMED`, `DV_E_LINDEX`, `DV_E_FORMATETC`, `E_NOINTERFACE`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `E_OUTOFMEMORY`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateFromFile(nullptr, L"", nullptr, 0U, nullptr, nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateFromFileEx`

**Kind:** `Function` | **Ordinal:** `1225` | **RVA:** `0x7AE50` | **CC:** `stdcall` | **x86 stack:** `52B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatefromfileex)

Extends OleCreateFromFile functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple presentation formats or data, instead of the single format supported by OleCreateFromFile .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalTlsAllocData`, `ole32!IsValidPtrOut`, `ole32!wValidateCreateParams`, `ole32!wGetMonikerAndClassFromFile`, `ole32!wCreateFromFileEx`, `ole32!wStuffIconOfFileEx`, `ole32!COleTls::IsNULL`
- **Callers (2 across corpus):** `ole32!wCreatePackageEx`, `ole32!OleCreateFromFile`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateFromFileEx(const GUID* rclsid, const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | This parameter is reserved and must be CLSID_NULL. |
| 1 | `fileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to the name of the file from which the new object should be initialized. |
| 2 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 4 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 5 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 6 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 7 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of FORMATETC structures. When pAdviseSink is NULL , each element of this array is passed as the pFormatEtc parameter to a call to the object's IOleCache::Cache . |
| 8 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. |
| 9 | `rgdwConnection` | `std::uint32_t*` | `out` | `8/4B` | Location to return the array of dwConnection values returned when the pAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 10 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter may be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 11 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. |
| 12 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `E_OUTOFMEMORY`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateFromFileEx(nullptr, L"", nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLink`

**Kind:** `Function` | **Ordinal:** `1226` | **RVA:** `0x7B0E0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelink)

Creates an OLE compound-document linked object. In `ole32.dll`, it accepts 7 parameter(s) (`pmkLinkSrc`, `riid`, `renderopt`, `formatEtc` (+3 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateLinkEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLink(void* pmkLinkSrc, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkLinkSrc` | `void*` | `in` | `8/4B` | Pointer to the IMoniker interface on the moniker that can be used to locate the source of the linked object. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface the caller later uses to communicate with the new object (usually IID_IOleObject, defined in the OLE headers as the interface identifier for IOleObject ). |
| 2 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Specifies a value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. Additional considerations are described in the Remarks section below. |
| 3 | `formatEtc` | `void*` | `in` | `8/4B` | Pointer to a value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. The OLERENDER value chosen affects the possible values for the lpFormatEtc parameter. |
| 4 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to an instance of IOleClientSite , the primary interface through which the object will request services from its container. This parameter can be NULL . |
| 5 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object. This parameter cannot be NULL . |
| 6 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid . Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `OLE_E_CANT_BINDTOSOURCE`, `E_NOINTERFACE`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLink(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLinkEx`

**Kind:** `Function` | **Ordinal:** `1227` | **RVA:** `0x7B170` | **CC:** `stdcall` | **x86 stack:** `48B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelinkex)

Extends OleCreateLink functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple formats of presentations or data, instead of the single format supported by OleCreateLink .

- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~76 decompiled lines.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wValidateCreateParams`, `ole32!wValidateFormatEtcEx`, `ole32!wCreateLinkEx`, `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `ole32!OleCreateLink`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLinkEx(void* pmkLinkSrc, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkLinkSrc` | `void*` | `in` | `8/4B` | Pointer to a moniker to the object to create a link to. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 3 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 4 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 5 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 6 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of FORMATETC structures. When pAdviseSink is NULL , each element of this array is passed as the pFormatEtc parameter to a call to the object's IOleCache::Cache . |
| 7 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. |
| 8 | `rgdwConnection` | `std::uint32_t*` | `out` | `8/4B` | Location to return the array of dwConnection values returned when the IAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 9 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter can be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 10 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. |
| 11 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLinkEx(nullptr, nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLinkFromData`

**Kind:** `Function` | **Ordinal:** `1228` | **RVA:** `0x7B300` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelinkfromdata)

Creates a linked object from a data transfer object retrieved either from the clipboard or as part of an OLE drag-and-drop operation.

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateLinkFromDataEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `mfc140!COleClientItem::CreateLinkFromData`, `mfc140d!COleClientItem::CreateLinkFromData`, `mfc140u!COleClientItem::CreateLinkFromData`, `mfc140ud!COleClientItem::CreateLinkFromData`, `mfc42!COleClientItem::CreateLinkFromData`, `mfc42u!COleClientItem::CreateLinkFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLinkFromData(void* pSrcDataObj, const GUID* riid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data transfer object from which the linked object is to be created. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of interface the caller later uses to communicate with the new object (usually IID_IOleObject, defined in the OLE headers as the interface identifier for IOleObject ). |
| 2 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. Additional considerations are described in the following Remarks section. |
| 3 | `pFormatEtc` | `void*` | `in` | `8/4B` | Pointer to a value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. The OLERENDER value chosen affects the possible values for the pFormatEtc parameter. |
| 4 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to an instance of IOleClientSite , the primary interface through which the object will request services from its container. This parameter can be NULL . |
| 5 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object. This parameter cannot be NULL . |
| 6 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `CLIPBRD_E_CANT_OPEN`, `OLE_E_CANT_GETMONIKER`, `OLE_E_CANT_BINDTOSOURCE`, `E_NOINTERFACE`, `E_INVALIDARG`, `OLE_E_NOCONNECTION`, `MK_E_NOOBJECT`, `E_OUTOFMEMORY`, `OLE_E_CLASSDIFF`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLinkFromData(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLinkFromDataEx`

**Kind:** `Function` | **Ordinal:** `1229` | **RVA:** `0x7B390` | **CC:** `stdcall` | **x86 stack:** `48B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelinkfromdataex)

Extends OleCreateLinkFromData functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple formats of presentations or data, instead of the single format supported by OleCreateLinkFromData .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wValidateCreateParams`, `ole32!wQueryLinkFormats`, `ole32!wValidateFormatEtcEx`, `ole32!wGetMonikerAndClassFromObject`, `ole32!wQueryUseCustomLink`, `ole32!BindMoniker`, `ole32!wCreateLinkEx`, `ole32!OleRun`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `ole32!OleCreateLinkFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLinkFromDataEx(void* pSrcDataObj, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObj` | `void*` | `in` | `8/4B` | Pointer to the data object to create a link object from. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 3 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 4 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 5 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 6 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of FORMATETC structures. When pAdviseSink is NULL , each element of this array is passed as the pFormatEtc parameter to a call to the object's IOleCache::Cache . |
| 7 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. |
| 8 | `rgdwConnection` | `std::uint32_t*` | `inout` | `8/4B` | Location to return the array of dwConnection values returned when the pAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 9 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter can be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 10 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. |
| 11 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `OLE_E_NOCONNECTION`, `MK_E_NOOBJECT`, `E_OUTOFMEMORY`, `OLE_E_CLASSDIFF`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLinkFromDataEx(nullptr, nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLinkToFile`

**Kind:** `Function` | **Ordinal:** `1230` | **RVA:** `0x7B690` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelinktofile)

Creates an object that is linked to a file. In `ole32.dll`, it accepts 7 parameter(s) (`fileName`, `riid`, `renderopt`, `formatEtc` (+3 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~29 decompiled lines, zero internal branches).
- **Direct Callees:** `ole32!OleCreateLinkToFileEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `mfc140!COleClientItem::CreateLinkFromFile`, `mfc140d!COleClientItem::CreateLinkFromFile`, `mfc140u!COleClientItem::CreateLinkFromFile`, `mfc140ud!COleClientItem::CreateLinkFromFile`, `mfc42!COleClientItem::CreateLinkFromFile`, `mfc42u!COleClientItem::CreateLinkFromFile`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLinkToFile(const wchar_t* fileName, const GUID* riid, std::uint32_t renderopt, void* formatEtc, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a string naming the source file to be linked to. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface the caller later uses to communicate with the new object (usually IID_IOleObject, defined in the OLE headers as the interface identifier for IOleObject ). |
| 2 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. Additional considerations are described in the following Remarks section. |
| 3 | `formatEtc` | `void*` | `in` | `8/4B` | Pointer to a value from the enumeration OLERENDER that indicates the locally cached drawing or data-retrieval capabilities the newly created object is to have. The OLERENDER value chosen affects the possible values for the pFormatEtc parameter. |
| 4 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to an instance of IOleClientSite , the primary interface through which the object will request services from its container. This parameter can be NULL . |
| 5 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object. This parameter cannot be NULL . |
| 6 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `STG_E_FILENOTFOUND`, `OLE_E_CANT_BINDTOSOURCE`, `E_NOINTERFACE`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLinkToFile(L"", nullptr, 0U, nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateLinkToFileEx`

**Kind:** `Function` | **Ordinal:** `1231` | **RVA:** `0x7B720` | **CC:** `stdcall` | **x86 stack:** `48B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatelinktofileex)

Extends OleCreateLinkToFile functionality by supporting more efficient instantiation of objects in containers requiring caching of multiple formats of presentations or data, instead of the single format supported by OleCreateLinkToFile .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!wValidateCreateParams`, `ole32!wGetMonikerAndClassFromFile`, `ole32!wCreateFromFileEx`, `ole32!wValidateFormatEtcEx`, `ole32!wCreateLinkEx`, `combase!CoTaskMemFree`, `ole32!wStuffIconOfFileEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `ole32!wCreatePackageEx`, `ole32!OleCreateLinkToFile`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateLinkToFileEx(const wchar_t* fileName, const GUID* riid, std::uint32_t dwFlags, std::uint32_t renderopt, std::uint32_t cFormats, std::uint32_t* rgAdvf, void* rgFormatEtc, void* adviseSink, std::uint32_t* rgdwConnection, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to the name of the file to create a link to. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface of the object to return. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be 0 or OLECREATE_LEAVERUNNING (0x00000001). |
| 3 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value taken from the OLERENDER enumeration. |
| 4 | `cFormats` | `std::uint32_t` | `in` | `4/4B` | When renderopt is OLERENDER_FORMAT, indicates the number of FORMATETC structures in the rgFormatEtc array, which must be at least one. In all other cases, this parameter must be zero. |
| 5 | `rgAdvf` | `std::uint32_t*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of DWORD elements, each of which is a combination of values from the ADVF enumeration. |
| 6 | `rgFormatEtc` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, points to an array of FORMATETC structures. When pAdviseSink is NULL , each element of this array is passed as the pFormatEtc parameter to a call to the object's IOleCache::Cache . |
| 7 | `adviseSink` | `void*` | `in` | `8/4B` | When renderopt is OLERENDER_FORMAT, may be either a valid IAdviseSink pointer, indicating custom caching or processing of data advises, or NULL , indicating default caching of data formats. |
| 8 | `rgdwConnection` | `std::uint32_t*` | `out` | `8/4B` | Location to return the array of dwConnection values returned when the IAdviseSink interface is registered for each advisory connection using IDataObject::DAdvise , or NULL if the returned advisory connections are not needed. |
| 9 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the primary interface through which the object will request services from its container. This parameter may be NULL , in which case it is the caller's responsibility to establish the client site as soon as possible using IOleObject::SetClientSite . |
| 10 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the storage to use for the object and any default data or presentation caching established for it. |
| 11 | `ppvObj` | `void**` | `out` | `8/4B` | Address of output pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t rgAdvfVal{};
std::uint32_t rgdwConnectionVal{};
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateLinkToFileEx(L"", nullptr, 0U, 0U, 0U, &rgAdvfVal, nullptr, nullptr, &rgdwConnectionVal, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateMenuDescriptor`

**Kind:** `Function` | **Ordinal:** `1232` | **RVA:** `0x95360` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatemenudescriptor)

Creates and returns an OLE menu descriptor (that is, an OLE-provided data structure that describes the menus) for OLE to use when dispatching menu messages and commands.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GlobalAlloc`, `kernelbase!GlobalLock`, `kernelbase!GlobalFree`, `user32!GetSubMenu`, `user32!GetMenuItemID`, `kernelbase!GlobalUnlock`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (18 across corpus):** `mfc140!COleControl::BuildSharedMenu`, `mfc140!COleDocIPFrameWnd::BuildSharedMenu`, `mfc140!COleIPFrameWnd::BuildSharedMenu`, `mfc140d!_AFXCTL_UIACTIVE_INFO::_AFXCTL_UIACTIVE_INFO`, `mfc140d!COleDocIPFrameWnd::BuildSharedMenu`, `mfc140d!COleIPFrameWnd::BuildSharedMenu`
- **Signature:** `void* CBNT_WINAPI OleCreateMenuDescriptor(HMENU hmenuCombined, void* menuWidths)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hmenuCombined` | `HMENU` | `in` | `8/4B` | Handle to the combined menu created by the object. |
| 1 | `menuWidths` | `void*` | `in` | `8/4B` | Pointer to an array of six LONG values giving the number of menus in each group. |

- **Returns:** Returns the handle to the descriptor, or NULL if insufficient memory is available.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleCreateMenuDescriptor(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!OleCreatePictureIndirectExt`

**Kind:** `Function` | **Ordinal:** `1233` | **RVA:** `0x2A9A0` | **CC:** `stdcall` | **x86 stack:** `16B`

Creates picture indirect ext within the OLE compound/automation; delegates to `ntdll!RtlAllocateHeap`, `ole32!CPicture::CPicture`, `ole32!CGdiCustodian::Create`, `ole32!CGdiCustodian::AddObj`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ole32!CPicture::CPicture`, `ole32!CGdiCustodian::Create`, `ole32!CGdiCustodian::AddObj`, `ole32!CPicture::PictSetSize`, `ole32!_FHbmpsOfHicon`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `ole32!OleLoadPictureFileExt`, `oleaut32!OleCreatePictureIndirect`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreatePictureIndirectExt(std::uintptr_t contextValue, void* context, std::int32_t value, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreatePictureIndirectExt(0ULL, nullptr, 0, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreatePropertyFrameIndirectExt`

**Kind:** `Function` | **Ordinal:** `1234` | **RVA:** `0xC17D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Creates property frame indirect ext within the OLE compound/automation; delegates to `ole32!COlePropertySheet::COlePropertySheet`, `ole32!COlePropertySheet::DoModal`, `ole32!COlePropertySheet::~COlePropertySheet`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!COlePropertySheet::COlePropertySheet`, `ole32!COlePropertySheet::DoModal`, `ole32!COlePropertySheet::~COlePropertySheet`
- **Callers (1 across corpus):** `oleaut32!OleCreatePropertyFrameIndirect`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreatePropertyFrameIndirectExt(void* pParams)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pParams` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing params storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_POINTER`, `E_INVALIDARG`, `E_FAIL`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleCreatePropertyFrameIndirectExt(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleCreateStaticFromData`

**Kind:** `Function` | **Ordinal:** `1235` | **RVA:** `0x7B9E0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olecreatestaticfromdata)

Creates a static object, that contains only a representation, with no native data, from a data transfer object. Note The OLESTREAM to IStorage conversion functions also convert static objects.

- **Internal Behavior / Modes:** Dispatches `switch (LOWORD(foretc[1]))` across 4 case(s) (incl. `2`, `8`, `3`, `0xE`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!wValidateFormatEtc`, `ole32!UtQueryPictFormat`, `ole32!wCreateObject`, `ole32!WriteFmtUserTypeStg`, `combase!CoTaskMemFree`, `ole32!ReleaseStgMedium`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (7 across corpus):** `mfc140!COleClientItem::CreateStaticFromData`, `mfc140d!COleClientItem::CreateStaticFromData`, `mfc140u!COleClientItem::CreateStaticFromData`, `mfc140ud!COleClientItem::CreateStaticFromData`, `mfc42!COleClientItem::CreateStaticFromData`, `mfc42u!COleClientItem::CreateStaticFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleCreateStaticFromData(void* pSrcDataObj, const GUID* iid, std::uint32_t renderopt, void* pFormatEtc, void* pClientSite, void* pStg, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data transfer object that holds the data from which the object will be created. |
| 1 | `iid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface with which the caller is to communicate with the new object (usually IID_IOleObject, defined in the OLE headers as the interface identifier for IOleObject ). |
| 2 | `renderopt` | `std::uint32_t` | `in` | `4/4B` | Value from the enumeration OLERENDER indicating the locally cached drawing or data-retrieval capabilities that the container wants in the newly created component. It is an error to pass the render options OLERENDER_NONE or OLERENDER_ASIS to this function. |
| 3 | `pFormatEtc` | `void*` | `in` | `8/4B` | Depending on which of the OLERENDER flags is used as the value of renderopt , may be a pointer to one of the FORMATETC enumeration values. Refer to the OLERENDER enumeration for restrictions. |
| 4 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to an instance of IOleClientSite , the primary interface through which the object will request services from its container. This parameter can be NULL . |
| 5 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface for storage for the object. This parameter cannot be NULL . |
| 6 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly created object. |

- **Returns:** This function returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `OLE_E_CANT_BINDTOSOURCE`, `E_OUTOFMEMORY`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_FILE_NOT_FOUND`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleCreateStaticFromData(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleDestroyMenuDescriptor`

**Kind:** `Function` | **Ordinal:** `1236` | **RVA:** `0x954E0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oledestroymenudescriptor)

Called by the container to free the shared menu descriptor allocated by the OleCreateMenuDescriptor function.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `ole32!wGetOleMenuPtr`, `kernelbase!GlobalUnlock`, `kernelbase!GlobalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (16 across corpus):** `mfc140!_AFXCTL_UIACTIVE_INFO::~_AFXCTL_UIACTIVE_INFO`, `mfc140!COleDocIPFrameWnd::DestroySharedMenu`, `mfc140d!_AFXCTL_UIACTIVE_INFO::~_AFXCTL_UIACTIVE_INFO`, `mfc140d!COleDocIPFrameWnd::DestroySharedMenu`, `mfc140d!COleIPFrameWnd::DestroySharedMenu`, `mfc140u!_AFXCTL_UIACTIVE_INFO::~_AFXCTL_UIACTIVE_INFO`
- **Signature:** `std::int32_t CBNT_WINAPI OleDestroyMenuDescriptor(void* holemenu)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `holemenu` | `void*` | `in` | `8/4B` | Handle to the shared menu descriptor that was returned by the OleCreateMenuDescriptor function. |

- **Returns:** This function does not return a value.
- **Possible Error / Status Codes:** `S_OK`, `E_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleDestroyMenuDescriptor(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleDoAutoConvert`

**Kind:** `Function` | **Ordinal:** `1237` | **RVA:** `0x7BD40` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oledoautoconvert)

Automatically converts an object to a new class if automatic conversion for that object class is set in the registry.

- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~50 decompiled lines.
- **Direct Callees:** `coml2!ReadClassStg`, `ole32!OleGetAutoConvertInternal`, `ole32!ReadFmtUserTypeStg`, `ole32!OleRegGetUserType`, `coml2!WriteClassStg`, `ole32!WriteFmtUserTypeStg`, `ole32!SetBitOleStg`, `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `ole32!OleLoadWithoutBinding`
- **Signature:** `std::int32_t CBNT_WINAPI OleDoAutoConvert(void* pStg, GUID* pClsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | A pointer to the IStorage interface on the storage object to be converted. |
| 1 | `pClsidNew` | `GUID*` | `out` | `8/4B` | A pointer to the new CLSID for the object being converted. If there was no automatic conversion, this may be the same as the original class. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `REGDB_E_KEYMISSING`, `E_FAIL`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `OLE_E_REGDB_KEY`, `REGDB_E_INVALIDVALUE`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleDoAutoConvert(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleDraw`

**Kind:** `Function` | **Ordinal:** `1238` | **RVA:** `0x32610` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole/nf-ole-oledraw)

Enables drawing objects more easily. You can use it instead of calling IViewObject::Draw directly.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~33 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (8 across corpus):** `ieframe!COleControlHost::_Draw`, `ieframe!CDocObjectHost::_OnPaint`, `mfc140!CHtmlView::OnDrawIconicThumbnailOrLivePreview`, `mfc140d!CHtmlView::OnDrawIconicThumbnailOrLivePreview`, `mfc140u!CHtmlView::OnDrawIconicThumbnailOrLivePreview`, `mfc140ud!CHtmlView::OnDrawIconicThumbnailOrLivePreview`
- **Signature:** `std::int32_t CBNT_WINAPI OleDraw(void* context, std::uint32_t aspect, void* hdcDraw, const void* bounds)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `aspect` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying aspect. |
| 2 | `hdcDraw` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing hdc draw storage. |
| 3 | `bounds` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying bounds input data. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `OLE_E_BLANK`, `E_ABORT`, `OLE_E_INVALIDRECT`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `DV_E_NOIVIEWOBJECT`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleDraw(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleDuplicateData`

**Kind:** `Function` | **Ordinal:** `1239` | **RVA:** `0x53C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleduplicatedata)

Duplicates the data found in the specified handle and returns a handle to the duplicated data. The source data is in a clipboard format. Use this function to help implement some of the data transfer interfaces such as IDataObject .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!UtDupGlobal`, `gdi32!CopyEnhMetaFileW`, `ole32!UtDupPalette`, `ole32!VerifyStructFromHGlobal`, `kernelbase!GlobalLock`, `kernelbase!GlobalUnlock`, `kernelbase!GlobalFree`, `gdi32!CopyMetaFileW`, `ole32!BmDuplicate`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (13 across corpus):** `chartv!sub_180010D4C`, `mfc140!_AfxCopyStgMedium`, `mfc140d!_AfxCopyStgMedium`, `mfc140u!_AfxCopyStgMedium`, `mfc140ud!_AfxCopyStgMedium`, `mfc42!_AfxCopyStgMedium`
- **Signature:** `HANDLE CBNT_WINAPI OleDuplicateData(HANDLE hSrc, std::uint16_t cfFormat, std::uint32_t uiFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSrc` | `HANDLE` | `in` | `8/4B` | Handle of the source data. |
| 1 | `cfFormat` | `std::uint16_t` | `in` | `2/2B` | Clipboard format of the source data. |
| 2 | `uiFlags` | `std::uint32_t` | `in` | `4/4B` | Flags to be used to allocate global memory for the copied data. These flags are passed to GlobalAlloc. If the value of uiFlags is NULL , GMEM_MOVEABLE is used as a default flag. |

- **Returns:** On success the HANDLE to the source data is returned; on failure a NULL value is returned.
- **Possible Error / Status Codes:** `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleDuplicateData(nullptr, 0U, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!OleFlushClipboard`

**Kind:** `Function` | **Ordinal:** `1240` | **RVA:** `0x269A0` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleflushclipboard)

Carries out the clipboard shutdown sequence. It also releases the IDataObject pointer that was placed on the clipboard by the OleSetClipboard function.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `ole32!IsOleInitialized`, `kernelbase!InitOnceExecuteOnce`, `ole32!OleFlushClipboardInternal`, `ole32!McGenEventWrite_EventWriteTransfer`, `combase!CoVrfShouldCallOleInit`, `ole32!ClipboardInitializeBroker`, `ole32!ExecuteClipboardBrokerFunctionAndTryToRecoverIfFailureLi`, `ole32!OleInternalOriginateError`, `ole32!OleClipboardTracing::OleFlushClipboardEtw`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (21 across corpus):** `avifil32!AVIClearClipboard`, `dskquoui!DetailsView::OnDestroy`, `dskquoui!`DetailsView::ThreadProc'::`1'::catch$0`, `edgehtml!FormClearClipboard`, `edgehtml!FormSetClipboard`, `edgehtml!ControlToEdgeIFlashShimHandlerOleSetClipboardApcCall`
- **Signature:** `std::int32_t CBNT_WINAPI OleFlushClipboard()`

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `CLIPBRD_E_CANT_OPEN`, `CLIPBRD_E_CANT_CLOSE`, `E_FAIL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleFlushClipboard();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleGetAutoConvert`

**Kind:** `Function` | **Ordinal:** `1241` | **RVA:** `0x99BD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olegetautoconvert)

Determines whether the registry is set for objects of a specified CLSID to be automatically converted to another CLSID, and if so, retrieves the new CLSID.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `combase!CoCreateInstance`, `ole32!GetClassInfoWithInprocOrLocalServer`, `ole32!wil::details::in1diag3::Return_Hr`, `ole32!wil::com_ptr_t<...>::~com_ptr_t<...>`, `combase!InternalRegOpenClassKey`, `ole32!OleRegGetString`, `combase!CLSIDFromString`, `kernelbase!RegCloseKey`, `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI OleGetAutoConvert(const GUID* clsidOld, GUID* pClsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const GUID*` | `in` | `8/4B` | The CLSID for the object. |
| 1 | `pClsidNew` | `GUID*` | `out` | `8/4B` | A pointer to a variable to receive the new CLSID, if any. If auto-conversion for clsidOld is not set in the registry, clsidOld is returned. The pClsidNew parameter is never NULL . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `REGDB_E_KEYMISSING`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `E_POINTER`, `E_ACCESSDENIED`, `ERROR_ACCESS_DENIED`, `STATUS_SINGLE_STEP`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleGetAutoConvert(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleGetClipboard`

**Kind:** `Function` | **Ordinal:** `1242` | **RVA:** `0xE2A0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olegetclipboard)

Retrieves a data object that you can use to access the contents of the clipboard.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `ole32!IsOleInitialized`, `ole32!OleClipboardAggregateTelemetry::OleGetClipboardAggregate`, `ole32!OleClipboardTracing::OleGetClipboardEtw`, `combase!CoVrfShouldCallOleInit`, `kernelbase!InitOnceExecuteOnce`, `ole32!GetClipDataObjectFromTLS`, `ole32!CallerCanAccessClipboardData`, `ole32!SetClipDataObjectInTLS`, `ole32!ClipboardInitializeBroker`, `ole32!ExecuteClipboardBrokerFunctionAndTryToRecoverIfFailureLi`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (37 across corpus):** `avifil32!AVIGetFromClipboard`, `edgehtml!ControlToEdgeIFlashShimHandlerOleGetClipboardApcCall`, `edgehtml!CPasteCommand::PasteFromClipboard`, `edgehtml!CDoc::QueryStatusHelper`, `edgehtml!CDOMClipboardEvent::Var_get_clipboardData`, `explorerframe!CShellBrowser::_SafeFlushClipboard`
- **Signature:** `std::int32_t CBNT_WINAPI OleGetClipboard(void* ppDataObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppDataObj` | `void*` | `out` | `8/4B` | Address of IDataObject pointer variable that receives the interface pointer to the clipboard data object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `CLIPBRD_E_CANT_OPEN`, `CLIPBRD_E_CANT_CLOSE`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_FAIL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleGetClipboard(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleGetClipboardWithEnterpriseInfo`

**Kind:** `Function` | **Ordinal:** `1243` | **RVA:** `0x86A90` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olegetclipboardwithenterpriseinfo)

Enables Windows Information Protection enlightened applications to retrieve an IDataObject from the OLE Clipboard accompanied by Windows Information Protection information about the data and the source application.This information allows the enlightened application to take over responsibility for applying Windows Information Protection...

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `edputil!EdpGetIsManaged`, `ole32!OleGetClipboard`, `ole32!wil::details::in1diag3::Return_Hr`, `edputil!EdpGetContextForWindow`, `ole32!EdpInlSetCurrentThreadPolicyEvaluation`, `ole32!Microsoft::WRL::ComPtr<IUnknown>::InternalRelease`, `ole32!GetDataObjectEnterpriseId`, `ole32!wil::last_error_context::last_error_context`, `ole32!wil::details::FreeProcessHeap`, `ole32!wil::last_error_context::~last_error_context`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI OleGetClipboardWithEnterpriseInfo(void** dataObject, wchar_t** dataEnterpriseId, wchar_t** sourceDescription, wchar_t** targetDescription, wchar_t** dataDescription)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dataObject` | `void**` | `out` | `8/4B` | Address of IDataObject pointer variable that receives the interface pointer to the clipboard data object. |
| 1 | `dataEnterpriseId` | `void*` | `out` | `8/4B` | The enterprise id of the application that set the clipboard data. If the data is personal, this will be an empty string. |
| 2 | `sourceDescription` | `void*` | `out` | `8/4B` | The description of the application that set the clipboard. |
| 3 | `targetDescription` | `void*` | `out` | `8/4B` | The description of the caller's application to be used in auditing. |
| 4 | `dataDescription` | `void*` | `out` | `8/4B` | The description of the data object to be used in auditing. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `CLIPBRD_E_CANT_OPEN`, `CLIPBRD_E_CANT_CLOSE`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_FAIL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
void* dataObjectOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleGetClipboardWithEnterpriseInfo(void** dataObject, wchar_t** dataEnterpriseId, wchar_t** sourceDescription, wchar_t** targetDescription, wchar_t** dataDescription);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleGetIconOfClass`

**Kind:** `Function` | **Ordinal:** `1244` | **RVA:** `0x9B120` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olegeticonofclass)

Returns a handle to a metafile containing an icon and a string label for the specified CLSID.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!OleStdGetAuxUserType`, `ole32!OleStdGetUserTypeOfClass`, `ole32!QueryClassesRootValueW`, `ole32!StringCchCopyW`, `ole32!HIconAndSourceFromClass`, `kernelbase!GetModuleFileNameW`, `user32!LoadIconW`, `ole32!OleMetafilePictFromIconAndLabel`, `user32!DestroyCursor`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`, `NtQueryVirtualMemory`, `NtContinue`, `NtContinueEx`
- **Callers (17 across corpus):** `edgehtml!CServer::Draw`, `edgehtml!CServer::GetExtent`, `mfc140!COleClientItem::GetIconicMetafile`, `mfc140d!COleClientItem::GetIconicMetafile`, `mfc140u!COleClientItem::GetIconicMetafile`, `mfc140ud!COleClientItem::GetIconicMetafile`
- **Signature:** `HGLOBAL CBNT_WINAPI OleGetIconOfClass(const GUID* rclsid, wchar_t* label, std::int32_t fUseTypeAsLabel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID for which the icon and string are to be requested. |
| 1 | `label` | `wchar_t*` | `in, opt` | `8/4B` | A pointer to the label for the icon. |
| 2 | `fUseTypeAsLabel` | `std::int32_t` | `in` | `4/4B` | Indicates whether to use the user type string in the CLSID as the icon label. |

- **Returns:** If the function succeeds, the return value is a handle to a metafile that contains and icon and label for the specified CLSID. Otherwise, the function returns NULL .
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SUCCESS`, `ERROR_MOD_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `STATUS_DLL_NOT_FOUND`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
wchar_t labelBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeOleGetIconOfClass(nullptr, labelBuf, 0);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!OleGetIconOfFile`

**Kind:** `Function` | **Ordinal:** `1245` | **RVA:** `0x9B290` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olegeticonoffile)

Returns a handle to a metafile containing an icon and string label for the specified file name.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `shell32!SHGetFileInfoWStub`, `user32!DestroyCursor`, `ole32!GetClassFileEx`, `ole32!HIconAndSourceFromClass`, `ole32!StringCchCopyW`, `ole32!FIconFileFromClass`, `ole32!safe_lstrlenW`, `shell32!ExtractAssociatedIconW`, `kernelbase!GetModuleFileNameW`
- **Syscall Reach:** `NtUserDestroyCursor`, `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtRaiseException`, `NtQueryVirtualMemory`, `NtContinue`
- **Callers (2 across corpus):** `ole32!wStuffIconOfFileEx`, `oledlg!UpdateClassIcon_0`
- **Signature:** `HGLOBAL CBNT_WINAPI OleGetIconOfFile(wchar_t* path, std::int32_t fUseFileAsLabel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `path` | `wchar_t*` | `in` | `8/4B` | A pointer to a file for which the icon and string are to be requested. |
| 1 | `fUseFileAsLabel` | `std::int32_t` | `in` | `4/4B` | Indicates whether to use the file name as the icon label. |

- **Returns:** If the function succeeds, the return value is a handle to a metafile that contains and icon and label for the specified file. If there is no CLSID in the registration database for the file, then the function returns the string "Document". If lpszPath is NULL , the function returns NULL .
- **Possible Error / Status Codes:** `E_FAIL`, `S_OK`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_SUCCESS`, `ERROR_MOD_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `STATUS_DLL_NOT_FOUND`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_WAIT_1`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
wchar_t pathBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeOleGetIconOfFile(pathBuf, 0);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!OleGetPackageClipboardOwner`

**Kind:** `Function` | **Ordinal:** `802` | **RVA:** `0x89710` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves package clipboard owner within the OLE compound/automation; delegates to `user32!GetClipboardOwnerStub`, `ole32!GetPackagedPLMClipboardOwnerInternal`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `user32!GetClipboardOwnerStub`, `ole32!GetPackagedPLMClipboardOwnerInternal`
- **Signature:** `std::int32_t CBNT_WINAPI OleGetPackageClipboardOwner(wchar_t** ppszPackageFullName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppszPackageFullName` | `wchar_t**` | `out` | `8/4B` | Address of a pointer variable (`wchar_t**`) that receives the returned ppsz package full name. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t* ppszPackageFullNameOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleGetPackageClipboardOwner(&ppszPackageFullNameOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleIconToCursorExt`

**Kind:** `Function` | **Ordinal:** `1246` | **RVA:** `0xBF500` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes OLE compound/automation `icon to cursor ext` operation in `ole32.dll`; delegates to `kernelbase!GetVersion`, `user32!GetSystemMetrics`, `user32!CopyImage`, `kernelbase!LockResource`; reaches syscall(s) `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetVersion`, `user32!GetSystemMetrics`, `user32!CopyImage`, `kernelbase!LockResource`, `user32!GetDC`, `gdi32!CreateCompatibleBitmapStub`, `ole32!SafeInt<long,SafeIntInternal::SafeIntExceptionHandler<..`, `gdi32!SetBitmapBitsStub`, `kernelbase!GlobalAlloc`, `kernelbase!GlobalLock`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (1 across corpus):** `oleaut32!OleIconToCursor`
- **Signature:** `HICON CBNT_WINAPI OleIconToCursorExt(HINSTANCE hInst, HICON hIcon)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hInst` | `HINSTANCE` | `in` | `8/4B` | Handle (`HINSTANCE`) identifying the target inst. |
| 1 | `hIcon` | `HICON` | `in` | `8/4B` | Handle (`HICON`) identifying the target icon. |

- **Returns:** Returns `HICON`.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleIconToCursorExt(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!OleInitialize`

**Kind:** `Function` | **Ordinal:** `1247` | **RVA:** `0x38470` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleinitialize)

Initializes the COM library on the current apartment, identifies the concurrency model as single-thread apartment (STA), and enables additional functionality described in the Remarks section below.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `combase!CoInitializeEx`, `ole32!COleStaticMutexSem::Request`, `ole32!COleStaticMutexSem::Release`, `combase!CoVrfNotifyOleInit`, `ole32!CheckInitDde`, `kernelbase!InitOnceExecuteOnce`, `ole32!RegisterOLEAtoms`, `user32!RegisterWindowMessageW`, `ole32!CheckUninitDde`, `combase!CoUninitialize`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI OleInitialize(void* pvReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `OLE_E_WRONGCOMPOBJ`, `RPC_E_CHANGED_MODE`, `CO_E_OLE1DDE_DISABLED`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleInitialize(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleInitializeWOW`

**Kind:** `Function` | **Ordinal:** `1248` | **RVA:** `0x7D110` | **CC:** `stdcall` | **x86 stack:** `8B`

Initializes wow within the OLE compound/automation; delegates to `ole32!UploadSQMData<enum Ole32SQMFlags>`, `ole32!OleInitializeEx`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!UploadSQMData<enum Ole32SQMFlags>`, `ole32!OleInitializeEx`
- **Signature:** `std::int32_t CBNT_WINAPI OleInitializeWOW(void* mallocInterface, void* wowThunk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mallocInterface` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing malloc interface storage. |
| 1 | `wowThunk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wow thunk storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleInitializeWOW(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleIsCurrentClipboard`

**Kind:** `Function` | **Ordinal:** `1249` | **RVA:** `0x3C6A0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleiscurrentclipboard)

Determines whether the data object pointer previously placed on the clipboard by the OleSetClipboard function is still on the clipboard.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!OleIsCurrentClipboardInternal`
- **Callers (19 across corpus):** `dskquoui!DetailsView::OnDestroy`, `dskquoui!`DetailsView::ThreadProc'::`1'::catch$0`, `edgehtml!FormClearClipboard`, `mfc140!COleDataSource::GetClipboardOwner`, `mfc140d!COleDataSource::GetClipboardOwner`, `mfc140d!COleDataSource::SetClipboard`
- **Signature:** `std::int32_t CBNT_WINAPI OleIsCurrentClipboard(void* pDataObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data object containing clipboard data of interest, which the caller previously placed on the clipboard. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleIsCurrentClipboard(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleIsRunning`

**Kind:** `Function` | **Ordinal:** `1250` | **RVA:** `0x3D410` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleisrunning)

Determines whether a compound document object is currently in the running state.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (20 across corpus):** `mfc140!COleLinkingDoc::XOleItemContainer::GetObjectA`, `mfc140!COleLinkingDoc::XOleItemContainer::IsRunning`, `mfc140!COleClientItem::Run`, `mfc140d!COleLinkingDoc::XOleItemContainer::GetObjectA`, `mfc140d!COleClientItem::IsRunning`, `mfc140d!COleLinkingDoc::XOleItemContainer::IsRunning`
- **Signature:** `std::int32_t CBNT_WINAPI OleIsRunning(void* pObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pObject` | `void*` | `in` | `8/4B` | Pointer to the IOleObject interface on the object of interest. |

- **Returns:** The return value is TRUE if the object is running; otherwise, it is FALSE .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleIsRunning(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLoad`

**Kind:** `Function` | **Ordinal:** `1251` | **RVA:** `0x7BEA0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleload)

Loads into memory an object nested within a specified storage object.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalTlsAllocData`, `ole32!COleTls::IsNULL`, `ole32!OleLoadWithoutBinding`, `ole32!wBindIfRunning`
- **Callers (14 across corpus):** `mfc140!AfxInternalOleLoadFromStorage`, `mfc140d!AfxInternalOleLoadFromStorage`, `mfc140u!AfxInternalOleLoadFromStorage`, `mfc140ud!AfxInternalOleLoadFromStorage`, `mfc42!COleClientItem::ConvertTo`, `mfc42!COleClientItem::CreateCloneFrom`
- **Signature:** `std::int32_t CBNT_WINAPI OleLoad(void* pStg, const GUID* riid, void* pClientSite, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object from which to load the specified object. |
| 1 | `riid` | `const GUID*` | `in` | `8/4B` | Reference to the identifier of the interface that the caller wants to use to communicate with the object after it is loaded. |
| 2 | `pClientSite` | `void*` | `in` | `8/4B` | Pointer to the IOleClientSite interface on the client site object being loaded. |
| 3 | `ppvObj` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppvObj contains the requested interface pointer on the newly loaded object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following. Additionally, this function can return any of the error values returned by the IPersistStorage::Load method.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_OUTOFMEMORY`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleLoad(nullptr, nullptr, nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLoadFromStream`

**Kind:** `Function` | **Ordinal:** `1252` | **RVA:** `0x3E4C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole/nf-ole-oleloadfromstream)

Loads an object from the stream. In `ole32.dll`, it accepts 3 parameter(s) (`iStream`, `gUID`, `outPointer`); delegates to `combase!InternalTlsAllocData`, `ole32!IsValidPtrOut`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalTlsAllocData`, `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `coml2!ReadClassStm`, `combase!CoCreateInstance`
- **Callers (41 across corpus):** `atl!ATL::CComVariant::ReadFromStream`, `cic!ATL::CComVariant::ReadFromStream`, `clbcatq!VariantReadFromStream`, `comsnap!sub_180011834`, `comsvcs!CMarshalInterceptor::LoadAndCompose`, `comsvcs!CPlayer::ProcessContainerHeader`
- **Signature:** `std::int32_t CBNT_WINAPI OleLoadFromStream(void* iStream, const void* gUID, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iStream` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stream storage. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** This function returns S_OK on success. Other possible values include the following. This function can also return any of the error values returned by the ReadClassStm and CoCreateInstance functions, and the IPersistStream::Load method.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_NOINTERFACE`, `CO_E_NOT_SUPPORTED`, `E_INVALIDARG`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_POINTER`, `E_ACCESSDENIED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleLoadFromStream(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLoadPictureExt`

**Kind:** `Function` | **Ordinal:** `1253` | **RVA:** `0x2A880` | **CC:** `stdcall` | **x86 stack:** `32B`

Loads picture ext within the OLE compound/automation; delegates to `ntdll!RtlAllocateHeap`, `ole32!CPicture::CPicture`, `ole32!_PictLoadPicture`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ole32!CPicture::CPicture`, `ole32!_PictLoadPicture`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `ole32!OleLoadPictureFileExt`, `oleaut32!OleLoadPictureEx`
- **Signature:** `std::int32_t CBNT_WINAPI OleLoadPictureExt(void* pstm, std::uint32_t lSize, std::int32_t fRunmode, void* context, std::uint32_t xSizeDesired, std::uint32_t ySizeDesired, char dwFlags, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pstm storage. |
| 1 | `lSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of size. |
| 2 | `fRunmode` | `std::int32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::int32_t`) controlling runmode behavior. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `xSizeDesired` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of x size desired. |
| 5 | `ySizeDesired` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of y size desired. |
| 6 | `dwFlags` | `char` | `in` | `1/1B` | Bitmask or mode selector (`char`) controlling flags behavior. |
| 7 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_POINTER`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleLoadPictureExt(nullptr, 0U, 0, nullptr, 0U, 0U, char{}, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLoadPictureFileExt`

**Kind:** `Function` | **Ordinal:** `1254` | **RVA:** `0xC1F20` | **CC:** `stdcall` | **x86 stack:** `32B`

Loads picture file ext within the OLE compound/automation; delegates to `oleaut32!VariantInit`, `oleaut32!VariantChangeType`, `ole32!CreateFileStream`, `ole32!OleLoadPictureExt`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~44 decompiled lines.
- **Direct Callees:** `oleaut32!VariantInit`, `oleaut32!VariantChangeType`, `ole32!CreateFileStream`, `ole32!OleLoadPictureExt`, `ole32!OleCreatePictureIndirectExt`, `oleaut32!VariantClear`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `oleaut32!OleLoadPictureFileEx`
- **Signature:** `std::int32_t CBNT_WINAPI OleLoadPictureFileExt(VariantValue fileName, std::uint32_t desiredWidth, std::uint32_t desiredHeight, std::uint32_t flags, void** outPicture)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `VariantValue` | `in` | `24/16B` | By-value COM `VARIANT` container (`VariantValue`: 24 bytes on x64, 16 bytes on Win32) holding file name. |
| 1 | `desiredWidth` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying desired width. |
| 2 | `desiredHeight` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying desired height. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outPicture` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out picture. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `DISP_E_PARAMNOTFOUND`, `S_OK`, `E_POINTER`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* outPictureOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleLoadPictureFileExt(CbNt::Layers::VariantValue{}, 0U, 0U, 0U, &outPictureOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLoadPicturePathExt`

**Kind:** `Function` | **Ordinal:** `1255` | **RVA:** `0xBF9B0` | **CC:** `stdcall` | **x86 stack:** `24B`

Loads picture path ext within the OLE compound/automation; delegates to `ole32!_PictLoadURL`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!_PictLoadURL`
- **Callers (1 across corpus):** `oleaut32!OleLoadPicturePath`
- **Signature:** `std::int32_t CBNT_WINAPI OleLoadPicturePathExt(wchar_t* p_szURLorPath, void* pa_qunkCaller, std::uint32_t p_riid, std::uint32_t flags, void* pr_qqvRet, void** p_dwFlags_0)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `p_szURLorPath` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for p sz ur lor path. |
| 1 | `pa_qunkCaller` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pa qunk caller storage. |
| 2 | `p_riid` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying p riid. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `pr_qqvRet` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pr qqv ret storage. |
| 5 | `p_dwFlags_0` | `void**` | `in` | `8/4B` | Bitmask or mode selector (`void**`) controlling p dw flags 0 behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
wchar_t p_szURLorPathBuf[64]{};
void* p_dwFlags_0Out = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOleLoadPicturePathExt(p_szURLorPathBuf, nullptr, 0U, 0U, nullptr, &p_dwFlags_0Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleLockRunning`

**Kind:** `Function` | **Ordinal:** `1256` | **RVA:** `0x3BF20` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olelockrunning)

Locks an already running object into its running state or unlocks it from its running state.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~25 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (22 across corpus):** `atl!ATL::CAxHostWindow::OnInPlaceActivate`, `atl!ATL::CAxHostWindow::OnInPlaceActivateEx`, `mfc140!COleClientItem::Close`, `mfc140!COleClientItem::OnActivate`, `mfc140d!COleClientItem::Close`, `mfc140d!COleClientItem::OnActivate`
- **Signature:** `std::int32_t CBNT_WINAPI OleLockRunning(void* pUnknown, std::int32_t fLock, std::int32_t fLastUnlockCloses)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnknown` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface on the object, which the function uses to query for a pointer to IRunnableObject . |
| 1 | `fLock` | `std::int32_t` | `in` | `4/4B` | TRUE locks the object into its running state. FALSE unlocks the object from its running state. |
| 2 | `fLastUnlockCloses` | `std::int32_t` | `in` | `4/4B` | TRUE specifies that if the connection being released is the last external lock on the object, the object should close. FALSE specifies that the object should remain open until closed by the user or another process. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleLockRunning(nullptr, 0, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleMetafilePictFromIconAndLabel`

**Kind:** `Function` | **Ordinal:** `1257` | **RVA:** `0x9B5F0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olemetafilepictfromiconandlabel)

Creates a metafile in which the specified icon and label are drawn. In `ole32.dll`, it accepts 4 parameter(s) (`hIcon`, `label`, `sourceFile`, `iIconIndex`); transitions via `NtUserGetDC`, `NtAlertThreadByThreadIdEx`; returns `HGLOBAL`.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `user32!GetDC`, `ole32!safe_lstrlenW`, `ntdll!RtlAllocateHeap`, `kernelbase!AreFileApisANSI`, `kernelbase!WideCharToMultiByte`, `gdi32!CreateMetaFileAStub`, `kernelbase!GlobalAlloc`, `gdi32!CloseMetaFileStub`, `gdi32!DeleteMetaFileStub`, `ole32!StringCchCopyW`
- **Syscall Reach:** `NtUserGetDC`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `ole32!OleGetIconOfClass`, `ole32!OleGetIconOfFile`, `oledlg!UpdateResultIcon`
- **Signature:** `HGLOBAL CBNT_WINAPI OleMetafilePictFromIconAndLabel(HICON hIcon, wchar_t* label, wchar_t* sourceFile, std::uint32_t iIconIndex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hIcon` | `HICON` | `in` | `8/4B` | Handle to the icon that is to be drawn into the metafile. This parameter can be NULL . If hIcon is NULL , this function returns NULL without creating a metafile. |
| 1 | `label` | `wchar_t*` | `in` | `8/4B` | The icon label. This parameter can be NULL . If lpszLabel is NULL , the resulting metafile will not include a label. |
| 2 | `sourceFile` | `wchar_t*` | `in` | `8/4B` | The path and file name of the icon file. This string can be obtained through the user interface or from the registration database. This parameter can be NULL . |
| 3 | `iIconIndex` | `std::uint32_t` | `in` | `4/4B` | The location of the icon within the file named by lpszSourceFile , expressed as an offset in bytes from the beginning of file. |

- **Returns:** A global handle to a METAFILEPICT structure containing the icon and label. The metafile uses the MM_ANISOTROPIC mapping mode. If an error occurs, the returned handle is NULL . In this case, the caller can call GetLastError to obtain further information.
- **Possible Error / Status Codes:** `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
wchar_t labelBuf[64]{};
wchar_t sourceFileBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeOleMetafilePictFromIconAndLabel(nullptr, labelBuf, sourceFileBuf, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!OleNoteObjectVisible`

**Kind:** `Function` | **Ordinal:** `1258` | **RVA:** `0x7C4A0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olenoteobjectvisible)

Increments or decrements an external reference that keeps an object in the running state.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!CoLockObjectExternal`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Signature:** `std::int32_t CBNT_WINAPI OleNoteObjectVisible(void* pUnknown, std::int32_t fVisible)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnknown` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface on the object that is to be locked or unlocked. |
| 1 | `fVisible` | `std::int32_t` | `in` | `4/4B` | Whether the object is visible. If TRUE , OLE increments the reference count to hold the object visible and alive regardless of external or internal IUnknown::AddRef and IUnknown::Release operations, registrations, or revocation. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_UNEXPECTED`, `CO_E_OBJNOTREG`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_STACK`, `STATUS_UNWIND`, `STATUS_INVALID_DISPOSITION`, `STATUS_UNWIND_CONSOLIDATE`, `STATUS_LONGJUMP`, `STATUS_BAD_FUNCTION_TABLE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleNoteObjectVisible(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleQueryCreateFromData`

**Kind:** `Function` | **Ordinal:** `1259` | **RVA:** `0x1C630` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olequerycreatefromdata)

Checks whether a data object has one of the formats that would allow it to become an embedded object through a call to either the OleCreateFromData or OleCreateStaticFromData function.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`, `ole32!wQueryEmbedFormats`
- **Callers (8 across corpus):** `mfc140!COleClientItem::CanCreateFromData`, `mfc140d!COleClientItem::CanCreateFromData`, `mfc140u!COleClientItem::CanCreateFromData`, `mfc140ud!COleClientItem::CanCreateFromData`, `mfc42!COleClientItem::CanCreateFromData`, `mfc42u!COleClientItem::CanCreateFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleQueryCreateFromData(void* pSrcDataObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObject` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data transfer object to be queried. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleQueryCreateFromData(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleQueryLinkFromData`

**Kind:** `Function` | **Ordinal:** `1260` | **RVA:** `0x1C870` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olequerylinkfromdata)

Determines whether an OLE linked object (rather than an OLE embedded object) can be created from a clipboard data object.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`, `ole32!wQueryLinkFormats`
- **Callers (10 across corpus):** `edgehtml!Tree::ElementNode::ParseDragData`, `mfc140!COleClientItem::CanCreateLinkFromData`, `mfc140d!COleClientItem::CanCreateLinkFromData`, `mfc140u!COleClientItem::CanCreateLinkFromData`, `mfc140ud!COleClientItem::CanCreateLinkFromData`, `mfc42!COleClientItem::CanCreateLinkFromData`
- **Signature:** `std::int32_t CBNT_WINAPI OleQueryLinkFromData(void* pSrcDataObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSrcDataObject` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the clipboard data object from which the object is to be created. |

- **Returns:** Returns S_OK if the OleCreateLinkFromData function can be used to create the linked object; otherwise S_FALSE.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleQueryLinkFromData(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleRegEnumFormatEtc`

**Kind:** `Function` | **Ordinal:** `1261` | **RVA:** `0x9D0C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleregenumformatetc)

Creates an enumeration object that can be used to enumerate data formats that an OLE object server has registered in the system registry.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwDirection & 0xFFFFFFFC`.
- **Direct Callees:** `ole32!IsValidPtrOut`, `combase!CoIsOle1Class`, `ole32!CreateEnumFormatEtc10`, `ole32!CreateEnumFormatEtc`
- **Callers (1 across corpus):** `packager!CPackage::EnumFormatEtc`
- **Signature:** `std::int32_t CBNT_WINAPI OleRegEnumFormatEtc(const GUID* clsid, std::uint32_t dwDirection, void* ppenum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | CLSID of the class whose formats are being requested. |
| 1 | `dwDirection` | `std::uint32_t` | `in` | `4/4B` | Indicates whether to enumerate formats that can be passed to IDataObject::GetData or formats that can be passed to IDataObject::SetData . Possible values are taken from the enumeration DATADIR . |
| 2 | `ppenum` | `void*` | `out` | `8/4B` | Address of IEnumFORMATETC pointer variable that receives the interface pointer to the enumeration object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `OLE_E_REGDB_KEY`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleRegEnumFormatEtc(nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleRegEnumVerbs`

**Kind:** `Function` | **Ordinal:** `1262` | **RVA:** `0x9DEC0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleregenumverbs)

Supplies an enumeration of the registered verbs for the specified class. Developers of custom DLL object applications use this function to emulate the behavior of the default object handler.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ucrtbase!memset`, `ole32!IsValidPtrOut`, `ole32!GetClassInfoWithInprocOrLocalServer`, `ole32!wil::com_ptr_t<...>::reset`, `ole32!GetOleClassInfoVerbIterator`, `combase!CoIsOle1Class`, `combase!ProgIDFromCLSID`, `ole32!StringCchCopyExW`, `combase!CoTaskMemFree`, `ole32!StringCchCopyW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI OleRegEnumVerbs(const GUID* clsid, void* ppenum)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | Class identifier whose verbs are being requested. |
| 1 | `ppenum` | `void*` | `out` | `8/4B` | Address of IEnumOLEVERB * pointer variable that receives the interface pointer to the new enumeration object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `OLE_E_REGDB_KEY`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleRegEnumVerbs(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleRegGetMiscStatus`

**Kind:** `Function` | **Ordinal:** `1263` | **RVA:** `0x3D7F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olereggetmiscstatus)

Returns miscellaneous information about the presentation and behaviors supported by the specified CLSID from the registry. This function is used by developers of custom DLL object applications to emulate the behavior of the OLE default handler.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!FusionpOleRegGetMiscStatus`, `ole32!GetClassInfoWithInprocOrLocalServer`, `combase!InternalRegOpenClassKey`, `kernelbase!RegOpenKeyExW`, `kernelbase!RegCloseKey`, `ole32!wil::details::in1diag3::Return_Hr`, `ole32!OleClassInfoRegGetMiscStatus`, `ole32!wil::com_ptr_t<...>::~com_ptr_t<...>`, `ole32!OleRegGetDword_0`, `ole32!OleRegGetDword`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI OleRegGetMiscStatus(const GUID* clsid, std::uint32_t dwAspect, std::uint32_t* pdwStatus)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID of the class for which status information is to be requested. |
| 1 | `dwAspect` | `std::uint32_t` | `in` | `4/4B` | The presentation aspect of the class for which information is requested. Possible values are taken from the DVASPECT enumeration. |
| 2 | `pdwStatus` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the variable that receives the status information. |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `OLE_E_REGDB_KEY`, `E_INVALIDARG`, `E_UNEXPECTED`, `ERROR_ACCESS_DENIED`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t pdwStatusVal{};
const auto res = CbNt::Layers::Ole32::InvokeOleRegGetMiscStatus(nullptr, 0U, &pdwStatusVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleRegGetUserType`

**Kind:** `Function` | **Ordinal:** `1264` | **RVA:** `0x12F60` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olereggetusertype)

Gets the user type of the specified class from the registry. Developers of custom DLL object applications use this function to emulate the behavior of the OLE default handler.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ole32!GetClassInfoWithInprocOrLocalServer`, `ole32!wil::details::in1diag3::Return_Hr`, `combase!WindowsGetStringRawBuffer`, `ole32!ResolveStringOrResourceReference`, `ole32!wil::details::unique_storage<wil::details::resource_poli`, `ole32!UtDupString`, `combase!InternalRegOpenClassKey`, `ole32!wil::com_ptr_t<...>::~com_ptr_t<...>`, `kernelbase!RegOpenKeyExW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (89 across corpus):** `cic!ATL::IOleObjectImpl<CListPad>::GetUserType`, `cic!ATL::IOleObjectImpl<CMMCCtrl>::GetUserType`, `cic!ATL::IOleObjectImpl<CSysColorCtrl>::GetUserType`, `comsnap!sub_18000F0A0`, `explorerframe!CIEFrameAuto::get_Type`, `ieframe!ATL::IOleObjectImpl<CNscTree>::GetUserType`
- **Signature:** `std::int32_t CBNT_WINAPI OleRegGetUserType(const GUID* clsid, std::uint32_t dwFormOfType, wchar_t** pszUserType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID of the class for which the user type is to be requested. |
| 1 | `dwFormOfType` | `std::uint32_t` | `in` | `4/4B` | The form of the user-presentable string. Possible values are taken from the enumeration USERCLASSTYPE . |
| 2 | `pszUserType` | `void*` | `out` | `8/4B` | A pointer to a string that receives the user type. |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `OLE_E_REGDB_KEY`, `E_INVALIDARG`, `REGDB_E_INVALIDVALUE`, `E_UNEXPECTED`, `ERROR_ACCESS_DENIED`, `ERROR_SUCCESS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleRegGetUserType(const GUID* clsid, std::uint32_t dwFormOfType, wchar_t** pszUserType);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleReleaseEnumVerbCache`

**Kind:** `Function` | **Ordinal:** `1265` | **RVA:** `0x32990` | **CC:** `stdcall` | **x86 stack:** `0B`

Releases enum verb cache within the OLE compound/automation; invoked by `combase!ProcessUninitialize`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (1 across corpus):** `combase!ProcessUninitialize`
- **Signature:** `std::int32_t CBNT_WINAPI OleReleaseEnumVerbCache()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleReleaseEnumVerbCache();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleRun`

**Kind:** `Function` | **Ordinal:** `1266` | **RVA:** `0x2E2B0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olerun)

Puts an OLE compound document object into the running state. In `ole32.dll`, it accepts 1 parameter(s) (`pUnknown`); delegates to `ole32!IsValidInterface`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (52 across corpus):** `admtmpl!CPolicySnapIn::Initialize`, `edgehtml!BinaryControlHolder::CallOleRun`, `fhtask!PerformRehydration`, `iasdatastore!sub_180003D98`, `iasmigplugin!sub_180047930`, `iasrecst!sub_180009060`
- **Signature:** `std::int32_t CBNT_WINAPI OleRun(void* pUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnknown` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface on the object, with which it will query for a pointer to the IRunnableObject interface, and then call its Run method. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `OLE_E_CLASSDIFF`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleRun(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSave`

**Kind:** `Function` | **Ordinal:** `1267` | **RVA:** `0x7C4C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olesave)

Saves an object opened in transacted mode into the specified storage object.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`, `coml2!WriteClassStg`
- **Callers (39 across corpus):** `ieframe!COleControlHost::SaveObject`, `mfc140!COleClientItem::CreateCloneFrom`, `mfc140!COleClientItem::GetEmbeddedItemData`, `mfc140!COleClientItem::ReadItemCompound`, `mfc140!COleClientItem::XOleClientSite::SaveObject`, `mfc140!COleClientItem::WriteItemCompound`
- **Signature:** `std::int32_t CBNT_WINAPI OleSave(void* pPS, void* pStg, std::int32_t fSameAsLoad)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pPS` | `void*` | `in` | `8/4B` | Pointer to the IPersistStorage interface on the object to be saved. |
| 1 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the destination storage object to which the object indicated in pPS is to be saved. |
| 2 | `fSameAsLoad` | `std::int32_t` | `in` | `4/4B` | TRUE indicates that pStg is the same storage object from which the object was loaded or created; FALSE indicates that pStg was loaded or created from a different storage object. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSave(nullptr, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSavePictureFileExt`

**Kind:** `Function` | **Ordinal:** `1268` | **RVA:** `0xC2060` | **CC:** `stdcall` | **x86 stack:** `8B`

Saves picture file ext within the OLE compound/automation; delegates to `ole32!CreateFileStream`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CreateFileStream`
- **Callers (1 across corpus):** `oleaut32!OleSavePictureFile`
- **Signature:** `std::int32_t CBNT_WINAPI OleSavePictureFileExt(void* objectContext, wchar_t* bstrFile)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `bstrFile` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for bstr file. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `DISP_E_NOTACOLLECTION`
```cpp
wchar_t bstrFileBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeOleSavePictureFileExt(nullptr, bstrFileBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSaveToStream`

**Kind:** `Function` | **Ordinal:** `1269` | **RVA:** `0x37390` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole/nf-ole-olesavetostream)

Saves an object with the IPersistStream interface on it to the specified stream.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidInterface`, `coml2!WriteClassStm`
- **Callers (70 across corpus):** `atl!ATL::CComVariant::WriteToStream`, `cic!ATL::CComVariant::WriteToStream`, `clbcatq!VariantWriteToStream`, `comsnap!sub_180012C28`, `comsvcs!Protected_SaveToStream`, `comsvcs!CQCComClassInfo::SerializeCompositeMoniker`
- **Signature:** `std::int32_t CBNT_WINAPI OleSaveToStream(void* iPersistStream, void* iStream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iPersistStream` | `void*` | `in` | `8/4B` | Pointer to the IPersistStream interface on the object to be saved to the stream. The pPStm parameter cannot be NULL . |
| 1 | `iStream` | `void*` | `in` | `8/4B` | Pointer to the IStream interface on the stream in which the object is to be saved. |

- **Returns:** This function returns S_OK on success. Other possible values include the following. This function can also return any of the error values returned by the WriteClassStm function or the IPersistStream::Save method.
- **Possible Error / Status Codes:** `S_OK`, `OLE_E_BLANK`, `E_INVALIDARG`, `OLE_E_OLEVERB`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSaveToStream(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSetAutoConvert`

**Kind:** `Function` | **Ordinal:** `1270` | **RVA:** `0x99BE0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olesetautoconvert)

Specifies a CLSID for automatic conversion to a different class when an object of that class is loaded.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalRegOpenClassKey`, `kernelbase!RegDeleteKeyExW`, `combase!StringFromGUID2`, `ole32!wRegSetValue`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI OleSetAutoConvert(const GUID* clsidOld, const GUID* clsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const GUID*` | `in` | `8/4B` | The CLSID of the object class to be converted. |
| 1 | `clsidNew` | `const GUID*` | `in` | `8/4B` | The CLSID of the object class that should replace clsidOld . This new CLSID replaces any existing auto-conversion information in the registry for clsidOld . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `REGDB_E_WRITEREGDB`, `REGDB_E_KEYMISSING`, `ERROR_ACCESS_DENIED`, `ERROR_SUCCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSetAutoConvert(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSetClipboard`

**Kind:** `Function` | **Ordinal:** `1271` | **RVA:** `0x26530` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olesetclipboard)

Places a pointer to a specific data object onto the clipboard. This makes the data object accessible to the OleGetClipboard function.

- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `HKEY_LOCAL_MACHINE`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Synchronization / Locks:** `InitOnce`
- **Direct Callees:** `ole32!McGenEventWrite_EventWriteTransfer`, `ole32!IsOleInitialized`, `combase!CoVrfShouldCallOleInit`, `kernelbase!InitOnceExecuteOnce`, `ole32!ClipboardInitializeBroker`, `ole32!ExecuteClipboardBrokerFunctionAndTryToRecoverIfFailureLi`, `ole32!OleInternalOriginateError`, `ucrtbase!memset`, `kernel32!GetCurrentProcess`, `kernelbase!GetPackageFullName`
- **Syscall Reach:** `NtAlertThreadByThreadId`, `NtWaitForAlertByThreadId`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
- **Callers (36 across corpus):** `avifil32!AVIPutFileOnClipboard`, `cabview!CCabItemMenu::InvokeCommand`, `cabview!CCabFolder::OnCopy`, `dskquoui!DetailsView::OnCommand`, `edgecontent!Bhx::EdgeCommonCommands::ExecCopyFromStream`, `edgehtml!FormSetClipboard`
- **Signature:** `std::int32_t CBNT_WINAPI OleSetClipboard(void* pDataObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pDataObj` | `void*` | `in` | `8/4B` | Pointer to the IDataObject interface on the data object from which the data to be placed on the clipboard can be obtained. This parameter can be NULL ; in which case the clipboard is emptied. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `CLIPBRD_E_CANT_OPEN`, `CLIPBRD_E_CANT_EMPTY`, `CLIPBRD_E_CANT_CLOSE`, `CLIPBRD_E_CANT_SET`, `CO_E_NOTINITIALIZED`, `E_FAIL`, `ERROR_SUCCESS`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_INVALID_PARAMETER_2`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_OWNER`, `STATUS_OBJECT_NAME_COLLISION`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSetClipboard(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSetContainedObject`

**Kind:** `Function` | **Ordinal:** `1272` | **RVA:** `0x372D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olesetcontainedobject)

Notifies an object that it is embedded in an OLE container, which ensures that reference counting is done correctly for containers that support links to embedded objects.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`
- **Callers (10 across corpus):** `ieframe!CEUPPFirstRunUIHost::InPlaceActivate`, `mfc140!COleClientItem::FinishCreate`, `mfc140d!COleClientItem::FinishCreate`, `mfc140u!COleClientItem::FinishCreate`, `mfc140ud!COleClientItem::FinishCreate`, `mfc42!COleClientItem::FinishCreate`
- **Signature:** `std::int32_t CBNT_WINAPI OleSetContainedObject(void* pUnknown, std::int32_t fContained)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnknown` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the object. |
| 1 | `fContained` | `std::int32_t` | `in` | `4/4B` | TRUE if the object is an embedded object; FALSE otherwise. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSetContainedObject(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleSetMenuDescriptor`

**Kind:** `Function` | **Ordinal:** `1273` | **RVA:** `0x95540` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-olesetmenudescriptor)

Installs or removes OLE dispatching code from the container's frame window.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `user32!IsWindow`, `ole32!IsValidInterface`, `ole32!wGetOleMenuPtr`, `kernelbase!GlobalSize`, `ntdll!RtlAllocateHeap`, `kernelbase!GlobalUnlock`, `ucrtbase!memmove`, `user32!GetPropW`, `ole32!CFrameFilter::RemoveWndProc`, `ole32!CSafeRefCount::SafeRelease`
- **Syscall Reach:** `NtUserValidateHandleSecure`, `NtUserMapDesktopObject`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`
- **Callers (12 across corpus):** `mfc140!COleClientItem::OnDeactivateUI`, `mfc140!COleClientItem::OnSetMenu`, `mfc140d!COleClientItem::OnDeactivateUI`, `mfc140d!COleClientItem::OnSetMenu`, `mfc140u!COleClientItem::OnDeactivateUI`, `mfc140u!COleClientItem::OnSetMenu`
- **Signature:** `std::int32_t CBNT_WINAPI OleSetMenuDescriptor(void* holemenu, HWND hwndFrame, HWND hwndActiveObject, void* frame, void* activeObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `holemenu` | `void*` | `in` | `8/4B` | Handle to the composite menu descriptor returned by the OleCreateMenuDescriptor function. If NULL , the dispatching code is unhooked. |
| 1 | `hwndFrame` | `HWND` | `in` | `8/4B` | Handle to the container's frame window where the in-place composite menu is to be installed. |
| 2 | `hwndActiveObject` | `HWND` | `in` | `8/4B` | Handle to the object's in-place activation window. OLE dispatches menu messages and commands to this window. |
| 3 | `frame` | `void*` | `in` | `8/4B` | Pointer to the IOleInPlaceFrame interface on the container's frame window. |
| 4 | `activeObj` | `void*` | `in` | `8/4B` | Pointer to the IOleInPlaceActiveObject interface on the active in-place object. |

- **Returns:** This function returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_HANDLE`, `E_OUTOFMEMORY`, `OLE_E_INVALIDHWND`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_INVALID_WINDOW_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleSetMenuDescriptor(nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleTranslateAccelerator`

**Kind:** `Function` | **Ordinal:** `1274` | **RVA:** `0x95710` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oletranslateaccelerator)

Called by the object application, allows an object's container to translate accelerators according to the container's accelerator table.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~34 decompiled lines.
- **Direct Callees:** `ole32!IsValidInterface`, `ole32!IsAccelerator`, `ole32!IsMDIAccelerator`, `ole32!wSysKeyToKey`, `user32!SendMessageW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `mfc140!COleIPFrameWnd::PreTranslateMessage`, `mfc140d!COleIPFrameWnd::PreTranslateMessage`, `mfc140u!COleIPFrameWnd::PreTranslateMessage`, `mfc140ud!COleIPFrameWnd::PreTranslateMessage`, `mfc42!COleIPFrameWnd::PreTranslateMessage`, `mfc42u!COleIPFrameWnd::PreTranslateMessage`
- **Signature:** `std::int32_t CBNT_WINAPI OleTranslateAccelerator(void* frame, void* frameInfo, MSG* msg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `frame` | `void*` | `in` | `8/4B` | Pointer to the IOleInPlaceFrame interface to which the keystroke might be sent. |
| 1 | `frameInfo` | `void*` | `in` | `8/4B` | Pointer to an OLEINPLACEFRAMEINFO structure containing the accelerator table obtained from the container. |
| 2 | `msg` | `MSG*` | `in` | `8/4B` | Pointer to an MSG structure containing the keystroke. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `S_FALSE`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeOleTranslateAccelerator(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleTranslateColorExt`

**Kind:** `Function` | **Ordinal:** `1275` | **RVA:** `0x31E70` | **CC:** `stdcall` | **x86 stack:** `12B`

Translates color ext within the OLE compound/automation; delegates to `user32!GetSysColor`, `kernelbase!GetVersion`, `gdi32!GetPaletteEntriesStub`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `iStart & 0xFF000000`, `iStart & 0xFFFF0000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `user32!GetSysColor`, `kernelbase!GetVersion`, `gdi32!GetPaletteEntriesStub`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `oleaut32!OleTranslateColor`
- **Signature:** `std::int32_t CBNT_WINAPI OleTranslateColorExt(std::uint32_t iStart, HPALETTE hpal, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iStart` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying start. |
| 1 | `hpal` | `HPALETTE` | `in, opt` | `8/4B` | Value parameter (`HPALETTE`) specifying hpal. |
| 2 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeOleTranslateColorExt(0U, HPALETTE{}, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!OleUninitialize`

**Kind:** `Function` | **Ordinal:** `1276` | **RVA:** `0xA180` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-oleuninitialize)

Closes the COM library on the apartment, releases any class factories, other COM objects, or servers held by the apartment, disables RPC on the apartment, and frees any resources the apartment maintains.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!COleTls::IsNULL`, `ole32!ClipboardUninitialize`, `ole32!CheckUninitDde`, `ole32!COleStaticMutexSem::Request`, `ole32!COleStaticMutexSem::Release`, `combase!CoVrfNotifyOleUninit`, `combase!CoUninitialize`, `combase!CoVrfNotifyExtraOleUninit`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtQuerySystemInformation`, `NtRaiseHardError`, `NtRaiseException`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Callers (114 across corpus):** `advpack!RegisterOCX`, `advpack!RegisterOCXs`, `atl!ATL::AtlAxWindowProc`, `avifil32!AVIClearClipboard`, `avifil32!AVIFileExit`, `avifil32!AVIGetFromClipboard`
- **Signature:** `void CBNT_WINAPI OleUninitialize()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_POSSIBLE_DEADLOCK`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_FAIL_FAST_EXCEPTION`, `STATUS_TIMEOUT`, `STATUS_SUCCESS`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeOleUninitialize(); !res.has_value()) { /* handle load error */ }
```

### `ole32!OpenOrCreateStream`

**Kind:** `Function` | **Ordinal:** `1277` | **RVA:** `0xAB5C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to or create stream within the OLE/COM runtime; invoked by `ole32!CCacheNode::Save`, `ole32!StSave10NativeData`, `ole32!Ut10NativeStmToContentsStm`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Callers (9 across corpus):** `ole32!CCacheNode::Save`, `ole32!StSave10NativeData`, `ole32!Ut10NativeStmToContentsStm`, `ole32!UtContentsStmTo10NativeStm`, `ole32!UtOlePresStmToContentsStm`, `ole32!GenObjToOLE2Stm`
- **Signature:** `std::int32_t CBNT_WINAPI OpenOrCreateStream(void* pstgSave, const wchar_t* szNewName, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstgSave` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pstg save storage. |
| 1 | `szNewName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying new name. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STG_E_FILEALREADYEXISTS`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeOpenOrCreateStream(nullptr, L"", &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ProgIDFromCLSID`

**Kind:** `Forwarded` | **Ordinal:** `1278` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.ProgIDFromCLSID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-progidfromclsid)

Retrieves the ProgID for a given CLSID. (Forwarded directly from `ole32!ProgIDFromCLSID` to `api-ms-win-core-com-l1-1-0.ProgIDFromCLSID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!ProgIDFromCLSID`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!ProgIDFromCLSID`
- **Signature:** `std::int32_t CBNT_WINAPI ProgIDFromCLSID(const GUID* clsid, void* progID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | The CLSID for which the ProgID is to be requested. |
| 1 | `progID` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives the ProgID string. The string that represents clsid includes enclosing braces. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeProgIDFromCLSID(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!PropStgNameToFmtId`

**Kind:** `Function` | **Ordinal:** `1279` | **RVA:** `0x4B6A0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-propstgnametofmtid)

The PropStgNameToFmtId function converts a property set storage or stream name to its format identifier.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!PropStgNameToFmtId`
- **Signature:** `std::int32_t CBNT_WINAPI PropStgNameToFmtId(wchar_t* oszName, void* pfmtid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `oszName` | `wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the stream name of a simple property set or the storage name of a nonsimple property set. |
| 1 | `pfmtid` | `void*` | `out` | `8/4B` | A pointer to a FMTID variable that receives the format identifier of the property set specified by oszName . |

- **Returns:** This function supports the standard return value E_INVALIDARG as well as the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
wchar_t oszNameBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokePropStgNameToFmtId(oszNameBuf, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!PropSysAllocString`

**Kind:** `Function` | **Ordinal:** `1280` | **RVA:** `0x4B6C0` | **CC:** `stdcall`

Executes COM property variant/storage `sys alloc string` operation in `ole32.dll`; delegates to `oleaut32!SysAllocString`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `oleaut32!SysAllocString`
- **Signature:** `wchar_t* CBNT_WINAPI PropSysAllocString(const wchar_t* str)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying str. |

- **Returns:** `wchar_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokePropSysAllocString(L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!PropSysFreeString`

**Kind:** `Function` | **Ordinal:** `1281` | **RVA:** `0x4B6E0` | **CC:** `stdcall`

Executes COM property variant/storage `sys free string` operation in `ole32.dll`; delegates to `oleaut32!SysFreeString`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `oleaut32!SysFreeString`
- **Signature:** `void CBNT_WINAPI PropSysFreeString(wchar_t* bstr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bstr` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for bstr. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    wchar_t bstrBuf[64]{};
if (auto res = CbNt::Layers::Ole32::InvokePropSysFreeString(bstrBuf); !res.has_value()) { /* handle load error */ }
```

### `ole32!PropVariantChangeType`

**Kind:** `Function` | **Ordinal:** `1282` | **RVA:** `0x4B700` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/propvarutil/nf-propvarutil-propvariantchangetype)

Coerces a value stored as a PROPVARIANT structure to an equivalent value of a different variant type.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgPropVariantChangeType`
- **Signature:** `std::int32_t CBNT_WINAPI PropVariantChangeType(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uint16_t vt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 2 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 3 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 4 | `vt` | `std::uint16_t` | `in` | `2/2B` | Type: VARTYPE Specifies the new type for the value. See the tables below for recognized type names. |

- **Returns:** Type: HRESULT Returns S_OK if successful, or a standard COM error value otherwise. If the requested coercion is not possible, an error is returned.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokePropVariantChangeType(0ULL, 0ULL, 0ULL, 0ULL, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!PropVariantClear`

**Kind:** `Forwarded` | **Ordinal:** `1283` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.PropVariantClear` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-propvariantclear)

The PropVariantClear function frees all elements that can be freed in a given PROPVARIANT structure. For complex elements with known element pointers, the underlying elements are freed prior to freeing the containing element. (Forwarded directly from `ole32!PropVariantClear` to `api-ms-win-core-com-l1-1-0.PropVariantClear`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!PropVariantClear`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!PropVariantClear`
- **Signature:** `std::int32_t CBNT_WINAPI PropVariantClear(void* pvar)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvar` | `void*` | `in` | `8/4B` | A pointer to an initialized PROPVARIANT structure for which any deallocatable elements are to be freed. On return, all zeroes are written to the PROPVARIANT structure. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokePropVariantClear(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!PropVariantCopy`

**Kind:** `Forwarded` | **Ordinal:** `1284` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.PropVariantCopy` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-propvariantcopy)

The PropVariantCopy function copies the contents of one PROPVARIANT structure to another. (Forwarded directly from `ole32!PropVariantCopy` to `api-ms-win-core-com-l1-1-0.PropVariantCopy`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!PropVariantCopy`; Dispatches `switch (vt)` across 10 case(s) (incl. `30`, `65`, `70`, `66`, `67`, `68`); Checks flag/bitmask branch(es): `vt & 0x1000`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!PropVariantCopy`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI PropVariantCopy(void* pvarDest, const void* pvarSrc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvarDest` | `void*` | `inout` | `8/4B` | Pointer to an uninitialized PROPVARIANT structure that receives the copy. |
| 1 | `pvarSrc` | `const void*` | `in` | `8/4B` | Pointer to the PROPVARIANT structure to be copied. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `STG_E_INVALIDPARAMETER`, `STG_E_INSUFFICIENTMEMORY`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokePropVariantCopy(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadClassStg`

**Kind:** `Function` | **Ordinal:** `1285` | **RVA:** `0x3DDD0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-readclassstg)

The ReadClassStg function reads the CLSID previously written to a storage object with the WriteClassStg function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!ReadClassStg`
- **Callers (19 across corpus):** `mfc140!COleConvertDialog::COleConvertDialog`, `mfc140!AfxInternalOleLoadFromStorage`, `mfc140!COleClientItem::ConvertTo`, `mfc140!COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo`, `mfc140d!COleConvertDialog::COleConvertDialog`, `mfc140d!AfxInternalOleLoadFromStorage`
- **Signature:** `std::int32_t CBNT_WINAPI ReadClassStg(void* pStg, GUID* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object containing the CLSID to be retrieved. |
| 1 | `pclsid` | `GUID*` | `out` | `8/4B` | Pointer to where the CLSID is written. May return CLSID_NULL. |

- **Returns:** This function supports the standard return value E_OUTOFMEMORY, in addition to the following: This function also returns any of the error values returned by the IStorage::Stat method.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeReadClassStg(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadClassStm`

**Kind:** `Function` | **Ordinal:** `1286` | **RVA:** `0x3BC50` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-readclassstm)

The ReadClassStm function reads the CLSID previously written to a stream object with the WriteClassStm function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!ReadClassStm`
- **Callers (16 across corpus):** `explorerframe!CBandSite::LoadFromStreamBS`, `ieframe!CBandSite::LoadFromStreamBS`, `itircl!sub_18000BFA0`, `mfc140!CArchivePropExchange::ExchangePersistentProp`, `mfc140!CPropsetPropExchange::ExchangePersistentProp`, `mfc140d!CArchivePropExchange::ExchangePersistentProp`
- **Signature:** `std::int32_t CBNT_WINAPI ReadClassStm(void* pStm, GUID* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the IStream interface on the stream object that contains the CLSID to be read. This CLSID must have been previously written to the stream object using WriteClassStm . |
| 1 | `pclsid` | `GUID*` | `out` | `8/4B` | A pointer to where the CLSID is to be written. |

- **Returns:** This function also returns any of the error values returned by the ISequentialStream::Read method.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeReadClassStm(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadFmtUserTypeStg`

**Kind:** `Function` | **Ordinal:** `1287` | **RVA:** `0x7D7E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-readfmtusertypestg)

The ReadFmtUserTypeStg function returns the clipboard format and user type previously saved with the WriteFmtUserTypeStg function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ole32!ReadCompObjStm`, `ole32!IsValidPtrOut`, `ole32!CompObjStmData::~CompObjStmData`, `ole32!UtGetUNICODEData`
- **Callers (32 across corpus):** `mfc140!COleConvertDialog::COleConvertDialog`, `mfc140!COleClientItem::ConvertTo`, `mfc140!COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo`, `mfc140!COleControl::XPersistStorage::Load`, `mfc140d!COleConvertDialog::COleConvertDialog`, `mfc140d!COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo`
- **Signature:** `std::int32_t CBNT_WINAPI ReadFmtUserTypeStg(void* pstg, std::uint16_t* pcf, wchar_t** userType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | Pointer to the IStorage interface on the storage object from which the information is to be read. |
| 1 | `pcf` | `std::uint16_t*` | `out` | `8/4B` | Pointer to where the clipboard format is to be written on return. It can be NULL , indicating the format is of no interest to the caller. |
| 2 | `userType` | `void*` | `out` | `8/4B` | Address of LPWSTR pointer variable that receives a pointer to the null-terminated Unicode user-type string. |

- **Returns:** This function supports the standard return values E_FAIL, E_INVALIDARG, and E_OUTOFMEMORY, in addition to the following: This function also returns any of the error values returned by the ISequentialStream::Read method.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeReadFmtUserTypeStg(void* pstg, std::uint16_t* pcf, wchar_t** userType);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadOleStg`

**Kind:** `Function` | **Ordinal:** `1288` | **RVA:** `0x7C840` | **CC:** `stdcall` | **x86 stack:** `24B`

Reads ole stg within the OLE/COM runtime; delegates to `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!StRead`, `ole32!ReadMonikerStm`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!StRead`, `ole32!ReadMonikerStm`, `ole32!SkipMonikerStm`
- **Callers (4 across corpus):** `ole32!CDefLink::Load`, `ole32!CDefObject::Load`, `ole32!COleCache::Save`, `ole32!ReadRealClassStg`
- **Signature:** `std::int32_t CBNT_WINAPI ReadOleStg(void* pv, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, void** pva, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv storage. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 3 | `outValue3` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value3 on output. |
| 4 | `pva` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned pva. |
| 5 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STG_E_FILENOTFOUND`, `S_OK`, `OLE_E_CANT_BINDTOSOURCE`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
void* pvaOut = nullptr;
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeReadOleStg(nullptr, &outValueVal, &outValue2Val, &outValue3Val, &pvaOut, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadStorageProperties`

**Kind:** `Function` | **Ordinal:** `827` | **RVA:** `0x3DDD0` | **CC:** `stdcall` | **x86 stack:** `8B`

Reads storage properties within the OLE/COM runtime; delegates to `coml2!ReadClassStg`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!ReadClassStg`
- **Callers (19 across corpus):** `mfc140!COleConvertDialog::COleConvertDialog`, `mfc140!AfxInternalOleLoadFromStorage`, `mfc140!COleClientItem::ConvertTo`, `mfc140!COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo`, `mfc140d!COleConvertDialog::COleConvertDialog`, `mfc140d!AfxInternalOleLoadFromStorage`
- **Signature:** `std::int32_t CBNT_WINAPI ReadStorageProperties(void* pStg, void* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stg storage. |
| 1 | `pclsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pclsid storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeReadStorageProperties(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReadStringStream`

**Kind:** `Function` | **Ordinal:** `1289` | **RVA:** `0xAB640` | **CC:** `stdcall` | **x86 stack:** `8B`

Reads string stream within the OLE/COM runtime; delegates to `ole32!CStmBufRead::Read`, `ole32!GetSafeAllocSize`, `combase!CoTaskMemAlloc`, `ole32!StringCbLengthW`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Dynamically allocates temporary or output heap memory; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CStmBufRead::Read`, `ole32!GetSafeAllocSize`, `combase!CoTaskMemAlloc`, `ole32!StringCbLengthW`, `combase!CoTaskMemFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `ole32!CDefLink::Load`, `ole32!ReadCompObjStm`
- **Signature:** `std::int32_t CBNT_WINAPI ReadStringStream(void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeReadStringStream(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!RegisterActiveObjectExt`

**Kind:** `Function` | **Ordinal:** `1290` | **RVA:** `0x34B50` | **CC:** `stdcall` | **x86 stack:** `16B`

Registers active object ext within the OLE/COM runtime; delegates to `ole32!CreateActiveObjectMoniker`, `combase!InternalIsApartmentInitialized`, `combase!InternalIsProcessInitialized`, `ole32!CRunningObjectTable::Create`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CreateActiveObjectMoniker`, `combase!InternalIsApartmentInitialized`, `combase!InternalIsProcessInitialized`, `ole32!CRunningObjectTable::Create`
- **Callers (1 across corpus):** `oleaut32!RegisterActiveObject`
- **Signature:** `std::int32_t CBNT_WINAPI RegisterActiveObjectExt(std::uintptr_t contextValue, const void* rclsid, std::uint32_t flags, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `rclsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying rclsid input data. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_NOTINITIALIZED`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeRegisterActiveObjectExt(0ULL, nullptr, 0U, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!RegisterDragDrop`

**Kind:** `Function` | **Ordinal:** `1291` | **RVA:** `0xDBC0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-registerdragdrop)

Registers the specified window as one that can be the target of an OLE drag-and-drop operation and specifies the IDropTarget instance to use for drop operations.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Direct Callees:** `ole32!IsOleInitialized`, `ole32!RegisterDragDropImpl`, `ole32!IsContainerDragOperation`, `ole32!RegisterDragDropForHostDragOperation`, `combase!CoVrfShouldCallOleInit`, `ole32!McGenEventWrite_EventWriteTransfer`, `ole32!McTemplateU0d_EventWriteTransfer`
- **Callers (34 across corpus):** `cryptui!CertMgrDialogProc`, `dskquoui!DetailsView::RegisterAsDropTarget`, `explorerframe!CBreadcrumbBar::GetWindowsDDT`, `explorerframe!FileExplorerCustomTitlebar::MakeTitleBarScaffoldingW`, `explorerframe!CNscTree::_DtRegister`, `explorerframe!CExplorerFrame::_LoadFrameState`
- **Signature:** `std::int32_t CBNT_WINAPI RegisterDragDrop(HWND hwnd, void* pDropTarget)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hwnd` | `HWND` | `in` | `8/4B` | Handle to a window that can be a target for an OLE drag-and-drop operation. |
| 1 | `pDropTarget` | `void*` | `in` | `8/4B` | Pointer to the IDropTarget interface on the object that is to be the target of a drag-and-drop operation in a specified window. This interface is used to communicate OLE drag-and-drop information for that window. |

- **Returns:** This function returns S_OK on success. Other possible values include the following. Note If you use CoInitialize or CoInitializeEx instead of OleInitialize to initialize COM, RegisterDragDrop will always return an E_OUTOFMEMORY error.
- **Possible Error / Status Codes:** `S_OK`, `DRAGDROP_E_INVALIDHWND`, `DRAGDROP_E_ALREADYREGISTERED`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeRegisterDragDrop(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!ReleaseStgMedium`

**Kind:** `Function` | **Ordinal:** `1292` | **RVA:** `0xD3C0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-releasestgmedium)

Frees the specified storage medium. In `ole32.dll`, it accepts 1 parameter(s) (`STGMEDIUM`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `void`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GlobalFree`, `ole32!IsValidInterface`, `combase!CoTaskMemFree`, `gdi32!DeleteObject`, `gdi32!DeleteEnhMetaFileStub`, `kernelbase!GlobalLock`, `gdi32!DeleteMetaFileStub`, `kernelbase!GlobalUnlock`, `kernelbase!DeleteFileW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (460 across corpus):** `aclui!CSecurityDialogData::GetUserGroup`, `aclui!CSidCache::LookupSidsFromObject`, `appresolver!sub_18002DFE0`, `appresolver!sub_18005AB10`, `appresolver!sub_18005AB98`, `appresolver!sub_18005C9D8`
- **Signature:** `void CBNT_WINAPI ReleaseStgMedium(void* STGMEDIUM)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `STGMEDIUM` | `void*` | `in` | `8/4B` | Pointer to the storage medium that is to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeReleaseStgMedium(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!RevokeActiveObjectExt`

**Kind:** `Function` | **Ordinal:** `1293` | **RVA:** `0x32FF0` | **CC:** `stdcall` | **x86 stack:** `8B`

Revokes active object ext within the OLE/COM runtime; delegates to `combase!InternalIsApartmentInitialized`, `combase!InternalIsProcessInitialized`, `ole32!CRunningObjectTable::Create`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!InternalIsApartmentInitialized`, `combase!InternalIsProcessInitialized`, `ole32!CRunningObjectTable::Create`
- **Callers (1 across corpus):** `oleaut32!RevokeActiveObject`
- **Signature:** `std::int32_t CBNT_WINAPI RevokeActiveObjectExt(std::uint32_t registerCookie, void* reserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `registerCookie` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying register cookie. |
| 1 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved ABI parameter (`void*`); ignored by the retired stub. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_NOTINITIALIZED`, `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeRevokeActiveObjectExt(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!RevokeDragDrop`

**Kind:** `Function` | **Ordinal:** `1294` | **RVA:** `0xE810` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-revokedragdrop)

Revokes the registration of the specified application window as a potential target for OLE drag-and-drop operations.

- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~21 decompiled lines.
- **Direct Callees:** `ole32!IsOleInitialized`, `ole32!RevokeDragDropImpl`, `ole32!IsContainerDragOperation`, `ole32!McGenEventWrite_EventWriteTransfer`, `combase!CoVrfShouldCallOleInit`, `ole32!RevokeDragDropForHostDragOperation`, `ole32!McTemplateU0d_EventWriteTransfer`
- **Callers (35 across corpus):** `cryptui!CertMgrDialogProc`, `dskquoui!DetailsView::RegisterAsDropTarget`, `explorerframe!FileExplorerCustomTitlebar::~FileExplorerCustomTitle`, `explorerframe!CExplorerFrame::OnBrowserClosed`, `explorerframe!CNscTree::_OnWindowCleanup`, `explorerframe!CShellBrowser::_UnregisterAsDropTarget`
- **Signature:** `std::int32_t CBNT_WINAPI RevokeDragDrop(HWND hwnd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hwnd` | `HWND` | `in` | `8/4B` | Handle to a window previously registered as a target for an OLE drag-and-drop operation. |

- **Returns:** This function returns S_OK on success. Other possible values include the following.
- **Possible Error / Status Codes:** `S_OK`, `DRAGDROP_E_NOTREGISTERED`, `DRAGDROP_E_INVALIDHWND`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeRevokeDragDrop(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!RoGetAgileReference`

**Kind:** `Forwarded` | **Ordinal:** `1295` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `api-ms-win-core-com-l1-1-1.RoGetAgileReference` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-rogetagilereference)

Creates an agile reference for an object specified by the given interface. (Forwarded directly from `ole32!RoGetAgileReference` to `api-ms-win-core-com-l1-1-1.RoGetAgileReference`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!RoGetAgileReference`; Checks flag/bitmask branch(es): `options & 0xFFFFFFFE`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `combase!RoGetAgileReference`
- **Syscall Reach:** `NtSetEvent`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetAgileReference(std::int32_t options, const GUID* gUID, void* iUnknown, void** iAgileReference)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `options` | `std::int32_t` | `in` | `4/4B` | The registration options. |
| 1 | `gUID` | `const GUID*` | `in` | `8/4B` | The interface ID of the object for which an agile reference is being obtained. |
| 2 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer to the interface to be encapsulated in an agile reference. It must be the same type as riid . It may be a pointer to an in-process object or a pointer to a proxy of an object. |
| 3 | `iAgileReference` | `void**` | `out` | `8/4B` | The agile reference for the object. Call the Resolve method to localize the object into the apartment in which Resolve is called. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_NOINTERFACE`, `CO_E_NOT_SUPPORTED`, `E_UNEXPECTED`, `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
void* iAgileReferenceOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeRoGetAgileReference(0, nullptr, nullptr, &iAgileReferenceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!SNB_UserFree`

**Kind:** `Function` | **Ordinal:** `1296` | **RVA:** `0x486A0` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `SNB` handle/value; delegates to `combase!Ordinal_200`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_200`
- **Signature:** `void CBNT_WINAPI SNB_UserFree(std::uint32_t* rpcFlags, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeSNB_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!SNB_UserFree64`

**Kind:** `Function` | **Ordinal:** `1297` | **RVA:** `0x486B0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `SNB` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_220`, `combase!SNB_UserFree64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_220`, `combase!SNB_UserFree64`
- **Signature:** `void CBNT_WINAPI SNB_UserFree64(std::uint32_t* rpcFlags, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeSNB_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!SNB_UserMarshal`

**Kind:** `Function` | **Ordinal:** `1298` | **RVA:** `0x486C0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `SNB` handle/value; delegates to `combase!Ordinal_198`, `combase!SNB_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_198`, `combase!SNB_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI SNB_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!SNB_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `1299` | **RVA:** `0x486D0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `SNB` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_218`, `combase!SNB_UserMarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_218`, `combase!SNB_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI SNB_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!SNB_UserSize`

**Kind:** `Function` | **Ordinal:** `1300` | **RVA:** `0x486E0` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `SNB` handle/value; delegates to `combase!Ordinal_197`, `combase!SNB_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_197`, `combase!SNB_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI SNB_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!SNB_UserSize64`

**Kind:** `Function` | **Ordinal:** `1301` | **RVA:** `0x486F0` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `SNB` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_217`, `combase!SNB_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_217`, `combase!SNB_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI SNB_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!SNB_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `1302` | **RVA:** `0x48700` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `SNB` handle/value; delegates to `combase!Ordinal_199`, `combase!SNB_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_199`, `combase!SNB_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI SNB_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!SNB_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `1303` | **RVA:** `0x48710` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `SNB` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_219`, `combase!SNB_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_219`, `combase!SNB_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI SNB_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSNB_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserFree`

**Kind:** `Function` | **Ordinal:** `1304` | **RVA:** `0x48720` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `STGMEDIUM` handle/value; delegates to `combase!Ordinal_204`, `combase!STGMEDIUM_UserFree`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_204`, `combase!STGMEDIUM_UserFree`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserFree_0`
- **Signature:** `void CBNT_WINAPI STGMEDIUM_UserFree(std::uint32_t* rpcFlags, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserFree(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!STGMEDIUM_UserFree64`

**Kind:** `Function` | **Ordinal:** `1305` | **RVA:** `0x48730` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `STGMEDIUM` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_224`, `combase!STGMEDIUM_UserFree64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_224`, `combase!STGMEDIUM_UserFree64`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserFree64_0`
- **Signature:** `void CBNT_WINAPI STGMEDIUM_UserFree64(std::uint32_t* rpcFlags, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t rpcFlagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserFree64(&rpcFlagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!STGMEDIUM_UserFreeExt`

**Kind:** `Function` | **Ordinal:** `828` | **RVA:** `0xC6930` | **CC:** `stdcall` | **x86 stack:** `8B`

MIDL user-marshal helper in `ole32.dll` that releases unmarshaled resources owned by a `STGMEDIUM` handle/value (extended wire marshaling entry); delegates to `combase!Ordinal_204`, `combase!STGMEDIUM_UserFree`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!Ordinal_204`, `combase!STGMEDIUM_UserFree`
- **Callers (1 across corpus):** `oleaut32!STGMEDIUM_UserFree`
- **Signature:** `void CBNT_WINAPI STGMEDIUM_UserFreeExt(std::uint32_t* flags, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserFreeExt(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!STGMEDIUM_UserMarshal`

**Kind:** `Function` | **Ordinal:** `1306` | **RVA:** `0x48740` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `STGMEDIUM` handle/value; delegates to `combase!Ordinal_202`, `combase!STGMEDIUM_UserMarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_202`, `combase!STGMEDIUM_UserMarshal`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserMarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `1307` | **RVA:** `0x48750` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `STGMEDIUM` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_222`, `combase!STGMEDIUM_UserMarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_222`, `combase!STGMEDIUM_UserMarshal64`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserMarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserMarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserMarshalExt`

**Kind:** `Function` | **Ordinal:** `829` | **RVA:** `0xC6950` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that serializes into an NDR wire buffer a `STGMEDIUM` handle/value (extended wire marshaling entry); delegates to `combase!Ordinal_202`, `combase!STGMEDIUM_UserMarshal`.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!Ordinal_202`, `combase!STGMEDIUM_UserMarshal`
- **Callers (1 across corpus):** `oleaut32!STGMEDIUM_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserMarshalExt(std::uint32_t* flags, std::uint8_t* buffer, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserMarshalExt(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserSize`

**Kind:** `Function` | **Ordinal:** `1308` | **RVA:** `0x48760` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `STGMEDIUM` handle/value; delegates to `combase!Ordinal_201`, `combase!STGMEDIUM_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_201`, `combase!STGMEDIUM_UserSize`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI STGMEDIUM_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserSize(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserSize64`

**Kind:** `Function` | **Ordinal:** `1309` | **RVA:** `0x48770` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `STGMEDIUM` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_221`, `combase!STGMEDIUM_UserSize64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_221`, `combase!STGMEDIUM_UserSize64`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserSize64_0`
- **Signature:** `std::uint32_t CBNT_WINAPI STGMEDIUM_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserSize64(&rpcFlagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserSizeExt`

**Kind:** `Function` | **Ordinal:** `830` | **RVA:** `0xC6970` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that computes the NDR wire buffer size required to serialize a `STGMEDIUM` handle/value (extended wire marshaling entry); delegates to `combase!Ordinal_201`, `combase!STGMEDIUM_UserSize`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_201`, `combase!STGMEDIUM_UserSize`
- **Callers (1 across corpus):** `oleaut32!STGMEDIUM_UserSize`
- **Signature:** `std::uint32_t CBNT_WINAPI STGMEDIUM_UserSizeExt(std::uint32_t* flags, std::uint32_t offset, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserSizeExt(&flagsVal, 0U, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `1310` | **RVA:** `0x48780` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `STGMEDIUM` handle/value; delegates to `combase!Ordinal_203`, `combase!STGMEDIUM_UserUnmarshal`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_203`, `combase!STGMEDIUM_UserUnmarshal`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserUnmarshal(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `1311` | **RVA:** `0x48790` | **CC:** `stdcall`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `STGMEDIUM` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!Ordinal_223`, `combase!STGMEDIUM_UserUnmarshal64`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!Ordinal_223`, `combase!STGMEDIUM_UserUnmarshal64`
- **Callers (1 across corpus):** `sti!STGMEDIUM_UserUnmarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling rpc flags behavior. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `userObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing user object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t rpcFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserUnmarshal64(&rpcFlagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!STGMEDIUM_UserUnmarshalExt`

**Kind:** `Function` | **Ordinal:** `831` | **RVA:** `0xC6990` | **CC:** `stdcall` | **x86 stack:** `12B`

MIDL user-marshal helper in `ole32.dll` that deserializes from an NDR wire buffer a `STGMEDIUM` handle/value (extended wire marshaling entry); delegates to `combase!Ordinal_203`, `combase!STGMEDIUM_UserUnmarshal`.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `combase!Ordinal_203`, `combase!STGMEDIUM_UserUnmarshal`
- **Callers (1 across corpus):** `oleaut32!STGMEDIUM_UserUnmarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI STGMEDIUM_UserUnmarshalExt(std::uint32_t* flags, std::uint8_t* buffer, void* object)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `object` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing object storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeSTGMEDIUM_UserUnmarshalExt(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!SetConvertStg`

**Kind:** `Function` | **Ordinal:** `1312` | **RVA:** `0x7C9C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-setconvertstg)

The SetConvertStg function sets the convert bit in a storage object to indicate that the object is to be converted to a new class when it is opened. The setting can be retrieved with a call to the GetConvertStg function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!SetBitOleStg`
- **Callers (6 across corpus):** `mfc140!COleClientItem::ConvertTo`, `mfc140d!_AfxOleDoConvert`, `mfc140u!COleClientItem::ConvertTo`, `mfc140ud!_AfxOleDoConvert`, `mfc42!_AfxOleDoConvert`, `mfc42u!_AfxOleDoConvert`
- **Signature:** `std::int32_t CBNT_WINAPI SetConvertStg(void* pStg, std::int32_t fConvert)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | IStorage pointer to the storage object in which to set the conversion bit. |
| 1 | `fConvert` | `std::int32_t` | `in` | `4/4B` | If TRUE , sets the conversion bit for the object to indicate the object is to be converted when opened. If FALSE , clears the conversion bit. |

- **Returns:** See the IStorage::CreateStream , IStorage::OpenStream , ISequentialStream::Read , and ISequentialStream::Write methods for possible storage and stream access errors.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeSetConvertStg(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!SetDocumentBitStg`

**Kind:** `Function` | **Ordinal:** `1313` | **RVA:** `0x7C9E0` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes Security Reference Monitor `t document bit stg` operation in `ole32.dll`; delegates to `ole32!SetBitOleStg`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ole32!SetBitOleStg`
- **Signature:** `std::int32_t CBNT_WINAPI SetDocumentBitStg(void* pstg, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pstg storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeSetDocumentBitStg(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!SetErrorInfo`

**Kind:** `Forwarded` | **Ordinal:** `1314` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.CoSetErrorInfo` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-seterrorinfo)

Sets the error information object for the current logical thread of execution. (Forwarded directly from `ole32!SetErrorInfo` to `api-ms-win-core-com-private-l1-1-1.CoSetErrorInfo`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!CoSetErrorInfo`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!CoSetErrorInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI SetErrorInfo(std::uint32_t dwReserved, void* perrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. Must be zero. |
| 1 | `perrinfo` | `void*` | `in, opt` | `8/4B` | An error object. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `DISP_E_EXCEPTION`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeSetErrorInfo(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!SetOleautModule`

**Kind:** `Function` | **Ordinal:** `832` | **RVA:** `0x339A0` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes Security Reference Monitor `t oleaut module` operation in `ole32.dll`; invoked by `oleaut32!DllMain`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `oleaut32!DllMain`
- **Signature:** `void CBNT_WINAPI SetOleautModule(HINSTANCE instance)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `instance` | `HINSTANCE` | `in` | `8/4B` | Handle (`HINSTANCE`) identifying the target instance. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeSetOleautModule(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!SetWOWThunkGlobalPtr`

**Kind:** `Function` | **Ordinal:** `1315` | **RVA:** `0x42D00` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes Security Reference Monitor `t wow thunk global ptr` operation in `ole32.dll`; invoked by `ole32!CAntiMoniker::`vector deleting destructor'`, `ole32!CBaseMoniker::`vector deleting destructor'`, `ole32!CDefLink::`vector deleting destructor'`.

- **Internal Behavior / Modes:** Straight-line execution (~9 decompiled lines, zero internal branches).
- **Callers (21 across corpus):** `ole32!CAntiMoniker::`vector deleting destructor'`, `ole32!CBaseMoniker::`vector deleting destructor'`, `ole32!CDefLink::`vector deleting destructor'`, `ole32!CFileMoniker::`vector deleting destructor'`, `ole32!CFrameFilter::`vector deleting destructor'`, `ole32!CItemMoniker::`vector deleting destructor'`
- **Signature:** `void CBNT_WINAPI SetWOWThunkGlobalPtr(void* objectContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeSetWOWThunkGlobalPtr(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!StdTypesGetClassObject`

**Kind:** `Function` | **Ordinal:** `833` | **RVA:** `0x41990` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes OLE/COM runtime `std types get class object` operation in `ole32.dll`; delegates to `ole32!CreateClassObj`.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Direct Callees:** `ole32!CreateClassObj`
- **Callers (1 across corpus):** `oleaut32!DllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI StdTypesGetClassObject(const void* rclsid, const void* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying rclsid input data. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStdTypesGetClassObject(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StdTypesRegisterServer`

**Kind:** `Function` | **Ordinal:** `834` | **RVA:** `0xB8840` | **CC:** `stdcall` | **x86 stack:** `0B`

Executes OLE/COM runtime `std types register server` operation in `ole32.dll`; delegates to `ole32!OpenClassesRootKeyExW`, `advapi32!RegOpenKeyW`, `ole32!RegisterClassW`, `kernelbase!RegCloseKey`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`.

- **Internal Behavior / Modes:** Executes 8 conditional branch(es) and 1 loop(s) across ~48 decompiled lines.
- **Direct Callees:** `ole32!OpenClassesRootKeyExW`, `advapi32!RegOpenKeyW`, `ole32!RegisterClassW`, `kernelbase!RegCloseKey`, `kernelbase!RegFlushKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI StdTypesRegisterServer()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_SUCCESS`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_PARAMETER`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_CALL_NOT_IMPLEMENTED`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStdTypesRegisterServer();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgConvertPropertyToVariant`

**Kind:** `Function` | **Ordinal:** `1316` | **RVA:** `0x4B720` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/propidl/nf-propidl-stgconvertpropertytovariant)

The StgConvertPropertyToVariant function converts a SERIALIZEDPROPERTYVALUE data type to a PROPVARIANT data type.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgConvertPropertyToVariant`
- **Signature:** `std::uint8_t CBNT_WINAPI StgConvertPropertyToVariant(const void* pprop, std::uint16_t codePage, void* pvar, void* pma)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pprop` | `const void*` | `in` | `8/4B` | A pointer to SERIALIZEDPROPERTYVALUE . |
| 1 | `codePage` | `std::uint16_t` | `in` | `2/2B` | A property set codepage. |
| 2 | `pvar` | `void*` | `out` | `8/4B` | A pointer to PROPVARIANT . |
| 3 | `pma` | `void*` | `in` | `8/4B` | A pointer to a class that implements the IMemoryAllocator abstract class. |

- **Returns:** Returns TRUE is the property converted was an indirect type ( VT_STREAM or VT_STREAMED_OBJECT ); otherwise FALSE .
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStgConvertPropertyToVariant(nullptr, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!StgConvertVariantToProperty`

**Kind:** `Function` | **Ordinal:** `1317` | **RVA:** `0x4B740` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/propidl/nf-propidl-stgconvertvarianttoproperty)

The StgConvertVariantToProperty function converts a PROPVARIANT data type to a SERIALIZEDPROPERTYVALUE data type.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgConvertVariantToProperty`
- **Signature:** `void* CBNT_WINAPI StgConvertVariantToProperty(const void* pvar, std::uint16_t codePage, void* pprop, std::uint32_t* pcb, std::uint32_t pid, std::uint8_t fReserved, std::uint32_t* pcIndirect)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvar` | `const void*` | `in` | `8/4B` | A pointer to PROPVARIANT . |
| 1 | `codePage` | `std::uint16_t` | `in` | `2/2B` | A property set codepage. |
| 2 | `pprop` | `void*` | `out, opt` | `8/4B` | Optional. A pointer to SERIALIZEDPROPERTYVALUE . |
| 3 | `pcb` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to the remaining stream length, updated to the actual property size on return. |
| 4 | `pid` | `std::uint32_t` | `in` | `4/4B` | The propid (used if indirect). |
| 5 | `fReserved` | `std::uint8_t` | `in` | `1/1B` | Reserver. The value must be FALSE . |
| 6 | `pcIndirect` | `std::uint32_t*` | `inout, opt` | `8/4B` | Optional. A pointer to the indirect property count. |

- **Returns:** Returns a pointer to SERIALIZEDPROPERTYVALUE .
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
std::uint32_t pcbVal{};
std::uint32_t pcIndirectVal{};
const auto res = CbNt::Layers::Ole32::InvokeStgConvertVariantToProperty(nullptr, 0U, nullptr, &pcbVal, 0U, 0U, &pcIndirectVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!StgCreateDocfile`

**Kind:** `Function` | **Ordinal:** `1318` | **RVA:** `0x4B780` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgcreatedocfile)

The StgCreateDocfile function creates a new compound file storage object using the COM-provided compound file implementation for the IStorage interface.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgCreateDocfile`
- **Callers (24 across corpus):** `dskquoui!DetailsView::OnCmdExport`, `hlink!HLBC::HrInitNew`, `ieframe!CClassHolder::Initialize`, `ieframe!CDocObjectHost::_AppHackForExcel95`, `mfc140!COleDocument::OnNewDocument`, `mfc140!COleDocument::OnOpenDocument`
- **Signature:** `std::int32_t CBNT_WINAPI StgCreateDocfile(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string name for the compound file being created. It is passed uninterpreted to the file system. This can be a relative name or NULL . If NULL , a temporary compound file is allocated with a unique name. |
| 1 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the access mode to use when opening the new storage object. For more information, see STGM Constants . |
| 2 | `reserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; must be zero. |
| 3 | `ppstgOpen` | `void**` | `out` | `8/4B` | A pointer to the location of the IStorage pointer to the new storage object. |

- **Returns:** StgCreateDocfile can also return any file system errors or system errors wrapped in an HRESULT . For more information, see Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppstgOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgCreateDocfile(L"", 0U, 0U, &ppstgOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgCreateDocfileOnILockBytes`

**Kind:** `Function` | **Ordinal:** `1319` | **RVA:** `0x4B760` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgcreatedocfileonilockbytes)

The StgCreateDocfileOnILockBytes function creates and opens a new compound file storage object on top of a byte-array object provided by the caller. The storage object supports the COM-provided, compound-file implementation for the IStorage interface.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgCreateDocfileOnILockBytes`
- **Callers (29 across corpus):** `ieframe!CAsyncStorage::_Create`, `ieframe!COleControlHost::_PersistInit`, `inked!sub_1800151A0`, `mfc140!COleControlSite::CreateOrLoad`, `mfc140!COleServerItem::GetEmbedSourceData`, `mfc140!COleClientItem::GetEmbeddedItemData`
- **Signature:** `std::int32_t CBNT_WINAPI StgCreateDocfileOnILockBytes(void* plkbyt, std::uint32_t grfMode, std::uint32_t reserved, void** ppstgOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plkbyt` | `void*` | `in` | `8/4B` | A pointer to the ILockBytes interface on the underlying byte-array object on which to create a compound file. |
| 1 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the access mode to use when opening the new compound file. For more information, see STGM Constants and the Remarks section below. |
| 2 | `reserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; must be zero. |
| 3 | `ppstgOpen` | `void**` | `out` | `8/4B` | A pointer to the location of the IStorage pointer on the new storage object. |

- **Returns:** The StgCreateDocfileOnILockBytes function can also return any file system errors, or system errors wrapped in an HRESULT , or ILockBytes interface error return values. For more information, see Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppstgOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgCreateDocfileOnILockBytes(nullptr, 0U, 0U, &ppstgOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgCreatePropSetStg`

**Kind:** `Function` | **Ordinal:** `1320` | **RVA:** `0x4B7A0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgcreatepropsetstg)

The StgCreatePropSetStg function creates a property set storage object from a specified storage object. The property set storage object supplies the system-provided, stand-alone implementation of the IPropertySetStorage interface.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgCreatePropSetStg`
- **Signature:** `std::int32_t CBNT_WINAPI StgCreatePropSetStg(void* pStorage, std::uint32_t dwReserved, void** ppPropSetStg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStorage` | `void*` | `in` | `8/4B` | A pointer to the storage object that contains or will contain one or more property sets. |
| 1 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; must be zero. |
| 2 | `ppPropSetStg` | `void**` | `out` | `8/4B` | A pointer to IPropertySetStorage * pointer variable that receives the interface pointer to the property-set storage object. |

- **Returns:** This function supports the standard return value E_INVALIDARG as well as the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
void* ppPropSetStgOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgCreatePropSetStg(nullptr, 0U, &ppPropSetStgOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgCreatePropStg`

**Kind:** `Function` | **Ordinal:** `1321` | **RVA:** `0x4B7C0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgcreatepropstg)

The StgCreatePropStg function creates and opens a property set in a specified storage or stream object. The property set supplies the system-provided, stand-alone implementation of the IPropertyStorage interface.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgCreatePropStg`
- **Callers (3 across corpus):** `wiaservc!CWiaPropStg::CopyRWStreamProps`, `wiaservc!CWiaPropStg::CreateStorage`, `wiaservc!CWIADevInfo::Initialize`
- **Signature:** `std::int32_t CBNT_WINAPI StgCreatePropStg(void* pUnk, const void* fmtid, const GUID* pclsid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the storage or stream object that stores the new property set. |
| 1 | `fmtid` | `const void*` | `in` | `8/4B` | The FMTID of the property set to be created. |
| 2 | `pclsid` | `const GUID*` | `in` | `8/4B` | A Pointer to the initial CLSID for this property set. May be NULL , in which case pclsid is set to all zeroes. |
| 3 | `grfFlags` | `std::uint32_t` | `in` | `4/4B` | The values from PROPSETFLAG Constants that determine how the property set is created and opened. |
| 4 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved; must be zero. |
| 5 | `ppPropStg` | `void**` | `out` | `8/4B` | The address of an IPropertyStorage * pointer variable that receives the interface pointer to the new property set. |

- **Returns:** This function supports the standard return values E_INVALIDARG and E_UNEXPECTED, in addition to the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
void* ppPropStgOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgCreatePropStg(nullptr, nullptr, nullptr, 0U, 0U, &ppPropStgOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgCreateStorageEx`

**Kind:** `Function` | **Ordinal:** `1322` | **RVA:** `0x3A9F0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgcreatestorageex)

The StgCreateStorageEx function creates a new storage object using a provided implementation for the IStorage or IPropertySetStorage interfaces.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgCreateStorageEx`
- **Callers (5 across corpus):** `msfeeds!sub_18003907C`, `msfeeds!sub_18005928C`, `syncinfrastructure!sub_18002433C`, `syncinfrastructure!sub_180024668`, `thumbcache!CGlobalThumbsDBStore::_GetStorage`
- **Signature:** `std::int32_t CBNT_WINAPI StgCreateStorageEx(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the path of the file to create. It is passed uninterpreted to the file system. |
| 1 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the access mode to use when opening the new storage object. |
| 2 | `stgfmt` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the storage file format. For more information, see the STGFMT enumeration. |
| 3 | `grfAttrs` | `std::uint32_t` | `in` | `4/4B` | A value that depends on the value of the stgfmt parameter. |
| 4 | `pStgOptions` | `void*` | `in` | `8/4B` | The pStgOptions parameter is valid only if the stgfmt parameter is set to STGFMT_DOCFILE. |
| 5 | `pSecurityDescriptor` | `void*` | `in` | `8/4B` | Enables the ACLs to be set when the file is created. If not NULL , needs to be a pointer to the SECURITY_ATTRIBUTES structure. |
| 6 | `riid` | `const GUID*` | `in` | `8/4B` | A value that specifies the interface identifier (IID) of the interface pointer to return. This IID may be for the IStorage interface or the IPropertySetStorage interface. |
| 7 | `ppObjectOpen` | `void**` | `out` | `8/4B` | A pointer to an interface pointer variable that receives a pointer for an interface on the new storage object; contains NULL if operation failed. |

- **Returns:** This function can also return any file system errors or system errors wrapped in an HRESULT . For more information, see Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppObjectOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgCreateStorageEx(L"", 0U, 0U, 0U, nullptr, nullptr, nullptr, &ppObjectOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgGetIFillLockBytesOnFile`

**Kind:** `Function` | **Ordinal:** `1323` | **RVA:** `0x4B7E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-stggetifilllockbytesonfile)

[The StgGetIFillLockBytesOnFile function is obsolete. The following information is provided to support versions of Windows prior to Windows 2000.] The StgGetIFillLockBytesOnFile function opens a wrapper object on a temporary file.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgGetIFillLockBytesOnFile`
- **Signature:** `std::int32_t CBNT_WINAPI StgGetIFillLockBytesOnFile(const wchar_t* pwcsName, void** ppflb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the null-terminated unicode string name of the file for which a wrapper object is created. |
| 1 | `ppflb` | `void**` | `out` | `8/4B` | A pointer to IFillLockBytes * pointer variable that receives the interface pointer to the new byte array wrapper object. |

- **Returns:** This function supports the standard return values E_OUTOFMEMORY, E_UNEXPECTED, E_INVALIDARG, and E_FAIL, in addition to the following: The StgGetIFillLockBytesOnFile function can also return any file system errors.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `E_INVALIDARG`, `E_FAIL`
```cpp
void* ppflbOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgGetIFillLockBytesOnFile(L"", &ppflbOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgGetIFillLockBytesOnILockBytes`

**Kind:** `Function` | **Ordinal:** `1324` | **RVA:** `0x4B800` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-stggetifilllockbytesonilockbytes)

[The StgGetIFillLockBytesOnILockBytes function is obsolete and the following information is provided for versions of Windows prior to Windows 2000.] Creates a new wrapper object on a byte array object provided by the caller.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgGetIFillLockBytesOnILockBytes`
- **Signature:** `std::int32_t CBNT_WINAPI StgGetIFillLockBytesOnILockBytes(void* pilb, void** ppflb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pilb` | `void*` | `in` | `8/4B` | Pointer to an existing byte array object. |
| 1 | `ppflb` | `void**` | `out` | `8/4B` | Pointer to IFillLockBytes pointer variable that receives the interface pointer to the new byte array wrapper object. |

- **Returns:** This function supports the standard return values E_UNEXPECTED and E_FAIL, as well as the following:
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `E_FAIL`
```cpp
void* ppflbOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgGetIFillLockBytesOnILockBytes(nullptr, &ppflbOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgIsStorageFile`

**Kind:** `Function` | **Ordinal:** `1325` | **RVA:** `0x4B820` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgisstoragefile)

The StgIsStorageFile function indicates whether a particular disk file contains a storage object.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgIsStorageFile`
- **Callers (7 across corpus):** `dskquoui!DetailsView::Importer::Import`, `mfc140!COleDocument::OnOpenDocument`, `mfc140d!COleDocument::OnOpenDocument`, `mfc140u!COleDocument::OnOpenDocument`, `mfc140ud!COleDocument::OnOpenDocument`, `quartz!CFilterGraph::RenderFileTryStg`
- **Signature:** `std::int32_t CBNT_WINAPI StgIsStorageFile(const wchar_t* pwcsName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | Pointer to the null-terminated Unicode string name of the disk file to be examined. The pwcsName parameter is passed uninterpreted to the underlying file system. |

- **Returns:** StgIsStorageFile function can also return any file system errors or system errors wrapped in an HRESULT . See Error Handling Strategies and Handling Unknown Errors
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStgIsStorageFile(L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgIsStorageILockBytes`

**Kind:** `Function` | **Ordinal:** `1326` | **RVA:** `0x4B840` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgisstorageilockbytes)

The StgIsStorageILockBytes function indicates whether the specified byte array contains a storage object.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgIsStorageILockBytes`
- **Callers (4 across corpus):** `mfc140d!COleClientItem::ReadItemFlat`, `mfc140d!COleClientItem::WriteItemFlat`, `mfc140ud!COleClientItem::ReadItemFlat`, `mfc140ud!COleClientItem::WriteItemFlat`
- **Signature:** `std::int32_t CBNT_WINAPI StgIsStorageILockBytes(void* plkbyt)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plkbyt` | `void*` | `in` | `8/4B` | ILockBytes pointer to the byte array to be examined. |

- **Returns:** This function can also return any file system errors, or system errors wrapped in an HRESULT , or ILockBytes interface error return values. See Error Handling Strategies and Handling Unknown Errors
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStgIsStorageILockBytes(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenAsyncDocfileOnIFillLockBytes`

**Kind:** `Function` | **Ordinal:** `1327` | **RVA:** `0x4B860` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-stgopenasyncdocfileonifilllockbytes)

[The StgOpenAsyncDocfileOnIFillLockBytes function is obsolete. The following information is provided to support versions of Windows prior to Windows 2000.] The StgOpenAsyncDocfileOnIFillLockBytes opens an existing root asynchronous storage object on a byte-array wrapper object provided by the caller.

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgOpenAsyncDocfileOnIFillLockBytes`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenAsyncDocfileOnIFillLockBytes(void* pflb, std::uint32_t grfMode, std::uint32_t asyncFlags, void** ppstgOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pflb` | `void*` | `in` | `8/4B` | A IFillLockBytes pointer to the byte-array wrapper object that contains the storage object to be opened. |
| 1 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the access mode to use to open the storage object. The most common access mode, taken from STGM Constants , is STGM_READ. |
| 2 | `asyncFlags` | `std::uint32_t` | `in` | `4/4B` | A value that indicates whether a connection point on a storage is inherited by its substorages and streams. ASYNC_MODE_COMPATIBILITY indicates that the connection point is inherited; ASYNC_MODE_DEFAULT indicates that the connection point is not inherited. |
| 3 | `ppstgOpen` | `void**` | `out` | `8/4B` | A pointer to IStorage * pointer variable that receives the interface pointer to the root asynchronous storage object. |

- **Returns:** This function supports the standard return values E_OUTOFMEMORY, E_UNEXPECTED, E_INVALIDARG, and E_FAIL, as well as the following:
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `E_INVALIDARG`, `E_FAIL`
```cpp
void* ppstgOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenAsyncDocfileOnIFillLockBytes(nullptr, 0U, 0U, &ppstgOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenPropStg`

**Kind:** `Function` | **Ordinal:** `1328` | **RVA:** `0x4B880` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgopenpropstg)

The StgOpenPropStg function opens a specified property set in a specified storage or stream object. The property set supplies the system-provided, stand-alone implementation of the IPropertyStorage interface.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgOpenPropStg`
- **Callers (2 across corpus):** `wiaservc!CWiaPropStg::CopyRWStreamProps`, `wiaservc!CWiaPropStg::SetPropertyStream`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenPropStg(void* pUnk, const void* fmtid, std::uint32_t grfFlags, std::uint32_t dwReserved, void** ppPropStg)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | The interface pointer for IUnknown interface on the storage or stream object that contains the requested property set object. |
| 1 | `fmtid` | `const void*` | `in` | `8/4B` | The FMTID of the property set to be opened. |
| 2 | `grfFlags` | `std::uint32_t` | `in` | `4/4B` | The values from PROPSETFLAG Constants . |
| 3 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use; must be zero. |
| 4 | `ppPropStg` | `void**` | `out` | `8/4B` | A pointer to an IPropertyStorage * pointer variable that receives the interface pointer to the requested property set. |

- **Returns:** This function supports the standard return values E_INVALIDARG and E_UNEXPECTED, in addition to the following:
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
void* ppPropStgOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenPropStg(nullptr, nullptr, 0U, 0U, &ppPropStgOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenStorage`

**Kind:** `Function` | **Ordinal:** `1329` | **RVA:** `0x38C30` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgopenstorage)

The StgOpenStorage function opens an existing root storage object in the file system.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgOpenStorage`
- **Callers (17 across corpus):** `dskquoui!DetailsView::Importer::Import`, `mfc140!COleDocument::OnOpenDocument`, `mfc140d!COleDocument::OnOpenDocument`, `mfc140u!COleDocument::OnOpenDocument`, `mfc140ud!COleDocument::OnOpenDocument`, `mmcshext!sub_180008EEC`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenStorage(const wchar_t* pwcsName, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the path of the null -terminated Unicode string file that contains the storage object to open. This parameter is ignored if the pstgPriority parameter is not NULL . |
| 1 | `pstgPriority` | `void*` | `in` | `8/4B` | A pointer to the IStorage interface that should be NULL . If not NULL , this parameter is used as described below in the Remarks section. |
| 2 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the access mode to use to open the storage object. |
| 3 | `snbExclude` | `const wchar_t* const*` | `in` | `8/4B` | If not NULL , pointer to a block of elements in the storage to be excluded as the storage object is opened. The exclusion occurs regardless of whether a snapshot copy happens on the open. Can be NULL . |
| 4 | `reserved` | `std::uint32_t` | `in` | `4/4B` | Indicates reserved for future use; must be zero. |
| 5 | `ppstgOpen` | `void**` | `out` | `8/4B` | A pointer to a IStorage * pointer variable that receives the interface pointer to the opened storage. |

- **Returns:** The StgOpenStorage function can also return any file system errors or system errors wrapped in an HRESULT . For more information, see Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppstgOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenStorage(L"", nullptr, 0U, nullptr, 0U, &ppstgOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenStorageEx`

**Kind:** `Function` | **Ordinal:** `1330` | **RVA:** `0x38690` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgopenstorageex)

The StgOpenStorageEx function opens an existing root storage object in the file system.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgOpenStorageEx`
- **Callers (15 across corpus):** `certenroll!myPolicyCacheWriteFile`, `docprop!sub_1800020F0`, `docprop!sub_180002A9C`, `msfeeds!sub_1800107F0`, `msfeeds!sub_1800112E0`, `msfeeds!sub_18001161C`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenStorageEx(const wchar_t* pwcsName, std::uint32_t grfMode, std::uint32_t stgfmt, std::uint32_t grfAttrs, void* pStgOptions, void* pSecurityDescriptor, const GUID* riid, void** ppObjectOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwcsName` | `const wchar_t*` | `in` | `8/4B` | A pointer to the path of the null-terminated Unicode string file that contains the storage object. |
| 1 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the access mode to open the new storage object. For more information, see STGM Constants . |
| 2 | `stgfmt` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the storage file format. For more information, see the STGFMT enumeration. |
| 3 | `grfAttrs` | `std::uint32_t` | `in` | `4/4B` | A value that depends upon the value of the stgfmt parameter. STGFMT_DOCFILE must be zero (0) or FILE_FLAG_NO_BUFFERING . |
| 4 | `pStgOptions` | `void*` | `inout` | `8/4B` | A pointer to an STGOPTIONS structure that contains data about the storage object opened. |
| 5 | `pSecurityDescriptor` | `void*` | `in` | `8/4B` | Reserved; must be zero. |
| 6 | `riid` | `const GUID*` | `in` | `8/4B` | A value that specifies the GUID of the interface pointer to return. Can also be the header-specified value for IID_IStorage to obtain the IStorage interface or for IID_IPropertySetStorage to obtain the IPropertySetStorage interface. |
| 7 | `ppObjectOpen` | `void**` | `out` | `8/4B` | The address of an interface pointer variable that receives a pointer for an interface on the storage object opened; contains NULL if operation failed. |

- **Returns:** This function can also return any file system errors or system errors wrapped in an HRESULT . For more information, see Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppObjectOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenStorageEx(L"", 0U, 0U, 0U, nullptr, nullptr, nullptr, &ppObjectOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenStorageOnHandle`

**Kind:** `Function` | **Ordinal:** `1331` | **RVA:** `0x4B8A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Opens a handle or reference to storage on handle within the COM structured storage; delegates to `coml2!StgOpenStorageOnHandle`.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgOpenStorageOnHandle`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenStorageOnHandle(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, const void* riid, void** ppObjectOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 2 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 3 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 4 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 5 | `ppObjectOpen` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned object open. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppObjectOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenStorageOnHandle(0ULL, 0ULL, 0ULL, 0ULL, nullptr, &ppObjectOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgOpenStorageOnILockBytes`

**Kind:** `Function` | **Ordinal:** `1332` | **RVA:** `0x3B5D0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgopenstorageonilockbytes)

The StgOpenStorageOnILockBytes function opens an existing storage object that does not reside in a disk file, but instead has an underlying byte array provided by the caller.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgOpenStorageOnILockBytes`
- **Callers (18 across corpus):** `ieframe!CAsyncStorage::_Open`, `mfc140!COleControlSite::CreateOrLoad`, `mfc140!COleDocument::OnLoadDocumentFromStream`, `mfc140!COleClientItem::ReadItemFlat`, `mfc140d!COleControlSite::CreateOrLoad`, `mfc140d!COleDocument::OnLoadDocumentFromStream`
- **Signature:** `std::int32_t CBNT_WINAPI StgOpenStorageOnILockBytes(void* plkbyt, void* pstgPriority, std::uint32_t grfMode, const wchar_t* const* snbExclude, std::uint32_t reserved, void** ppstgOpen)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `plkbyt` | `void*` | `in` | `8/4B` | ILockBytes pointer to the underlying byte array object that contains the storage object to be opened. |
| 1 | `pstgPriority` | `void*` | `in` | `8/4B` | A pointer to the IStorage interface that should be NULL . If not NULL , this parameter is used as described below in the Remarks section. |
| 2 | `grfMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the access mode to use to open the storage object. For more information, see STGM Constants and the Remarks section below. |
| 3 | `snbExclude` | `const wchar_t* const*` | `in` | `8/4B` | Can be NULL . If not NULL , this parameter points to a block of elements in this storage that are to be excluded as the storage object is opened. This exclusion occurs independently of whether a snapshot copy happens on the open. |
| 4 | `reserved` | `std::uint32_t` | `in` | `4/4B` | Indicates reserved for future use; must be zero. |
| 5 | `ppstgOpen` | `void**` | `out` | `8/4B` | Points to the location of an IStorage pointer to the opened storage on successful return. |

- **Returns:** The StgOpenStorageOnILockBytes function can also return any file system errors, or system errors wrapped in an HRESULT , or ILockBytes interface error return values. See Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppstgOpenOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeStgOpenStorageOnILockBytes(nullptr, nullptr, 0U, nullptr, 0U, &ppstgOpenOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StgPropertyLengthAsVariant`

**Kind:** `Function` | **Ordinal:** `1333` | **RVA:** `0x4B8C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/propapi/nf-propapi-stgpropertylengthasvariant)

The StgPropertyLengthAsVariant function examines a SERIALIZEDPROPERTYVALUE and returns the amount of memory that this property would occupy as a PROPVARIANT .

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `coml2!StgPropertyLengthAsVariant`
- **Signature:** `std::uint32_t CBNT_WINAPI StgPropertyLengthAsVariant(const void* pProp, std::uint32_t cbProp, std::uint16_t codePage, std::uint8_t bReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProp` | `const void*` | `in` | `8/4B` | A pointer to a SERIALIZEDPROPERTYVALUE . |
| 1 | `cbProp` | `std::uint32_t` | `in` | `4/4B` | The size of the pProp buffer in bytes. |
| 2 | `codePage` | `std::uint16_t` | `in` | `2/2B` | A property set code page. |
| 3 | `bReserved` | `std::uint8_t` | `in` | `1/1B` | Reserved. Must be 0. |

- **Returns:** Returns the amount of memory the property would occupy as a PROPVARIANT .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStgPropertyLengthAsVariant(nullptr, 0U, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!StgSetTimes`

**Kind:** `Function` | **Ordinal:** `1334` | **RVA:** `0x4B8E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-stgsettimes)

The StgSetTimes function sets the creation, access, and modification times of the indicated file, if supported by the underlying file system.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!StgSetTimes`
- **Signature:** `std::int32_t CBNT_WINAPI StgSetTimes(const wchar_t* name, const FILETIME* pctime, const FILETIME* patime, const FILETIME* pmtime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `name` | `const wchar_t*` | `in` | `8/4B` | Pointer to the name of the file to be changed. |
| 1 | `pctime` | `const FILETIME*` | `in` | `8/4B` | Pointer to the new value for the creation time. |
| 2 | `patime` | `const FILETIME*` | `in` | `8/4B` | Pointer to the new value for the access time. |
| 3 | `pmtime` | `const FILETIME*` | `in` | `8/4B` | Pointer to the new value for the modification time. |

- **Returns:** The StgSetTimes function can also return any file system errors or system errors wrapped in an HRESULT . See Error Handling Strategies and Handling Unknown Errors .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStgSetTimes(L"", nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StringFromCLSID`

**Kind:** `Forwarded` | **Ordinal:** `1335` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.StringFromCLSID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromclsid)

Converts a CLSID into a string of printable characters. Different CLSIDs always convert to different strings. (Forwarded directly from `ole32!StringFromCLSID` to `api-ms-win-core-com-l1-1-0.StringFromCLSID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!StringFromCLSID`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!StringFromCLSID`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromCLSID(const GUID* rclsid, void* outStr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The CLSID to be converted. |
| 1 | `outStr` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives a pointer to the resulting string. The string that represents rclsid includes enclosing braces. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `EINVAL`, `ERANGE`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStringFromCLSID(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StringFromGUID2`

**Kind:** `Forwarded` | **Ordinal:** `1336` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.StringFromGUID2` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromguid2)

Converts a globally unique identifier (GUID) into a string of printable characters. (Forwarded directly from `ole32!StringFromGUID2` to `api-ms-win-core-com-l1-1-0.StringFromGUID2`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!StringFromGUID2`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!StringFromGUID2`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromGUID2(const GUID* rguid, wchar_t* str, std::int32_t cchMax)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguid` | `const GUID*` | `in` | `8/4B` | The GUID to be converted. |
| 1 | `str` | `wchar_t*` | `out` | `8/4B` | A pointer to a caller-allocated string variable to receive the resulting string. The string that represents rguid includes enclosing braces. |
| 2 | `cchMax` | `std::int32_t` | `in` | `4/4B` | The number of characters available in the lpsz buffer. |

- **Returns:** If the function succeeds, the return value is the number of characters in the returned string, including the null terminator. If the buffer is too small to contain the string, the return value is 0.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t strBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeStringFromGUID2(nullptr, strBuf, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!StringFromIID`

**Kind:** `Forwarded` | **Ordinal:** `1337` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-l1-1-0.StringFromIID` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromiid)

Converts an interface identifier into a string of printable characters. (Forwarded directly from `ole32!StringFromIID` to `api-ms-win-core-com-l1-1-0.StringFromIID`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!StringFromIID`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!StringFromIID`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromIID(const GUID* rclsid, wchar_t** outStr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const GUID*` | `in` | `8/4B` | The interface identifier to be converted. |
| 1 | `outStr` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives a pointer to the resulting string. The string that represents rclsid includes enclosing braces. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeStringFromIID(const GUID* rclsid, wchar_t** outStr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!UpdateDCOMSettings`

**Kind:** `Forwarded` | **Ordinal:** `1338` | **CC:** `stdcall` | **x86 stack:** `0B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.UpdateDCOMSettings`

Updates dcom settings within the Modern COM/WinRT runtime; delegates to `combase!GetCatalogHelper`, `combase!CRpcResolver::GetConnection`, `rpcrt4!NdrClientCall2`, `combase!CRpcResolver::RetryRPC`. (Forwarded directly from `ole32!UpdateDCOMSettings` to `api-ms-win-core-com-private-l1-1-1.UpdateDCOMSettings`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!UpdateDCOMSettings`; Marshals arguments over RPC client stub (`NdrClientCall*`).
- **Direct Callees:** `combase!UpdateDCOMSettings`
- **Signature:** `void CBNT_WINAPI UpdateDCOMSettings()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeUpdateDCOMSettings(); !res.has_value()) { /* handle load error */ }
```

### `ole32!UpdateProcessTracing`

**Kind:** `Forwarded` | **Ordinal:** `1339` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `api-ms-win-core-com-private-l1-1-1.UpdateProcessTracing`

Updates process tracing within the Modern COM/WinRT runtime; delegates to `combase!CRpcResolver::ControlTracingForProcess`. (Forwarded directly from `ole32!UpdateProcessTracing` to `api-ms-win-core-com-private-l1-1-1.UpdateProcessTracing`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!UpdateProcessTracing`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `combase!UpdateProcessTracing`
- **Signature:** `std::int32_t CBNT_WINAPI UpdateProcessTracing(std::uint32_t flags, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeUpdateProcessTracing(0U, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!UtConvertDvtd16toDvtd32`

**Kind:** `Function` | **Ordinal:** `1340` | **RVA:** `0xAC6A0` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes OLE/COM runtime `ut convert dvtd16to dvtd32` operation in `ole32.dll`; delegates to `kernelbase!AreFileApisANSI`, `ucrtbase!memset`, `kernelbase!MultiByteToWideChar`, `ucrtbase!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!AreFileApisANSI`, `ucrtbase!memset`, `kernelbase!MultiByteToWideChar`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `ole32!Convert10TargetDevice`, `ole32!UtReadOlePresStmHeader`
- **Signature:** `std::int32_t CBNT_WINAPI UtConvertDvtd16toDvtd32(std::uint16_t* outputWords, std::int32_t* outInt, wchar_t* dst)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 1 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 2 | `dst` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for dst. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
std::int32_t outIntVal{};
wchar_t dstBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeUtConvertDvtd16toDvtd32(nullptr, &outIntVal, dstBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!UtConvertDvtd32toDvtd16`

**Kind:** `Function` | **Ordinal:** `1341` | **RVA:** `0xAC910` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes OLE/COM runtime `ut convert dvtd32to dvtd16` operation in `ole32.dll`; delegates to `kernelbase!AreFileApisANSI`, `ucrtbase!memset`, `kernelbase!WideCharToMultiByte`, `ucrtbase!memmove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!AreFileApisANSI`, `ucrtbase!memset`, `kernelbase!WideCharToMultiByte`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `ole32!Convert20TargetDevice`, `ole32!UtWriteOlePresStmHeader`
- **Signature:** `std::int32_t CBNT_WINAPI UtConvertDvtd32toDvtd16(void* ptd, std::int32_t* outInt, char* dst)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ptd` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ptd storage. |
| 1 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 2 | `dst` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for dst. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_5`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::int32_t outIntVal{};
char dstBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeUtConvertDvtd32toDvtd16(nullptr, &outIntVal, dstBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!UtGetDvtd16Info`

**Kind:** `Function` | **Ordinal:** `1342` | **RVA:** `0xACC20` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes OLE/COM runtime `ut get dvtd16 info` operation in `ole32.dll`; invoked by `ole32!Convert10TargetDevice`, `ole32!UtReadOlePresStmHeader`.

- **Internal Behavior / Modes:** Executes 10 conditional branch(es) and 3 loop(s) across ~98 decompiled lines.
- **Callers (2 across corpus):** `ole32!Convert10TargetDevice`, `ole32!UtReadOlePresStmHeader`
- **Signature:** `std::int32_t CBNT_WINAPI UtGetDvtd16Info(std::uintptr_t contextValue, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeUtGetDvtd16Info(0ULL, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!UtGetDvtd32Info`

**Kind:** `Function` | **Ordinal:** `1343` | **RVA:** `0xACD90` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes OLE/COM runtime `ut get dvtd32 info` operation in `ole32.dll`; delegates to `ole32!safe_lstrlenW`.

- **Internal Behavior / Modes:** Executes 10 conditional branch(es) and 0 loop(s) across ~94 decompiled lines.
- **Direct Callees:** `ole32!safe_lstrlenW`
- **Callers (2 across corpus):** `ole32!Convert20TargetDevice`, `ole32!UtWriteOlePresStmHeader`
- **Signature:** `std::int32_t CBNT_WINAPI UtGetDvtd32Info(void* ptd, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ptd` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ptd storage. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::Ole32::InvokeUtGetDvtd32Info(nullptr, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserFree`

**Kind:** `Forwarded` | **Ordinal:** `1344` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserFree`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `WdtpInterfacePointer` handle/value; invoked by `combase!WdtpInterfacePointer_UserFree64`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserFree` to `COMBASE.WdtpInterfacePointer_UserFree`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserFree`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserFree`
- **Signature:** `void CBNT_WINAPI WdtpInterfacePointer_UserFree(void* iUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!WdtpInterfacePointer_UserFree64`

**Kind:** `Forwarded` | **Ordinal:** `1345` | **CC:** `stdcall` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserFree64`

MIDL user-marshal helper in `combase.dll` that releases unmarshaled resources owned by a `WdtpInterfacePointer` handle/value (64-bit NDR64 transfer syntax); invoked by `combase!WdtpInterfacePointer_UserFree64`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserFree64` to `COMBASE.WdtpInterfacePointer_UserFree64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserFree64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserFree64`
- **Signature:** `void CBNT_WINAPI WdtpInterfacePointer_UserFree64(void* iUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserFree64(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ole32!WdtpInterfacePointer_UserMarshal`

**Kind:** `Forwarded` | **Ordinal:** `1346` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserMarshal`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `WdtpInterfacePointer` handle/value; delegates to `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!CBaseMarshalingStreamOnBuffer::CBaseMarshalingStreamOnBu`, `combase!CoMarshalInterface`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserMarshal` to `COMBASE.WdtpInterfacePointer_UserMarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserMarshal`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserMarshal(std::uint32_t* pFlags, std::uint32_t dwDestContext, std::uint8_t* pContext, void* pUnk, void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `dwDestContext` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dest context. |
| 2 | `pContext` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing context storage. |
| 3 | `pUnk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unk storage. |
| 4 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t pFlagsVal{};
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserMarshal(&pFlagsVal, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserMarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1347` | **CC:** `stdcall` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserMarshal64`

MIDL user-marshal helper in `combase.dll` that serializes into an NDR wire buffer a `WdtpInterfacePointer` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!wil::details::FeatureImpl<...>::__private_IsEnabled`, `combase!CBaseMarshalingStreamOnBuffer::CBaseMarshalingStreamOnBu`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserMarshal64` to `COMBASE.WdtpInterfacePointer_UserMarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserMarshal64`; Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserMarshal64(void* uSER_MARSHAL_CB, std::uint32_t wireBuffer, std::uint8_t* userObject, void* iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `wireBuffer` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying wire buffer. |
| 2 | `userObject` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing user object storage. |
| 3 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 4 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserMarshal64(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserSize`

**Kind:** `Forwarded` | **Ordinal:** `1348` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserSize`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `WdtpInterfacePointer` handle/value; delegates to `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserSize` to `COMBASE.WdtpInterfacePointer_UserSize`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserSize`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserSize`
- **Signature:** `std::uintptr_t CBNT_WINAPI WdtpInterfacePointer_UserSize(std::uintptr_t rpcFlags, std::uint8_t dwDestCtx, std::uint32_t userObject, void* pUnk, void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rpcFlags` | `std::uintptr_t` | `in` | `8/4B` | Bitmask or mode selector (`std::uintptr_t`) controlling rpc flags behavior. |
| 1 | `dwDestCtx` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying dest ctx. |
| 2 | `userObject` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying user object. |
| 3 | `pUnk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unk storage. |
| 4 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserSize(0ULL, 0U, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserSize64`

**Kind:** `Forwarded` | **Ordinal:** `1349` | **CC:** `stdcall` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserSize64`

MIDL user-marshal helper in `combase.dll` that computes the NDR wire buffer size required to serialize a `WdtpInterfacePointer` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!SafeIntExceptionHandler<...>::SafeIntOnOverflow`, `combase!AdditionHelper<...>::AdditionThrow<SafeIntExceptionHandl`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserSize64` to `COMBASE.WdtpInterfacePointer_UserSize64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserSize64`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI WdtpInterfacePointer_UserSize64(void* uSER_MARSHAL_CB, std::uint32_t wireSize, std::uint32_t userObject, void* iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `wireSize` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of wire size. |
| 2 | `userObject` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying user object. |
| 3 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 4 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserSize64(nullptr, 0U, 0U, nullptr, nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserUnmarshal`

**Kind:** `Forwarded` | **Ordinal:** `1350` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserUnmarshal`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `WdtpInterfacePointer` handle/value; delegates to `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserUnmarshal` to `COMBASE.WdtpInterfacePointer_UserUnmarshal`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserUnmarshal`; Executes 1 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserUnmarshal`
- **Signature:** `const std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserUnmarshal(void* pContext, const std::uint8_t* pBuffer, void** ppIf, void* IId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `pBuffer` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying buffer input data. |
| 2 | `ppIf` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned if. |
| 3 | `IId` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing i id storage. |

- **Returns:** `const std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* ppIfOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserUnmarshal(nullptr, nullptr, &ppIfOut, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!WdtpInterfacePointer_UserUnmarshal64`

**Kind:** `Forwarded` | **Ordinal:** `1351` | **CC:** `stdcall` | **Forwards to:** `COMBASE.WdtpInterfacePointer_UserUnmarshal64`

MIDL user-marshal helper in `combase.dll` that deserializes from an NDR wire buffer a `WdtpInterfacePointer` handle/value (64-bit NDR64 transfer syntax); delegates to `combase!CUserMarshalInfo::CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`. (Forwarded directly from `ole32!WdtpInterfacePointer_UserUnmarshal64` to `COMBASE.WdtpInterfacePointer_UserUnmarshal64`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `combase!WdtpInterfacePointer_UserUnmarshal64`; Executes 1 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.
- **Direct Callees:** `combase!WdtpInterfacePointer_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserUnmarshal64(void* uSER_MARSHAL_CB, std::uint8_t* wireBuffer, void** iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `wireBuffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing wire buffer storage. |
| 2 | `iUnknown` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned unknown. |
| 3 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
void* iUnknownOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeWdtpInterfacePointer_UserUnmarshal64(nullptr, nullptr, &iUnknownOut, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `ole32!WriteClassStg`

**Kind:** `Function` | **Ordinal:** `1352` | **RVA:** `0x44190` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-writeclassstg)

The WriteClassStg function stores the specified class identifier (CLSID) in a storage object.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!WriteClassStg`
- **Callers (11 across corpus):** `mfc140!COleClientItem::ConvertTo`, `mfc140!COleLinkingDoc::SaveToStorage`, `mfc140d!COleLinkingDoc::SaveToStorage`, `mfc140d!_AfxOleDoConvert`, `mfc140u!COleClientItem::ConvertTo`, `mfc140u!COleLinkingDoc::SaveToStorage`
- **Signature:** `std::int32_t CBNT_WINAPI WriteClassStg(void* pStg, const GUID* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStg` | `void*` | `in` | `8/4B` | IStorage pointer to the storage object that gets a new CLSID. |
| 1 | `rclsid` | `const GUID*` | `in` | `8/4B` | Pointer to the CLSID to be stored with the object. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWriteClassStg(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WriteClassStm`

**Kind:** `Function` | **Ordinal:** `1353` | **RVA:** `0x3C740` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/coml2api/nf-coml2api-writeclassstm)

The WriteClassStm function stores the specified CLSID in the stream.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `coml2!WriteClassStm`
- **Callers (21 across corpus):** `atl!ATL::CComVariant::WriteToStream`, `cic!ATL::CComVariant::WriteToStream`, `clbcatq!VariantWriteToStream`, `comsnap!sub_180012C28`, `ieframe!ATL::CComVariant::WriteToStream`, `itircl!sub_18000C450`
- **Signature:** `std::int32_t CBNT_WINAPI WriteClassStm(void* pStm, const GUID* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | IStream pointer to the stream into which the CLSID is to be written. |
| 1 | `rclsid` | `const GUID*` | `in` | `8/4B` | Specifies the CLSID to write to the stream. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWriteClassStm(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WriteFmtUserTypeStg`

**Kind:** `Function` | **Ordinal:** `1354` | **RVA:** `0x2E330` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ole2/nf-ole2-writefmtusertypestg)

The WriteFmtUserTypeStg function writes a clipboard format and user type to the storage object.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ole32!IsValidInterface`, `ole32!ReadCompObjStm`, `coml2!ReadClassStg`, `combase!ProgIDFromCLSID`, `ole32!CStmBufWrite::CreateStream`, `ole32!CompObjStmData::~CompObjStmData`, `combase!CoTaskMemFree`, `ole32!ANSIStrToStm`, `ole32!WriteStringStream`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (18 across corpus):** `edgehtml!CServer::Save`, `mfc140!COleClientItem::ConvertTo`, `mfc140d!_AfxOleDoConvert`, `mfc140u!COleClientItem::ConvertTo`, `mfc140ud!_AfxOleDoConvert`, `mfc42!_AfxOleDoConvert`
- **Signature:** `std::int32_t CBNT_WINAPI WriteFmtUserTypeStg(void* pstg, std::uint16_t cf, wchar_t* userType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | IStorage pointer to the storage object where the information is to be written. |
| 1 | `cf` | `std::uint16_t` | `in` | `2/2B` | Specifies the clipboard format that describes the structure of the native area of the storage object. |
| 2 | `userType` | `wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated Unicode string that specifies the object's current user type. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
wchar_t userTypeBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeWriteFmtUserTypeStg(nullptr, 0U, userTypeBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WriteOleStg`

**Kind:** `Function` | **Ordinal:** `1355` | **RVA:** `0x7CE10` | **CC:** `stdcall` | **x86 stack:** `16B`

Writes ole stg within the OLE/COM runtime; delegates to `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!WriteOleStgEx`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `ole32!IsValidPtrOut`, `ole32!IsValidInterface`, `ole32!WriteOleStgEx`
- **Callers (3 across corpus):** `ole32!CDefObject::InitNew`, `ole32!CDefObject::Load`, `ole32!wCreateStgAroundNative`
- **Signature:** `std::int32_t CBNT_WINAPI WriteOleStg(void* pstg, void* pOleObj, std::uintptr_t contextValue, void** pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pstg storage. |
| 1 | `pOleObj` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ole obj storage. |
| 2 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 3 | `pv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned pv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* pvOut = nullptr;
const auto res = CbNt::Layers::Ole32::InvokeWriteOleStg(nullptr, nullptr, 0ULL, &pvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WriteStorageProperties`

**Kind:** `Function` | **Ordinal:** `835` | **RVA:** `0xC69B0` | **CC:** `stdcall` | **x86 stack:** `16B`

Writes storage properties within the OLE/COM runtime; delegates to `coml2!WriteClassStg`, `ole32!WriteFmtUserTypeStg`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Direct Callees:** `coml2!WriteClassStg`, `ole32!WriteFmtUserTypeStg`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `oleaut32!GenericTypeLibOLE::SaveOrCopyChanges`
- **Signature:** `std::int32_t CBNT_WINAPI WriteStorageProperties(void* storage, const void* classId, std::uint16_t format, wchar_t* userType)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `storage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing storage storage. |
| 1 | `classId` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying class id input data. |
| 2 | `format` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying format. |
| 3 | `userType` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for user type. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
wchar_t userTypeBuf[64]{};
const auto res = CbNt::Layers::Ole32::InvokeWriteStorageProperties(nullptr, nullptr, 0U, userTypeBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ole32!WriteStringStream`

**Kind:** `Function` | **Ordinal:** `1356` | **RVA:** `0x2EAC0` | **CC:** `stdcall` | **x86 stack:** `8B`

Writes string stream within the OLE/COM runtime; delegates to `ole32!CStmBufWrite::Write`, `ole32!safe_lstrlenW`, `ucrtbase!memmove`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ole32!CStmBufWrite::Write`, `ole32!safe_lstrlenW`, `ucrtbase!memmove`
- **Callers (1 across corpus):** `ole32!WriteFmtUserTypeStg`
- **Signature:** `std::int32_t CBNT_WINAPI WriteStringStream(void* context, const wchar_t* src)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `src` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying src. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::Ole32::InvokeWriteStringStream(nullptr, L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```
