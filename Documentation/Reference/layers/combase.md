# CBNT Tier 3 `combase.dll` Reference (`ComBaseExports.h` — `608` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `combase.dll` (`CbNt::Layers::ComBase`).

**Total Documented Entries:** `608` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `combase!Ordinal_1`

**Kind:** `OrdinalOnly` | **Ordinal:** `1` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_1`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_1()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_1(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_63`

**Kind:** `OrdinalOnly` | **Ordinal:** `63` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_63`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_63(std::uintptr_t param, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_63(0ULL, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_64`

**Kind:** `OrdinalOnly` | **Ordinal:** `64` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_64`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_64(std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_64(&outValueVal);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_65`

**Kind:** `OrdinalOnly` | **Ordinal:** `65` | **CC:** `stdcall` | **x86 stack:** `16B`

Undocumented ordinal-only routine (`Ordinal_65`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_65(void* context, void* context2, void* context3, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |
| 3 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_65(nullptr, nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_66`

**Kind:** `OrdinalOnly` | **Ordinal:** `66` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_66`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_66(std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_66(&outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_67`

**Kind:** `OrdinalOnly` | **Ordinal:** `67` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_67`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_67(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_67(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_68`

**Kind:** `OrdinalOnly` | **Ordinal:** `68` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_68`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_68(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_68(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_69`

**Kind:** `OrdinalOnly` | **Ordinal:** `69` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_69`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_69(void* context, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_69(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_70`

**Kind:** `OrdinalOnly` | **Ordinal:** `70` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_70`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_70()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_70();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_71`

**Kind:** `OrdinalOnly` | **Ordinal:** `71` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_71`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_71()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_71();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_79`

**Kind:** `OrdinalOnly` | **Ordinal:** `79` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_79`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_79(void* context, void* context2, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_79(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_80`

**Kind:** `OrdinalOnly` | **Ordinal:** `80` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_80`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_80(void* context, void* context2, wchar_t* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_80(nullptr, nullptr, bufferBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_81`

**Kind:** `OrdinalOnly` | **Ordinal:** `81` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_81`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_81(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_81(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_86`

**Kind:** `OrdinalOnly` | **Ordinal:** `86` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_86`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_86(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_86(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_87`

**Kind:** `OrdinalOnly` | **Ordinal:** `87` | **CC:** `stdcall` | **x86 stack:** `24B`

Undocumented ordinal-only routine (`Ordinal_87`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_87(void* context, std::uint32_t flags, const HANDLE* param, std::uint32_t flags2, std::uint32_t flags3, std::uint32_t flags4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `param` | `const HANDLE*` | `in` | `8/4B` | Read-only pointer (`const HANDLE*`) supplying param input data. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 4 | `flags3` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags3 behavior. |
| 5 | `flags4` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags4 behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_87(nullptr, 0U, nullptr, 0U, 0U, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_88`

**Kind:** `OrdinalOnly` | **Ordinal:** `88` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_88`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_88(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_88(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_90`

**Kind:** `OrdinalOnly` | **Ordinal:** `90` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_90`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_90(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_90(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_92`

**Kind:** `OrdinalOnly` | **Ordinal:** `92` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_92`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_92(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_92(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_93`

**Kind:** `OrdinalOnly` | **Ordinal:** `93` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_93`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_93(std::uintptr_t param, std::uint32_t flags, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_93(0ULL, 0U, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_95`

**Kind:** `OrdinalOnly` | **Ordinal:** `95` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_95`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_95()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_95(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_96`

**Kind:** `OrdinalOnly` | **Ordinal:** `96` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_96`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_96()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_96(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_97`

**Kind:** `OrdinalOnly` | **Ordinal:** `97` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_97`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_97()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_97();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_98`

**Kind:** `OrdinalOnly` | **Ordinal:** `98` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_98`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_98(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_98(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_99`

**Kind:** `OrdinalOnly` | **Ordinal:** `99` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_99`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_99()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_99(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_100`

**Kind:** `OrdinalOnly` | **Ordinal:** `100` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_100`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_100(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_100(0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_101`

**Kind:** `OrdinalOnly` | **Ordinal:** `101` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_101`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_101()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_101(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_102`

**Kind:** `OrdinalOnly` | **Ordinal:** `102` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_102`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_102()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_102(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_103`

**Kind:** `OrdinalOnly` | **Ordinal:** `103` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_103`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_103(char* ansiBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ansiBuffer` | `char*` | `inout` | `8/4B` | Pointer to a writable narrow character buffer for ansi buffer. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    char ansiBufferBuf[64]{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_103(ansiBufferBuf); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_104`

**Kind:** `OrdinalOnly` | **Ordinal:** `104` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_104`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_104()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_104(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_110`

**Kind:** `OrdinalOnly` | **Ordinal:** `110` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_110`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_110(void* messageDispatcher)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `messageDispatcher` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message dispatcher storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_110(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_111`

**Kind:** `OrdinalOnly` | **Ordinal:** `111` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_111`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_111()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_111(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_112`

**Kind:** `OrdinalOnly` | **Ordinal:** `112` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_112`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_112(const void* inputBuffer, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_112(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_120`

**Kind:** `OrdinalOnly` | **Ordinal:** `120` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_120`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_120(void* shutdownCallback, std::uint64_t* outApartmentIdentifier, void** outRegCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `shutdownCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing shutdown callback storage. |
| 1 | `outApartmentIdentifier` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out apartment identifier on output. |
| 2 | `outRegCookie` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out reg cookie. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t outApartmentIdentifierVal{};
void* outRegCookieOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_120(nullptr, &outApartmentIdentifierVal, &outRegCookieOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_121`

**Kind:** `OrdinalOnly` | **Ordinal:** `121` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_121`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_121(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_121(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_122`

**Kind:** `OrdinalOnly` | **Ordinal:** `122` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_122`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_122(std::uint64_t* param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t paramVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_122(&paramVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_123`

**Kind:** `OrdinalOnly` | **Ordinal:** `123` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_123`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_123(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_123(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_124`

**Kind:** `OrdinalOnly` | **Ordinal:** `124` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_124`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_124(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_124(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_125`

**Kind:** `OrdinalOnly` | **Ordinal:** `125` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_125`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_125(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_125(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_126`

**Kind:** `OrdinalOnly` | **Ordinal:** `126` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_126`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_126(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_126(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_127`

**Kind:** `OrdinalOnly` | **Ordinal:** `127` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_127`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_127(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_127(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_128`

**Kind:** `OrdinalOnly` | **Ordinal:** `128` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_128`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_128(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_128(0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_129`

**Kind:** `OrdinalOnly` | **Ordinal:** `129` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_129`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_129(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_129(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_130`

**Kind:** `OrdinalOnly` | **Ordinal:** `130` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_130`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_130(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_130(0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_133`

**Kind:** `OrdinalOnly` | **Ordinal:** `133` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_133`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_133(std::int32_t priority)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `priority` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying priority. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_133(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_134`

**Kind:** `OrdinalOnly` | **Ordinal:** `134` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_134`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_134()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_134();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_135`

**Kind:** `OrdinalOnly` | **Ordinal:** `135` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_135`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_135(void* context, void* context2, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_135(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_136`

**Kind:** `OrdinalOnly` | **Ordinal:** `136` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_136`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_136(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_136(&outPointerOut);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_137`

**Kind:** `OrdinalOnly` | **Ordinal:** `137` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_137`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_137()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_137(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_138`

**Kind:** `OrdinalOnly` | **Ordinal:** `138` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_138`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_138(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_138(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_139`

**Kind:** `OrdinalOnly` | **Ordinal:** `139` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_139`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_139(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_139(&outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_140`

**Kind:** `OrdinalOnly` | **Ordinal:** `140` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_140`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_140(void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_140(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_141`

**Kind:** `OrdinalOnly` | **Ordinal:** `141` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_141`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_141(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_141(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_142`

**Kind:** `OrdinalOnly` | **Ordinal:** `142` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_142`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_142(std::uintptr_t unused1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_142(0ULL); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_143`

**Kind:** `OrdinalOnly` | **Ordinal:** `143` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_143`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_143(void* context, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_143(nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_145`

**Kind:** `OrdinalOnly` | **Ordinal:** `145` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_145`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_145()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_145();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_146`

**Kind:** `OrdinalOnly` | **Ordinal:** `146` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_146`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_146(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_146(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_147`

**Kind:** `OrdinalOnly` | **Ordinal:** `147` | **CC:** `stdcall` | **x86 stack:** `16B`

Undocumented ordinal-only routine (`Ordinal_147`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_147(void* activatableClassId, std::uint64_t userContext, void** instance)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `activatableClassId` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing activatable class id storage. |
| 1 | `userContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying user context. |
| 2 | `instance` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned instance. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* instanceOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_147(nullptr, 0ULL, &instanceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_148`

**Kind:** `OrdinalOnly` | **Ordinal:** `148` | **CC:** `stdcall` | **x86 stack:** `20B`

Undocumented ordinal-only routine (`Ordinal_148`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_148(void* activatableClassId, std::uint64_t userContext, const GUID* iid, void** factory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `activatableClassId` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing activatable class id storage. |
| 1 | `userContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying user context. |
| 2 | `iid` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying iid input data. |
| 3 | `factory` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned factory. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* factoryOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_148(nullptr, 0ULL, nullptr, &factoryOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_149`

**Kind:** `OrdinalOnly` | **Ordinal:** `149` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_149`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_149(void* context, std::uint16_t wordValue, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `wordValue` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying word value. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_149(nullptr, 0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_150`

**Kind:** `OrdinalOnly` | **Ordinal:** `150` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_150`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_150()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_150(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_151`

**Kind:** `OrdinalOnly` | **Ordinal:** `151` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_151`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_151()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_151(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_152`

**Kind:** `OrdinalOnly` | **Ordinal:** `152` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_152`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_152(void* context, std::uint16_t wordValue, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `wordValue` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying word value. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_152(nullptr, 0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_153`

**Kind:** `OrdinalOnly` | **Ordinal:** `153` | **CC:** `stdcall` | **x86 stack:** `20B`

Undocumented ordinal-only routine (`Ordinal_153`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_153(std::int32_t scope, HANDLE userToken, std::uint32_t flags, const GUID* iid, void** outContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `scope` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying scope. |
| 1 | `userToken` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target user token. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `iid` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying iid input data. |
| 4 | `outContext` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out context. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outContextOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_153(0, nullptr, 0U, nullptr, &outContextOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_154`

**Kind:** `OrdinalOnly` | **Ordinal:** `154` | **CC:** `stdcall` | **x86 stack:** `28B`

Undocumented ordinal-only routine (`Ordinal_154`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_154(const GUID* clsid, void* outerUnknown, std::uint32_t clsContext, std::uint64_t userContext, const GUID* iid, void** outObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying clsid input data. |
| 1 | `outerUnknown` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving outer unknown on output. |
| 2 | `clsContext` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying cls context. |
| 3 | `userContext` | `std::uint64_t` | `in, opt` | `8/8B` | Value parameter (`std::uint64_t`) specifying user context. |
| 4 | `iid` | `const GUID*` | `in` | `8/4B` | Read-only pointer (`const GUID*`) supplying iid input data. |
| 5 | `outObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out object. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outObjectOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_154(nullptr, nullptr, 0U, 0ULL, nullptr, &outObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_155`

**Kind:** `OrdinalOnly` | **Ordinal:** `155` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_155`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_155()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_155();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_156`

**Kind:** `OrdinalOnly` | **Ordinal:** `156` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_156`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_156(std::int32_t value, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_156(0, 0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_157`

**Kind:** `OrdinalOnly` | **Ordinal:** `157` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_157`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_157(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_157(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_158`

**Kind:** `OrdinalOnly` | **Ordinal:** `158` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_158`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_158(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_158(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_159`

**Kind:** `OrdinalOnly` | **Ordinal:** `159` | **CC:** `stdcall` | **x86 stack:** `20B`

Undocumented ordinal-only routine (`Ordinal_159`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_159(void* context, void* context2, std::uint32_t flags, std::uintptr_t param, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 4 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_159(nullptr, nullptr, 0U, 0ULL, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_160`

**Kind:** `OrdinalOnly` | **Ordinal:** `160` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_160`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_160(void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_160(&outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_161`

**Kind:** `OrdinalOnly` | **Ordinal:** `161` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_161`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_161()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_161(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_162`

**Kind:** `OrdinalOnly` | **Ordinal:** `162` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_162`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_162()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_162();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_163`

**Kind:** `OrdinalOnly` | **Ordinal:** `163` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_163`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_163()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_163(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_164`

**Kind:** `OrdinalOnly` | **Ordinal:** `164` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_164`) in `combase.dll`.

- **Signature:** `const char* CBNT_WINAPI Ordinal_164(std::uintptr_t param, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `const char*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_164(0ULL, &outPointerOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_165`

**Kind:** `OrdinalOnly` | **Ordinal:** `165` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_165`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_165(std::uintptr_t param, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 1 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_165(0ULL, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_166`

**Kind:** `OrdinalOnly` | **Ordinal:** `166` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_166`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_166(std::uintptr_t param, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_166(0ULL, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_167`

**Kind:** `OrdinalOnly` | **Ordinal:** `167` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_167`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_167(void* context, void* context2, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_167(nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_168`

**Kind:** `OrdinalOnly` | **Ordinal:** `168` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_168`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_168(void* context, std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_168(nullptr, &outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_169`

**Kind:** `OrdinalOnly` | **Ordinal:** `169` | **CC:** `stdcall` | **x86 stack:** `20B`

Undocumented ordinal-only routine (`Ordinal_169`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_169(void* context, void* context2, wchar_t* buffer, wchar_t* buffer2, wchar_t* buffer3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 3 | `buffer2` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer2. |
| 4 | `buffer3` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t bufferBuf[64]{};
wchar_t buffer2Buf[64]{};
wchar_t buffer3Buf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_169(nullptr, nullptr, bufferBuf, buffer2Buf, buffer3Buf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_170`

**Kind:** `OrdinalOnly` | **Ordinal:** `170` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_170`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_170(void* context, void* context2, wchar_t* buffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 2 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t bufferBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_170(nullptr, nullptr, bufferBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_171`

**Kind:** `OrdinalOnly` | **Ordinal:** `171` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_171`) in `combase.dll`.

- **Signature:** `void* CBNT_WINAPI Ordinal_171(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_171(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_172`

**Kind:** `OrdinalOnly` | **Ordinal:** `172` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_172`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_172(std::uint32_t flags, const void* inputBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_172(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_173`

**Kind:** `OrdinalOnly` | **Ordinal:** `173` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_173`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_173(std::uint32_t* outValue, std::uint64_t* param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `param` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
std::uint64_t paramVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_173(&outValueVal, &paramVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_174`

**Kind:** `OrdinalOnly` | **Ordinal:** `174` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_174`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_174(std::uint32_t flags, const void* inputBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 1 | `inputBuffer` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying input buffer input data. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_174(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_175`

**Kind:** `OrdinalOnly` | **Ordinal:** `175` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_175`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_175(std::uint32_t* outValue, std::uint64_t* param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `param` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
std::uint64_t paramVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_175(&outValueVal, &paramVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_176`

**Kind:** `OrdinalOnly` | **Ordinal:** `176` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_176`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_176(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_176(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_177`

**Kind:** `OrdinalOnly` | **Ordinal:** `177` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_177`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_177()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_177(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_178`

**Kind:** `OrdinalOnly` | **Ordinal:** `178` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_178`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_178()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_178(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_179`

**Kind:** `OrdinalOnly` | **Ordinal:** `179` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_179`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_179(std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_179(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_180`

**Kind:** `OrdinalOnly` | **Ordinal:** `180` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_180`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_180(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_180(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_181`

**Kind:** `OrdinalOnly` | **Ordinal:** `181` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_181`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_181(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_181(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_182`

**Kind:** `OrdinalOnly` | **Ordinal:** `182` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_182`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_182()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_182(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_183`

**Kind:** `DataExport` | **Ordinal:** `183`

Exported data global `combase!Ordinal_183` (ordinal `#183`). Not a callable function entry point.


- **Returns:** Address of exported data symbol.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto* desc = CbNt::Layers::FindExportByOrdinal(CbNt::Layers::ComBase::kExports, 183U);
```

### `combase!Ordinal_184`

**Kind:** `OrdinalOnly` | **Ordinal:** `184` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_184`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_184(void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_184(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_185`

**Kind:** `OrdinalOnly` | **Ordinal:** `185` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_185`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_185(std::uint8_t* outputData, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_185(nullptr, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_186`

**Kind:** `OrdinalOnly` | **Ordinal:** `186` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_186`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_186(std::uint8_t* outputData, std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_186(nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_187`

**Kind:** `OrdinalOnly` | **Ordinal:** `187` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_187`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_187(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_187(&outValueVal, nullptr, &outPointerOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_188`

**Kind:** `OrdinalOnly` | **Ordinal:** `188` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_188`) in `combase.dll`.

- **Signature:** `std::uint8_t CBNT_WINAPI Ordinal_188(std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_188(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_189`

**Kind:** `OrdinalOnly` | **Ordinal:** `189` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_189`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_189(std::uint8_t* outputData, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_189(nullptr, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_190`

**Kind:** `OrdinalOnly` | **Ordinal:** `190` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_190`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_190(std::uint8_t* outputData, std::uint8_t* outputData2, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `outputData2` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data2 on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_190(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_191`

**Kind:** `OrdinalOnly` | **Ordinal:** `191` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_191`) in `combase.dll`.

- **Signature:** `std::uint32_t* CBNT_WINAPI Ordinal_191(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::uint32_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_191(&outValueVal, nullptr, &outPointerOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_192`

**Kind:** `OrdinalOnly` | **Ordinal:** `192` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_192`) in `combase.dll`.

- **Signature:** `std::uint8_t CBNT_WINAPI Ordinal_192(std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_192(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_193`

**Kind:** `OrdinalOnly` | **Ordinal:** `193` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_193`) in `combase.dll`.

- **Signature:** `std::uintptr_t CBNT_WINAPI Ordinal_193(std::uint8_t* outputData, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_193(nullptr, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_194`

**Kind:** `OrdinalOnly` | **Ordinal:** `194` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_194`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_194(std::uint8_t* outputData, std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_194(nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_195`

**Kind:** `OrdinalOnly` | **Ordinal:** `195` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_195`) in `combase.dll`.

- **Signature:** `const std::uint8_t* CBNT_WINAPI Ordinal_195(std::uint32_t* outValue, std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `const std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_195(&outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_196`

**Kind:** `OrdinalOnly` | **Ordinal:** `196` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_196`) in `combase.dll`.

- **Signature:** `std::uint8_t CBNT_WINAPI Ordinal_196(std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uint8_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_196(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_197`

**Kind:** `OrdinalOnly` | **Ordinal:** `197` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_197`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_197(std::uint32_t* outValue, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_197(&outValueVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_198`

**Kind:** `OrdinalOnly` | **Ordinal:** `198` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_198`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_198(std::uint32_t* outValue, std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_198(&outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_199`

**Kind:** `OrdinalOnly` | **Ordinal:** `199` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_199`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_199(std::uint32_t* outValue, std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_199(&outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_200`

**Kind:** `OrdinalOnly` | **Ordinal:** `200` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_200`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_200(std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t outValueVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_200(&outValueVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_201`

**Kind:** `OrdinalOnly` | **Ordinal:** `201` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_201`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_201(std::uint32_t* outValue, std::uint32_t flags, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_201(&outValueVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_202`

**Kind:** `OrdinalOnly` | **Ordinal:** `202` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_202`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_202(std::uint32_t* outValue, std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_202(&outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_203`

**Kind:** `OrdinalOnly` | **Ordinal:** `203` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_203`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_203(std::uint32_t* outValue, std::uint8_t* outputData, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outputData` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output data on output. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_203(&outValueVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_204`

**Kind:** `OrdinalOnly` | **Ordinal:** `204` | **CC:** `stdcall` | **x86 stack:** `8B`

Undocumented ordinal-only routine (`Ordinal_204`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_204(std::uint32_t* outValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t outValueVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_204(&outValueVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_205`

**Kind:** `OrdinalOnly` | **Ordinal:** `205` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_205`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_205(std::uint32_t* flags, std::uint32_t offset, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_205(&flagsVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_206`

**Kind:** `OrdinalOnly` | **Ordinal:** `206` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_206`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_206(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_206(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_207`

**Kind:** `OrdinalOnly` | **Ordinal:** `207` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_207`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_207(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_207(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_208`

**Kind:** `OrdinalOnly` | **Ordinal:** `208` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_208`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_208(std::uint32_t* flags, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_208(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_209`

**Kind:** `OrdinalOnly` | **Ordinal:** `209` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_209`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_209(std::uint32_t* flags, std::uint32_t offset, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_209(&flagsVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_210`

**Kind:** `OrdinalOnly` | **Ordinal:** `210` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_210`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_210(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_210(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_211`

**Kind:** `OrdinalOnly` | **Ordinal:** `211` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_211`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_211(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_211(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_212`

**Kind:** `OrdinalOnly` | **Ordinal:** `212` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_212`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_212(std::uint32_t* flags, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_212(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_213`

**Kind:** `OrdinalOnly` | **Ordinal:** `213` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_213`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_213(std::uint32_t* flags, std::uint32_t offset, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_213(&flagsVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_214`

**Kind:** `OrdinalOnly` | **Ordinal:** `214` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_214`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_214(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_214(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_215`

**Kind:** `OrdinalOnly` | **Ordinal:** `215` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_215`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_215(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_215(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_216`

**Kind:** `OrdinalOnly` | **Ordinal:** `216` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_216`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_216(std::uint32_t* flags, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_216(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_217`

**Kind:** `OrdinalOnly` | **Ordinal:** `217` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_217`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_217(std::uint32_t* flags, std::uint32_t offset, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_217(&flagsVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_218`

**Kind:** `OrdinalOnly` | **Ordinal:** `218` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_218`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_218(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_218(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_219`

**Kind:** `OrdinalOnly` | **Ordinal:** `219` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_219`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_219(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_219(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_220`

**Kind:** `OrdinalOnly` | **Ordinal:** `220` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_220`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_220(std::uint32_t* flags, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_220(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_221`

**Kind:** `OrdinalOnly` | **Ordinal:** `221` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_221`) in `combase.dll`.

- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_221(std::uint32_t* flags, std::uint32_t offset, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `offset` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying offset. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_221(&flagsVal, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!Ordinal_222`

**Kind:** `OrdinalOnly` | **Ordinal:** `222` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_222`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_222(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_222(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_223`

**Kind:** `OrdinalOnly` | **Ordinal:** `223` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_223`) in `combase.dll`.

- **Signature:** `std::uint8_t* CBNT_WINAPI Ordinal_223(std::uint32_t* flags, std::uint8_t* buffer, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `buffer` | `std::uint8_t*` | `inout` | `8/4B` | Pointer (`std::uint8_t*`) referencing buffer storage. |
| 2 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t flagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_223(&flagsVal, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_224`

**Kind:** `OrdinalOnly` | **Ordinal:** `224` | **CC:** `stdcall`

Undocumented ordinal-only routine (`Ordinal_224`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_224(std::uint32_t* flags, void* value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `value` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing value storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t flagsVal{};
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_224(&flagsVal, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_225`

**Kind:** `OrdinalOnly` | **Ordinal:** `225` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_225`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_225(void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_225(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_226`

**Kind:** `OrdinalOnly` | **Ordinal:** `226` | **CC:** `stdcall` | **x86 stack:** `12B`

Undocumented ordinal-only routine (`Ordinal_226`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_226(void* context, std::int32_t value, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_226(nullptr, 0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_227`

**Kind:** `OrdinalOnly` | **Ordinal:** `227` | **CC:** `stdcall` | **x86 stack:** `24B`

Undocumented ordinal-only routine (`Ordinal_227`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_227(wchar_t* buffer, void* context, std::uint32_t flags, void* context2, void* context3, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buffer` | `wchar_t*` | `inout` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for buffer. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 4 | `context3` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context3 storage. |
| 5 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t bufferBuf[64]{};
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_227(bufferBuf, nullptr, 0U, nullptr, nullptr, &outPointerOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_228`

**Kind:** `OrdinalOnly` | **Ordinal:** `228` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_228`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_228(std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_228(0U); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_229`

**Kind:** `OrdinalOnly` | **Ordinal:** `229` | **CC:** `stdcall` | **x86 stack:** `0B`

Undocumented ordinal-only routine (`Ordinal_229`) in `combase.dll`.

- **Signature:** `void CBNT_WINAPI Ordinal_229()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeOrdinal_229(); !res.has_value()) { /* handle load error */ }
```

### `combase!Ordinal_230`

**Kind:** `OrdinalOnly` | **Ordinal:** `230` | **CC:** `stdcall` | **x86 stack:** `4B`

Undocumented ordinal-only routine (`Ordinal_230`) in `combase.dll`.

- **Signature:** `const char* CBNT_WINAPI Ordinal_230(std::uintptr_t param)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |

- **Returns:** `const char*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_230(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!Ordinal_231`

**Kind:** `OrdinalOnly` | **Ordinal:** `231` | **CC:** `stdcall` | **Min Build:** `26340`

Undocumented ordinal-only routine (`Ordinal_231`) in `combase.dll`.

- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_231(std::uint32_t attribute, std::uint64_t* attributeValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `attribute` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying attribute. |
| 1 | `attributeValue` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing attribute value storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t attributeValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_231(0U, &attributeValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!Ordinal_232`

**Kind:** `OrdinalOnly` | **Ordinal:** `232` | **CC:** `stdcall` | **Min Build:** `26340`

Undocumented ordinal-only routine (`Ordinal_232`) in `combase.dll`.

- **Signature:** `bool CBNT_WINAPI Ordinal_232(std::uint64_t count, const void* attributes, std::uint32_t attribute, std::uint64_t* attributeValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `count` | `std::uint64_t` | `in` | `8/8B` | Count or size value (`std::uint64_t`) specifying the extent of count. |
| 1 | `attributes` | `const void*` | `in` | `8/4B` | Bitmask or mode selector (`const void*`) controlling attributes behavior. |
| 2 | `attribute` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying attribute. |
| 3 | `attributeValue` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing attribute value storage. |

- **Returns:** Returns `bool`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t attributeValueVal{};
const auto res = CbNt::Layers::ComBase::InvokeOrdinal_232(0ULL, nullptr, 0U, &attributeValueVal);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserFree`

**Kind:** `Function` | **Ordinal:** `85` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_userfree)

Frees resources on the server side when called by RPC stub files.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`
- **Callers (7 across corpus):** `combase!HRGN_UserFree`, `edgehtml!CLIPFORMAT_UserFree64_0`, `edgehtml!CLIPFORMAT_UserFree_0`, `msctfp!CLIPFORMAT_UserFree`, `msctfp!CLIPFORMAT_UserFree64`, `ole32!CLIPFORMAT_UserFreeExt`
- **Signature:** `void CBNT_WINAPI CLIPFORMAT_UserFree(std::uint32_t* arg1, std::uint16_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CLIPFORMAT_UserFree64`

**Kind:** `Function` | **Ordinal:** `89` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_userfree64)

Frees resources on the server side when called by RPC stub files.

- **Signature:** `void CBNT_WINAPI CLIPFORMAT_UserFree64(std::uint32_t* arg1, std::uint16_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CLIPFORMAT_UserMarshal`

**Kind:** `Function` | **Ordinal:** `91` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-clipformat_usermarshal)

Marshals a CLIPFORMAT object into the RPC buffer.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `combase!REMOTE_CALL`, `ucrtbase!memset`, `user32!GetClipboardFormatNameW`, `combase!0CUserMarshalInfo`, `combase!StringCbCopyNW`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (4 across corpus):** `edgehtml!CLIPFORMAT_UserMarshal_0`, `msctfp!CLIPFORMAT_UserMarshal`, `ole32!CLIPFORMAT_UserMarshalExt`, `windowscodecs!CLIPFORMAT_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint8_t*` | `inout` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | The object. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `94` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `CLIPFORMAT User Marshal64`; delegates to `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `combase!REMOTE_CALL`, `user32!GetClipboardFormatNameW`; reaches syscall(s) `NtUserGetClipboardFormatName`; invoked by `edgehtml!CLIPFORMAT_UserMarshal64_0`, `msctfp!CLIPFORMAT_UserMarshal64`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `combase!REMOTE_CALL`, `user32!GetClipboardFormatNameW`, `combase!0CUserMarshalInfo`, `combase!StringCbCopyNW`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (2 across corpus):** `edgehtml!CLIPFORMAT_UserMarshal64_0`, `msctfp!CLIPFORMAT_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserSize`

**Kind:** `Function` | **Ordinal:** `105` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `CLIPFORMAT User Size`; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserGetClipboardFormatName`; invoked by `edgehtml!CLIPFORMAT_UserSize_0`, `msctfp!CLIPFORMAT_UserSize`, `ole32!CLIPFORMAT_UserSizeExt`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!REMOTE_CALL`, `user32!GetClipboardFormatNameW`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (4 across corpus):** `edgehtml!CLIPFORMAT_UserSize_0`, `msctfp!CLIPFORMAT_UserSize`, `ole32!CLIPFORMAT_UserSizeExt`, `windowscodecs!CLIPFORMAT_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI CLIPFORMAT_UserSize(std::uint32_t* arg1, std::uint32_t arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserSize64`

**Kind:** `Function` | **Ordinal:** `106` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `CLIPFORMAT User Size64`; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!REMOTE_CALL`, `rpcrt4!RpcRaiseException`; reaches syscall(s) `NtUserGetClipboardFormatName`; invoked by `edgehtml!CLIPFORMAT_UserSize64_0`, `msctfp!CLIPFORMAT_UserSize64`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!REMOTE_CALL`, `rpcrt4!RpcRaiseException`, `user32!GetClipboardFormatNameW`
- **Syscall Reach:** `NtUserGetClipboardFormatName`
- **Callers (2 across corpus):** `edgehtml!CLIPFORMAT_UserSize64_0`, `msctfp!CLIPFORMAT_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI CLIPFORMAT_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `107` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `CLIPFORMAT User Unmarshal`; delegates to `combase!IsInSendMessageExPresent`, `combase!0CUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserRegisterWindowMessage`; invoked by `edgehtml!CLIPFORMAT_UserUnmarshal_0`, `msctfp!CLIPFORMAT_UserUnmarshal`, `ole32!CLIPFORMAT_UserUnmarshalExt`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!0CUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`, `user32!RegisterWindowMessageW`
- **Syscall Reach:** `NtUserRegisterWindowMessage`
- **Callers (4 across corpus):** `edgehtml!CLIPFORMAT_UserUnmarshal_0`, `msctfp!CLIPFORMAT_UserUnmarshal`, `ole32!CLIPFORMAT_UserUnmarshalExt`, `windowscodecs!CLIPFORMAT_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CLIPFORMAT_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `108` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `CLIPFORMAT User Unmarshal64`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`; reaches syscall(s) `NtUserRegisterWindowMessage`; invoked by `edgehtml!CLIPFORMAT_UserUnmarshal64_0`, `msctfp!CLIPFORMAT_UserUnmarshal64`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!REMOTE_CALL`, `user32!RegisterWindowMessageW`
- **Syscall Reach:** `NtUserRegisterWindowMessage`
- **Callers (2 across corpus):** `edgehtml!CLIPFORMAT_UserUnmarshal64_0`, `msctfp!CLIPFORMAT_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI CLIPFORMAT_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, std::uint16_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `std::uint16_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for arg3. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCLIPFORMAT_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CLSIDFromOle1Class`

**Kind:** `Function` | **Ordinal:** `109` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `CLSIDFrom Ole1 Class`; delegates to `combase!wCLSIDFromOle1Class`; invoked by `clbcatq!IsSelfRegProgID`, `ole32!GetEmbedSourceFromOle1@CClipDataObject`, `ole32!GetLinkSourceFromOle1@CClipDataObject`.

- **Direct Callees:** `combase!wCLSIDFromOle1Class`
- **Callers (6 across corpus):** `clbcatq!IsSelfRegProgID`, `ole32!GetEmbedSourceFromOle1@CClipDataObject`, `ole32!GetLinkSourceFromOle1@CClipDataObject`, `ole32!GetObjectDescriptorFromOle1@CClipDataObject`, `ole32!SetSz@CClass`, `ole32!wRegGetClassExt`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromOle1Class(wchar_t* lpsz, void* lpclsid, std::int32_t fForceAssign)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpsz` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for lpsz. |
| 1 | `lpclsid` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving lpclsid on output. |
| 2 | `fForceAssign` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying force assign. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_CLASSSTRING`
```cpp
wchar_t lpszBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeCLSIDFromOle1Class(lpszBuf, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CLSIDFromProgID`

**Kind:** `Function` | **Ordinal:** `113` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromprogid)

Looks up a CLSID in the registry, given a ProgID.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!InitializeCatalogIfNecessary`, `combase!QueryInterface@CComCatalog`, `combase!GetClassInfoFromProgId@CComCatalog`, `combase!Release@CComCatalog`, `combase!GetConfiguredClsid@CComClassInfo`, `combase!Release@CComClassInfo`, `combase!TLSAllocData@COleTls`
- **Callers (114 across corpus):** `activeds!InitializeRouter`, `atl!ATL::CreateNormalizedObject`, `azroles!sub_18002C158`, `combase!CLSIDFromProgIDEx`, `comsvcs!CreateInstance@CObjectContext`, `comsvcs!CreateInstance@CTxCtxObj`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromProgID(const wchar_t* progID, const void* lpclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `progID` | `const wchar_t*` | `in` | `8/4B` | A pointer to the ProgID whose CLSID is requested. |
| 1 | `lpclsid` | `const void*` | `out` | `8/4B` | Receives a pointer to the retrieved CLSID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_CLASSSTRING`, `REGDB_E_WRITEREGDB`, `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCLSIDFromProgID(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CLSIDFromProgIDEx`

**Kind:** `Function` | **Ordinal:** `114` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromprogidex)

Triggers automatic installation if the COMClassStore policy is enabled. This is analogous to the behavior of CoCreateInstance when neither CLSCTX_ENABLE_CODE_DOWNLOAD nor CLSCTX_NO_CODE_DOWNLOAD are specified.

- **Direct Callees:** `combase!CLSIDFromProgID`, `combase!CheckDownloadRegistrySettings`, `advapi32!InstallApplication`
- **Callers (6 across corpus):** `jscript!GetObjectFromProgID`, `jscript9!CreateObjectFromProgID@ScriptSite`, `jscript9!GetObject@ScriptSite`, `jscript9legacy!CreateObjectFromProgID@ScriptSite`, `jscript9legacy!GetObject@ScriptSite`, `vbscript!GetObjectFromProgID`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromProgIDEx(const wchar_t* progID, const void* lpclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `progID` | `const wchar_t*` | `in` | `8/4B` | A pointer to the ProgID whose CLSID is requested. |
| 1 | `lpclsid` | `const void*` | `out` | `8/4B` | Receives a pointer to the retrieved CLSID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_CLASSSTRING`, `REGDB_E_WRITEREGDB`, `E_INVALIDARG`, `E_UNEXPECTED`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCLSIDFromProgIDEx(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CLSIDFromString`

**Kind:** `Function` | **Ordinal:** `115` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-clsidfromstring)

Converts a string generated by the StringFromCLSID function back into the original CLSID.

- **Direct Callees:** `combase!wCLSIDFromString`
- **Callers (1,668 across corpus):** `activationmanager!_AddAndRegisterActivationPlugins@CActivationBrok`, `activationmanager!FindAppActivationFailedHandler`, `activeds!ADSIMkParseDisplayNameForOneCore`, `activeds!ConvertAccessControlEntryToAce`, `activesynccsp!sub_18000B1A4`, `admtmpl!GetWordBreakerObject@CFtrWordBreakerUtility`
- **Signature:** `std::int32_t CBNT_WINAPI CLSIDFromString(const wchar_t* lpsz, const void* pclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpsz` | `const wchar_t*` | `in` | `8/4B` | The zero terminated string representation of the CLSID or the ProgID or NULL . |
| 1 | `pclsid` | `const void*` | `out` | `8/4B` | A pointer to the CLSID. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_CLASSSTRING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCLSIDFromString(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer2_Connect`

**Kind:** `Function` | **Ordinal:** `116` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_connect)

[CStdAsyncStubBuffer2_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub.

- **Direct Callees:** `combase!CStdAsyncStubBuffer_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer2_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer2_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer2_Disconnect`

**Kind:** `Function` | **Ordinal:** `117` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_disconnect)

[CStdAsyncStubBuffer2_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub.

- **Signature:** `void CBNT_WINAPI CStdAsyncStubBuffer2_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer2_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CStdAsyncStubBuffer2_Release`

**Kind:** `Function` | **Ordinal:** `118` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer2_release)

[CStdAsyncStubBuffer2_Release is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Release method.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!NdrpAsyncStubMsgDestructor`, `combase!NdrpOleFree`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer2_Release(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer2_Release(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer_AddRef`

**Kind:** `Function` | **Ordinal:** `119` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_addref)

[CStdAsyncStubBuffer_AddRef is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::AddRef method.

- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer_AddRef(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_AddRef(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer_Connect`

**Kind:** `Function` | **Ordinal:** `131` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_connect)

[CStdAsyncStubBuffer_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (2 across corpus):** `combase!CStdAsyncStubBuffer2_Connect`, `xblgamesaveproxy!CStdAsyncStubBuffer_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer_Disconnect`

**Kind:** `Function` | **Ordinal:** `132` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_disconnect)

[CStdAsyncStubBuffer_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (6 across corpus):** `bitsproxy!CStdStubBuffer_Disconnect_0`, `lsmproxy!CStdStubBuffer_Disconnect_0`, `oleaut32!CStdStubBuffer_Disconnect_0`, `synchostps!CStdStubBuffer_Disconnect`, `syncinfrastructureps!CStdStubBuffer_Disconnect`, `xblgamesaveproxy!CStdAsyncStubBuffer_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdAsyncStubBuffer_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CStdAsyncStubBuffer_Invoke`

**Kind:** `Function` | **Ordinal:** `144` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_invoke)

[CStdAsyncStubBuffer_Invoke is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Invoke method.

- **Direct Callees:** `rpcrt4!RpcRaiseException`, `combase!NdrStubForwardingFunction`, `rpcrt4!NdrStubCall2`, `rpcrt4!NdrStubCall3`, `combase!Ndr64DcomAsyncStubCall`, `combase!NdrDcomAsyncStubCall`, `combase!NdrStubErrorHandler`
- **Callers (1 across corpus):** `xblgamesaveproxy!CStdAsyncStubBuffer_Invoke`
- **Signature:** `std::int32_t CBNT_WINAPI CStdAsyncStubBuffer_Invoke(void* pthis, void* prpcmsg, void* pRpcChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `prpcmsg` | `void*` | `in` | `8/4B` | Pointer to the RPCOLEMESSAGE structure. On input, the structure contains the marshalled input parameters. On output, the structure contains the marshalled output and return values. |
| 2 | `pRpcChannelBuffer` | `void*` | `in` | `8/4B` | Interface pointer to an IRpcChannelBuffer object. Channel used for communication between the client and server. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`, `RPC_S_UNSUPPORTED_TRANS_SYN`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_Invoke(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer_QueryInterface`

**Kind:** `Function` | **Ordinal:** `233` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_queryinterface)

[CStdAsyncStubBuffer_QueryInterface is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::QueryInterface method.

- **Callers (1 across corpus):** `xblgamesaveproxy!CStdAsyncStubBuffer_QueryInterface`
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
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdAsyncStubBuffer_Release`

**Kind:** `Function` | **Ordinal:** `234` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdasyncstubbuffer_release)

[CStdAsyncStubBuffer_Release is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Release method.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!NdrpAsyncStubMsgDestructor`, `combase!NdrpOleFree`
- **Callers (1 across corpus):** `xblgamesaveproxy!CStdAsyncStubBuffer_Release`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdAsyncStubBuffer_Release(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdAsyncStubBuffer_Release(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdStubBuffer2_Connect`

**Kind:** `Function` | **Ordinal:** `235` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_connect)

[CStdStubBuffer2_Connect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Connect method and connects the server object to the stub.

- **Direct Callees:** `combase!CStdStubBuffer_Connect`
- **Callers (2 across corpus):** `combase!Connect@?$CMetadataStub@U?$MetadataFormatStringD`, `windows.gaming.xboxlive.storage!CStdStubBuffer2_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer2_Connect(void* pthis, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer2_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdStubBuffer2_CountRefs`

**Kind:** `Function` | **Ordinal:** `236` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_countrefs)

[CStdStubBuffer2_CountRefs is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::CountRefs method.

- **Callers (1 across corpus):** `windows.gaming.xboxlive.storage!CStdStubBuffer2_CountRefs`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer2_CountRefs(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns the number of server objects connected to the stub.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer2_CountRefs(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdStubBuffer2_Disconnect`

**Kind:** `Function` | **Ordinal:** `237` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_disconnect)

[CStdStubBuffer2_Disconnect is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Callers (1 across corpus):** `windows.gaming.xboxlive.storage!CStdStubBuffer2_Disconnect`
- **Signature:** `void CBNT_WINAPI CStdStubBuffer2_Disconnect(void* pthis)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pthis` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer2_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CStdStubBuffer2_QueryInterface`

**Kind:** `Function` | **Ordinal:** `238` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer2_queryinterface)

[CStdStubBuffer2_QueryInterface is not supported and may be altered or unavailable in the future.] Implements the IRpcStubBuffer::QueryInterface method.

- **Direct Callees:** `combase!CStdStubBuffer_QueryInterface`
- **Callers (2 across corpus):** `combase!NdrCreateServerInterfaceFromStub`, `windows.gaming.xboxlive.storage!CStdStubBuffer2_QueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer2_QueryInterface(void* arg1, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or NULL when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer2_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_AddRef`

**Kind:** `Function` | **Ordinal:** `239` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_addref)

[CStdStubBuffer_AddRef is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_AddRef function implements the IRpcStubBuffer::AddRef method.

- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer_AddRef(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_AddRef(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_Connect`

**Kind:** `Function` | **Ordinal:** `240` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_connect)

[CStdStubBuffer_Connect is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Connect function implements the IRpcStubBuffer::Connect method and connects the server object to the stub.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!Forwarding_QueryInterface`
- **Callers (6 across corpus):** `bitsproxy!CStdStubBuffer_Connect_0`, `combase!CStdStubBuffer2_Connect`, `lsmproxy!CStdStubBuffer_Connect_0`, `oleaut32!CStdStubBuffer_Connect_0`, `synchostps!CStdStubBuffer_Connect`, `syncinfrastructureps!CStdStubBuffer_Connect`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_Connect(void* arg1, void* pUnkServer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pUnkServer` | `void*` | `in` | `8/4B` | Pointer to the IUnknown interface of the server object. |

- **Returns:** Returns S_OK if success. Returns E_NOINTERFACE on error.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_Connect(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_CountRefs`

**Kind:** `Function` | **Ordinal:** `241` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_countrefs)

[CStdStubBuffer_CountRefs is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_CountRefs function implements the IRpcStubBuffer::CountRefs method.

- **Callers (5 across corpus):** `bitsproxy!CStdStubBuffer_CountRefs_0`, `lsmproxy!CStdStubBuffer_CountRefs_0`, `oleaut32!CStdStubBuffer_CountRefs_0`, `synchostps!CStdStubBuffer_CountRefs`, `syncinfrastructureps!CStdStubBuffer_CountRefs`
- **Signature:** `std::uint32_t CBNT_WINAPI CStdStubBuffer_CountRefs(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** Returns the number of server objects connected to the stub.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_CountRefs(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_DebugServerQueryInterface`

**Kind:** `Function` | **Ordinal:** `242` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_debugserverqueryinterface)

[CStdStubBuffer_DebugServerQueryInterface is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_DebugServerQueryInterface function implements the IRpcStubBuffer::DebugServerQueryInterface method.

- **Callers (5 across corpus):** `bitsproxy!CStdStubBuffer_DebugServerQueryInterface_0`, `lsmproxy!CStdStubBuffer_DebugServerQueryInterface_0`, `oleaut32!CStdStubBuffer_DebugServerQueryInterface_0`, `synchostps!CStdStubBuffer_DebugServerQueryInterface`, `syncinfrastructureps!CStdStubBuffer_DebugServerQueryInterface`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_DebugServerQueryInterface(void* arg1, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `ppv` | `void**` | `out` | `8/4B` | Pointer to a pointer to the interface of the server object that is connected to the stub. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OBJNOTCONNECTED`
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_DebugServerQueryInterface(nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_DebugServerRelease`

**Kind:** `Function` | **Ordinal:** `243` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_debugserverrelease)

[CStdStubBuffer_DebugServerRelease is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_DebugServerRelease function implements the IRpcStubBuffer::DebugServerRelease method.

- **Signature:** `void CBNT_WINAPI CStdStubBuffer_DebugServerRelease(void* arg1, void* pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pv` | `void*` | `in` | `8/4B` | Pointer to the interface to release. The interface pointer comes from a call to the CStdStubBuffer_DebugServerQueryInterface method. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_DebugServerRelease(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CStdStubBuffer_Disconnect`

**Kind:** `Function` | **Ordinal:** `244` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_disconnect)

[CStdStubBuffer_Disconnect is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Disconnect function implements the IRpcStubBuffer::Disconnect method and disconnects the server object from the stub.

- **Signature:** `void CBNT_WINAPI CStdStubBuffer_Disconnect(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_Disconnect(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CStdStubBuffer_Invoke`

**Kind:** `Function` | **Ordinal:** `245` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_invoke)

[CStdStubBuffer_Invoke is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_Invoke function implements the IRpcStubBuffer::Invoke method.

- **Direct Callees:** `rpcrt4!NdrStubCall3`, `rpcrt4!NdrStubCall2`, `rpcrt4!RpcRaiseException`, `combase!CStdStubBuffer_Invoke`, `combase!NdrStubErrorHandler`
- **Callers (9 across corpus):** `bitsproxy!CStdStubBuffer_Invoke_0`, `combase!Invoke@?$CMetadataStub@U?$MetadataFormatStringDa`, `combase!CStdStubBuffer_Invoke`, `combase!NdrStubForwardingFunction`, `combase!ObjectMethodExceptionHandlingAction<<lambda_c9f3`, `lsmproxy!CStdStubBuffer_Invoke_0`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_Invoke(void* iRpcStubBuffer, void* param2, void* iRpcChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iRpcStubBuffer` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `param2` | `void*` | `in` | `8/4B` | Pointer to the RPCOLEMESSAGE structure. On input, the structure contains the marshalled input parameters. On output, the structure contains the marshalled output and return values. |
| 2 | `iRpcChannelBuffer` | `void*` | `in` | `8/4B` | Interface pointer to an IRpcChannelBuffer object. Channel used for communication between the client and server. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `RPC_S_UNSUPPORTED_TRANS_SYN`, `RPC_S_INVALID_BINDING`, `ERROR_OUTOFMEMORY`, `RPC_S_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_Invoke(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_IsIIDSupported`

**Kind:** `Function` | **Ordinal:** `246` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_isiidsupported)

[CStdStubBuffer_IsIIDSupported is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_IsIIDSupported function implements the IRpcStubBuffer::IsIIDSupported method.

- **Callers (5 across corpus):** `bitsproxy!CStdStubBuffer_IsIIDSupported_0`, `lsmproxy!CStdStubBuffer_IsIIDSupported_0`, `oleaut32!CStdStubBuffer_IsIIDSupported_0`, `synchostps!CStdStubBuffer_IsIIDSupported`, `syncinfrastructureps!CStdStubBuffer_IsIIDSupported`
- **Signature:** `void* CBNT_WINAPI CStdStubBuffer_IsIIDSupported(void* arg1, const void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID being tested for support. |

- **Returns:** If the IID is supported, returns a pointer to the IRpcStubBuffer object associated with the IID.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_IsIIDSupported(nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CStdStubBuffer_QueryInterface`

**Kind:** `Function` | **Ordinal:** `247` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-cstdstubbuffer_queryinterface)

[CStdStubBuffer_QueryInterface is not supported and may be altered or unavailable in the future.] The CStdStubBuffer_QueryInterface function implements the IRpcStubBuffer::QueryInterface method.

- **Callers (8 across corpus):** `bitsproxy!CStdStubBuffer_QueryInterface_0`, `combase!NdrGetBaseInterfaceFromStub`, `combase!CStdStubBuffer2_QueryInterface`, `combase!NdrCreateServerInterfaceFromStub`, `lsmproxy!CStdStubBuffer_QueryInterface_0`, `oleaut32!CStdStubBuffer_QueryInterface_0`
- **Signature:** `std::int32_t CBNT_WINAPI CStdStubBuffer_QueryInterface(void* arg1, const void* riid, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | IID of the interface to be queried. |
| 2 | `ppvObject` | `void**` | `out` | `8/4B` | Address to a pointer whose interface is queried or NULL when an interface is not supported. |

- **Returns:** Returns S_OK on success.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCStdStubBuffer_QueryInterface(nullptr, nullptr, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CleanupComl2StateInAllTls`

**Kind:** `Function` | **Ordinal:** `248` | **CC:** `stdcall` | **x86 stack:** `0B`

Cleans up coml2 state in all tls; delegates to `combase!GetTls@tagTLSMapEntry`, `combase!CleanupTlsComl2State`.

- **Direct Callees:** `combase!GetTls@tagTLSMapEntry`, `combase!CleanupTlsComl2State`
- **Callers (1 across corpus):** `coml2!DllMain`
- **Signature:** `void CBNT_WINAPI CleanupComl2StateInAllTls()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCleanupComl2StateInAllTls(); !res.has_value()) { /* handle load error */ }
```

### `combase!CleanupOleStateInAllTls`

**Kind:** `Function` | **Ordinal:** `249` | **CC:** `stdcall` | **x86 stack:** `0B`

Cleans up ole state in all tls; delegates to `combase!GetTls@tagTLSMapEntry`, `combase!CleanupTlsOleState`.

- **Direct Callees:** `combase!GetTls@tagTLSMapEntry`, `combase!CleanupTlsOleState`
- **Callers (1 across corpus):** `ole32!DllMain`
- **Signature:** `void CBNT_WINAPI CleanupOleStateInAllTls()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCleanupOleStateInAllTls(); !res.has_value()) { /* handle load error */ }
```

### `combase!CleanupTlsComl2State`

**Kind:** `Function` | **Ordinal:** `250` | **CC:** `stdcall` | **x86 stack:** `4B`

Cleans up tls coml2 state.

- **Callers (2 across corpus):** `combase!CleanupComl2StateInAllTls`, `coml2!DllMain`
- **Signature:** `std::uintptr_t CBNT_WINAPI CleanupTlsComl2State(void* tls)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tls` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing tls storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCleanupTlsComl2State(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CleanupTlsOleState`

**Kind:** `Function` | **Ordinal:** `251` | **CC:** `stdcall` | **x86 stack:** `4B`

Cleans up tls ole state.

- **Callers (2 across corpus):** `combase!CleanupOleStateInAllTls`, `ole32!DllMain`
- **Signature:** `std::uintptr_t CBNT_WINAPI CleanupTlsOleState(void* tls)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `tls` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing tls storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCleanupTlsOleState(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!ClearCleanupFlag`

**Kind:** `Function` | **Ordinal:** `252` | **CC:** `stdcall` | **x86 stack:** `4B`

Clears cleanup flag.

- **Callers (2 across corpus):** `ole32!DeletePatternAndExtensionTables`, `ole32!DestroyRunningObjectTable`
- **Signature:** `void CBNT_WINAPI ClearCleanupFlag(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeClearCleanupFlag(0); !res.has_value()) { /* handle load error */ }
```

### `combase!CoAddComDependencyOnPackage`

**Kind:** `Function` | **Ordinal:** `253` | **CC:** `stdcall` | **x86 stack:** `4B`

Adds com dependency on package; delegates to `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `kernelbase!VerifyPackageFamilyName`.

- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `kernelbase!VerifyPackageFamilyName`, `combase!Return_Win32@in1diag3@details@wil`, `combase!AddComDependencyOnPackage`, `combase!Return_Hr@in1diag3@details@wil`, `combase!1ApiContext@ExitProcessDiagnostics`
- **Signature:** `std::int32_t CBNT_WINAPI CoAddComDependencyOnPackage(const wchar_t* str)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `str` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying str. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoAddComDependencyOnPackage(L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoAddRefServerProcess`

**Kind:** `Function` | **Ordinal:** `254` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coaddrefserverprocess)

Increments a global per-process reference count.

- **Direct Callees:** `combase!AddRefServerProcess@CClassCache`, `combase!Init@CClassCache`
- **Callers (103 across corpus):** `aarsvc!IncrementObjectCount@ServiceModule@Internal@Wind`, `activationmanager!IncrementObjectCount@?$Module@$01V?$DefaultModul`, `audiosrv!IncrementObjectCount@ServiceModule@Internal@Wind`, `bcastdvruserservice!IncrementObjectCount@ServiceModule@Internal@Wind`
- **Signature:** `std::uint32_t CBNT_WINAPI CoAddRefServerProcess()`

- **Returns:** The current reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoAddRefServerProcess();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CoAllowUnmarshalerCLSID`

**Kind:** `Function` | **Ordinal:** `255` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coallowunmarshalerclsid)

Adds an unmarshaler CLSID to the allowed list for the calling process only.

- **Direct Callees:** `combase!IsApartmentInitialized`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@$$V`, `combase!LockExclusive@SRWLock@Wrappers@WRL@Microsoft`, `combase!FindOrCreateEntry@UnmarshalersTable`, `combase!InternalUnlock@SyncLockExclusive@Details@Wrappers@WRL@Microsoft`
- **Callers (3 across corpus):** `moshost!AllowUnmarshalerCLSID`, `srh!MarshalInterface@MarkupFragmentComWrapper`, `workfolderssvc!Initialize@CEcsHostServiceModule`
- **Signature:** `std::int32_t CBNT_WINAPI CoAllowUnmarshalerCLSID(const void* clsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const void*` | `in` | `8/4B` | The CLSID of the unmarshaler to be added to the per-process allowed list. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOTINITIALIZED`, `E_OUTOFMEMORY`, `E_FAIL`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoAllowUnmarshalerCLSID(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCancelCall`

**Kind:** `Function` | **Ordinal:** `256` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocancelcall)

Requests cancellation of an outbound DCOM method call pending on a specified thread.

- **Direct Callees:** `combase!GetEntry@CCallTable`, `combase!InternalRelease@?$ComPtr@UICancelMethodCalls`, `kernel32!GetCurrentThreadId`
- **Callers (72 across corpus):** `activationmanager!_CancelRPCs@CRPCTimeoutAndWaitOnAppLaunchGrace`, `apmon!winrt::impl::variadic_delegate<`VirtualIppEndpoi`, `applicationframe!Callback`, `appxdeploymentextensions.desktop!Callback`, `audiosrv!Uninitialize@AtmosCheck`, `composerframework!Callback`
- **Signature:** `std::int32_t CBNT_WINAPI CoCancelCall(std::uint32_t dwThreadId, std::uint32_t ulTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwThreadId` | `std::uint32_t` | `in` | `4/4B` | The identifier of the thread on which the pending DCOM call is to be canceled. If this parameter is 0, the call is on the current thread. |
| 1 | `ulTimeout` | `std::uint32_t` | `in` | `4/4B` | The number of seconds CoCancelCall waits for the server to complete the outbound call after the client requests cancellation. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_CANCEL_DISABLED`, `RPC_E_CALL_COMPLETE`, `RPC_E_CALL_CANCELED`, `RPC_E_NO_CONTEXT`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoCancelCall(0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCopyProxy`

**Kind:** `Function` | **Ordinal:** `257` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocopyproxy)

Makes a private copy of the specified proxy.

- **Direct Callees:** `combase!QueryInterface@CInternalUnk@CStdIdentity`, `combase!CopyProxy@CClientSecurity`, `combase!Release@CStdIdentity`, `combase!IUnknown_QueryInterface_Proxy`
- **Callers (31 across corpus):** `combase!MakeCloakedSCMProxy`, `combase!RemoteReleaseRifRef`, `combase!SetBlanket@CClientSecurity`, `cscsvc!EventDispatcher_QueryEventSinkInterface`, `es!0CEventSystem`, `es!ConnectToEventSystemTier2`
- **Signature:** `std::int32_t CBNT_WINAPI CoCopyProxy(void* pProxy, void** ppCopy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pProxy` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the proxy to be copied. This parameter cannot be NULL . |
| 1 | `ppCopy` | `void**` | `out` | `8/4B` | Address of the pointer variable that receives the interface pointer to the copy of the proxy. This parameter cannot be NULL . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_NOINTERFACE`
```cpp
void* ppCopyOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoCopyProxy(nullptr, &ppCopyOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateErrorInfo`

**Kind:** `Function` | **Ordinal:** `258` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `combase.dll` around `ntdll!RtlAllocateHeap` (the RtlAllocateHeap routine allocates a block of memory from a heap).

- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7 across corpus):** `combase!CErrorObjectCF_CreateInstance`, `combase!CreateErrorObjectFromProperties@ErrorObjectCreat`, `isosessionserver!OriginateComError`, `msxml6!setErrorInfo@_dispatchImpl`, `oleaut32!UnmarshalErrorInfo`, `oleaut32!CreateErrorInfo`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateErrorInfo(void** iCreateErrorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iCreateErrorInfo` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned create error info. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* iCreateErrorInfoOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoCreateErrorInfo(&iCreateErrorInfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateFreeThreadedMarshaler`

**Kind:** `Function` | **Ordinal:** `259` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreatefreethreadedmarshaler)

Creates an aggregatable object capable of context-dependent marshaling.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_GLBOPT_RoFlags & 0x200`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `combase!0CFreeMarshaler`, `combase!IsEqualGUID`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1,941 across corpus):** `aadtb!0FtmBase@WRL@Microsoft`, `aadtb!__abi_QueryInterface@__abi_FTMWeakRefData`, `aadtb!CoCreateFreeThreadedMarshaler_0`, `aarsvc!0FtmBase@WRL@Microsoft`, `aboutsettingshandlers!CoCreateFreeThreadedMarshaler`, `aboutsettingshandlers!sub_1800127F8`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateFreeThreadedMarshaler(void* punkOuter, void* ppunkMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `punkOuter` | `void*` | `in` | `8/4B` | A pointer to the aggregating object's controlling IUnknown . |
| 1 | `ppunkMarshal` | `void*` | `out` | `8/4B` | Address of the pointer variable that receives the interface pointer to the aggregatable marshaler. |

- **Returns:** This function can return the standard return value E_OUTOFMEMORY, as well as the following value.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `RPC_E_WRONG_THREAD`, `E_INVALIDARG`, `E_NOINTERFACE`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoCreateFreeThreadedMarshaler(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateGuid`

**Kind:** `Function` | **Ordinal:** `260` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateguid)

Creates a GUID, a unique 128-bit integer used for CLSIDs and interface identifiers.

- **Direct Callees:** `rpcrt4!UuidCreate`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@I`
- **Callers (1,267 across corpus):** `aadtb!CreateGuid@StringUtility`, `accountaccessor!sub_1800168D0`, `accountaccessor!sub_180018E70`, `accountaccessor!sub_1800219D0`, `aclui!SqmStartSession@CSecurityDialogData`, `activationmanager!GetHostInfo`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateGuid(void* pguid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pguid` | `void*` | `out` | `8/4B` | A pointer to the requested GUID. |

- **Returns:** Errors returned by UuidCreate are wrapped as an HRESULT .
- **Possible Error / Status Codes:** `S_OK`, `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `E_INVALIDARG`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoCreateGuid(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateInstance`

**Kind:** `Function` | **Ordinal:** `261` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstance)

Creates and default-initializes a single object of the class associated with a specified CLSID.

- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceExCopy`, `combase!CoCreateInstanceWorker`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (12,493 across corpus):** `aadauthhelper!IsInternetConnected@AsyncNonce`, `aadjcsp!sub_180007AB0`, `aadjcsp!sub_180009384`, `aadtb!Connect@XMLHTTPWebRequest`, `aadtb!GetCookieInfoForUri@POPCookieInfoManagerAdapter`, `aadtb!GetUserTilePictureHash@DesktopAPI`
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
const auto res = CbNt::Layers::ComBase::InvokeCoCreateInstance(nullptr, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateInstanceEx`

**Kind:** `Function` | **Ordinal:** `262` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstanceex)

Creates an instance of a specific class on a specific computer.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceWorker`, `combase!1ComEventActivity`, `combase!0ComEventActivity`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!CoVrfAggressiveDllUnloadInSTA`, `combase!DoCreateInstance@CComActivator`, `combase!TLSAllocData@COleTls`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!ContainsAddress@?$AutoInitializeFromFunctionAddressCodeSegment@P6AJAEBU_GUID`
- **Callers (63 across corpus):** `apmon!CoCreateWithImpersonation@ImpersonationHelpers@P`, `authbroker!ActivateAuthHostProcess`, `catsrvut!GetTable@CSdtEvent`, `catsrvut!PopulateCache@CSdtEvent`, `catsrvut!Save@SubscriptionSaver`, `catsrvut!UpdateStore@CSdtEvent`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceEx(const void* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* pServerInfo, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const void*` | `in` | `8/4B` | The CLSID of the object to be created. |
| 1 | `punkOuter` | `void*` | `in` | `8/4B` | If this parameter non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the new instance's controlling IUnknown . |
| 2 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | A value from the CLSCTX enumeration. |
| 3 | `pServerInfo` | `void*` | `in` | `8/4B` | Information about the computer on which to instantiate the object. See COSERVERINFO . |
| 4 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This value must be greater than 0. |
| 5 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `CO_E_NOT_SUPPORTED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoCreateInstanceEx(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateInstanceExFromPackage`

**Kind:** `Function` | **Ordinal:** `263` | **CC:** `stdcall` | **x86 stack:** `24B`

Creates instance ex from package; delegates to `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceFromPackageWorker`, `combase!Return_Hr@in1diag3@details@wil`.

- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceFromPackageWorker`, `combase!Return_Hr@in1diag3@details@wil`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceExFromPackage(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, std::uint32_t resultCount, void* results)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 1 | `packageFamilyName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for package family name. |
| 2 | `punkOuter` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving punk outer on output. |
| 3 | `classContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying class context. |
| 4 | `resultCount` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of result count. |
| 5 | `results` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving results on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
wchar_t packageFamilyNameBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeCoCreateInstanceExFromPackage(nullptr, packageFamilyNameBuf, nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateInstanceFromApp`

**Kind:** `Function` | **Ordinal:** `264` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cocreateinstancefromapp)

Creates an instance of a specific class on a specific computer from within an app container.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!0ComEventActivity`, `combase!RoOriginateError`, `combase!Return_Hr@in1diag3@details@wil`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!CoVrfAggressiveDllUnloadInSTA`, `combase!HandleUsageInExitProcess@ComActivationApiContext@ExitProcessDiagnostics`, `combase!TLSAllocData@COleTls`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!DoCreateInstance@CComActivator`
- **Callers (3 across corpus):** `mfplat!GetDecoderInfo@CWICDecoderProxy`, `windows.data.pdf!CreateWICFactoryInstance`, `windows.data.pdf!_CreateWICImagingFactory@CPdfStatics@Pdf@Data@Wi`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceFromApp(const void* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* reserved, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const void*` | `in` | `8/4B` | The CLSID of the object to be created. |
| 1 | `punkOuter` | `void*` | `in, opt` | `8/4B` | If this parameter non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the new instance's controlling IUnknown . |
| 2 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | A value from the CLSCTX enumeration. |
| 3 | `reserved` | `void*` | `in, opt` | `8/4B` | Reserved for future use. |
| 4 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This value must be greater than 0. |
| 5 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `CLASS_E_NOAGGREGATION`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoCreateInstanceFromApp(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateInstanceFromPackage`

**Kind:** `Function` | **Ordinal:** `265` | **CC:** `stdcall` | **x86 stack:** `24B`

Creates instance from package; delegates to `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceFromPackageWorker`, `combase!Return_Hr@in1diag3@details@wil`.

- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!CoCreateInstanceFromPackageWorker`, `combase!Return_Hr@in1diag3@details@wil`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateInstanceFromPackage(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, const void* arg5, void** arg6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 1 | `packageFamilyName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for package family name. |
| 2 | `punkOuter` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving punk outer on output. |
| 3 | `classContext` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying class context. |
| 4 | `arg5` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg5 input data. |
| 5 | `arg6` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg6. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_NOTIMPL`
```cpp
wchar_t packageFamilyNameBuf[64]{};
void* arg6Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoCreateInstanceFromPackage(nullptr, packageFamilyNameBuf, nullptr, 0ULL, nullptr, &arg6Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoCreateObjectInContext`

**Kind:** `Function` | **Ordinal:** `266` | **CC:** `stdcall` | **x86 stack:** `16B`

Creates object in context; delegates to `combase!IsNotImplInterface@CStdWrapper`, `combase!InitChannelIfNecessary`, `combase!GetCurrentContext`, `combase!PerformCallback`.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!IsNotImplInterface@CStdWrapper`, `combase!InitChannelIfNecessary`, `combase!GetCurrentContext`, `combase!PerformCallback`, `combase!InternalRelease@CObjectContext`
- **Signature:** `std::int32_t CBNT_WINAPI CoCreateObjectInContext(void* arg1, std::uintptr_t arg2, const void* riid, void** arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 3 | `arg4` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg4. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`, `E_INVALIDARG`
```cpp
void* arg4Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoCreateObjectInContext(nullptr, 0ULL, nullptr, &arg4Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDeactivateObject`

**Kind:** `Function` | **Ordinal:** `267` | **CC:** `stdcall` | **x86 stack:** `8B`

Deactivates object; delegates to `combase!Request@COleStaticMutexSem`, `combase!GetCurrentContext`, `combase!Lookup@CPIDTable`, `combase!Deactivate@CIDObject`.

- **Direct Callees:** `combase!Request@COleStaticMutexSem`, `combase!GetCurrentContext`, `combase!Lookup@CPIDTable`, `combase!Deactivate@CIDObject`, `combase!Release@CIDObject`, `combase!Release@COleStaticMutexSem`
- **Callers (1 across corpus):** `comsvcs!ReleaseObject@CJITActivation`
- **Signature:** `std::int32_t CBNT_WINAPI CoDeactivateObject(void* arg1, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `CO_E_OBJNOTCONNECTED`
```cpp
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoDeactivateObject(nullptr, &arg2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDecodeProxy`

**Kind:** `Function` | **Ordinal:** `268` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codecodeproxy)

Locates the implementation of a Component Object Model (COM) interface in a server process given an interface to a proxied object.

- **Direct Callees:** `combase!DecodeProxy@CRpcResolver`
- **Signature:** `std::int32_t CBNT_WINAPI CoDecodeProxy(std::uint32_t param1, std::uint64_t param2, void* param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | The process ID of the process that contains the proxy. |
| 1 | `param2` | `std::uint64_t` | `in` | `8/8B` | The address of an interface on a proxy to the object. ui64ProxyAddress is considered a 64-bit value type, rather than a pointer to a 64-bit value, and isn't a pointer to an object in the debugger process. |
| 2 | `param3` | `void*` | `out` | `8/4B` | A structure that contains the process ID, the thread ID, and the address of the server. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_ACCESSDENIED`, `RPC_E_INVALID_IPID`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoDecodeProxy(0U, 0ULL, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDecrementMTAUsage`

**Kind:** `Function` | **Ordinal:** `269` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codecrementmtausage)

Releases the increment made by a previous call to the CoIncrementMTAUsage function.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!DecrementMTAUsageHelper`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (569 across corpus):** `aarsvc!_EServiceModule@Internal@Windows`, `aarsvc!_ESvcHostModule@Internal@Windows`, `aarsvc!Uninitialize@ServiceModuleBase@Internal@Windows`, `aboutsettingshandlers!sub_180012CF8`, `aboutsettingshandlers!sub_18001312C`, `aboutsettingshandlers!sub_18001C36C`
- **Signature:** `std::int32_t CBNT_WINAPI CoDecrementMTAUsage(void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cookie` | `void*` | `in` | `8/4B` | A PVOID variable that was set by a previous call to the CoIncrementMTAUsage function. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoDecrementMTAUsage(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDisableCallCancellation`

**Kind:** `Function` | **Ordinal:** `270` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisablecallcancellation)

Undoes the action of a call to CoEnableCallCancellation . Disables cancellation of synchronous calls on the calling thread when all calls to CoEnableCallCancellation are balanced by calls to CoDisableCallCancellation .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`
- **Callers (122 across corpus):** `activationmanager!1CRPCTimeoutAndWaitOnAppLaunchGrace`, `activationmanager!Activate@AppActivation`, `apmon!VirtualIppEndpoint::`anonymous namespace'::Endpo`, `applicationframe!sub_18005D35C`, `appxdeploymentextensions.desktop!sub_1800620BC`, `audiosrv!EndAppSvcCall@AtmosCheck`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisableCallCancellation(void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_CANCEL_DISABLED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoDisableCallCancellation(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDisconnectContext`

**Kind:** `Function` | **Ordinal:** `271` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisconnectcontext)

Disconnects all proxy connections that are being maintained on behalf of all interface pointers that point to objects in the current context. This function blocks connections until all objects are successfully disconnected or the time-out expires. Only the context that actually manages the objects should call CoDisconnectContext .

- **Direct Callees:** `combase!GetCurrentContext`, `combase!InternalDisconnectContext`
- **Callers (90 across corpus):** `aarsvc!DisconnectCallback@ServiceModule@Internal@Window`, `adpsvc!sub_180010DB8`, `appreadiness!Invoke@?$CLambda@V<lambda_8a612d30e8d56713d4d4c3`, `appxdeploymentserver!sub_1801F5DE0`, `assignedaccessmanagersvc!sub_18000CCB0`, `audiosrv!DisconnectCallback@ServiceModule@Internal@Window`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisconnectContext(std::uint32_t dwTimeout)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The time in milliseconds after which CoDisconnectContext returns even if the proxy connections for all objects have not been disconnected. INFINITE is an acceptable value for this parameter. |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, and E_OUTOFMEMORY, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `RPC_E_TIMEOUT`, `CO_E_NOTSUPPORTED`, `RPC_E_NO_CONTEXT`, `CO_E_NOT_SUPPORTED`, `OLE_E_NOTRUNNING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoDisconnectContext(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoDisconnectObject`

**Kind:** `Function` | **Ordinal:** `272` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-codisconnectobject)

Disconnects all remote process connections being maintained on behalf of all the interface pointers that point to a specified object. Only the process that actually manages the object should call CoDisconnectObject .

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!IsValidInterface`, `combase!IsApartmentInitialized`, `combase!CStdPSFactoryBuffer_QueryInterface`, `combase!GetCurrentContext`, `combase!Request@COleStaticMutexSem`, `combase!Lookup@CPIDTable`, `combase!Release@COleStaticMutexSem`, `combase!DisconnectObject@CStdMarshal`, `combase!Release@CStdIdentity`
- **Callers (78 across corpus):** `audiosrv!ProviderFinalRelease@CVolumeStrip`, `audiosrv!UnregisterAppDeploymentNotifications@AtmosCheck`, `bisrv!BipTaskInstanceCleanup`, `btagservice!DisconnectObjectsWithCallback@DisconnectableObje`, `combase!DisconnectAllObjects@CCtxConnectionManager`, `combase!Finish@CFinishObject@CLSvrClassEntry@CClassCache`
- **Signature:** `std::int32_t CBNT_WINAPI CoDisconnectObject(void* pUnk, std::uint32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to any interface derived from IUnknown on the object to be disconnected. |
| 1 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |

- **Returns:** This function returns S_OK to indicate that all connections to remote processes were successfully deleted.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OBJNOTCONNECTED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoDisconnectObject(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoEnableCallCancellation`

**Kind:** `Function` | **Ordinal:** `273` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coenablecallcancellation)

Enables cancellation of synchronous calls on the calling thread.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`
- **Callers (99 across corpus):** `activationmanager!Activate@AppActivation`, `apmon!VirtualIppEndpoint::`anonymous namespace'::Endpo`, `applicationframe!sub_18005CC04`, `appxdeploymentextensions.desktop!sub_180061E3C`, `audiosrv!BeginAppSvcCall@AtmosCheck`, `composerframework!sub_18001D948`
- **Signature:** `std::int32_t CBNT_WINAPI CoEnableCallCancellation(void* pReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |

- **Returns:** This function can return the standard return values S_OK, E_FAIL, E_INVALIDARG, and E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoEnableCallCancellation(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoFileTimeNow`

**Kind:** `Function` | **Ordinal:** `274` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofiletimenow)

Returns the current time as a FILETIME structure. Note This function is provided for compatibility with 16-bit Windows.

- **Direct Callees:** `kernelbase!GetSystemTime`, `kernelbase!SystemTimeToFileTime`, `kernelbase!GetLastError`
- **Callers (10 across corpus):** `cpfilters!sub_180037598`, `edgehtml!Create@CDwnPost`, `ieframe!ArchiveDocumentText@CMHTMLArchive`, `ieframe!NextItem@CACLHistory`, `mshtml!Create@CDwnPost`, `mshtml!SetFileTimeNow@CDOMStoreEntry`
- **Signature:** `std::int32_t CBNT_WINAPI CoFileTimeNow(void* fileTime)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileTime` | `void*` | `out` | `8/4B` | A pointer to the FILETIME structure that receives the current time. |

- **Returns:** This function returns S_OK to indicate success.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoFileTimeNow(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoFreeUnusedLibraries`

**Kind:** `Function` | **Ordinal:** `275` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofreeunusedlibraries)

Unloads any DLLs that are no longer in use, probably because the DLL no longer has any instantiated COM objects outstanding. Note This function is provided for compatibility with 16-bit Windows.

- **Signature:** `void CBNT_WINAPI CoFreeUnusedLibraries()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCoFreeUnusedLibraries(); !res.has_value()) { /* handle load error */ }
```

### `combase!CoFreeUnusedLibrariesEx`

**Kind:** `Function` | **Ordinal:** `276` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cofreeunusedlibrariesex)

Unloads any DLLs that are no longer in use and whose unload delay has expired.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!LogCoFreeUnusedLibrariesEx`, `combase!CCFreeUnused`, `combase!TLSAllocData@COleTls`
- **Callers (36 across corpus):** `aphostservice!OnStopping@APHostService`, `aphostservice!ServiceStop@ServiceBase`, `aphostservice!_ServiceMainInner@ServiceBase`, `bthavctpsvc!DispatchServiceStopped@AVCTPService`, `cdpsvc!ServiceStopCallback@NTService`, `combase!MTADllUnloadCallback@CDllHost`
- **Signature:** `void CBNT_WINAPI CoFreeUnusedLibrariesEx(std::uint32_t dwUnloadDelay, std::uint32_t dwReserved)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwUnloadDelay` | `std::uint32_t` | `in` | `4/4B` | The delay in milliseconds between the time that the DLL has stated it can be unloaded until it becomes a candidate to unload. |
| 1 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be 0. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `S_OK`
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCoFreeUnusedLibrariesEx(0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `combase!CoGetActivationState`

**Kind:** `Function` | **Ordinal:** `277` | **CC:** `stdcall` | **x86 stack:** `24B`

Retrieves activation state; delegates to `combase!QueryPIDForActivation@CRpcResolver`.

- **Direct Callees:** `combase!QueryPIDForActivation@CRpcResolver`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetActivationState(GUID gUID, std::uint32_t param2, std::uint32_t* param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `GUID` | `in` | `16/16B` | By-value 128-bit globally unique identifier (`GUID`, `g uid`, 16 bytes). |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param2. |
| 2 | `param3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param3 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t param3Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetActivationState(GUID{}, 0U, &param3Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetApartmentID`

**Kind:** `Function` | **Ordinal:** `278` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves apartment id; delegates to `combase!IsApartmentInitialized`, `combase!GetCurrentContext`, `combase!GetEmptyContext`, `combase!GetOrCreateCOMActivatorForCurrentApartment@CApartmentHashTable`.

- **Direct Callees:** `combase!IsApartmentInitialized`, `combase!GetCurrentContext`, `combase!GetEmptyContext`, `combase!GetOrCreateCOMActivatorForCurrentApartment@CApartmentHashTable`
- **Callers (5 across corpus):** `comsvcs!ConfigureSTAProperty@CSWCContextConfigurator`, `comsvcs!DoWorkOnCallingThread@CSTAActivity`, `comsvcs!GetApartment@WorkPool`, `comsvcs!GetObjContext@CActivityWorkQueue`, `comsvcs!WorkerLoop@CSTAThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetApartmentID(std::int32_t arg1, std::uint32_t* hCOMActivator)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `hCOMActivator` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing com activator storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_NOTIMPL`, `CO_E_NOTINITIALIZED`
```cpp
std::uint32_t hCOMActivatorVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetApartmentID(0, &hCOMActivatorVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetApartmentType`

**Kind:** `Function` | **Ordinal:** `279` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetapartmenttype)

Returns the current apartment type and type qualifier.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `kernel32!GetCurrentThreadId`
- **Callers (1,144 across corpus):** `aadtb!_IsCurrentOriginSTA@_ContextCallback@details@Con`, `aadtb!_IsNonBlockingThread@_Task_impl_base@details@Con`, `aboutsettingshandlers!CoGetApartmentType`, `aboutsettingshandlers!sub_180030090`, `aboutsettingshandlers!sub_180047474`, `aboutsettingshandlers!sub_18008D7B0`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetApartmentType(void* pAptType, void* pAptQualifier)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pAptType` | `void*` | `out` | `8/4B` | APTTYPE enumeration value that specifies the type of the current apartment. |
| 1 | `pAptQualifier` | `void*` | `out` | `8/4B` | APTTYPEQUALIFIER enumeration value that specifies the type qualifier of the current apartment. |

- **Returns:** Returns S_OK if the call succeeded. Otherwise, one of the following error codes is returned.
- **Possible Error / Status Codes:** `S_OK`, `E_FAIL`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetApartmentType(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCallContext`

**Kind:** `Function` | **Ordinal:** `280` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcallcontext)

Retrieves the context of the current call on the current thread.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!QueryInterface@CServerSecurity`, `combase!TLSAllocData@COleTls`, `kernelbase!GetModuleHandleW`, `kernelbase!LoadLibraryExW`, `kernelbase!GetProcAddress`, `kernelbase!GetLastError`, `combase!0CGuidStr`, `combase!ComTraceMessage`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (334 across corpus):** `aadtb!AuthorizeCallingAppForSSOCookieGet@CodeSecurity`, `aadtb!GetCallingProcessHandle@CallerIdentity`, `aadwamextension!GetCallingProcessHandle@CallerIdentity`, `aarsvc!GetActivationSignalDetectorFromId@SignalDetector`, `aarsvc!GetAll@SignalDetectorStaticsInternal@Internal@Co`, `aarsvc!GetByType@SignalDetectorStaticsInternal@Internal`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallContext(const void* riid, void** ppInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | Interface identifier (IID) of the call context that is being requested. If you are using the default call context supported by standard marshaling, IID_IServerSecurity is available. |
| 1 | `ppInterface` | `void**` | `out` | `8/4B` | Address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppInterface contains the requested interface pointer. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_FILE_NOT_FOUND`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
void* ppInterfaceOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetCallContext(nullptr, &ppInterfaceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCallState`

**Kind:** `Function` | **Ordinal:** `281` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves call state.

- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallState(std::uint32_t arg1, std::uint32_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |
| 1 | `arg2` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
std::uint32_t arg2Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetCallState(0U, &arg2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCallerTID`

**Kind:** `Function` | **Ordinal:** `282` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcallertid)

Returns a pointer to a DWORD that contains the apartment ID of the caller's thread.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`
- **Callers (97 across corpus):** `activationmanager!GetCoreWindowForCallingThread@UserAwareWindowIde`, `appextension!GetCoreWindowForCallingThread@CallerIdentity`, `authbroker!GetAndVerifyAuthBrokerClientContext`, `authbroker!_GetAuthBrokerClientInfoFromRpcThread`, `certenroll!GetCoreWindowForCallingThread@CallerIdentity`, `clipboardserver!sub_18001F874`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCallerTID(std::uint32_t* lpdwTID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpdwTID` | `std::uint32_t*` | `out` | `8/4B` | Receives the apartment ID of the caller's thread. For a single threaded apartment (STA), this is the current thread ID. For a multithreaded apartment (MTA), the value is 0. For a neutral apartment (NA), the value is -1. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_FALSE`, `E_OUTOFMEMORY`, `E_INVALIDARG`
```cpp
std::uint32_t lpdwTIDVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetCallerTID(&lpdwTIDVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCancelObject`

**Kind:** `Function` | **Ordinal:** `283` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcancelobject)

Obtains a pointer to a call control interface, normally ICancelMethodCalls , on the cancel object corresponding to an outbound COM method call pending on the same or another client thread.

- **Direct Callees:** `combase!GetEntry@CCallTable`, `combase!InternalRelease@?$ComPtr@UICancelMethodCalls`, `kernel32!GetCurrentThreadId`
- **Callers (2 across corpus):** `ole32!TimerCallback@ClipboardWatchdog`, `usermgr!CancelCall@WatchdogEventCallMonitor@Events@Inter`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCancelObject(std::uint32_t dwThreadId, const void* iid, void** ppUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwThreadId` | `std::uint32_t` | `in` | `4/4B` | The identifier of the thread on which the pending COM call is to be canceled. If this parameter is 0, the call is on the current thread. |
| 1 | `iid` | `const void*` | `in` | `8/4B` | The globally unique identifier of an interface on the cancel object for the call to be canceled. This argument is usually IID_ICancelMethodCalls. |
| 2 | `ppUnk` | `void**` | `out` | `8/4B` | Receives the address of a pointer to the interface specified by riid . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_CANCEL_DISABLED`, `RPC_E_NO_CONTEXT`
```cpp
void* ppUnkOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetCancelObject(0U, nullptr, &ppUnkOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetClassObject`

**Kind:** `Function` | **Ordinal:** `284` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetclassobject)

Provides a pointer to an interface on a class object associated with a specified CLSID.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!0ComEventActivity`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!DoGetClassObject@CComActivator`, `combase!1ComEventActivity`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`, `combase!1ApiContext@ExitProcessDiagnostics`
- **Callers (250 across corpus):** `aarsvc!ForceRefreshOneSettingViaBroker@VoiceActivationP`, `acmigration!SyncCallThread`, `activeds!ADSIMkParseDisplayNameForOneCore`, `agentactivationruntimewindows!ForceRefreshOneSettingViaBroker@AgentActivaction`, `apmon!GetPrintSupportSessionManager@PrintSupportJobHan`, `appointmentapis!RuntimeClassInitialize@AppointmentDataProviderTr`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetClassObject(const void* rclsid, std::uint32_t dwClsContext, void* pvReserved, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID associated with the data and code that you will use to create the objects. |
| 1 | `dwClsContext` | `std::uint32_t` | `in` | `4/4B` | The context in which the executable code is to be run. To enable a remote activation, include CLSCTX_REMOTE_SERVER. For more information on the context values and their use, see the CLSCTX enumeration. |
| 2 | `pvReserved` | `void*` | `in, opt` | `8/4B` | A pointer to computer on which to instantiate the class object. If this parameter is NULL , the class object is instantiated on the current computer or at the computer specified under the class's RemoteServerName key, according to the interpretation of the... |
| 3 | `riid` | `const void*` | `in` | `8/4B` | Reference to the identifier of the interface, which will be supplied in _ppv_ on successful return. |
| 4 | `ppv` | `void*` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid . Upon successful return, * ppv contains the requested interface pointer. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`, `REGDB_E_READREGDB`, `CO_E_DLLNOTFOUND`, `CO_E_APPNOTFOUND`, `E_ACCESSDENIED`, `CO_E_ERRORINDLL`, `CO_E_APPDIDNTREG`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetClassObject(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetClassObjectFromPackage`

**Kind:** `Function` | **Ordinal:** `285` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves class object from package; delegates to `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!0ComEventActivity`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!0ComEventActivity`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!Return_Hr@in1diag3@details@wil`, `kernelbase!VerifyPackageFamilyName`, `combase!Return_Win32@in1diag3@details@wil`, `combase!$LogIfNotMainPackageFamily@AEAY0BM@$$CBDAEBU_GUID`, `combase!reset@?$unique_ptr@USRCacheManager`, `combase!TLSAllocData@COleTls`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetClassObjectFromPackage(void* rclsid, wchar_t* packageFamilyName, std::uintptr_t arg3, const void* riid, void** ppvClassObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rclsid storage. |
| 1 | `packageFamilyName` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for package family name. |
| 2 | `arg3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg3. |
| 3 | `riid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying riid input data. |
| 4 | `ppvClassObj` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv class obj. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `E_NOTIMPL`
```cpp
wchar_t packageFamilyNameBuf[64]{};
void* ppvClassObjOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetClassObjectFromPackage(nullptr, packageFamilyNameBuf, 0ULL, nullptr, &ppvClassObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetClassVersion`

**Kind:** `Function` | **Ordinal:** `286` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves class version; delegates to `combase!GetComCatalogObject`.

- **Direct Callees:** `combase!GetComCatalogObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetClassVersion(void* param1, std::uint32_t* param2, std::uint32_t* param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `param2` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param2 storage. |
| 2 | `param3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param3 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t param2Val{};
std::uint32_t param3Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetClassVersion(nullptr, &param2Val, &param3Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetContextToken`

**Kind:** `Function` | **Ordinal:** `287` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcontexttoken)

Returns a pointer to an implementation of IObjContext for the current context.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!IsThreadInNTA`, `combase!TLSAllocData@COleTls`
- **Callers (59 across corpus):** `combase!DoCallback@CRemoteUnknown`, `constraintindex.search!Get@?$Agile@PE$AAU?$IAsyncOperationWithProgress@`, `constraintindex.search!Get@?$Agile@PE$AAU?$IVectorView@PE$AAUISettingRe`, `constraintindex.search!Get@?$Agile@PE$AAU?$IVectorView@PE$AAVDownloadOp`, `constraintindex.search!Get@?$Agile@PE$AAU?$IVectorView@PE$AAVStorageFol`, `constraintindex.search!Get@?$Agile@PE$AAU?$IVectorView@PE$AAVSystemSett`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetContextToken(std::uintptr_t* pToken)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pToken` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to an implementation of IObjContext for the current context. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `CO_E_NOTINITIALIZED`
```cpp
std::uintptr_t pTokenVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetContextToken(&pTokenVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCurrentLogicalThreadId`

**Kind:** `Function` | **Ordinal:** `288` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcurrentlogicalthreadid)

Returns the logical thread identifier of the current physical thread.

- **Direct Callees:** `combase!TLSGetLogicalThread`
- **Callers (19 across corpus):** `chakra!Initialize@AsyncWinRTCompletionHandlerPriorityWr`, `chakra!Invoke@AsyncWinRTCompletionHandlerPriorityWrappe`, `comsvcs!CallBypassingLock`, `comsvcs!CallRequiresTransaction`, `comsvcs!DeliverNotifications@CRMClerk`, `comsvcs!Enter@CJITActivation`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetCurrentLogicalThreadId(void* pguid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pguid` | `void*` | `out` | `8/4B` | A pointer to a GUID that contains the logical thread ID on return. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetCurrentLogicalThreadId(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetCurrentProcess`

**Kind:** `Function` | **Ordinal:** `289` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetcurrentprocess)

Returns a value that is unique to the current thread. CoGetCurrentProcess can be used to avoid thread ID reuse problems.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!GetThreadID@CRpcResolver`, `kernelbase!GetTickCount`, `combase!TLSAllocData@COleTls`
- **Callers (3 across corpus):** `combase!CoRegisterMallocSpy`, `ole32!GetLocalRunningObjectForDde`, `ole32!Register@CRunningObjectTable`
- **Signature:** `std::uint32_t CBNT_WINAPI CoGetCurrentProcess()`

- **Returns:** The function returns the unique identifier of the current thread.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetCurrentProcess();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CoGetDefaultContext`

**Kind:** `Function` | **Ordinal:** `290` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetdefaultcontext)

Retrieves a reference to the default context of the specified apartment.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Dispatches `switch (aptType)` across 4 case(s) (incl. `APTTYPE_STA`, `APTTYPE_MTA`, `APTTYPE_NA`, `APTTYPE_MAINSTA`).
- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!Request@COleStaticMutexSem`, `combase!TLSLookupThreadId`, `combase!Release@COleStaticMutexSem`
- **Callers (4 across corpus):** `combase!CreateInstance@CApartmentActivator`, `combase!GetActivationPropertiesIn`, `combase!CoTestIssueRundown`, `comsvcs!SwitchApartmentsAndCreateObject@CPool`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetDefaultContext(std::int32_t param1, const void* gUID, void** param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | The apartment type of the default context that is being requested. This parameter can be one of the following values. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | The interface identifier (IID) of the interface that is being requested on the default context. Typically, the caller requests IID_IObjectContext. The default context does not support all of the normal object context interfaces. |
| 2 | `param3` | `void**` | `out` | `8/4B` | A reference to the interface specified by riid on the default context. If the object's component is non-configured, (that is, the object's component has not been imported into a COM+ application), or if the CoGetDefaultContext function is called from a... |

- **Returns:** This method can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `CO_E_NOTINITIALIZED`, `E_NOINTERFACE`
```cpp
void* param3Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetDefaultContext(0, nullptr, &param3Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetErrorInfo`

**Kind:** `Function` | **Ordinal:** `291` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves error info; delegates to `combase!QueryInterface@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!Release@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!TlsClearErrorInfo`, `combase!TLSAllocData@COleTls`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!QueryInterface@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!Release@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!TlsClearErrorInfo`, `combase!TLSAllocData@COleTls`, `combase!Release@CErrorObject`
- **Callers (148 across corpus):** `activationmanager!Activate@AppActivation`, `appxdeploymentclient!$get_runtime_activation_factory_impl@$00@impl@wi`, `appxdeploymentclient!0hresult_error@winrt`, `appxdeploymentclient!CreateSchemaCache@CommonHelpers@AppxProvisionPac`, `appxdeploymentclient!originate@hresult_error@winrt`, `appxdeploymentclient!GetErrorInfo_0`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetErrorInfo(std::int32_t arg1, void** ppvObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `ppvObject` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv object. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_FALSE`, `S_OK`
```cpp
void* ppvObjectOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetErrorInfo(0, &ppvObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetInstanceFromFile`

**Kind:** `Function` | **Ordinal:** `292` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetinstancefromfile)

Creates a new object and initializes it from a file using IPersistFile::Load .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`, `combase!DoGetInstanceFromFile@CComActivator`, `combase!1ApiContext@ExitProcessDiagnostics`
- **Callers (1 across corpus):** `ole32!BindToObject@CFileMoniker`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInstanceFromFile(void* pServerInfo, void* pClsid, void* punkOuter, std::uint32_t dwClsCtx, std::uint32_t grfMode, wchar_t* pwszName, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a COSERVERINFO structure that specifies the computer on which to instantiate the object and the authentication setting to be used. |
| 1 | `pClsid` | `void*` | `in, opt` | `8/4B` | A pointer to the class identifier of the object to be created. This parameter can be NULL , in which case there is a call to GetClassFile , using pwszName as its parameter to get the class of the object to be instantiated. |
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
const auto res = CbNt::Layers::ComBase::InvokeCoGetInstanceFromFile(nullptr, nullptr, nullptr, 0U, 0U, pwszNameBuf, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetInstanceFromIStorage`

**Kind:** `Function` | **Ordinal:** `293` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetinstancefromistorage)

Creates a new object and initializes it from a storage object through an internal call to IPersistFile::Load .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`, `combase!DoGetInstanceFromStorage@CComActivator`, `combase!1ApiContext@ExitProcessDiagnostics`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInstanceFromIStorage(void* pServerInfo, void* pClsid, void* punkOuter, std::uint32_t dwClsCtx, void* pstg, std::uint32_t dwCount, void* pResults)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pServerInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a COSERVERINFO structure that specifies the computer on which to instantiate the object and the authentication setting to be used. |
| 1 | `pClsid` | `void*` | `in, opt` | `8/4B` | A pointer to the class identifier of the object to be created. This parameter can be NULL , in which case there is a call to IStorage::Stat to find the class of the object. |
| 2 | `punkOuter` | `void*` | `in, opt` | `8/4B` | When non- NULL , indicates the instance is being created as part of an aggregate, and punkOuter is to be used as the pointer to the new instance's controlling IUnknown . |
| 3 | `dwClsCtx` | `std::uint32_t` | `in` | `4/4B` | Values from the CLSCTX enumeration. |
| 4 | `pstg` | `void*` | `in` | `8/4B` | A pointer to the storage object used to initialize the object with IPersistFile::Load . This parameter cannot be NULL . |
| 5 | `dwCount` | `std::uint32_t` | `in` | `4/4B` | The number of structures in pResults . This parameter must be greater than 0. |
| 6 | `pResults` | `void*` | `inout` | `8/4B` | An array of MULTI_QI structures. Each structure has three members: the identifier for a requested interface ( pIID ), the location to return the interface pointer ( pItf ) and the return value of the call to QueryInterface ( hr ). |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetInstanceFromIStorage(nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetInterfaceAndReleaseStream`

**Kind:** `Function` | **Ordinal:** `294` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetinterfaceandreleasestream)

Unmarshals a buffer containing an interface pointer and releases the stream when an interface pointer has been marshaled from another thread to the calling thread.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!IsValidInterface`, `combase!CoUnmarshalInterface`, `combase!Release@CMemStm`, `combase!Return_Win32Msg@in1diag3@details@wil`
- **Callers (473 across corpus):** `aadtb!_Perform@?$_MarshalHelper@U?$IVectorView@PE$AAVW`, `aadtb!_Perform@?$_MarshalHelper@UIAsyncAction@Foundati`, `aadtb!_Perform@?$_MarshalHelper@UIBuffer@Streams@Stora`, `aadtb!_Perform@?$_MarshalHelper@UIStorageItem@Storage@`, `aadtb!_Perform@?$_MarshalHelper@VStorageFile@Storage@W`, `aadtb!_Perform@?$_MarshalHelper@VStorageFolder@Storage`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetInterfaceAndReleaseStream(void* pStm, const void* iid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the IStream interface on the stream to be unmarshaled. |
| 1 | `iid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface requested from the unmarshaled object. |
| 2 | `ppv` | `void*` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer to the unmarshaled interface. |

- **Returns:** This function can return the standard return values S_OK and E_INVALIDARG, as well as any of the values returned by CoUnmarshalInterface .
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `ERROR_POSSIBLE_DEADLOCK`, `E_FAIL`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTCONNECTED`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetInterfaceAndReleaseStream(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetMalloc`

**Kind:** `Function` | **Ordinal:** `295` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetmalloc)

Retrieves a pointer to the default OLE task memory allocator (which supports the system implementation of the IMalloc interface) so applications can call its methods to manage memory.

- **Callers (537 across corpus):** `aadjcsp!sub_18000AC40`, `abovelockapphost!sub_180023F08`, `aclui!Realloc@CTCoAllocPolicy`, `actioncenter!_CoTaskMemSize@CTCoAllocPolicy`, `actionqueue!Init@CWcpDll`, `activationmanager!_CoTaskMemSize@CTCoAllocPolicy`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetMalloc(std::uint32_t dwMemContext, void* ppMalloc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMemContext` | `std::uint32_t` | `in` | `4/4B` | This parameter must be 1. |
| 1 | `ppMalloc` | `void*` | `out` | `8/4B` | The address of an IMalloc* pointer variable that receives the interface pointer to the memory allocator. |

- **Returns:** This function can return the standard return values S_OK, E_INVALIDARG, and E_OUTOFMEMORY.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetMalloc(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetMarshalSizeMax`

**Kind:** `Function` | **Ordinal:** `296` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetmarshalsizemax)

Returns an upper bound on the number of bytes needed to marshal the specified interface pointer to the specified object.

- **Direct Callees:** `combase!CoGetMarshalSizeMaxEx`
- **Callers (46 across corpus):** `avifil32!sub_180010AB0`, `combase!GetIFDFromInterface`, `combase!GetSize@ContextInfo`, `comsvcs!FaultInMarshalBuffer@CRootTransactionStream`, `comsvcs!GetMarshalSizeMax@CTransactionMarshal`, `comsvcs!GetMarshalSizeMax@CTrkInfoCollection`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetMarshalSizeMax(std::uint32_t* pulSize, const void* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pulSize` | `std::uint32_t*` | `out` | `8/4B` | A pointer to the upper-bound value on the size, in bytes, of the data packet to be written to the marshaling stream. If this parameter is 0, the size of the packet is unknown. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface whose pointer is to be marshaled. This interface must be derived from the IUnknown interface. |
| 2 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 3 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. Values for dwDestContext come from the enumeration MSHCTX . |
| 4 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 5 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether the data to be marshaled is to be transmitted back to the client process the normal case or written to a global table, where it can be retrieved by multiple clients. Values come from the enumeration MSHLFLAGS . |

- **Returns:** This function can return the standard return value E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
std::uint32_t pulSizeVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetMarshalSizeMax(&pulSizeVal, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetModuleArchitecture`

**Kind:** `Function` | **Ordinal:** `297` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves module architecture; delegates to `kernelbase!CreateFileW`, `kernelbase!GetFileSizeEx`, `kernelbase!CreateFileMappingW`, `kernelbase!MapViewOfFile`; reaches syscall(s) `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`.

- **Internal Behavior / Modes:** Contains WoW64 / 32-bit compatibility path.
- **Direct Callees:** `kernelbase!CreateFileW`, `kernelbase!GetFileSizeEx`, `kernelbase!CreateFileMappingW`, `kernelbase!MapViewOfFile`, `ntdll!RtlImageNtHeaderEx`, `ntdll!RtlWow64GetEquivalentMachineCHPE`, `ntdll!RtlNtStatusToDosError`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@PEAGJ`, `kernelbase!UnmapViewOfFile`
- **Syscall Reach:** `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Callers (12 across corpus):** `appxdeploymentextensions.desktop!sub_1800DD470`, `appxdeploymentextensions.desktop!sub_18013B980`, `appxdeploymentextensions.onecore!CalculateBinaryCompatibilityPropertiesIfNecessar`, `appxdeploymentextensions.onecore!GetSupportedArchitecturesBasedOnDllPaths@Package`, `appxdeploymentextensions.onecore!ParsePerArchitectureDllPaths@PackagedComExtensio`, `appxdeploymentextensions.onecore!TryGetArchitectureOfSurrogateClass@PackagedComEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetModuleArchitecture(wchar_t* fileName, const void* pExeArchitecture)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for file name. |
| 1 | `pExeArchitecture` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying exe architecture input data. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `ERROR_USER_APC`, `ERROR_INVALID_PARAMETER`, `ERROR_FILE_HANDLE_REVOKED`, `ERROR_NEEDS_REMEDIATION`, `ERROR_OBJECT_NAME_EXISTS`, `ERROR_LOCK_VIOLATION`, `ERROR_BAD_EXE_FORMAT`, `ERROR_FILE_INVALID`, `INVALID_HANDLE_VALUE`, `ERROR_ALREADY_EXISTS`, `ERROR_DISK_FULL`
```cpp
wchar_t fileNameBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetModuleArchitecture(fileNameBuf, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetModuleType`

**Kind:** `Function` | **Ordinal:** `298` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves module type; delegates to `combase!CoGetModuleArchitecture`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@PEAGJ`; reaches syscall(s) `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`.

- **Direct Callees:** `combase!CoGetModuleArchitecture`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@PEAGJ`
- **Syscall Reach:** `NtQueryInformationFile`, `NtCreateSection`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`
- **Callers (10 across corpus):** `catsrv!CheckAssembliesForBitness`, `catsrv!RegisterRuntimeAssembly`, `catsrvut!CheckDllTypes@CCOMComponentRegistrar`, `catsrvut!RegisterDll@CCOMComponentRegistrar`, `catsrvut!SetErrorIfClsidAlreadyInstalled@CCOMComponentReg`, `catsrvut!TestUserDll@CCOMComponentRegistrar`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetModuleType(wchar_t* fileName, std::uint32_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for file name. |
| 1 | `arg2` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `ERROR_BAD_EXE_FORMAT`, `S_OK`, `E_OUTOFMEMORY`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `ERROR_USER_APC`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
wchar_t fileNameBuf[64]{};
std::uint32_t arg2Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoGetModuleType(fileNameBuf, &arg2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetObjectContext`

**Kind:** `Function` | **Ordinal:** `299` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetobjectcontext)

Returns the context for the current object.

- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!GetCurrentContext`, `combase!QueryInterface@CObjectContext`
- **Callers (523 across corpus):** `aadtb!0?$_AsyncInfoImpl@PE$AAUIAsyncAction@Foundation@`, `aadtb!0?$_ContinuationTaskHandle@VAccountId`, `aadtb!0?$_ContinuationTaskHandle@VCSecureString`, `aadtb!R<lambda_7b8498a12273488957d4576d2e3cda73>`, `aadtb!_FinalizeAndRunContinuations@?$_Task_impl@PE$AAU`, `aadtb!_FinalizeAndRunContinuations@?$_Task_impl@PE$AAV`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetObjectContext(const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | A reference to the ID of an interface that is implemented on the context object. For objects running within COM applications, IID_IComThreadingInfo, IID_IContext, and IID_IContextCallback are available. |
| 1 | `ppv` | `void*` | `out` | `8/4B` | The address of a pointer to the interface specified by riid on the context object. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_NOINTERFACE`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetObjectContext(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetPSClsid`

**Kind:** `Function` | **Ordinal:** `300` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetpsclsid)

Returns the CLSID of the DLL that implements the proxy and stub for the specified interface.

- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!Request@COleStaticMutexSem`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_FixUAFInReleaseServerInterfaceHelper`, `combase!GetPSClsidHelper@CRIFTable`, `combase!4OpaqueString@ObjectLibrary`, `combase!Release@COleStaticMutexSem`, `combase!WindowsDeleteString`, `combase!Return_Hr@in1diag3@details@wil`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `audiosrv!AddProcessingModeSupport_for_VSS@EffectPack`, `audiosrv!InitializeStreamAndModeDescriptors`, `audiosrv!IsAppPinningEnabled@CSpatialAudioResourceManager`, `audiosrv!IsLegacyVssRelevant@CSpatialAudioTech`, `mshtml!IsHVSIEnabled_Platform`, `netcenter!_AddTaskLinks@CSNOCplCore`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetPSClsid(const void* riid, void* pClsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | The interface whose proxy/stub CLSID is to be returned. |
| 1 | `pClsid` | `void*` | `out` | `8/4B` | Specifies where to store the proxy/stub CLSID for the interface specified by riid . |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `REGDB_E_IIDNOTREG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetPSClsid(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetProcessIdentifier`

**Kind:** `Function` | **Ordinal:** `301` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves process identifier.

- **Callers (1 across corpus):** `comsvcs!HandleTrackingInitialization@CMTSPackage`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetProcessIdentifier(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetProcessIdentifier(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetStandardMarshal`

**Kind:** `Function` | **Ordinal:** `302` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetstandardmarshal)

Creates a default, or standard, marshaling object in either the client process or the server process, depending on the caller, and returns a pointer to that object's IMarshal implementation.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Checks flag/bitmask branch(es): `mshlflags & 0x7FF8FFC0`.
- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!QueryInterface@ActivationPropertiesOut`, `combase!QueryInterface@ActivationPropertiesIn`, `combase!IUnknown_QueryInterface_Proxy`, `combase!QueryInterface@CStdIdentity`, `combase!$IID_PPV_ARGS_Helper@V?$ComPtr@UIMarshalingStream`, `combase!GetUnmarshalClass@CStdMarshal`, `combase!EnterNTA`, `combase!GetCurrentContext`, `combase!GetCurrentApartmentId`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Callers (30 across corpus):** `applicationframe!sub_18001B090`, `combase!CoRegisterDisconnectCallback`, `combase!GetWinRTActivationFactory@CObjServer`, `combase!GetWinRTInprocClassCrossApartmentCallback@CClass`, `coml2!GetMarshalSizeMax@CExposedDocFile`, `coml2!GetMarshalSizeMax@CExposedStream`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetStandardMarshal(const void* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags, void* ppMarshal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface whose pointer is to be marshaled. This interface must be derived from the IUnknown interface. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. |
| 2 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. Values come from the enumeration MSHCTX . |
| 3 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 4 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | Indicates whether the data to be marshaled is to be transmitted back to the client process (the normal case) or written to a global table where it can be retrieved by multiple clients. Values come from the MSHLFLAGS enumeration. |
| 5 | `ppMarshal` | `void*` | `out` | `8/4B` | The address of IMarshal* pointer variable that receives the interface pointer to the standard marshaler. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_STACK`, `STATUS_UNWIND`, `STATUS_INVALID_DISPOSITION`, `STATUS_UNWIND_CONSOLIDATE`, `STATUS_LONGJUMP`, `STATUS_BAD_FUNCTION_TABLE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetStandardMarshal(nullptr, nullptr, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetStdMarshalEx`

**Kind:** `Function` | **Ordinal:** `303` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogetstdmarshalex)

Creates an aggregated standard marshaler for use with lightweight client-side handlers.

- **Direct Callees:** `combase!IsValidInterface`, `combase!InitChannelIfNecessary`, `combase!$QueryInterface@UINoMarshal`, `combase!GetStdId`, `combase!Release@CStdIdentity`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@$$V`
- **Callers (35 across corpus):** `abovelockapphost!sub_18003FDEC`, `activationmanager!_GetStdMarshaler@CWrlLightweightHandlerBase`, `coreuicomponents!QueryInterface@?$CWrlLightweightHandlerClient@U?`, `coreuicomponents!_GetStdMarshaler@CWrlLightweightHandlerBase`, `edgecontent!CWebBrowserHandler_CreateInstance`, `edgehtml!AccessAllowedWorker@COmWindowProxy`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetStdMarshalEx(void* pUnkOuter, std::uint32_t smexflags, void* ppUnkInner)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnkOuter` | `void*` | `in` | `8/4B` | A pointer to the controlling IUnknown . |
| 1 | `smexflags` | `std::uint32_t` | `in` | `4/4B` | One of two values indicating whether the aggregated standard marshaler is on the client side or the server side. These flags are defined in the STDMSHLFLAGS enumeration. |
| 2 | `ppUnkInner` | `void*` | `out` | `8/4B` | On successful return, address of pointer to the IUnknown interface on the newly-created aggregated standard marshaler. If an error occurs, this value is NULL . |

- **Returns:** This function returns S_OK.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetStdMarshalEx(nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetSystemSecurityPermissions`

**Kind:** `Function` | **Ordinal:** `304` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cogetsystemsecuritypermissions)

Returns the default values of the Security Descriptors of the machine-wide launch and access permissions, as well as launch and access limits.

- **Direct Callees:** `combase!GetSystemSecurityDescriptors@CRpcResolver`
- **Callers (1 across corpus):** `comuid!sub_180010D2C`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetSystemSecurityPermissions(std::int32_t param1, void** param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | A value from the COMSD enumeration. Specifies the type of the requested system security permissions, such as launch permissions, access permissions, launch restrictions, and access restrictions. |
| 1 | `param2` | `void**` | `out` | `8/4B` | Pointer to a caller-supplied variable that this routine sets to the address of a buffer containing the SECURITY_DESCRIPTOR for the system security permissions. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_FAIL`, `E_OUTOFMEMORY`
```cpp
void* param2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoGetSystemSecurityPermissions(0, &param2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoGetTreatAsClass`

**Kind:** `Function` | **Ordinal:** `305` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cogettreatasclass)

Returns the CLSID of an object that can emulate the specified object.

- **Direct Callees:** `combase!CoGetTreatAsClassWorker`
- **Callers (25 across corpus):** `appventsubsystems64!0ComRegistryEntry@VirtualCOM@Subsystems@AppV`, `combase!Complete@CClassEntry@CClassCache`, `combase!GetClassInformationForDde@CClassCache`, `combase!GetClassObjectActivator@CClassCache`, `combase!GetClassObjectActivatorOld@CClassCache`, `combase!GetRootTreatAsClass`
- **Signature:** `std::int32_t CBNT_WINAPI CoGetTreatAsClass(const void* clsidOld, const void* pClsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const void*` | `in` | `8/4B` | The CLSID of the object that can be emulated (treated as) an object with a different CLSID. |
| 1 | `pClsidNew` | `const void*` | `out` | `8/4B` | A pointer to where the CLSID that can emulate clsidOld objects is retrieved. This parameter cannot be NULL . If there is no emulation information for clsidOld objects, the clsidOld parameter is supplied. |

- **Returns:** This function can return the following values, as well as any error values returned by the CLSIDFromString function.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `REGDB_E_READREGDB`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoGetTreatAsClass(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoImpersonateClient`

**Kind:** `Function` | **Ordinal:** `306` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coimpersonateclient)

Enables the server to impersonate the client of the current call for the duration of the call.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!QueryInterface@CServerSecurity`, `combase!ImpersonateClient@CServerSecurity`, `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`, `kernelbase!GetModuleHandleW`, `kernelbase!LoadLibraryExW`, `kernelbase!GetProcAddress`, `kernelbase!GetLastError`, `combase!wStringFromGUID2`, `combase!ComTraceMessage`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (491 across corpus):** `activationmanager!ActivateApplicationForComponentUI@ApplicationAct`, `activationmanager!GetCallerImpersonationToken@ApplicationActivatio`, `activationmanager!_CheckDebugPermission@ActivationManagerShim@Exec`, `adpsvc!sub_18000DD08`, `adpsvc!sub_180019038`, `appcontracts!GetCallerImpersonationToken`
- **Signature:** `std::int32_t CBNT_WINAPI CoImpersonateClient()`

- **Returns:** This function supports the standard return values, including S_OK.
- **Possible Error / Status Codes:** `S_OK`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_FILE_NOT_FOUND`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoImpersonateClient();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoIncrementMTAUsage`

**Kind:** `Function` | **Ordinal:** `307` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coincrementmtausage)

Keeps MTA support active when no MTA threads are running.

- **Direct Callees:** `combase!IsRunningInRPCSS`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!IncrementMTAUsageHelper`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (368 across corpus):** `aboutsettingshandlers!sub_18001D1A8`, `accountsrt!sub_1800130AC`, `activationmanager!GetAppContainerDirectoryExclusions@StateRepoPack`, `apisethost.appexecutionalias!<lambda_8f68228c3417552bad88c133b8d028f2>::opera`, `apisethost.appexecutionalias!<lambda_d633dd4a9a49a84a3c9428bd0b0a3282>::opera`, `appointmentapis!StartSelf@MakeAsyncWorkerBase@details`
- **Signature:** `std::int32_t CBNT_WINAPI CoIncrementMTAUsage(void* pCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pCookie` | `void*` | `out` | `8/4B` | Address of a PVOID variable that receives the cookie for the CoDecrementMTAUsage function, or NULL if the call fails. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoIncrementMTAUsage(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoInitializeEx`

**Kind:** `Function` | **Ordinal:** `308` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinitializeex)

Initializes the COM library for use by the calling thread, sets the thread's concurrency model, and creates a new apartment for the thread if one is required.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwCoInit & 0xE`, `dwCoInit & 0xA`.
- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!_CoInitializeEx`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!IsInSendMessageExPresent`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@KJ`, `combase!IsTaskName`, `combase!Return_Hr@in1diag3@details@wil`, `combase!1ApiContext@ExitProcessDiagnostics`
- **Callers (2,382 across corpus):** `aadauthhelper!IsInternetConnected@AsyncNonce`, `aarsvc!ServiceMainSharedProcess@?$Service@VAgentActivat`, `aboutsettingshandlers!sub_18001D1A8`, `aboutsettingshandlers!sub_18001D4DC`, `aboutsettingshandlers!sub_18001DC08`, `accountsrt!sub_180032D58`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitializeEx(void* pvReserved, std::uint32_t dwCoInit)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 1 | `dwCoInit` | `std::uint32_t` | `in` | `4/4B` | The concurrency model and initialization options for the thread. Values for this parameter are taken from the COINIT enumeration. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoInitializeEx(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoInitializeSecurity`

**Kind:** `Function` | **Ordinal:** `309` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinitializesecurity)

Registers security and sets the default security values for the process.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwCapabilities & 0x4000`, `g_GLBOPT_RoFlags & 0x40`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!Query@FeatureDevelopmentProperties`, `combase!IsApartmentInitialized`, `combase!<lambda_b0dc4f2acc5dfa3920fff315afd6e4d9>::operator()`, `combase!Copy@CAuthInfo`, `combase!CoVrfCheckClientSecurityBlanket`, `combase!Request@COleStaticMutexSem`, `combase!Release@?$AddComReferenceCounting_WeaklyReferenceableReferenceCountingLayer@UStackTrace`, `combase!CopySecDesc`, `combase!LookupPrincName`, `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (69 across corpus):** `aarsvc!$InitializeSecurity@USecurityPolicyEveryoneLocal`, `aboutsettingshandlers!sub_180096580`, `agentactivationruntimewindows!SetProcessCOMSecurity@AgentActivation@Windows@Vo`, `appreadiness!<lambda_3a4c894ccdd7b8ca00a98df9ab5b79a7>::opera`, `autotimesvc!sub_18000B588`, `axinstsv!InitializeSecurity@CAxisServHelper`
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
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `RPC_E_TOO_LATE`, `RPC_E_NO_GOOD_SECURITY_PACKAGES`, `E_OUT_OF_MEMORY`, `HRESULT_FROM_WIN32(ERROR_SUCCESS)`, `CO_E_NOTINITIALIZED`, `E_UNEXPECTED`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoInitializeSecurity(nullptr, 0, nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoInitializeWOW`

**Kind:** `Function` | **Ordinal:** `310` | **CC:** `stdcall` | **x86 stack:** `8B`

Initializes wow; delegates to `combase!TLSAllocData@COleTls`, `ntdll!RtlEndStrongEnumerationHashTable`, `combase!CoInitializeEx`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`, `ntdll!RtlEndStrongEnumerationHashTable`, `combase!CoInitializeEx`
- **Callers (1 across corpus):** `ole32!CoInitializeWOW`
- **Signature:** `std::int32_t CBNT_WINAPI CoInitializeWOW(void* mallocInterface, void* wowThunk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mallocInterface` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing malloc interface storage. |
| 1 | `wowThunk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wow thunk storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_INIT_TLS`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoInitializeWOW(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoInvalidateRemoteMachineBindings`

**Kind:** `Function` | **Ordinal:** `311` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coinvalidateremotemachinebindings)

Tells the service control manager to flush any cached RPC binding handles for the specified computer. Only administrators may call this function.

- **Direct Callees:** `combase!FlushSCMBindings@CRpcResolver`
- **Signature:** `std::int32_t CBNT_WINAPI CoInvalidateRemoteMachineBindings(wchar_t* pszMachineName)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszMachineName` | `wchar_t*` | `in` | `8/4B` | The computer name for which binding handles should be flushed, or an empty string to signify that all handles in the cache should be flushed. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_ACCESSDENIED`, `E_INVALIDARG`
```cpp
wchar_t pszMachineNameBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeCoInvalidateRemoteMachineBindings(pszMachineNameBuf);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoIsHandlerConnected`

**Kind:** `Function` | **Ordinal:** `312` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coishandlerconnected)

Determines whether a remote object is connected to the corresponding in-process object.

- **Direct Callees:** `combase!IsValidInterface`
- **Callers (3 across corpus):** `dispbroker.desktop!TryEnsureGlobalBroker@SessionBrokerInstance@impl`, `ole32!Advise@CDAHolder`, `ole32!Advise@COAHolder`
- **Signature:** `std::int32_t CBNT_WINAPI CoIsHandlerConnected(void* pUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the controlling IUnknown interface on the remote object. |

- **Returns:** If the object is not remote or if it is remote and still connected, the return value is TRUE ; otherwise, it is FALSE .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoIsHandlerConnected(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoIsOle1Class`

**Kind:** `Function` | **Ordinal:** `313` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coisole1class)

Determines whether the specified CLSID represents an OLE 1 object.

- **Callers (24 across corpus):** `combase!GetInstanceHelper`, `combase!wCoTreatAsClass`, `ole32!BindToObject@CFileMoniker`, `ole32!Create@CDefObject`, `ole32!CreateAndLoadPresObj@CCacheNode`, `ole32!EnumFormatEtc@CDataObjectImpl@CDdeObject`
- **Signature:** `std::int32_t CBNT_WINAPI CoIsOle1Class(const void* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID to be checked. |

- **Returns:** If the CLSID refers to an OLE 1 object, the return value is TRUE ; otherwise, it is FALSE .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoIsOle1Class(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoLockObjectExternal`

**Kind:** `Function` | **Ordinal:** `314` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-colockobjectexternal)

Called either to lock an object to ensure that it stays in memory, or to release such a lock.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!IsValidInterface`, `combase!InitChannelIfNecessary`, `ucrtbase!_local_unwind`, `combase!EnterNTA`, `combase!GetCurrentContext`, `combase!GetCurrentApartmentId`, `combase!ObtainStdIDFromUnk`, `combase!LockObjectExternal@CStdIdentity`, `combase!Release@CStdIdentity`, `combase!TLSAllocData@COleTls`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Callers (35 across corpus):** `dskquoui!RegisterAsDropTarget@DetailsView`, `framedyn!LockServer@CWbemGlueFactory`, `framedynos!LockServer@CWbemGlueFactory`, `hlink!HrPingObjectRecursive`, `mfc140!1COleServerItem`, `mfc140!LockExternal@COleLinkingDoc`
- **Signature:** `std::int32_t CBNT_WINAPI CoLockObjectExternal(void* pUnk, std::int32_t fLock, std::int32_t fLastUnlockReleases)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the object to be locked or unlocked. |
| 1 | `fLock` | `std::int32_t` | `in` | `4/4B` | Indicates whether the object is to be locked or released. If this parameter is TRUE , the object is kept in memory, independent of AddRef / Release operations, registrations, or revocations. |
| 2 | `fLastUnlockReleases` | `std::int32_t` | `in` | `4/4B` | If the lock is the last reference that is supposed to keep an object alive, specify TRUE to release all pointers to the object (there may be other references that are not supposed to keep it alive). |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, E_UNEXPECTED, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_OBJNOTREG`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_STACK`, `STATUS_UNWIND`, `STATUS_INVALID_DISPOSITION`, `STATUS_UNWIND_CONSOLIDATE`, `STATUS_LONGJUMP`, `STATUS_BAD_FUNCTION_TABLE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoLockObjectExternal(nullptr, 0, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoMarshalHresult`

**Kind:** `Function` | **Ordinal:** `315` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalhresult)

Marshals an HRESULT to the specified stream, from which it can be unmarshaled using the CoUnmarshalHresult function.

- **Direct Callees:** `combase!IsValidInterface`
- **Callers (1 across corpus):** `oleaut32!DispMarshalHresult`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalHresult(void* pstm, std::int32_t hresult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | A pointer to the marshaling stream. See IStream . |
| 1 | `hresult` | `std::int32_t` | `in` | `4/4B` | The HRESULT in the originating process. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `STG_E_MEDIUMFULL`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoMarshalHresult(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoMarshalInterThreadInterfaceInStream`

**Kind:** `Function` | **Ordinal:** `316` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalinterthreadinterfaceinstream)

Marshals an interface pointer from one thread to another thread in the same process.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!IsValidInterface`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!wCoMarshalInterThreadInterfaceInStream`
- **Callers (274 across corpus):** `aadtb!_Do_call@?$_Func_impl@U?$_Callable_obj@V<lambda_`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalInterThreadInterfaceInStream(const void* riid, void* pUnk, void* ppStm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface to be marshaled. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled, which must be derived from IUnknown . This parameter can be NULL . |
| 2 | `ppStm` | `void*` | `out` | `8/4B` | The address of the IStream * pointer variable that receives the interface pointer to the stream that contains the marshaled interface. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoMarshalInterThreadInterfaceInStream(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoMarshalInterface`

**Kind:** `Function` | **Ordinal:** `317` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-comarshalinterface)

Writes into a stream the data required to initialize a proxy object in some client process.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`); Checks flag/bitmask branch(es): `mshlflags & 0x7FF8FFC0`.
- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!QueryInterface@CClientChannel`, `combase!QueryInterface@CNdrStream`, `combase!GetMarshalingContextAttribute@CNdrStream`, `combase!QueryInterface@ActivationPropertiesOut`, `combase!QueryInterface@ActivationPropertiesIn`, `combase!GetContextMarshaler@CObjectContext`, `combase!MarshalInterface@CDestObjectWrapper`, `combase!QueryInterface@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!wStringFromGUID2`
- **Callers (1,415 across corpus):** `accountsrt!sub_180010010`, `accountsrt!sub_1800101C0`, `accountsrt!sub_180010370`, `accountsrt!sub_18001B630`, `accountsrt!sub_18001B7E0`, `accountsrt!sub_18001B990`
- **Signature:** `std::int32_t CBNT_WINAPI CoMarshalInterface(void* pStm, const void* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream to be used during marshaling. See IStream . |
| 1 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 2 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the interface to be marshaled. This interface must be derived from the IUnknown interface. |
| 3 | `dwDestContext` | `std::uint32_t` | `in` | `4/4B` | The destination context where the specified interface is to be unmarshaled. The possible values come from the enumeration MSHCTX . |
| 4 | `pvDestContext` | `void*` | `in, opt` | `8/4B` | This parameter is reserved and must be NULL . |
| 5 | `mshlflags` | `std::uint32_t` | `in` | `4/4B` | The flags that specify whether the data to be marshaled is to be transmitted back to the client process (the typical case) or written to a global table, where it can be retrieved by multiple clients. The possible values come from the MSHLFLAGS enumeration. |

- **Returns:** This function can return the standard return values E_FAIL, E_OUTOFMEMORY, and E_UNEXPECTED, the stream-access error values returned by IStream , as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoMarshalInterface(nullptr, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoPopServiceDomain`

**Kind:** `Function` | **Ordinal:** `318` | **CC:** `stdcall` | **x86 stack:** `4B`

Pops service domain; delegates to `combase!LeaveServiceDomain`.

- **Direct Callees:** `combase!LeaveServiceDomain`
- **Callers (2 across corpus):** `comsvcs!AsyncApplicationCallProcessInitializers@CApplica`, `comsvcs!CoLeaveServiceDomain`
- **Signature:** `std::int32_t CBNT_WINAPI CoPopServiceDomain(void** ppObjContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppObjContext` | `void**` | `out, opt` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned obj context. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
void* ppObjContextOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoPopServiceDomain(&ppObjContextOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoPushServiceDomain`

**Kind:** `Function` | **Ordinal:** `319` | **CC:** `stdcall` | **x86 stack:** `4B`

Pushes service domain; delegates to `combase!IsValidInterface`, `combase!IsApartmentInitialized`, `combase!CoVrfNotifyEnterServiceDomain`.

- **Direct Callees:** `combase!IsValidInterface`, `combase!IsApartmentInitialized`, `combase!CoVrfNotifyEnterServiceDomain`
- **Callers (2 across corpus):** `comsvcs!AsyncApplicationCallProcessInitializers@CApplica`, `comsvcs!CoEnterServiceDomain`
- **Signature:** `std::int32_t CBNT_WINAPI CoPushServiceDomain(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `CO_E_NOTINITIALIZED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoPushServiceDomain(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoQueryAuthenticationServices`

**Kind:** `Function` | **Ordinal:** `320` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryauthenticationservices)

Retrieves a list of the authentication services registered when the process called CoInitializeSecurity .

- **Direct Callees:** `combase!Request@COleStaticMutexSem`, `combase!CoTaskMemAlloc`, `combase!StringCchCopyW`, `combase!CoTaskMemFree`, `combase!Release@COleStaticMutexSem`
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
const auto res = CbNt::Layers::ComBase::InvokeCoQueryAuthenticationServices(&pcAuthSvcVal, &asAuthSvcOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoQueryClientBlanket`

**Kind:** `Function` | **Ordinal:** `321` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryclientblanket)

Called by the server to find out about the client that invoked the method executing on the current thread. This is a helper function for IServerSecurity::QueryBlanket .

- **Direct Callees:** `combase!CoGetCallContext`, `combase!QueryBlanket@CServerSecurity`, `combase!Release@CServerSecurity`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (4 across corpus):** `combase!CheckAccessControl`, `combase!CoVrfCheckServerSecurityBlanket`, `combase!ValidateAccessCheckClient`, `msaatext!sub_180007280`
- **Signature:** `std::int32_t CBNT_WINAPI CoQueryClientBlanket(std::uint32_t* pAuthnSvc, std::uint32_t* pAuthzSvc, void* pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pPrivs, std::uint32_t* pCapabilities)`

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
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
std::uint32_t pAuthnSvcVal{};
std::uint32_t pAuthzSvcVal{};
std::uint32_t pAuthnLevelVal{};
std::uint32_t pImpLevelVal{};
std::uint32_t pCapabilitiesVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoQueryClientBlanket(&pAuthnSvcVal, &pAuthzSvcVal, nullptr, &pAuthnLevelVal, &pImpLevelVal, nullptr, &pCapabilitiesVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoQueryProxyBlanket`

**Kind:** `Function` | **Ordinal:** `322` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coqueryproxyblanket)

Retrieves the authentication information the client uses to make calls on the specified proxy. This is a helper function for IClientSecurity::QueryBlanket .

- **Direct Callees:** `combase!QueryInterface@CInternalUnk@CStdIdentity`, `combase!QueryBlanket@CClientSecurity`, `combase!Release@CStdIdentity`
- **Callers (15 across corpus):** `combase!QueryBlanket@CClientSecurity`, `cscobj!CreateInstance@COfflineFilesCache`, `cscobj!CreateInstanceAndMarshalToGIT@?$CObjectInGIT@VCC`, `cscobj!CscCom_SetClientProxyBlanket`, `cscobj!CscCom_SetOneClientProxyBlanket`, `cscsvc!CscCom_SetClientProxyBlanket`
- **Signature:** `std::int32_t CBNT_WINAPI CoQueryProxyBlanket(void* pProxy, std::uint32_t* pwAuthnSvc, std::uint32_t* pAuthzSvc, void* pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pAuthInfo, std::uint32_t* pCapabilites)`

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
const auto res = CbNt::Layers::ComBase::InvokeCoQueryProxyBlanket(nullptr, &pwAuthnSvcVal, &pAuthzSvcVal, nullptr, &pAuthnLevelVal, &pImpLevelVal, nullptr, &pCapabilitesVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoReactivateObject`

**Kind:** `Function` | **Ordinal:** `323` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Co Reactivate Object`; delegates to `combase!Reactivate@CIDObject`, `combase!Release@CIDObject`; invoked by `comsvcs!CreateNextObject@CJITActivation`.

- **Direct Callees:** `combase!Reactivate@CIDObject`, `combase!Release@CIDObject`
- **Callers (1 across corpus):** `comsvcs!CreateNextObject@CJITActivation`
- **Signature:** `std::int32_t CBNT_WINAPI CoReactivateObject(void* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_UNEXPECTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoReactivateObject(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterActivationFilter`

**Kind:** `Function` | **Ordinal:** `324` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisteractivationfilter)

Registers a process-wide filter to process activation requests.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!Return_Hr@in1diag3@details@wil`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterActivationFilter(void* pActivationFilter)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pActivationFilter` | `void*` | `in` | `8/4B` | Pointer to the filter to register. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOT_SUPPORTED`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterActivationFilter(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterClassObject`

**Kind:** `Function` | **Ordinal:** `325` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisterclassobject)

Registers an EXE class object with OLE so other applications can connect to it.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwClsContext & 0xFFFFFFE2`, `flags & 0xFFFFFFE0`, `flags & 0xF`, `flags & 0x10`.
- **Direct Callees:** `combase!IsApartmentInitialized`, `combase!IsValidInterface`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_PackagedComElevationSupport_v2`, `combase!LookForConfiguredClsid`, `combase!CCRegisterServer`, `combase!EnsureObjServerCreated`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!CarefullyQueryNewInterface`, `combase!IsWppLevelEnabled`, `combase!EnterNTA`
- **Callers (165 across corpus):** `aarsvc!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `activationmanager!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `activationmanager!ActivationManagerShimFactory_Initialize`, `appcontracts!RuntimeClassInitialize@AppServiceServiceComponen`, `appreadiness!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `appxdeploymentserver!sub_1801F4C4C`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterClassObject(const void* rclsid, void* pUnk, std::uint32_t dwClsContext, std::uint32_t flags, std::uint32_t* lpdwRegister)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID to be registered. |
| 1 | `pUnk` | `void*` | `in` | `8/4B` | A pointer to the IUnknown interface on the class object whose availability is being published. |
| 2 | `dwClsContext` | `std::uint32_t` | `in` | `4/4B` | The context in which the executable code is to be run. For information on these context values, see the CLSCTX enumeration. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Indicates how connections are made to the class object. For information on these flags, see the REGCLS enumeration. |
| 4 | `lpdwRegister` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a value that identifies the class object registered; later used by the CoRevokeClassObject function to revoke the registration. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `REGDB_E_CLASSNOTREG`
```cpp
std::uint32_t lpdwRegisterVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterClassObject(nullptr, nullptr, 0U, 0U, &lpdwRegisterVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterConsoleHandles`

**Kind:** `Function` | **Ordinal:** `326` | **CC:** `stdcall` | **x86 stack:** `16B`

Registers console handles; delegates to `combase!Return_Hr@in1diag3@details@wil`, `kernelbase!GetFileType`, `combase!RegisterConsoleHandles@CRpcResolver`; reaches syscall(s) `NtQueryVolumeInformationFile`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`.

- **Direct Callees:** `combase!Return_Hr@in1diag3@details@wil`, `kernelbase!GetFileType`, `combase!RegisterConsoleHandles@CRpcResolver`
- **Syscall Reach:** `NtQueryVolumeInformationFile`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterConsoleHandles(HANDLE stdInputHandle, HANDLE stdOutputHandle, void* stdErrorHandle, std::uint64_t* consoleHandlesId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `stdInputHandle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target std input handle. |
| 1 | `stdOutputHandle` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target std output handle. |
| 2 | `stdErrorHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing std error handle storage. |
| 3 | `consoleHandlesId` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing console handles id storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `NO_ERROR`, `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BAD_LENGTH`, `ERROR_INVALID_FUNCTION`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_FILE_HANDLE_REVOKED`, `STATUS_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_FILE_HANDLE_REVOKED`, `STATUS_STACK_BUFFER_OVERRUN`
```cpp
std::uint64_t consoleHandlesIdVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterConsoleHandles(nullptr, nullptr, nullptr, &consoleHandlesIdVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterDeviceCatalog`

**Kind:** `Function` | **Ordinal:** `327` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers device catalog; delegates to `combase!InitializeCatalogIfNecessary@CComCatalog`, `combase!Return_Hr@in1diag3@details@wil`, `combase!AddCatalog@DeviceCatalogs`, `combase!ForceRefresh@RegistrationChangeDetection`.

- **Direct Callees:** `combase!InitializeCatalogIfNecessary@CComCatalog`, `combase!Return_Hr@in1diag3@details@wil`, `combase!AddCatalog@DeviceCatalogs`, `combase!ForceRefresh@RegistrationChangeDetection`
- **Callers (9 across corpus):** `audioses!GetAudioEffectsConfiguration@AudioPolicyConfig@I`, `frameservercore!FSCoCreateObject`, `frameservercore!InternalInitialize@CDeviceTransformManager`, `mfcore!sub_1803305E0`, `mfmediaengine!sub_1802CA9A0`, `mfplat!InstantiateTransform@CMFTransformActivate`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterDeviceCatalog(const wchar_t* deviceInstanceId, void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `deviceInstanceId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying device instance id. |
| 1 | `cookie` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing cookie storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterDeviceCatalog(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterInitializeSpy`

**Kind:** `Function` | **Ordinal:** `328` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregisterinitializespy)

Registers an implementation of the IInitializeSpy interface. The IInitializeSpy interface is defined to allow developers to perform initialization and cleanup on COM apartments.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!CoTaskMemAlloc`, `combase!CoTaskMemFree`, `kernel32!GetCurrentThreadId`, `combase!TLSAllocData@COleTls`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (34 across corpus):** `applicationframe!sub_1800696B0`, `appresolver!sub_18005295C`, `authui!_GetCachedSTAObject`, `contentdeliverymanager.utilities!sub_18003D770`, `desktopswitcherdatamodel!sub_180034450`, `edgehtml!Register@CInitializeSpy@CDoc`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterInitializeSpy(void* pSpy, void* puliCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSpy` | `void*` | `in` | `8/4B` | A pointer to an instance of the IInitializeSpy implementation. |
| 1 | `puliCookie` | `void*` | `out` | `8/4B` | The address at which to store a cookie that identifies this registration. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `E_NOINTERFACE`, `E_OUTOFMEMORY`, `CO_E_INIT_TLS`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterInitializeSpy(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterMallocSpy`

**Kind:** `Function` | **Ordinal:** `329` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregistermallocspy)

Registers an implementation of the IMallocSpy interface, thereafter requiring OLE to call its wrapper methods around every call to the corresponding IMalloc method.

- **Direct Callees:** `combase!Request@COleStaticMutexSem`, `combase!_GCSpyTable`, `ntdll!RtlAllocateHeap`, `kernelbase!LocalAlloc`, `ucrtbase!memset`, `combase!CoGetCurrentProcess`, `combase!Release@COleStaticMutexSem`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterMallocSpy(void* pMallocSpy)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMallocSpy` | `void*` | `in` | `8/4B` | A pointer to an instance of the IMallocSpy implementation. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `CO_E_OBJISREG`, `E_OUTOFMEMORY`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterMallocSpy(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterMessageFilter`

**Kind:** `Function` | **Ordinal:** `330` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coregistermessagefilter)

Registers with OLE the instance of an IMessageFilter interface, which is to be used for handling concurrency issues on the current thread. Only one message filter can be registered for each thread. Threads in multithreaded apartments cannot have message filters.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!ComTraceMessage`, `combase!IsValidInterface`, `combase!IsWppLevelEnabled`, `combase!$ComTraceMessageT@J`
- **Callers (10 across corpus):** `edgehtml!Register@MessageFilter`, `edgehtml!Unregister@MessageFilter`, `ieframe!0CDelayedKeyMsgFilterStack`, `ieframe!UnInitialize@CDelayedKeyMsgFilter`, `ieframe!_OnSetClientSite@CWebBrowserOC`, `inkobjcore!EnsureTabletManager@CComTpcPlatformManager`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterMessageFilter(void* messageFilter, void* lplpMessageFilter)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `messageFilter` | `void*` | `in, opt` | `8/4B` | A pointer to the IMessageFilter interface on the message filter. This message filter should be registered on the current thread, replacing the previous message filter (if any). |
| 1 | `lplpMessageFilter` | `void*` | `out, opt` | `8/4B` | Address of the IMessageFilter * pointer variable that receives the interface pointer to the previously registered message filter. If there was no previously registered message filter for the current thread, the value of * lplpMessageFilter is NULL . |

- **Returns:** If the instance was registered or revoked successfully, the return value is S_OK; otherwise, it is S_FALSE.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterMessageFilter(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterPSClsid`

**Kind:** `Function` | **Ordinal:** `331` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregisterpsclsid)

Enables a downloaded DLL to register its custom interfaces within its running process so that the marshaling code will be able to marshal those interfaces.

- **Direct Callees:** `combase!InitChannelIfNecessary`, `combase!RegisterPSClsid@CRIFTable`
- **Callers (11 across corpus):** `edgecontent!RegisterProxyStubCLSIDs@KnownObjects`, `flightsettings!Windows::Internal::Flighting::RegisterWorkerSink`, `isosessionclient!EnsurePerApartmentRegistration@Detail@ProxyStub@`, `isosessionserver!EnsurePerApartmentRegistration@Detail@ProxyStub@`, `mapi32!RegisterProxyStub`, `mapistub!RegisterProxyStub`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterPSClsid(const void* riid, const void* rclsid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `const void*` | `in` | `8/4B` | A pointer to the IID of the interface to be registered. |
| 1 | `rclsid` | `const void*` | `in` | `8/4B` | A pointer to the CLSID of the DLL that contains the proxy/stub code for the custom interface specified by riid . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterPSClsid(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterRacActivationToken`

**Kind:** `Function` | **Ordinal:** `332` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers rac activation token; delegates to `combase!Return_Hr@in1diag3@details@wil`, `combase!RegisterRacActivationToken@CRpcResolver`.

- **Direct Callees:** `combase!Return_Hr@in1diag3@details@wil`, `combase!RegisterRacActivationToken@CRpcResolver`
- **Callers (1 across corpus):** `activationmanager!SetExtensionContext@AppActivation`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterRacActivationToken(void* param1, std::uint64_t* param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `param2` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint64_t param2Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterRacActivationToken(nullptr, &param2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterSurrogate`

**Kind:** `Function` | **Ordinal:** `333` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coregistersurrogate)

Registers the surrogate process through its ISurrogate interface pointer.

- **Direct Callees:** `combase!IsApartmentInitialized`, `combase!IsValidInterface`, `combase!InitializeISurrogate@CCOMSurrogate`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterSurrogate(void* pSurrogate)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pSurrogate` | `void*` | `in` | `8/4B` | A pointer to the ISurrogate interface on the surrogate process to be registered. |

- **Returns:** This function returns S_OK to indicate that the surrogate process was registered successfully.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOTINITIALIZED`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterSurrogate(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRegisterSurrogateEx`

**Kind:** `Function` | **Ordinal:** `334` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers surrogate ex; delegates to `combase!IsApartmentInitialized`, `ntdll!RtlAllocateHeap`, `combase!0CSurrogateProcessActivator`, `combase!Initialize@CSurrogateProcessActivator`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Direct Callees:** `combase!IsApartmentInitialized`, `ntdll!RtlAllocateHeap`, `combase!0CSurrogateProcessActivator`, `combase!Initialize@CSurrogateProcessActivator`, `combase!OpenCatalog@CSurrogateProcessActivator`, `combase!StartNTServiceIfNecessary@CSurrogateProcessActivator`, `combase!SetupFusionContext@CSurrogateProcessActivator`, `combase!SetupSecurity@CSurrogateProcessActivator`, `combase!SetupSurrogateTimeout@CSurrogateProcessActivator`, `combase!CloseCatalog@CSurrogateProcessActivator`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `ole32!CoRegisterSurrogateEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoRegisterSurrogateEx(void* rguidProcessID, void* pISurrogate)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguidProcessID` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rguid process id storage. |
| 1 | `pISurrogate` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing i surrogate storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `CO_E_ALREADYINITIALIZED`, `CO_E_NOTINITIALIZED`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRegisterSurrogateEx(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoReleaseMarshalData`

**Kind:** `Function` | **Ordinal:** `335` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreleasemarshaldata)

Destroys a previously marshaled data packet.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!InitChannelIfNecessary`, `ucrtbase!memset`, `combase!ReadObjRef`, `combase!CustomReleaseMarshalData`, `combase!GetAllowedStdObjRefFlags`, `combase!DetermineEffectiveUnmarshalingPolicyForStream`, `combase!ReleaseMarshalObjRef`, `combase!DecRefCnt@OXIDEntry`, `combase!InternalRelease@CObjectContext`
- **Callers (785 across corpus):** `abovelockapphost!sub_18001AFAC`, `accountsrt!sub_18000D45C`, `activationmanager!1CMarshalStream@CMarshaledInterface`, `aepic!1?$AutoStubBias@U?$IAsyncOperation@PEAU?$IVector`, `appcontracts!1?$AutoStubBias@U?$IAsyncOperation@PEAU?$IVector`, `appcontracts!1?$AutoStubBias@U?$IAsyncOperation@PEAUIBackgrou`
- **Signature:** `std::int32_t CBNT_WINAPI CoReleaseMarshalData(void* pStm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream that contains the data packet to be destroyed. See IStream . |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `RPC_E_INVALID_OBJREF`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoReleaseMarshalData(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoReleaseServerProcess`

**Kind:** `Function` | **Ordinal:** `336` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreleaseserverprocess)

Decrements the global per-process reference count.

- **Callers (80 across corpus):** `aarsvc!DecrementObjectCount@ServiceModule@Internal@Wind`, `activationmanager!DecrementObjectCount@?$Module@$01V?$DefaultModul`, `audiosrv!DecrementObjectCount@?$Module@$01VServiceModule@`, `bcastdvruserservice!DecrementObjectCount@ServiceModule@Internal@Wind`, `btagservice!DecrementObjectCount@?$Module@$01VComServiceModu`, `bthavctpsvc!DecrementObjectCount@?$Module@$01VComServiceModu`
- **Signature:** `std::uint32_t CBNT_WINAPI CoReleaseServerProcess()`

- **Returns:** If the server application should initiate its cleanup, the function returns 0; otherwise, the function returns a nonzero value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoReleaseServerProcess();
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!CoResumeClassObjects`

**Kind:** `Function` | **Ordinal:** `337` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coresumeclassobjects)

Called by a server that can register multiple class objects to inform the SCM about all registered classes, and permits activation requests for those class objects.

- **Callers (67 across corpus):** `aarsvc!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `activationmanager!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `appreadiness!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `appxdeploymentserver!sub_1801F4C4C`, `assignedaccessmanagersvc!sub_18000B944`, `audiosrv!$RegisterCOMObject@$00@Details@WRL@Microsoft`
- **Signature:** `std::int32_t CBNT_WINAPI CoResumeClassObjects()`

- **Returns:** This function returns S_OK to indicate that the CLSID was retrieved successfully.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoResumeClassObjects();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRetireServer`

**Kind:** `Function` | **Ordinal:** `338` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Retire Server`; delegates to `combase!RetireServer@CRpcResolver`; invoked by `comsvcs!AppHangTerminateProcess@CTrackerServerImpl`, `comsvcs!RecycleProcessInternal@CTrackerServerImpl`.

- **Direct Callees:** `combase!RetireServer@CRpcResolver`
- **Callers (2 across corpus):** `comsvcs!AppHangTerminateProcess@CTrackerServerImpl`, `comsvcs!RecycleProcessInternal@CTrackerServerImpl`
- **Signature:** `std::int32_t CBNT_WINAPI CoRetireServer(void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `gUID` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing g uid storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRetireServer(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevertToSelf`

**Kind:** `Function` | **Ordinal:** `339` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coreverttoself)

Restores the authentication information on a thread of execution.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!QueryInterface@CServerSecurity`, `combase!RevertToSelf@CServerSecurity`, `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`, `kernelbase!GetModuleHandleW`, `kernelbase!LoadLibraryExW`, `kernelbase!GetProcAddress`, `kernelbase!GetLastError`, `combase!wStringFromGUID2`, `combase!ComTraceMessage`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Callers (594 across corpus):** `activationmanager!ActivateApplicationForComponentUI@ApplicationAct`, `activationmanager!GetCallerImpersonationToken@ApplicationActivatio`, `activationmanager!_CheckDebugPermission@ActivationManagerShim@Exec`, `adpsvc!sub_18000CE74`, `adpsvc!sub_18000DD08`, `adpsvc!sub_180018FD0`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevertToSelf()`

- **Returns:** This function supports the standard return values, including S_OK to indicate success.
- **Possible Error / Status Codes:** `S_OK`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_CRUNTIME_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_FILE_NOT_FOUND`, `ERROR_FILENAME_EXCED_RANGE`, `ERROR_ACCESS_DENIED`, `ERROR_ALERTED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevertToSelf();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeClassObject`

**Kind:** `Function` | **Ordinal:** `340` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-corevokeclassobject)

Informs OLE that a class object, previously registered with the CoRegisterClassObject function, is no longer available for use.

- **Direct Callees:** `combase!IsApartmentInitialized`, `combase!Revoke@CClassCache`
- **Callers (242 across corpus):** `aarsvc!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `aarsvc!UnregisterCOMObject@?$Module@$01VServiceModule@I`, `activationmanager!$RegisterCOMObject@$00@Details@WRL@Microsoft`, `activationmanager!1CActivationBrokerManager`, `activationmanager!UnregisterCOMObject@?$Module@$01V?$DefaultModule`, `adpsvc!sub_180010B50`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeClassObject(std::uint32_t dwRegister)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwRegister` | `std::uint32_t` | `in` | `4/4B` | A token previously returned from the CoRegisterClassObject function. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTREG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeClassObject(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeConsoleHandles`

**Kind:** `Function` | **Ordinal:** `341` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Co Revoke Console Handles`; delegates to `combase!RevokeConsoleHandles@CRpcResolver`.

- **Direct Callees:** `combase!RevokeConsoleHandles@CRpcResolver`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeConsoleHandles(std::uint64_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeConsoleHandles(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeDeviceCatalog`

**Kind:** `Function` | **Ordinal:** `342` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Revoke Device Catalog`; delegates to `combase!RemoveCatalog@DeviceCatalogs`, `combase!ForceRefresh@RegistrationChangeDetection`; invoked by `audioses!1?$unique_storage@U?$resource_policy@PEAUCO_DEVI`, `frameservercore!FSCoCreateObject`, `frameservercore!InternalInitialize@CDeviceTransformManager`.

- **Direct Callees:** `combase!RemoveCatalog@DeviceCatalogs`, `combase!ForceRefresh@RegistrationChangeDetection`
- **Callers (13 across corpus):** `audioses!1?$unique_storage@U?$resource_policy@PEAUCO_DEVI`, `frameservercore!FSCoCreateObject`, `frameservercore!InternalInitialize@CDeviceTransformManager`, `mfcore!sub_18032F730`, `mfcore!sub_1803305E0`, `mfmediaengine!sub_1802C98C8`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeDeviceCatalog(void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cookie` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing cookie storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeDeviceCatalog(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeInitializeSpy`

**Kind:** `Function` | **Ordinal:** `343` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-corevokeinitializespy)

Revokes a registered implementation of the IInitializeSpy interface.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `kernel32!GetCurrentThreadId`, `combase!UnlinkSpyNode`, `combase!TLSAllocData@COleTls`
- **Callers (32 across corpus):** `applicationframe!sub_180067790`, `appresolver!sub_180031D00`, `authui!PreUninitialize@CCachedSTAObject`, `contentdeliverymanager.utilities!sub_180035A20`, `desktopswitcherdatamodel!sub_180033390`, `edgehtml!PostUninitialize@CInitializeSpy@CDoc`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeInitializeSpy(ULARGE_INTEGER uliCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uliCookie` | `ULARGE_INTEGER` | `in` | `8/8B` | A ULARGE_INTEGER cookie identifying the registration. |

- **Returns:** This function can return the standard return value E_INVALIDARG, as well as S_OK to indicate success.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `CO_E_INIT_TLS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeInitializeSpy(ULARGE_INTEGER{});
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeMallocSpy`

**Kind:** `Function` | **Ordinal:** `344` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-corevokemallocspy)

Revokes a registered IMallocSpy object.

- **Direct Callees:** `combase!Request@COleStaticMutexSem`, `combase!_GCSpyTable`, `combase!Release@COleStaticMutexSem`
- **Callers (1 across corpus):** `combase!CSpyMalloc_Free`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeMallocSpy()`

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_OBJNOTREG`, `E_ACCESSDENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeMallocSpy();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoRevokeRacActivationToken`

**Kind:** `Function` | **Ordinal:** `345` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Co Revoke Rac Activation Token`; delegates to `combase!RevokeRacActivationToken@CRpcResolver`; invoked by `activationmanager!1AppActivation`.

- **Direct Callees:** `combase!RevokeRacActivationToken@CRpcResolver`
- **Callers (1 across corpus):** `activationmanager!1AppActivation`
- **Signature:** `std::int32_t CBNT_WINAPI CoRevokeRacActivationToken(std::uint64_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoRevokeRacActivationToken(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSetCancelObject`

**Kind:** `Function` | **Ordinal:** `346` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosetcancelobject)

Sets (registers) or resets (unregisters) a cancel object for use during subsequent cancel operations on the current thread.

- **Direct Callees:** `combase!IsValidInterface`, `combase!InternalRelease@?$ComPtr@UICancelMethodCalls`, `combase!SetEntry@CCallTable`, `combase!PopCallObject@CCallTable`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetCancelObject(void* pUnk)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnk` | `void*` | `in, opt` | `8/4B` | Pointer to the IUnknown interface on the cancel object to be set or reset on the current thread. If this parameter is NULL , the topmost cancel object is reset. |

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `E_ACCESSDENIED`, `E_NOINTERFACE`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoSetCancelObject(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSetErrorInfo`

**Kind:** `Function` | **Ordinal:** `347` | **CC:** `stdcall` | **x86 stack:** `8B`

Updates or configures error info; delegates to `combase!AddRef@CErrorObject`, `combase!TLSAllocData@COleTls`, `ntdll!RtlFreeHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!AddRef@CErrorObject`, `combase!TLSAllocData@COleTls`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (147 across corpus):** `activationmanager!1CapturedComError@Com`, `activationmanager!ActivateApplicationForContractCore@ActivationMan`, `appxdeploymentserver!SetErrorInfo`, `appxdeploymentserver!sub_18015F0C8`, `appxdeploymentserver!sub_180175538`, `appxdeploymentserver!sub_180196C48`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetErrorInfo(std::int32_t arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoSetErrorInfo(0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSetOutgoingCallState`

**Kind:** `Function` | **Ordinal:** `348` | **CC:** `stdcall` | **x86 stack:** `8B`

Updates or configures outgoing call state; delegates to `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (2 across corpus):** `shcore!1?$lambda_call@V<lambda_40b2a08122caf1bafa347372`, `shcore!s_QueuePoolTask@WorkThreadManager`
- **Signature:** `std::int32_t CBNT_WINAPI CoSetOutgoingCallState(std::uint64_t* arg1, std::uint64_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
std::uint64_t arg1Val{};
std::uint64_t arg2Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoSetOutgoingCallState(&arg1Val, &arg2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSetProxyBlanket`

**Kind:** `Function` | **Ordinal:** `349` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosetproxyblanket)

Sets the authentication information that will be used to make calls on the specified proxy. This is a helper function for IClientSecurity::SetBlanket .

- **Direct Callees:** `combase!QueryInterface@CInternalUnk@CStdIdentity`, `combase!SetBlanket@CClientSecurity`, `combase!IUnknown_QueryInterface_Proxy`, `combase!Release@CStdIdentity`
- **Callers (628 across corpus):** `aboutsettingshandlers!sub_180017C50`, `aboutsettingshandlers!sub_180096580`, `acmigration!WmiQueryMatchingPluginHelper`, `activationclient!ActivateApplicationForComponentUI@ApplicationAct`, `apmon!CoCreateWithImpersonation@ImpersonationHelpers@P`, `appidsvc!pfnwk`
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
const auto res = CbNt::Layers::ComBase::InvokeCoSetProxyBlanket(nullptr, 0U, 0U, pServerPrincNameBuf, 0U, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSuspendClassObjects`

**Kind:** `Function` | **Ordinal:** `350` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cosuspendclassobjects)

Prevents any new activation requests from the SCM on all class objects registered within the process.

- **Direct Callees:** `combase!SuspendProcessClassObjects@CClassCache`
- **Callers (3 across corpus):** `axinstsv!Run@CAxisServModule`, `doclient!_Shutdown@CService`, `wiaservc!StopServiceCallback@CShutdownScheduledTask@WiaSe`
- **Signature:** `std::int32_t CBNT_WINAPI CoSuspendClassObjects()`

- **Returns:** This function returns S_OK to indicate that the activation of class objects was successfully suspended.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoSuspendClassObjects();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoSwitchCallContext`

**Kind:** `Function` | **Ordinal:** `351` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-coswitchcallcontext)

Switches the call context object used by CoGetCallContext .

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!TLSAllocData@COleTls`
- **Callers (65 across corpus):** `cdp!0ComSuspendImpersonationScope@shared`, `cdp!1ComSuspendImpersonationScope@shared`, `cdp!GetAllUserAccountsAsync@AccountProviderlet@share`, `cdp!GetUserAccountAsync@AccountProviderlet@shared`, `cdp!HasStableUserIdAsync@AccountProviderlet@shared`, `flightsettings!FlightSettingsAPICommon::SwitchToBrokerCallingCo`
- **Signature:** `std::int32_t CBNT_WINAPI CoSwitchCallContext(void* pNewObject, void** ppOldObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pNewObject` | `void*` | `in, opt` | `8/4B` | A pointer to an interface on the new call context object. COM stores this pointer without adding a reference to the pointer until CoSwitchCallContext is called with another object. |
| 1 | `ppOldObject` | `void**` | `out` | `8/4B` | The address of pointer variable that receives a pointer to the call context object of the call currently in progress. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `E_OUT_OF_MEMORY`
```cpp
void* ppOldObjectOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCoSwitchCallContext(nullptr, &ppOldObjectOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoTaskMemAlloc`

**Kind:** `Function` | **Ordinal:** `352` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemalloc)

Allocates a block of task memory in the same way that IMalloc::Alloc does.

- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (26,949 across corpus):** `aadauthhelper!GetSerializedAuthBuffer@FidoSession`, `aadcloudap!ensure_data@?$tip_test@V?$merged_data@U_tip_GetK`, `aadcloudap!ensure_data@?$tip_test@V?$merged_data@U_tip_RDPA`, `aadcloudap!reserve@write_buffer@tson`, `aadjcsp!sub_18000AC40`, `aadtb!$GetImplementedIIDS@V?$ActivationFactory@U?$Impl`
- **Signature:** `void* CBNT_WINAPI CoTaskMemAlloc(std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cb` | `std::size_t` | `in` | `8/4B` | The size of the memory block to be allocated, in bytes. |

- **Returns:** If the function succeeds, it returns the allocated memory block. Otherwise, it returns NULL .
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoTaskMemAlloc(0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CoTaskMemFree`

**Kind:** `Function` | **Ordinal:** `353` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemfree)

Frees a block of task memory previously allocated through a call to the CoTaskMemAlloc or CoTaskMemRealloc function.

- **Direct Callees:** `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (30,553 across corpus):** `aadcloudap!1?$unique_storage@U?$resource_policy@PEAXP6AXPEA`, `aadcloudap!Release@?$merged_data@U_tip_GetKeysTip@TipTest`, `aadcloudap!complete_helper@?$shared_data@$0A@$0A@$0A`, `aadcloudap!end_update@?$shared_data@$0A@$0A@$0A`, `aadcloudap!reserve@write_buffer@tson`, `aadjcsp!sub_18000A86C`
- **Signature:** `void CBNT_WINAPI CoTaskMemFree(void* pv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in, opt` | `8/4B` | A pointer to the memory block to be freed. If this parameter is NULL , the function has no effect. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCoTaskMemFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CoTaskMemRealloc`

**Kind:** `Function` | **Ordinal:** `354` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemrealloc)

Changes the size of a previously allocated block of task memory.

- **Callers (1,203 across corpus):** `aboutsettingshandlers!sub_1800832C0`, `abovelockapphost!sub_18000CA78`, `abovelockapphost!sub_18000E050`, `abovelockapphost!sub_1800289C4`, `accountsrt!sub_1800056FC`, `aclui!Realloc@CTCoAllocPolicy`
- **Signature:** `void* CBNT_WINAPI CoTaskMemRealloc(void* pv, std::size_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pv` | `void*` | `in, opt` | `8/4B` | A pointer to the memory block to be reallocated. This parameter can be NULL , as discussed in Remarks. |
| 1 | `cb` | `std::size_t` | `in` | `8/4B` | The size of the memory block to be reallocated, in bytes. This parameter can be 0, as discussed in Remarks. |

- **Returns:** If the function succeeds, it returns the reallocated memory block. Otherwise, it returns NULL .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoTaskMemRealloc(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!CoTestCancel`

**Kind:** `Function` | **Ordinal:** `355` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotestcancel)

Determines whether the call being executed on the server has been canceled by the client.

- **Direct Callees:** `combase!CoGetCallContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
- **Signature:** `std::int32_t CBNT_WINAPI CoTestCancel()`

- **Returns:** This function can return the standard return values E_FAIL, E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `RPC_S_CALLPENDING`, `RPC_E_CALL_CANCELED`, `S_OK`, `E_NOINTERFACE`, `RPC_E_CALL_COMPLETE`, `ERROR_INVALID_PARAMETER`, `ERROR_MORE_DATA`, `ERROR_SOME_NOT_MAPPED`, `ERROR_INSUFFICIENT_BUFFER`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER_4`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_CRUNTIME_PARAMETER`, `STATUS_NOT_IMPLEMENTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoTestCancel();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoTreatAsClass`

**Kind:** `Function` | **Ordinal:** `356` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-cotreatasclass)

Establishes or removes an emulation, in which objects of one class are treated as objects of a different class.

- **Callers (6 across corpus):** `mfc140!ActivateAs@COleClientItem`, `mfc140d!_AfxOleDoTreatAsClass`, `mfc140u!ActivateAs@COleClientItem`, `mfc140ud!_AfxOleDoTreatAsClass`, `mfc42!_AfxOleDoTreatAsClass`, `mfc42u!_AfxOleDoTreatAsClass`
- **Signature:** `std::int32_t CBNT_WINAPI CoTreatAsClass(const void* clsidOld, const void* clsidNew)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsidOld` | `const void*` | `in` | `8/4B` | The CLSID of the object to be emulated. |
| 1 | `clsidNew` | `const void*` | `in` | `8/4B` | The CLSID of the object that should emulate the original object. This replaces any existing emulation for clsidOld . This parameter can be CLSID_NULL, in which case any existing emulation for clsidOld is removed. |

- **Returns:** This function can return the standard return values E_INVALIDARG, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `REGDB_E_WRITEREGDB`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoTreatAsClass(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoUninitialize`

**Kind:** `Function` | **Ordinal:** `357` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-couninitialize)

Closes the COM library on the current thread, unloads all DLLs loaded by the thread, frees any other resources that the thread maintains, and forces all RPC connections on the thread to close.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!UnlinkSpyNode`, `ntdll!RtlDllShutdownInProgress`, `combase!wCoUninitialize`, `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!Log_Win32Msg@in1diag3@details@wil`, `combase!TLSAllocData@COleTls`, `combase!CoVrfNotifyExtraUninit`, `combase!CoVrfNotifyCoUninit`, `ucrtbase!memset`, `kernelbase!RaiseFailFastException`
- **Syscall Reach:** `NtQuerySystemInformation`, `NtRaiseHardError`, `NtRaiseException`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Callers (3,732 across corpus):** `aadauthhelper!IsInternetConnected@AsyncNonce`, `aarsvc!1AgentActivationRuntimeUserService`, `aboutsettingshandlers!sub_18001319C`, `aboutsettingshandlers!sub_18001D1A8`, `aboutsettingshandlers!sub_18001D4DC`, `aboutsettingshandlers!sub_18001DC08`
- **Signature:** `void CBNT_WINAPI CoUninitialize()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_POSSIBLE_DEADLOCK`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_NOT_SUPPORTED`, `WAIT_TIMEOUT`, `STATUS_FAIL_FAST_EXCEPTION`, `STATUS_TIMEOUT`, `STATUS_SUCCESS`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCoUninitialize(); !res.has_value()) { /* handle load error */ }
```

### `combase!CoUnloadingWOW`

**Kind:** `Function` | **Ordinal:** `358` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Unloading WOW`.

- **Signature:** `std::int32_t CBNT_WINAPI CoUnloadingWOW(std::int32_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoUnloadingWOW(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoUnmarshalHresult`

**Kind:** `Function` | **Ordinal:** `359` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-counmarshalhresult)

Unmarshals an HRESULT type from the specified stream.

- **Direct Callees:** `combase!IsValidInterface`
- **Callers (1 across corpus):** `oleaut32!DispUnmarshalHresult`
- **Signature:** `std::int32_t CBNT_WINAPI CoUnmarshalHresult(void* pstm, std::int32_t* phresult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | A pointer to the stream from which the HRESULT is to be unmarshaled. |
| 1 | `phresult` | `std::int32_t*` | `out` | `8/4B` | A pointer to the unmarshaled HRESULT . |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `STG_E_INVALIDPOINTER`, `E_INVALIDARG`
```cpp
std::int32_t phresultVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoUnmarshalHresult(nullptr, &phresultVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoUnmarshalInterface`

**Kind:** `Function` | **Ordinal:** `360` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-counmarshalinterface)

Initializes a newly created proxy using data written into the stream by a previous call to the CoMarshalInterface function, and returns an interface pointer to that proxy.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!InitChannelIfNecessary`, `ucrtbase!memset`, `combase!ReadObjRef`, `combase!CoCreateInstance`, `combase!GetAllowedStdObjRefFlags`, `combase!IsRestrictedInternalInterface`, `combase!DetermineEffectiveUnmarshalingPolicyForStream`, `combase!GetCallObjectFromStream`, `kernel32!GetCurrentProcessId`, `combase!IsValidObjRefHeader`
- **Callers (145 across corpus):** `appventsubsystems64!co_get_class_object@activation_marshaller_client`, `atl!AtlUnmarshalPtr`, `avifil32!sub_180010480`, `bisrv!BipUnmarshalActivationContext`, `biwinrt!RuntimeClassInitialize@CBackgroundTaskInstance@B`, `combase!ClientNotify`
- **Signature:** `std::int32_t CBNT_WINAPI CoUnmarshalInterface(void* pStm, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStm` | `void*` | `in` | `8/4B` | A pointer to the stream from which the interface is to be unmarshaled. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface to be unmarshaled. For IID_NULL , the returned interface is the one defined by the stream, objref.iid. |
| 2 | `ppv` | `void*` | `out` | `8/4B` | The address of pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer for the unmarshaled interface. |

- **Returns:** This function can return the standard return value E_FAIL, errors returned by CoCreateInstance , and the following values.
- **Possible Error / Status Codes:** `E_FAIL`, `S_OK`, `STG_E_INVALIDPOINTER`, `CO_E_NOTINITIALIZED`, `CO_E_OBJNOTCONNECTED`, `REGDB_E_CLASSNOTREG`, `E_NOINTERFACE`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `E_UNEXPECTED`, `E_ACCESSDENIED`, `E_OUTOFMEMORY`, `S_FALSE`, `E_ABORT`, `RPC_E_INVALID_OBJREF`, `CLASS_E_NOAGGREGATION`, `E_POINTER`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoUnmarshalInterface(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoVrfCheckThreadState`

**Kind:** `Function` | **Ordinal:** `361` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Vrf Check Thread State`; delegates to `combase!VerifyThreadStateEnabled@ComVerifierSettings`, `combase!StringCchCopyA`, `combase!CoVrfFormatInitUninitMessagesWithStacks`, `ntdll!RtlApplicationVerifierStop`; reaches syscall(s) `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!VerifyThreadStateEnabled@ComVerifierSettings`, `combase!StringCchCopyA`, `combase!CoVrfFormatInitUninitMessagesWithStacks`, `ntdll!RtlApplicationVerifierStop`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Signature:** `std::int32_t CBNT_WINAPI CoVrfCheckThreadState(void* param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCoVrfCheckThreadState(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoVrfGetThreadState`

**Kind:** `Function` | **Ordinal:** `362` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Vrf Get Thread State`; delegates to `combase!VerifyThreadStateEnabled@ComVerifierSettings`, `combase!TLSAllocData@COleTls`, `ntdll!RtlAllocateHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!VerifyThreadStateEnabled@ComVerifierSettings`, `combase!TLSAllocData@COleTls`, `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI CoVrfGetThreadState(std::uint64_t* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeCoVrfGetThreadState(&arg1Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoVrfReleaseThreadState`

**Kind:** `Function` | **Ordinal:** `363` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Co Vrf Release Thread State`; delegates to `combase!3@YAXPEAX_K@Z`.

- **Direct Callees:** `combase!3@YAXPEAX_K@Z`
- **Signature:** `void CBNT_WINAPI CoVrfReleaseThreadState(void* block)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `block` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing block storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeCoVrfReleaseThreadState(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!CoWaitForMultipleHandles`

**Kind:** `Function` | **Ordinal:** `364` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cowaitformultiplehandles)

Waits for specified handles to be signaled or for a specified timeout period to elapse.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFE0`, `dwFlags & 0x18`, `dwFlags & 0x10`.
- **Direct Callees:** `combase!ThreadTypeSpecific`, `combase!DefaultWaitForHandles`, `combase!ClassicSTAThreadWaitForHandles`, `combase!IsInSendMessageExPresent`
- **Callers (2,226 across corpus):** `aarsvc!$WaitForCompletion@PEAU?$IAsyncOperation@I@Found`, `aarsvc!$WaitForCompletion@PEAU?$IAsyncOperation@PEAUIIn`, `aboutsettingshandlers!sub_18001A31C`, `aboutsettingshandlers!sub_18001C36C`, `aboutsettingshandlers!sub_180025D94`, `aboutsettingshandlers!sub_180073F5C`
- **Signature:** `std::int32_t CBNT_WINAPI CoWaitForMultipleHandles(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, HANDLE* pHandles, std::uint32_t* lpdwindex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The wait options. Possible values are taken from the COWAIT_FLAGS enumeration. |
| 1 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The timeout period, in milliseconds. |
| 2 | `cHandles` | `std::uint32_t` | `in` | `4/4B` | The number of elements in the pHandles array. |
| 3 | `pHandles` | `HANDLE*` | `in` | `8/4B` | An array of handles. |
| 4 | `lpdwindex` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that, when the returned status is S_OK, receives a value indicating the event that caused the function to return. |

- **Returns:** This function can return the following values. Note The return value of CoWaitForMultipleHandles can be nondeterministic if the COWAIT_ALERTABLE flag is set in dwFlags , or if pHandles includes one or more handles to mutex objects.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `S_OK`, `E_INVALIDARG`, `RPC_E_NO_SYNC`, `RPC_S_CALLPENDING`, `CO_E_NOT_SUPPORTED`
```cpp
HANDLE pHandlesVal{};
std::uint32_t lpdwindexVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoWaitForMultipleHandles(0U, 0U, 0U, &pHandlesVal, &lpdwindexVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CoWaitForMultipleObjects`

**Kind:** `Function` | **Ordinal:** `365` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cowaitformultipleobjects)

A replacement for CoWaitForMultipleHandles . This replacement API hides the options for CoWaitForMultipleHandles that are not supported in ASTA.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFFC`.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `combase!CoWaitForMultipleHandles`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (107 across corpus):** `abovelockapphost!sub_180024EEC`, `activesynccsp!sub_180008DF8`, `activesynccsp!sub_180008E90`, `activesynccsp!sub_18000C8F0`, `activesyncprovider!sub_1800ED5EC`, `activesyncprovider!sub_1800F101C`
- **Signature:** `std::int32_t CBNT_WINAPI CoWaitForMultipleObjects(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, const HANDLE* pHandles, std::uint32_t* lpdwindex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | CWMO_FLAGS flag controlling whether call/window message reentrancy is enabled from this wait. By default, neither COM calls nor window messages are dispatched from CoWaitForMultipleObjects in ASTA. |
| 1 | `dwTimeout` | `std::uint32_t` | `in` | `4/4B` | The timeout in milliseconds of the wait. |
| 2 | `cHandles` | `std::uint32_t` | `in` | `4/4B` | The length of the pHandles array. Must be &lt;= 56. |
| 3 | `pHandles` | `const HANDLE*` | `in` | `8/4B` | An array of handles to waitable kernel objects. |
| 4 | `lpdwindex` | `std::uint32_t*` | `out` | `8/4B` | Receives the index of the handle that satisfied the wait. |

- **Returns:** Same return values as CoWaitForMultipleHandles , except the ASTA-specific CO_E_NOTSUPPORTED cases instead return E_INVALIDARG from all apartment types.
- **Possible Error / Status Codes:** `CO_E_NOTSUPPORTED`, `E_INVALIDARG`, `ERROR_SUCCESS`, `S_OK`, `RPC_E_NO_SYNC`, `RPC_S_CALLPENDING`, `CO_E_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t lpdwindexVal{};
const auto res = CbNt::Layers::ComBase::InvokeCoWaitForMultipleObjects(0U, 0U, 0U, nullptr, &lpdwindexVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CreateErrorInfo`

**Kind:** `Function` | **Ordinal:** `366` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-createerrorinfo)

Creates an instance of a generic error object.

- **Signature:** `std::int32_t CBNT_WINAPI CreateErrorInfo(void** pperrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pperrinfo` | `void**` | `out` | `8/4B` | A system-implemented generic error object. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`
```cpp
void* pperrinfoOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeCreateErrorInfo(&pperrinfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!CreateStreamOnHGlobal`

**Kind:** `Function` | **Ordinal:** `367` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-createstreamonhglobal)

The CreateStreamOnHGlobal function creates a stream object that uses an HGLOBAL memory handle to store the stream contents.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GlobalAlloc`, `kernelbase!GlobalLock`, `kernelbase!GlobalUnlock`, `ntdll!RtlAllocateHeap`, `combase!0CMemStm`, `combase!CreateInstance@CRefMutexSem`, `kernelbase!GlobalSize`, `kernelbase!GlobalFree`, `combase!_GCMemStm`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2,088 across corpus):** `accessibilitycpl!CreateStream@HciModel`, `accountsrt!sub_180010010`, `accountsrt!sub_1800101C0`, `accountsrt!sub_180010370`, `accountsrt!sub_18001B630`, `accountsrt!sub_18001B7E0`
- **Signature:** `std::int32_t CBNT_WINAPI CreateStreamOnHGlobal(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* ppstm)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hGlobal` | `HGLOBAL` | `in` | `8/4B` | A memory handle allocated by the GlobalAlloc function, or if NULL a new handle is to be allocated instead. The handle must be allocated as moveable and nondiscardable. |
| 1 | `fDeleteOnRelease` | `std::int32_t` | `in` | `4/4B` | A value that indicates whether the underlying handle for this stream object should be automatically freed when the stream object is released. |
| 2 | `ppstm` | `void*` | `out` | `8/4B` | The address of IStream * pointer variable that receives the interface pointer to the new stream object. Its value cannot be NULL . |

- **Returns:** This function supports the standard return values E_INVALIDARG and E_OUTOFMEMORY, as well as the following.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `ERROR_INVALID_PARAMETER`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_DISCARDED`, `ERROR_INVALID_HANDLE`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeCreateStreamOnHGlobal(nullptr, 0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!DcomChannelSetHResult`

**Kind:** `Function` | **Ordinal:** `368` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Dcom Channel Set HResult`; delegates to `combase!DcomChannelSetHResultInternal`; invoked by `oleaut32!IDispatch_Invoke_Stub`.

- **Direct Callees:** `combase!DcomChannelSetHResultInternal`
- **Callers (1 across corpus):** `oleaut32!IDispatch_Invoke_Stub`
- **Signature:** `std::int32_t CBNT_WINAPI DcomChannelSetHResult(void* pvReserved, std::uint32_t* pulReserved, std::int32_t appsHR)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvReserved` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pv reserved storage. |
| 1 | `pulReserved` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing pul reserved storage. |
| 2 | `appsHR` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying apps hr. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t pulReservedVal{};
const auto res = CbNt::Layers::ComBase::InvokeDcomChannelSetHResult(nullptr, &pulReservedVal, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!DllDebugObjectRPCHook`

**Kind:** `Function` | **Ordinal:** `369` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Dll Debug Object RPCHook`.

- **Signature:** `std::uintptr_t CBNT_WINAPI DllDebugObjectRPCHook(std::int32_t arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeDllDebugObjectRPCHook(0, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!DllGetActivationFactory`

**Kind:** `Function` | **Ordinal:** `370` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Dll Get Activation Factory`; delegates to `combase!Create@?$Module@$00V?$DefaultModule@$00@Details@WRL@Microsoft`, `combase!$GetActivationFactory@$00@Details@WRL@Microsoft`; invoked by `combase!GetOrLoadWinRTInprocClass@CClassCache`, `combase!GetWinRTInprocClassCrossApartmentCallback@CClass`.

- **Direct Callees:** `combase!Create@?$Module@$00V?$DefaultModule@$00@Details@WRL@Microsoft`, `combase!$GetActivationFactory@$00@Details@WRL@Microsoft`
- **Callers (2 across corpus):** `combase!GetOrLoadWinRTInprocClass@CClassCache`, `combase!GetWinRTInprocClassCrossApartmentCallback@CClass`
- **Signature:** `std::int32_t CBNT_WINAPI DllGetActivationFactory(std::uint32_t* ppFactory, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ppFactory` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing factory storage. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t ppFactoryVal{};
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeDllGetActivationFactory(&ppFactoryVal, &arg2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!DllGetClassObject`

**Kind:** `Function` | **Ordinal:** `371` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-dllgetclassobject)

Retrieves the class object from a DLL object handler or object application. OLE does not provide this function. DLLs that support the OLE Component Object Model (COM) must implement DllGetClassObject in OLE object handlers or DLL applications.

- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`, `Interlocked Atomic`
- **Direct Callees:** `rpcrt4!NdrDllGetClassObject`, `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `combase!IsRoGetMetaDataFilePresent`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!$MakeAndInitialize@V?$CMetadataProxyStubFactory@U?$MetadataFormatStringDataSource@UDefaultMetadataFormatStringSourceHelper@Marshaling@Metadata@WinRT`, `combase!$AsIID@V?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `ntdll!RtlAllocateHeap`, `combase!0CStdClassFactory`, `combase!QueryInterface@CStdClassFactory`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (5 across corpus):** `combase!ATHostActivatorGetClassObject`, `combase!ICoCreateInstanceExWorker`, `combase!MTHostActivatorGetClassObject`, `combase!NTHostActivatorGetClassObject`, `combase!TryInternalCLSID`
- **Signature:** `std::int32_t CBNT_WINAPI DllGetClassObject(const void* rclsid, const void* riid, void* ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID that will associate the correct data and code. |
| 1 | `riid` | `const void*` | `in` | `8/4B` | A reference to the identifier of the interface that the caller is to use to communicate with the class object. Usually, this is IID_IClassFactory (defined in the OLE headers as the interface identifier for IClassFactory ). |
| 2 | `ppv` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives the interface pointer requested in riid. Upon successful return, * ppv contains the requested interface pointer. If an error occurs, the interface pointer is NULL . |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and E_UNEXPECTED, as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CLASS_E_CLASSNOTAVAILABLE`, `E_NOTIMPL`, `REGDB_E_CLASSNOTREG`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeDllGetClassObject(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!EnableHookObject`

**Kind:** `Function` | **Ordinal:** `372` | **CC:** `stdcall` | **x86 stack:** `8B`

Enables hook object; delegates to `combase!HkFindAndLoadDll`.

- **Direct Callees:** `combase!HkFindAndLoadDll`
- **Signature:** `std::int32_t CBNT_WINAPI EnableHookObject(std::int32_t arg1, std::int32_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |
| 1 | `arg2` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_UNEXPECTED`
```cpp
std::int32_t arg2Val{};
const auto res = CbNt::Layers::ComBase::InvokeEnableHookObject(0, &arg2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!FreePropVariantArray`

**Kind:** `Function` | **Ordinal:** `373` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-freepropvariantarray)

The FreePropVariantArray function calls PropVariantClear on each of the PROPVARIANT structures in the rgvars array to make the value zero for each of the members of the array.

- **Direct Callees:** `combase!FreePropVariantArrayWorker`
- **Callers (38 across corpus):** `docprop!sub_180006400`, `es!1CEventClass`, `es!1CSubscription`, `es!CheckPerUserMonikerSubscription`, `fdprint!sub_18000993C`, `pla!PlaiReadMetadata`
- **Signature:** `std::int32_t CBNT_WINAPI FreePropVariantArray(std::uint32_t cVariants, void* rgvars)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cVariants` | `std::uint32_t` | `in` | `4/4B` | Count of elements in the PROPVARIANT array ( rgvars ). |
| 1 | `rgvars` | `void*` | `in` | `8/4B` | Pointer to an initialized array of PROPVARIANT structures for which any deallocatable elements are to be freed. On exit, all zeroes are written to the PROPVARIANT structure (thus tagging them as VT_EMPTY). |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `STG_E_INVALIDPARAMETER`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeFreePropVariantArray(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!FreePropVariantArrayWorker`

**Kind:** `Function` | **Ordinal:** `374` | **CC:** `stdcall` | **x86 stack:** `12B`

Releases prop variant array worker; delegates to `combase!PropVariantClearWorker`.

- **Direct Callees:** `combase!PropVariantClearWorker`
- **Callers (3 across corpus):** `combase!FreePropVariantArray`, `coml2!PrQueryProperties`, `coml2!ReadMultiple@CPropertyStorage`
- **Signature:** `std::int32_t CBNT_WINAPI FreePropVariantArrayWorker(std::uint32_t cVariants, void* pvarg, std::int32_t arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cVariants` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying c variants. |
| 1 | `pvarg` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing pvarg storage. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `STG_E_INVALIDPARAMETER`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeFreePropVariantArrayWorker(0U, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!GetCatalogHelper`

**Kind:** `Function` | **Ordinal:** `375` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves catalog helper; delegates to `combase!InitializeCatalogIfNecessary@CComCatalog`, `combase!QueryInterface@CComCatalog`, `combase!Return_Hr@in1diag3@details@wil`.

- **Direct Callees:** `combase!InitializeCatalogIfNecessary@CComCatalog`, `combase!QueryInterface@CComCatalog`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (1 across corpus):** `combase!UpdateActivationSettings@CRpcResolver`
- **Signature:** `std::int32_t CBNT_WINAPI GetCatalogHelper(void* riid, void** ppvObj)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |
| 1 | `ppvObj` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv obj. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`
```cpp
void* ppvObjOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeGetCatalogHelper(nullptr, &ppvObjOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!GetErrorInfo`

**Kind:** `Function` | **Ordinal:** `376` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-geterrorinfo)

Obtains the error information pointer set by the previous call to SetErrorInfo in the current logical thread.

- **Signature:** `std::int32_t CBNT_WINAPI GetErrorInfo(std::uint32_t dwReserved, void** pperrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. Must be zero. |
| 1 | `pperrinfo` | `void**` | `out` | `8/4B` | An error object. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`
```cpp
void* pperrinfoOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeGetErrorInfo(0U, &pperrinfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!GetFuncDescs`

**Kind:** `Function` | **Ordinal:** `377` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves func descs; delegates to `combase!GetFuncDescs`.

- **Direct Callees:** `combase!GetFuncDescs`
- **Callers (3 across corpus):** `combase!GetVtbl`, `combase!GetFuncDescs`, `ole32!TryGetNdrTypeInfo`
- **Signature:** `std::uintptr_t CBNT_WINAPI GetFuncDescs(void* pRefTypeInfo, std::uintptr_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRefTypeInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing ref type info storage. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeGetFuncDescs(nullptr, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!GetHGlobalFromStream`

**Kind:** `Function` | **Ordinal:** `378` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-gethglobalfromstream)

The GetHGlobalFromStream function retrieves the global memory handle to a stream that was created through a call to the CreateStreamOnHGlobal function.

- **Direct Callees:** `combase!IsValidInterface`
- **Callers (131 across corpus):** `apds!sub_180004008`, `apds!sub_18000414C`, `appreadiness!ConvertAppsToXml`, `archiveint!xml_writer_get_final_content_and_length`, `certmgr!sub_18006B900`, `chartv!sub_180010D4C`
- **Signature:** `std::int32_t CBNT_WINAPI GetHGlobalFromStream(void* pstm, void* phglobal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pstm` | `void*` | `in` | `8/4B` | IStream pointer to the stream object previously created by a call to the CreateStreamOnHGlobal function. |
| 1 | `phglobal` | `void*` | `out` | `8/4B` | Pointer to the current memory handle used by the specified stream object. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeGetHGlobalFromStream(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!GetHookInterface`

**Kind:** `Function` | **Ordinal:** `379` | **CC:** `stdcall` | **x86 stack:** `4B`

Retrieves hook interface.

- **Signature:** `std::int32_t CBNT_WINAPI GetHookInterface(void** outHookInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outHookInterface` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out hook interface. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`
```cpp
void* outHookInterfaceOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeGetHookInterface(&outHookInterfaceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!GetRestrictedErrorInfo`

**Kind:** `Function` | **Ordinal:** `380` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-getrestrictederrorinfo)

Gets the restricted error information object set by a previous call to SetRestrictedErrorInfo in the current logical thread.

- **Direct Callees:** `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `oleaut32!GetErrorInfo`, `combase!QueryInterface@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `combase!IsRestrictedErrorObject`, `combase!$AsIID@V?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`
- **Callers (724 across corpus):** `accountsrt!sub_18000FC54`, `activationmanager!FailfastWithContextCallback@details@wil`, `activationmanager!RaiseRoOriginateOnWilExceptions@details@wil`, `aepic!TryTransitionToError@?$AsyncBase@U?$IAsyncOperat`, `aicomponentmgmt!FailfastWithContextCallback@details@wil`, `aicomponentmgmt!RaiseRoOriginateOnWilExceptions@details@wil`
- **Signature:** `std::int32_t CBNT_WINAPI GetRestrictedErrorInfo(void** arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | The restricted error info object associated with the current thread. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_NOINTERFACE`, `E_INVALIDARG`
```cpp
void* arg1Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeGetRestrictedErrorInfo(&arg1Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!HACCEL_UserFree`

**Kind:** `Function` | **Ordinal:** `381` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Free`.

- **Signature:** `void CBNT_WINAPI HACCEL_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HACCEL_UserFree64`

**Kind:** `Function` | **Ordinal:** `382` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Free64`.

- **Signature:** `void CBNT_WINAPI HACCEL_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HACCEL_UserMarshal`

**Kind:** `Function` | **Ordinal:** `383` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HACCEL_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `384` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HACCEL_UserSize`

**Kind:** `Function` | **Ordinal:** `385` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HACCEL_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HACCEL_UserSize64`

**Kind:** `Function` | **Ordinal:** `386` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HACCEL_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HACCEL_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `387` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HACCEL_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `388` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HACCEL User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HACCEL_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHACCEL_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBITMAP_UserFree`

**Kind:** `Function` | **Ordinal:** `389` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Free`; delegates to `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`; invoked by `actxprxy!HBITMAP_UserFree_0`, `ieproxy!HBITMAP_UserFree`, `msctfp!HBITMAP_UserFree`.

- **Direct Callees:** `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`
- **Callers (9 across corpus):** `actxprxy!HBITMAP_UserFree_0`, `ieproxy!HBITMAP_UserFree`, `msctfp!HBITMAP_UserFree`, `onecorecommonproxystub!HBITMAP_UserFree_0`, `onecoreuapcommonproxystub!HBITMAP_UserFree_0`, `pcshellcommonproxystub!HBITMAP_UserFree_0`
- **Signature:** `void CBNT_WINAPI HBITMAP_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HBITMAP_UserFree64`

**Kind:** `Function` | **Ordinal:** `390` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Free64`; delegates to `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`; invoked by `actxprxy!HBITMAP_UserFree64_0`, `ieproxy!HBITMAP_UserFree64`, `msctfp!HBITMAP_UserFree64`.

- **Direct Callees:** `combase!IsDeleteObjectPresent`, `gdi32!DeleteObject`, `rpcrt4!RpcRaiseException`
- **Callers (8 across corpus):** `actxprxy!HBITMAP_UserFree64_0`, `ieproxy!HBITMAP_UserFree64`, `msctfp!HBITMAP_UserFree64`, `onecorecommonproxystub!HBITMAP_UserFree64_0`, `onecoreuapcommonproxystub!HBITMAP_UserFree64_0`, `pcshellcommonproxystub!HBITMAP_UserFree64_0`
- **Signature:** `void CBNT_WINAPI HBITMAP_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HBITMAP_UserMarshal`

**Kind:** `Function` | **Ordinal:** `391` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Marshal`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`; invoked by `actxprxy!HBITMAP_UserMarshal_0`, `combase!STGMEDIUM_UserMarshal`, `ieframe!Pack@CStoredBitmapRaw`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`, `kernelbase!GetLastError`, `gdi32full!GetBitmapBits`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`
- **Callers (11 across corpus):** `actxprxy!HBITMAP_UserMarshal_0`, `combase!STGMEDIUM_UserMarshal`, `ieframe!Pack@CStoredBitmapRaw`, `ieproxy!HBITMAP_UserMarshal`, `msctfp!HBITMAP_UserMarshal`, `onecorecommonproxystub!HBITMAP_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBITMAP_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `392` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Marshal64`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`; invoked by `actxprxy!HBITMAP_UserMarshal64_0`, `combase!STGMEDIUM_UserMarshal64`, `ieproxy!HBITMAP_UserMarshal64`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetObjectW`, `gdi32full!GetBitmapBits`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`, `NtGdiGetBitmapBits`
- **Callers (9 across corpus):** `actxprxy!HBITMAP_UserMarshal64_0`, `combase!STGMEDIUM_UserMarshal64`, `ieproxy!HBITMAP_UserMarshal64`, `msctfp!HBITMAP_UserMarshal64`, `onecorecommonproxystub!HBITMAP_UserMarshal64_0`, `onecoreuapcommonproxystub!HBITMAP_UserMarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBITMAP_UserSize`

**Kind:** `Function` | **Ordinal:** `393` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Size`; delegates to `combase!IsGetObjectWPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `rpcrt4!RpcRaiseException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`; invoked by `actxprxy!HBITMAP_UserSize_0`, `combase!STGMEDIUM_UserSize`, `ieframe!GetPackSize@CStoredBitmapRaw`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `rpcrt4!RpcRaiseException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `gdi32full!GetObjectW`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`
- **Callers (11 across corpus):** `actxprxy!HBITMAP_UserSize_0`, `combase!STGMEDIUM_UserSize`, `ieframe!GetPackSize@CStoredBitmapRaw`, `ieproxy!HBITMAP_UserSize`, `msctfp!HBITMAP_UserSize`, `onecorecommonproxystub!HBITMAP_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HBITMAP_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HBITMAP_UserSize64`

**Kind:** `Function` | **Ordinal:** `394` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Size64`; delegates to `combase!IsGetObjectWPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `rpcrt4!RpcRaiseException`, `gdi32full!GetObjectW`; reaches syscall(s) `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`; invoked by `actxprxy!HBITMAP_UserSize64_0`, `combase!STGMEDIUM_UserSize64`, `ieproxy!HBITMAP_UserSize64`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `rpcrt4!RpcRaiseException`, `gdi32full!GetObjectW`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtGdiExtGetObjectW`, `NtGdiEnsureDpiDepDefaultGuiFontForPlateau`
- **Callers (9 across corpus):** `actxprxy!HBITMAP_UserSize64_0`, `combase!STGMEDIUM_UserSize64`, `ieproxy!HBITMAP_UserSize64`, `msctfp!HBITMAP_UserSize64`, `onecorecommonproxystub!HBITMAP_UserSize64_0`, `onecoreuapcommonproxystub!HBITMAP_UserSize64_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HBITMAP_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HBITMAP_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `395` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Unmarshal`; delegates to `combase!IsCreateBitmapPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker`; invoked by `actxprxy!HBITMAP_UserUnmarshal_0`, `ieframe!Unpack@CStoredBitmapRaw`, `ieproxy!HBITMAP_UserUnmarshal`.

- **Direct Callees:** `combase!IsCreateBitmapPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker`
- **Callers (10 across corpus):** `actxprxy!HBITMAP_UserUnmarshal_0`, `ieframe!Unpack@CStoredBitmapRaw`, `ieproxy!HBITMAP_UserUnmarshal`, `msctfp!HBITMAP_UserUnmarshal`, `onecorecommonproxystub!HBITMAP_UserUnmarshal_0`, `onecoreuapcommonproxystub!HBITMAP_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBITMAP_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `396` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBITMAP User Unmarshal64`; delegates to `combase!IsCreateBitmapPresent`, `combase!0CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker64`, `rpcrt4!RpcRaiseException`; invoked by `actxprxy!HBITMAP_UserUnmarshal64_0`, `ieproxy!HBITMAP_UserUnmarshal64`, `msctfp!HBITMAP_UserUnmarshal64`.

- **Direct Callees:** `combase!IsCreateBitmapPresent`, `combase!0CUserMarshalInfo`, `combase!HBITMAP_UserUnmarshalWorker64`, `rpcrt4!RpcRaiseException`
- **Callers (8 across corpus):** `actxprxy!HBITMAP_UserUnmarshal64_0`, `ieproxy!HBITMAP_UserUnmarshal64`, `msctfp!HBITMAP_UserUnmarshal64`, `onecorecommonproxystub!HBITMAP_UserUnmarshal64_0`, `onecoreuapcommonproxystub!HBITMAP_UserUnmarshal64_0`, `pcshellcommonproxystub!HBITMAP_UserUnmarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HBITMAP_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBITMAP_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBRUSH_UserFree`

**Kind:** `Function` | **Ordinal:** `397` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Free`.

- **Signature:** `void CBNT_WINAPI HBRUSH_UserFree(std::uint32_t* param1, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param1 storage. |
| 1 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t param1Val{};
    void* hBRUSHOut = nullptr;
if (auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserFree(&param1Val, &hBRUSHOut); !res.has_value()) { /* handle load error */ }
```

### `combase!HBRUSH_UserFree64`

**Kind:** `Function` | **Ordinal:** `398` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Free64`.

- **Signature:** `void CBNT_WINAPI HBRUSH_UserFree64(std::uint32_t* param1, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param1 storage. |
| 1 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t param1Val{};
    void* hBRUSHOut = nullptr;
if (auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserFree64(&param1Val, &hBRUSHOut); !res.has_value()) { /* handle load error */ }
```

### `combase!HBRUSH_UserMarshal`

**Kind:** `Function` | **Ordinal:** `399` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBRUSH_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `400` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserMarshal64(std::uint32_t* param1, std::uint8_t* param2, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param1 storage. |
| 1 | `param2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing param2 storage. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t param1Val{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserMarshal64(&param1Val, nullptr, &hBRUSHOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBRUSH_UserSize`

**Kind:** `Function` | **Ordinal:** `401` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HBRUSH_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HBRUSH_UserSize64`

**Kind:** `Function` | **Ordinal:** `402` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HBRUSH_UserSize64(std::uint32_t* param1, std::uint32_t param2, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param1 storage. |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param2. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t param1Val{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserSize64(&param1Val, 0U, &hBRUSHOut);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HBRUSH_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `403` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HBRUSH_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `404` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HBRUSH User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HBRUSH_UserUnmarshal64(std::uint32_t* param1, std::uint8_t* param2, void** hBRUSH)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param1 storage. |
| 1 | `param2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing param2 storage. |
| 2 | `hBRUSH` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned brush. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t param1Val{};
void* hBRUSHOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeHBRUSH_UserUnmarshal64(&param1Val, nullptr, &hBRUSHOut);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HDC_UserFree`

**Kind:** `Function` | **Ordinal:** `405` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HDC User Free`.

- **Signature:** `void CBNT_WINAPI HDC_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHDC_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HDC_UserFree64`

**Kind:** `Function` | **Ordinal:** `406` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HDC User Free64`.

- **Signature:** `void CBNT_WINAPI HDC_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHDC_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HDC_UserMarshal`

**Kind:** `Function` | **Ordinal:** `407` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HDC User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HDC_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `408` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HDC User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HDC_UserSize`

**Kind:** `Function` | **Ordinal:** `409` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HDC User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HDC_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HDC_UserSize64`

**Kind:** `Function` | **Ordinal:** `410` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HDC User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HDC_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HDC_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `411` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HDC User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HDC_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `412` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HDC User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HDC_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHDC_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserFree`

**Kind:** `Function` | **Ordinal:** `413` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Free`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `kernelbase!GlobalFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`; invoked by `ieproxy!HGLOBAL_UserFree`, `ieproxy!HGLOBAL_UserFree64`, `onecoreuapcommonproxystub!HGLOBAL_UserFree64_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `kernelbase!GlobalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `ieproxy!HGLOBAL_UserFree`, `ieproxy!HGLOBAL_UserFree64`, `onecoreuapcommonproxystub!HGLOBAL_UserFree64_0`, `onecoreuapcommonproxystub!HGLOBAL_UserFree_0`
- **Signature:** `void CBNT_WINAPI HGLOBAL_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HGLOBAL_UserFree64`

**Kind:** `Function` | **Ordinal:** `414` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Free64`.

- **Signature:** `void CBNT_WINAPI HGLOBAL_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HGLOBAL_UserMarshal`

**Kind:** `Function` | **Ordinal:** `415` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Marshal`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`; invoked by `combase!STGMEDIUM_UserMarshal`, `ieproxy!HGLOBAL_UserMarshal`, `onecoreuapcommonproxystub!HGLOBAL_UserMarshal_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`, `kernelbase!GlobalLock`, `ucrtbase!memmove`, `kernelbase!GlobalUnlock`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserMarshal`, `ieproxy!HGLOBAL_UserMarshal`, `onecoreuapcommonproxystub!HGLOBAL_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `416` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Marshal64`; delegates to `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`, `kernelbase!GlobalLock`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`; invoked by `combase!STGMEDIUM_UserMarshal64`, `ieproxy!HGLOBAL_UserMarshal64`, `onecoreuapcommonproxystub!HGLOBAL_UserMarshal64_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!AlignAndZeroGap`, `kernelbase!GlobalSize`, `kernelbase!GlobalLock`, `ucrtbase!memmove`, `kernelbase!GlobalUnlock`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserMarshal64`, `ieproxy!HGLOBAL_UserMarshal64`, `onecoreuapcommonproxystub!HGLOBAL_UserMarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `ERROR_DISCARDED`, `NO_ERROR`, `ERROR_NOT_LOCKED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserSize`

**Kind:** `Function` | **Ordinal:** `417` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Size`; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$?H_K@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`; invoked by `combase!STGMEDIUM_UserSize`, `ieproxy!HGLOBAL_UserSize`, `onecoreuapcommonproxystub!HGLOBAL_UserSize_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$?H_K@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `kernelbase!GlobalSize`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserSize`, `ieproxy!HGLOBAL_UserSize`, `onecoreuapcommonproxystub!HGLOBAL_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HGLOBAL_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserSize64`

**Kind:** `Function` | **Ordinal:** `418` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Size64`; delegates to `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `kernelbase!GlobalSize`, `rpcrt4!RpcRaiseException`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`; invoked by `combase!STGMEDIUM_UserSize64`, `ieproxy!HGLOBAL_UserSize64`, `onecoreuapcommonproxystub!HGLOBAL_UserSize64_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `kernelbase!GlobalSize`, `rpcrt4!RpcRaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserSize64`, `ieproxy!HGLOBAL_UserSize64`, `onecoreuapcommonproxystub!HGLOBAL_UserSize64_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HGLOBAL_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `419` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Unmarshal`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`; invoked by `ieproxy!HGLOBAL_UserUnmarshal`, `onecoreuapcommonproxystub!HGLOBAL_UserUnmarshal_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`, `combase!WdtpGlobalUnmarshal`
- **Callers (2 across corpus):** `ieproxy!HGLOBAL_UserUnmarshal`, `onecoreuapcommonproxystub!HGLOBAL_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HGLOBAL_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `420` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HGLOBAL User Unmarshal64`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`; invoked by `ieproxy!HGLOBAL_UserUnmarshal64`, `onecoreuapcommonproxystub!HGLOBAL_UserUnmarshal64_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`, `combase!WdtpGlobalUnmarshal64`
- **Callers (2 across corpus):** `ieproxy!HGLOBAL_UserUnmarshal64`, `onecoreuapcommonproxystub!HGLOBAL_UserUnmarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HGLOBAL_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHGLOBAL_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HICON_UserFree`

**Kind:** `Function` | **Ordinal:** `421` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HICON User Free`.

- **Signature:** `void CBNT_WINAPI HICON_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHICON_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HICON_UserFree64`

**Kind:** `Function` | **Ordinal:** `422` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HICON User Free64`.

- **Signature:** `void CBNT_WINAPI HICON_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHICON_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HICON_UserMarshal`

**Kind:** `Function` | **Ordinal:** `423` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HICON User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HICON_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `424` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HICON User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HICON_UserSize`

**Kind:** `Function` | **Ordinal:** `425` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HICON User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HICON_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HICON_UserSize64`

**Kind:** `Function` | **Ordinal:** `426` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HICON User Size64`; delegates to `combase!WdtpRemotableHandle_UserSize`; invoked by `acppage!HWND_UserSize64_0`, `acppage!HWND_UserSize_0`, `actioncenter!HWND_UserSize64_0`.

- **Direct Callees:** `combase!WdtpRemotableHandle_UserSize`
- **Callers (161 across corpus):** `acppage!HWND_UserSize64_0`, `acppage!HWND_UserSize_0`, `actioncenter!HWND_UserSize64_0`, `actioncenter!HWND_UserSize_0`, `actxprxy!HICON_UserSize64_0`, `actxprxy!HICON_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HICON_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HICON_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `427` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HICON User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HICON_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `428` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HICON User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HICON_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHICON_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMENU_UserFree`

**Kind:** `Function` | **Ordinal:** `429` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HMENU User Free`.

- **Signature:** `void CBNT_WINAPI HMENU_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHMENU_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HMENU_UserFree64`

**Kind:** `Function` | **Ordinal:** `430` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMENU User Free64`.

- **Signature:** `void CBNT_WINAPI HMENU_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHMENU_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HMENU_UserMarshal`

**Kind:** `Function` | **Ordinal:** `431` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMENU User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMENU_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `432` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMENU User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMENU_UserSize`

**Kind:** `Function` | **Ordinal:** `433` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMENU User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HMENU_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HMENU_UserSize64`

**Kind:** `Function` | **Ordinal:** `434` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMENU User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HMENU_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HMENU_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `435` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMENU User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMENU_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `436` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMENU User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMENU_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMENU_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMONITOR_UserFree`

**Kind:** `Function` | **Ordinal:** `437` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Free`.

- **Signature:** `void CBNT_WINAPI HMONITOR_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HMONITOR_UserFree64`

**Kind:** `Function` | **Ordinal:** `438` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Free64`.

- **Signature:** `void CBNT_WINAPI HMONITOR_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HMONITOR_UserMarshal`

**Kind:** `Function` | **Ordinal:** `439` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMONITOR_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `440` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMONITOR_UserSize`

**Kind:** `Function` | **Ordinal:** `441` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HMONITOR_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HMONITOR_UserSize64`

**Kind:** `Function` | **Ordinal:** `442` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HMONITOR_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HMONITOR_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `443` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HMONITOR_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `444` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HMONITOR User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HMONITOR_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHMONITOR_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HPALETTE_UserFree`

**Kind:** `Function` | **Ordinal:** `445` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Free`.

- **Signature:** `void CBNT_WINAPI HPALETTE_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HPALETTE_UserFree64`

**Kind:** `Function` | **Ordinal:** `446` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Free64`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `gdi32!DeleteObject`; invoked by `ole32!HPALETTE_UserFreeExt`, `windowscodecs!HPALETTE_UserFree_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `gdi32!DeleteObject`
- **Callers (2 across corpus):** `ole32!HPALETTE_UserFreeExt`, `windowscodecs!HPALETTE_UserFree_0`
- **Signature:** `void CBNT_WINAPI HPALETTE_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HPALETTE_UserMarshal`

**Kind:** `Function` | **Ordinal:** `447` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Marshal`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`; reaches syscall(s) `NtGdiDoPalette`; invoked by `combase!STGMEDIUM_UserMarshal`, `ole32!HPALETTE_UserMarshalExt`, `windowscodecs!HPALETTE_UserMarshal_0`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserMarshal`, `ole32!HPALETTE_UserMarshalExt`, `windowscodecs!HPALETTE_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HPALETTE_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `448` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Marshal64`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`; reaches syscall(s) `NtGdiDoPalette`; invoked by `combase!STGMEDIUM_UserMarshal64`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!AlignAndZeroGap`, `gdi32full!GetPaletteEntries`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (1 across corpus):** `combase!STGMEDIUM_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HPALETTE_UserSize`

**Kind:** `Function` | **Ordinal:** `449` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Size`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!$?HH@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`; reaches syscall(s) `NtGdiDoPalette`; invoked by `combase!STGMEDIUM_UserSize`, `ole32!HPALETTE_UserSizeExt`, `windowscodecs!HPALETTE_UserSize_0`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!$?HH@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `gdi32full!GetPaletteEntries`, `combase!$?D_K@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!Y?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (3 across corpus):** `combase!STGMEDIUM_UserSize`, `ole32!HPALETTE_UserSizeExt`, `windowscodecs!HPALETTE_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HPALETTE_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HPALETTE_UserSize64`

**Kind:** `Function` | **Ordinal:** `450` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Size64`; delegates to `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!$?HH@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`; reaches syscall(s) `NtGdiDoPalette`; invoked by `combase!STGMEDIUM_UserSize64`.

- **Direct Callees:** `combase!IsGetObjectWPresent`, `rpcrt4!RpcRaiseException`, `combase!$?HH@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `gdi32full!GetPaletteEntries`, `combase!$?D_K@?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$?HKHV?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!Y?$SafeInt@KV?$SafeIntExceptionHandler@VSafeIntTransmitException`
- **Syscall Reach:** `NtGdiDoPalette`
- **Callers (1 across corpus):** `combase!STGMEDIUM_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI HPALETTE_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HPALETTE_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `451` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Unmarshal`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`; invoked by `ole32!HPALETTE_UserUnmarshalExt`, `windowscodecs!HPALETTE_UserUnmarshal_0`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`, `combase!HPALETTE_UserUnmarshalWorker`
- **Callers (2 across corpus):** `ole32!HPALETTE_UserUnmarshalExt`, `windowscodecs!HPALETTE_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HPALETTE_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `452` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HPALETTE User Unmarshal64`; delegates to `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`.

- **Direct Callees:** `combase!IsInSendMessageExPresent`, `rpcrt4!RpcRaiseException`, `combase!0CUserMarshalInfo`, `combase!GetBufferSize@CUserMarshalInfo`, `combase!HPALETTE_UserUnmarshalWorker64`
- **Signature:** `std::uint8_t* CBNT_WINAPI HPALETTE_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_NOTIMPL`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHPALETTE_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HRGN_UserFree`

**Kind:** `Function` | **Ordinal:** `72` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HRGN User Free`.

- **Signature:** `void CBNT_WINAPI HRGN_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHRGN_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HRGN_UserFree64`

**Kind:** `Function` | **Ordinal:** `62` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HRGN User Free64`.

- **Signature:** `void CBNT_WINAPI HRGN_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHRGN_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HRGN_UserMarshal`

**Kind:** `Function` | **Ordinal:** `74` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HRGN User Marshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HRGN_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `73` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HRGN User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HRGN_UserSize`

**Kind:** `Function` | **Ordinal:** `76` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HRGN User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HRGN_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HRGN_UserSize64`

**Kind:** `Function` | **Ordinal:** `75` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HRGN User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HRGN_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HRGN_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `78` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HRGN User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HRGN_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `77` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HRGN User Unmarshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HRGN_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHRGN_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HSTRING_UserFree`

**Kind:** `Function` | **Ordinal:** `453` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_userfree)

Frees resources on the server side when called by RPC stub files.

- **Signature:** `void CBNT_WINAPI HSTRING_UserFree(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HSTRING_UserFree64`

**Kind:** `Function` | **Ordinal:** `454` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_userfree64)

Frees resources on the server side when called by RPC stub files.

- **Direct Callees:** `combase!WindowsDeleteString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (377 across corpus):** `aadtb!HSTRING_UserFree64_0`, `aadtb!HSTRING_UserFree_0`, `actxprxy!HSTRING_UserFree64_0`, `actxprxy!HSTRING_UserFree_0`, `adaptivecards!HSTRING_UserFree`, `adaptivecards!HSTRING_UserFree64`
- **Signature:** `void CBNT_WINAPI HSTRING_UserFree64(std::uint32_t* arg1, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HSTRING_UserMarshal`

**Kind:** `Function` | **Ordinal:** `455` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_usermarshal)

Marshals an HSTRING object into the RPC buffer.

- **Direct Callees:** `ucrtbase!memset`, `rpcrt4!NdrGetUserMarshalInfo`, `combase!HSTRING_Helper_MarshalNative`, `combase!IsGetEndPointMapperCrossVmPipeNamespacePresent`, `rpcrt4!RpcRaiseException`
- **Callers (188 across corpus):** `aadtb!HSTRING_UserMarshal_0`, `actxprxy!HSTRING_UserMarshal_0`, `adaptivecards!HSTRING_UserMarshal`, `appointmentactivation!HSTRING_UserMarshal`, `appxdeploymentclient!HSTRING_UserMarshal_0`, `authbroker!HSTRING_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HSTRING_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is S_OK .
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HSTRING_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `456` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_usermarshal64)

Marshals an HSTRING object into the RPC buffer.

- **Direct Callees:** `ucrtbase!memset`, `rpcrt4!NdrGetUserMarshalInfo`, `combase!HSTRING_Helper_MarshalNative`, `combase!IsGetEndPointMapperCrossVmPipeNamespacePresent`, `rpcrt4!RpcRaiseException`
- **Callers (188 across corpus):** `aadtb!HSTRING_UserMarshal64_0`, `actxprxy!HSTRING_UserMarshal64_0`, `adaptivecards!HSTRING_UserMarshal64`, `appointmentactivation!HSTRING_UserMarshal64`, `appxdeploymentclient!HSTRING_UserMarshal64_0`, `authbroker!HSTRING_UserMarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HSTRING_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint8_t*` | `inout` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is S_OK .
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HSTRING_UserSize`

**Kind:** `Function` | **Ordinal:** `457` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_usersize)

Calculates the wire size of the HSTRING object, and gets its handle and data.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (189 across corpus):** `aadtb!HSTRING_UserSize_0`, `actxprxy!HSTRING_UserSize_0`, `adaptivecards!HSTRING_UserSize`, `appointmentactivation!HSTRING_UserSize`, `appxdeploymentclient!HSTRING_UserSize_0`, `authbroker!HSTRING_UserSize_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HSTRING_UserSize(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | The current buffer offset where the object will be marshaled. The method has to account for any padding needed for the HSTRING object to be properly aligned when it will be marshaled to the buffer. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is S_OK .
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HSTRING_UserSize64`

**Kind:** `Function` | **Ordinal:** `458` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_usersize64)

Calculates the wire size of the HSTRING object, and gets its handle and data.

- **Direct Callees:** `rpcrt4!RpcRaiseException`
- **Callers (188 across corpus):** `aadtb!HSTRING_UserSize64_0`, `actxprxy!HSTRING_UserSize64_0`, `adaptivecards!HSTRING_UserSize64`, `appointmentactivation!HSTRING_UserSize64`, `appxdeploymentclient!HSTRING_UserSize64_0`, `authbroker!HSTRING_UserSize64_0`
- **Signature:** `std::uint32_t CBNT_WINAPI HSTRING_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | The current buffer offset where the object will be marshaled. The method has to account for any padding needed for the HSTRING object to be properly aligned when it will be marshaled to the buffer. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is S_OK .
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HSTRING_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `459` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_userunmarshal)

Unmarshals an HSTRING object from the RPC buffer.

- **Direct Callees:** `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`, `combase!RoOriginateErrorW`, `combase!WindowsDeleteString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (189 across corpus):** `aadtb!HSTRING_UserUnmarshal_0`, `actxprxy!HSTRING_UserUnmarshal_0`, `adaptivecards!HSTRING_UserUnmarshal`, `appointmentactivation!HSTRING_UserUnmarshal`, `appxdeploymentclient!HSTRING_UserUnmarshal_0`, `authbroker!HSTRING_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HSTRING_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `arg3` | `void*` | `out` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is one of the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_POINTER`, `CO_E_CLASS_CREATE_FAILED`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HSTRING_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `460` | **CC:** `stdcall` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/inspectable/nf-inspectable-hstring_userunmarshal64)

Unmarshals an HSTRING object from the RPC buffer.

- **Direct Callees:** `rpcrt4!NdrGetUserMarshalInfo`, `rpcrt4!RpcRaiseException`, `combase!ReadHYPER@CarefulBufferReader`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`, `combase!RoOriginateErrorW`, `combase!WindowsDeleteString`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (188 across corpus):** `aadtb!HSTRING_UserUnmarshal64_0`, `actxprxy!HSTRING_UserUnmarshal64_0`, `adaptivecards!HSTRING_UserUnmarshal64`, `appointmentactivation!HSTRING_UserUnmarshal64`, `appxdeploymentclient!HSTRING_UserUnmarshal64_0`, `authbroker!HSTRING_UserUnmarshal64_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HSTRING_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, void* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | The data used by RPC. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | The current buffer. This pointer may or may not be aligned on entry. |
| 2 | `arg3` | `void*` | `out` | `8/4B` | The string. |

- **Returns:** The value obtained from the returned HRESULT value is one of the following.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_POINTER`, `CO_E_CLASS_CREATE_FAILED`, `RPC_S_OK`, `RPC_S_INVALID_ARG`, `ERROR_INVALID_PARAMETER`, `ERROR_SUCCESS`, `ERROR_INVALID_USER_BUFFER`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHSTRING_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HWND_UserFree`

**Kind:** `Function` | **Ordinal:** `461` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `HWND User Free`.

- **Signature:** `void CBNT_WINAPI HWND_UserFree(std::uint32_t* arg1, HWND* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHWND_UserFree(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HWND_UserFree64`

**Kind:** `Function` | **Ordinal:** `462` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HWND User Free64`.

- **Signature:** `void CBNT_WINAPI HWND_UserFree64(std::uint32_t* arg1, HWND* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    std::uint32_t arg1Val{};
if (auto res = CbNt::Layers::ComBase::InvokeHWND_UserFree64(&arg1Val, nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!HWND_UserMarshal`

**Kind:** `Function` | **Ordinal:** `463` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HWND User Marshal`; delegates to `combase!WdtpRemotableHandle_UserMarshal`; invoked by `acppage!HWND_UserMarshal64_0`, `acppage!HWND_UserMarshal_0`, `actioncenter!HWND_UserMarshal64_0`.

- **Direct Callees:** `combase!WdtpRemotableHandle_UserMarshal`
- **Callers (161 across corpus):** `acppage!HWND_UserMarshal64_0`, `acppage!HWND_UserMarshal_0`, `actioncenter!HWND_UserMarshal64_0`, `actioncenter!HWND_UserMarshal_0`, `actxprxy!HICON_UserMarshal64_0`, `actxprxy!HICON_UserMarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshal(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserMarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HWND_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `464` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HWND User Marshal64`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserMarshal64(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserMarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HWND_UserSize`

**Kind:** `Function` | **Ordinal:** `465` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HWND User Size`.

- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSize(std::uint32_t* arg1, std::uint32_t arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserSize(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HWND_UserSize64`

**Kind:** `Function` | **Ordinal:** `466` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HWND User Size64`.

- **Signature:** `std::uint32_t CBNT_WINAPI HWND_UserSize64(std::uint32_t* arg1, std::uint32_t arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg2. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserSize64(&arg1Val, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!HWND_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `467` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `HWND User Unmarshal`.

- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshal(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserUnmarshal(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HWND_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `468` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `HWND User Unmarshal64`; delegates to `combase!WdtpRemotableHandle_UserUnmarshal`; invoked by `acppage!HWND_UserUnmarshal64_0`, `acppage!HWND_UserUnmarshal_0`, `actioncenter!HWND_UserUnmarshal64_0`.

- **Direct Callees:** `combase!WdtpRemotableHandle_UserUnmarshal`
- **Callers (161 across corpus):** `acppage!HWND_UserUnmarshal64_0`, `acppage!HWND_UserUnmarshal_0`, `actioncenter!HWND_UserUnmarshal64_0`, `actioncenter!HWND_UserUnmarshal_0`, `actxprxy!HICON_UserUnmarshal64_0`, `actxprxy!HICON_UserUnmarshal_0`
- **Signature:** `std::uint8_t* CBNT_WINAPI HWND_UserUnmarshal64(std::uint32_t* arg1, std::uint8_t* arg2, HWND* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg1 storage. |
| 1 | `arg2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing arg2 storage. |
| 2 | `arg3` | `HWND*` | `in` | `8/4B` | Pointer (`HWND*`) referencing arg3 storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeHWND_UserUnmarshal64(&arg1Val, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!HkOleRegisterObject`

**Kind:** `Function` | **Ordinal:** `469` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Hk Ole Register Object`.

- **Signature:** `std::int32_t CBNT_WINAPI HkOleRegisterObject(const void* arg1, const void* arg2, void* arg3, std::int32_t arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg1 input data. |
| 1 | `arg2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg2 input data. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg3 storage. |
| 3 | `arg4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg4. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_NOINTERFACE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeHkOleRegisterObject(nullptr, nullptr, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!IIDFromString`

**Kind:** `Function` | **Ordinal:** `470` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-iidfromstring)

Converts a string generated by the StringFromIID function back into the original interface identifier (IID).

- **Direct Callees:** `combase!wGUIDFromString`
- **Callers (415 across corpus):** `adsldp!sub_180008480`, `adsnt!sub_18003E37C`, `agentactivationruntimewindows!ParseEntry@AgentConfigurationProviderBase@Settin`, `apmon!TryParse@GuidHelpers@PrintCore`, `appraiser!GetUninstallStringAlloc@SetupXmlOutputter@Apprai`, `appxdeploymentextensions.desktop!sub_180052660`
- **Signature:** `std::int32_t CBNT_WINAPI IIDFromString(const wchar_t* lpsz, void* lpiid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpsz` | `const wchar_t*` | `in` | `8/4B` | A pointer to the string representation of the IID or NULL . |
| 1 | `lpiid` | `void*` | `out` | `8/4B` | A pointer to the requested IID on return. |

- **Returns:** This function can return the standard return values E_INVALIDARG, E_OUTOFMEMORY, and S_OK.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `S_OK`, `CO_E_IIDSTRING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeIIDFromString(L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalAppInvokeExceptionFilter`

**Kind:** `Function` | **Ordinal:** `471` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Internal App Invoke Exception Filter`; delegates to `combase!AppInvokeExceptionFilterWithMethodAddress`.

- **Direct Callees:** `combase!AppInvokeExceptionFilterWithMethodAddress`
- **Signature:** `std::uintptr_t CBNT_WINAPI InternalAppInvokeExceptionFilter(void* lpep, void* pvObject, void* riid, std::uint32_t dwMethod)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpep` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing lpep storage. |
| 1 | `pvObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv object storage. |
| 2 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |
| 3 | `dwMethod` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying method. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalAppInvokeExceptionFilter(nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!InternalCAggIdRelease`

**Kind:** `Function` | **Ordinal:** `472` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal CAgg Id Release`.

- **Signature:** `void CBNT_WINAPI InternalCAggIdRelease(std::uint8_t* pMemory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMemory` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing memory storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeInternalCAggIdRelease(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!InternalCAggIdSetHandler`

**Kind:** `Function` | **Ordinal:** `473` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal CAgg Id Set Handler`; invoked by `ole32!Create@CDefObject`.

- **Callers (1 across corpus):** `ole32!Create@CDefObject`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCAggIdSetHandler(void* cAggId, void* iUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cAggId` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing c agg id storage. |
| 1 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCAggIdSetHandler(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCCFreeUnused`

**Kind:** `Function` | **Ordinal:** `474` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal CCFree Unused`; delegates to `combase!CCFreeUnused`.

- **Direct Callees:** `combase!CCFreeUnused`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCCFreeUnused(std::uint32_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCCFreeUnused(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCCGetClassInformationForDde`

**Kind:** `Function` | **Ordinal:** `475` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal CCGet Class Information For Dde`; delegates to `combase!GetClassInformationForDde@CClassCache`; invoked by `ole32!CreateDdeSrvrWindow`, `ole32!MaybeCreateDocWindow`.

- **Direct Callees:** `combase!GetClassInformationForDde@CClassCache`
- **Callers (2 across corpus):** `ole32!CreateDdeSrvrWindow`, `ole32!MaybeCreateDocWindow`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCCGetClassInformationForDde(const void* clsid, void* ddeInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying clsid input data. |
| 1 | `ddeInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing dde info storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCCGetClassInformationForDde(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCCGetClassInformationFromKey`

**Kind:** `Function` | **Ordinal:** `476` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal CCGet Class Information From Key`; delegates to `combase!GetClassInformationFromKey@CClassCache`; invoked by `ole32!SrvrWndProc`.

- **Direct Callees:** `combase!GetClassInformationFromKey@CClassCache`
- **Callers (1 across corpus):** `ole32!SrvrWndProc`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCCGetClassInformationFromKey(void* ddeInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ddeInfo` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing dde info storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCCGetClassInformationFromKey(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCCSetDdeServerWindow`

**Kind:** `Function` | **Ordinal:** `477` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal CCSet Dde Server Window`; delegates to `combase!AcquireWriterLock@CRWLock`, `combase!SafeCastFromDWORD@CLSvrClassEntry@CClassCache`, `combase!ReleaseWriterLock@CRWLock`; invoked by `ole32!Create@CDDEServer`.

- **Direct Callees:** `combase!AcquireWriterLock@CRWLock`, `combase!SafeCastFromDWORD@CLSvrClassEntry@CClassCache`, `combase!ReleaseWriterLock@CRWLock`
- **Callers (1 across corpus):** `ole32!Create@CDDEServer`
- **Signature:** `std::uintptr_t CBNT_WINAPI InternalCCSetDdeServerWindow(std::uint32_t dwRegister, void* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwRegister` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying register. |
| 1 | `arg2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg2 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCCSetDdeServerWindow(0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!InternalCMLSendReceive`

**Kind:** `Function` | **Ordinal:** `478` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Internal CMLSend Receive`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCMLSendReceive(std::uint32_t param1, void* param2, std::uint32_t* param3, void* iInternalChannelBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param1. |
| 1 | `param2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param2 storage. |
| 2 | `param3` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param3 storage. |
| 3 | `iInternalChannelBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing internal channel buffer storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t param3Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalCMLSendReceive(0U, nullptr, &param3Val, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCMLSendReceive2`

**Kind:** `Function` | **Ordinal:** `479` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Internal CMLSend Receive2`; delegates to `combase!0CCliModalLoop`, `combase!IsRetryResult`, `combase!1CCliModalLoop`; invoked by `ole32!SendMsgAndWaitForReply@CDdeObject`, `ole32!Terminate@CDefClient`.

- **Direct Callees:** `combase!0CCliModalLoop`, `combase!IsRetryResult`, `combase!1CCliModalLoop`
- **Callers (2 across corpus):** `ole32!SendMsgAndWaitForReply@CDdeObject`, `ole32!Terminate@CDefClient`
- **Signature:** `std::uintptr_t CBNT_WINAPI InternalCMLSendReceive2(const void* arg1, std::uintptr_t arg2, std::int64_t* arg3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg1 input data. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |
| 2 | `arg3` | `std::int64_t*` | `in` | `8/4B` | Pointer (`std::int64_t*`) referencing arg3 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** `RPC_E_INVALID_OBJECT`, `S_FALSE`, `RPC_E_SERVERCALL_RETRYLATER`
```cpp
std::int64_t arg3Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalCMLSendReceive2(nullptr, 0ULL, &arg3Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!InternalCStdIdentityGetIProxyManager`

**Kind:** `Function` | **Ordinal:** `480` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal CStd Identity Get IProxy Manager`.

- **Signature:** `void* CBNT_WINAPI InternalCStdIdentityGetIProxyManager(void* cStdIdentity)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cStdIdentity` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing c std identity storage. |

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCStdIdentityGetIProxyManager(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!InternalCStdIdentityGetInternalUnk`

**Kind:** `Function` | **Ordinal:** `481` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal CStd Identity Get Internal Unk`; invoked by `ole32!CreateRemoteHandler`.

- **Callers (1 across corpus):** `ole32!CreateRemoteHandler`
- **Signature:** `std::uintptr_t CBNT_WINAPI InternalCStdIdentityGetInternalUnk(std::uintptr_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCStdIdentityGetInternalUnk(0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!InternalCStdIdentityUpdateFlags`

**Kind:** `Function` | **Ordinal:** `482` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal CStd Identity Update Flags`; delegates to `combase!SetTheseStdIdFlags@CStdIdentity`, `combase!GetStdIdFlags@CStdIdentity`; invoked by `ole32!CreateRemoteHandler`.

- **Direct Callees:** `combase!SetTheseStdIdFlags@CStdIdentity`, `combase!GetStdIdFlags@CStdIdentity`
- **Callers (1 across corpus):** `ole32!CreateRemoteHandler`
- **Signature:** `std::uint32_t CBNT_WINAPI InternalCStdIdentityUpdateFlags(void* cStdIdentity, std::uint32_t param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cStdIdentity` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing c std identity storage. |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param2. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCStdIdentityUpdateFlags(nullptr, 0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!InternalCallAsProxyExceptionFilter`

**Kind:** `Function` | **Ordinal:** `483` | **CC:** `stdcall` | **x86 stack:** `4B`

Calls as proxy exception filter.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCallAsProxyExceptionFilter(void* lpep)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpep` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing lpep storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCallAsProxyExceptionFilter(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCallFrameExceptionFilter`

**Kind:** `Function` | **Ordinal:** `484` | **CC:** `stdcall` | **x86 stack:** `8B`

Calls frame exception filter.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCallFrameExceptionFilter(void* lpep, std::int32_t* arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpep` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing lpep storage. |
| 1 | `arg2` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t arg2Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalCallFrameExceptionFilter(nullptr, &arg2Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCallerIsAppContainer`

**Kind:** `Function` | **Ordinal:** `485` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Caller Is App Container`; delegates to `combase!CallerIsAppContainer`.

- **Direct Callees:** `combase!CallerIsAppContainer`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCallerIsAppContainer(std::int32_t* pfCallerIsAppContainer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pfCallerIsAppContainer` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing pf caller is app container storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t pfCallerIsAppContainerVal{};
const auto res = CbNt::Layers::ComBase::InvokeInternalCallerIsAppContainer(&pfCallerIsAppContainerVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCanMakeOutCall`

**Kind:** `Function` | **Ordinal:** `486` | **CC:** `stdcall` | **x86 stack:** `4B`

Checks whether make out call.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCanMakeOutCall(std::int32_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCanMakeOutCall(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCanMakeOutCall2`

**Kind:** `Function` | **Ordinal:** `487` | **CC:** `stdcall` | **x86 stack:** `4B`

Checks whether make out call2; delegates to `combase!ClassicSTAThreadCanMakeOutCall`.

- **Direct Callees:** `combase!ClassicSTAThreadCanMakeOutCall`
- **Callers (1 across corpus):** `ole32!SendMsgAndWaitForReply@CDdeObject`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCanMakeOutCall2(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCanMakeOutCall2(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCoIsSurrogateProcess`

**Kind:** `Function` | **Ordinal:** `488` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Internal Co Is Surrogate Process`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCoIsSurrogateProcess()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCoIsSurrogateProcess();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCoRegisterDisconnectCallback`

**Kind:** `Function` | **Ordinal:** `489` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `combase.dll` routine implementing `Internal Co Register Disconnect Callback`; delegates to `combase!CoRegisterDisconnectCallback`; invoked by `ole32!Register@CRunningObjectTable`.

- **Direct Callees:** `combase!CoRegisterDisconnectCallback`
- **Callers (1 across corpus):** `ole32!Register@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCoRegisterDisconnectCallback(void* punk, std::uint32_t dwMarshalFlags, void* pSink, void* pvSinkCookie, void** ppvRegisterCookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `punk` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing punk storage. |
| 1 | `dwMarshalFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling marshal flags behavior. |
| 2 | `pSink` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing sink storage. |
| 3 | `pvSinkCookie` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv sink cookie storage. |
| 4 | `ppvRegisterCookie` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv register cookie. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppvRegisterCookieOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalCoRegisterDisconnectCallback(nullptr, 0U, nullptr, nullptr, &ppvRegisterCookieOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCoRegisterSurrogatedObject`

**Kind:** `Function` | **Ordinal:** `490` | **CC:** `stdcall` | **x86 stack:** `4B`

Wrapper in `combase.dll` around `ntdll!RtlAllocateHeap` (the RtlAllocateHeap routine allocates a block of memory from a heap).

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCoRegisterSurrogatedObject(void* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing arg1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_NOINTERFACE`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCoRegisterSurrogatedObject(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCoStdMarshalObject`

**Kind:** `Function` | **Ordinal:** `491` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `combase.dll` routine implementing `Internal Co Std Marshal Object`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCoStdMarshalObject(void* iStream, const void* gUID, void* iUnknown, void* param4, std::uint32_t param5, void* param6, std::uint32_t param7)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iStream` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stream storage. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 2 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 3 | `param4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param4 storage. |
| 4 | `param5` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param5. |
| 5 | `param6` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param6 storage. |
| 6 | `param7` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param7. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCoStdMarshalObject(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCoUnregisterDisconnectCallback`

**Kind:** `Function` | **Ordinal:** `492` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Co Unregister Disconnect Callback`; delegates to `combase!Request@COleStaticMutexSem`, `combase!Release@COleStaticMutexSem`, `combase!3@YAXPEAX_K@Z`; invoked by `ole32!1CROTItem`, `ole32!Register@CRunningObjectTable`, `ole32!RevokeHelper@CRunningObjectTable`.

- **Direct Callees:** `combase!Request@COleStaticMutexSem`, `combase!Release@COleStaticMutexSem`, `combase!3@YAXPEAX_K@Z`
- **Callers (3 across corpus):** `ole32!1CROTItem`, `ole32!Register@CRunningObjectTable`, `ole32!RevokeHelper@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCoUnregisterDisconnectCallback(void* param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalCoUnregisterDisconnectCallback(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCompleteObjRef`

**Kind:** `Function` | **Ordinal:** `493` | **CC:** `stdcall` | **x86 stack:** `16B`

Completes obj ref.

- **Signature:** `std::int32_t CBNT_WINAPI InternalCompleteObjRef(void* param1, const void* param2, const void* gUID, std::int32_t* param4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `param2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying param2 input data. |
| 2 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 3 | `param4` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing param4 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::int32_t param4Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalCompleteObjRef(nullptr, nullptr, nullptr, &param4Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCreateCAggId`

**Kind:** `Function` | **Ordinal:** `494` | **CC:** `stdcall` | **x86 stack:** `8B`

Creates c agg id; delegates to `ntdll!RtlAllocateHeap`, `combase!EffectiveUnmarshalingPolicyForUnknownSource`, `combase!0CAggId`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Direct Callees:** `ntdll!RtlAllocateHeap`, `combase!EffectiveUnmarshalingPolicyForUnknownSource`, `combase!0CAggId`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `ole32!Create@CDefObject`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCreateCAggId(void* clsid, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `E_FAIL`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalCreateCAggId(nullptr, &arg2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalCreateIdentityHandler`

**Kind:** `Function` | **Ordinal:** `495` | **CC:** `stdcall` | **x86 stack:** `12B`

Creates identity handler; delegates to `combase!GetCurrentApartmentId`, `combase!CreateIdentityHandler`.

- **Direct Callees:** `combase!GetCurrentApartmentId`, `combase!CreateIdentityHandler`
- **Callers (1 across corpus):** `ole32!CreateRemoteHandler`
- **Signature:** `std::int32_t CBNT_WINAPI InternalCreateIdentityHandler(void* pUnkOuter, void* riid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pUnkOuter` | `void*` | `out` | `8/4B` | Pointer (`void*`) to caller-supplied storage receiving unk outer on output. |
| 1 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |
| 2 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalCreateIdentityHandler(nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalDoATClassCreate`

**Kind:** `Function` | **Ordinal:** `496` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Internal Do ATClass Create`; delegates to `combase!GetApartmentActivators@CDllHost`, `combase!GetClassObject@CDllHost`; invoked by `ole32!ApartmentDllGetClassObject`.

- **Direct Callees:** `combase!GetApartmentActivators@CDllHost`, `combase!GetClassObject@CDllHost`
- **Callers (1 across corpus):** `ole32!ApartmentDllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI InternalDoATClassCreate(std::uintptr_t smuggledHandleOrPointer, void* clsid, void* iid, void** ppv)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `smuggledHandleOrPointer` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying smuggled handle or pointer. |
| 1 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 2 | `iid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iid storage. |
| 3 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppvOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalDoATClassCreate(0ULL, nullptr, nullptr, &ppvOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalFillLocalOXIDInfo`

**Kind:** `Function` | **Ordinal:** `497` | **CC:** `stdcall` | **x86 stack:** `8B`

Fills local oxid info.

- **Signature:** `std::int32_t CBNT_WINAPI InternalFillLocalOXIDInfo(const void* param1, void* param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying param1 input data. |
| 1 | `param2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param2 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalFillLocalOXIDInfo(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalFreeObjRef`

**Kind:** `Function` | **Ordinal:** `498` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases obj ref.

- **Signature:** `void CBNT_WINAPI InternalFreeObjRef(void* param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeInternalFreeObjRef(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!InternalGetWindowPropInterface`

**Kind:** `Function` | **Ordinal:** `499` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves window prop interface.

- **Signature:** `std::int32_t CBNT_WINAPI InternalGetWindowPropInterface(void* hWND, std::size_t param2, std::int32_t param3, void* param4, void* param5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWND` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wnd storage. |
| 1 | `param2` | `std::size_t` | `in` | `8/4B` | Value parameter (`std::size_t`) specifying param2. |
| 2 | `param3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param3. |
| 3 | `param4` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param4 storage. |
| 4 | `param5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param5 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalGetWindowPropInterface(nullptr, 0ULL, 0, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalGetWindowPropInterface2`

**Kind:** `Function` | **Ordinal:** `500` | **CC:** `stdcall` | **x86 stack:** `24B`

Retrieves window prop interface2; delegates to `ucrtbase!memset`, `combase!GetWindowPropInterface@CRpcResolver`, `combase!ClearOxidInfo`, `combase!CompleteObjRef`.

- **Direct Callees:** `ucrtbase!memset`, `combase!GetWindowPropInterface@CRpcResolver`, `combase!ClearOxidInfo`, `combase!CompleteObjRef`, `combase!EffectiveUnmarshalingPolicyForUnknownSource`, `combase!UnmarshalObjRef`, `combase!FreeObjRef`
- **Callers (2 across corpus):** `ole32!UnmarshalFromEndpointProperty`, `twinui.pcshell!GetDropEndPointByTraversingParentChain@DragDropS`
- **Signature:** `std::int32_t CBNT_WINAPI InternalGetWindowPropInterface2(void* hWnd, std::uintptr_t dwCookie, std::int32_t arg3, const void* iid, void** ppv, std::int32_t* isLocalOxid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWnd` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wnd storage. |
| 1 | `dwCookie` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying cookie. |
| 2 | `arg3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying arg3. |
| 3 | `iid` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying iid input data. |
| 4 | `ppv` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppv. |
| 5 | `isLocalOxid` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving is local oxid on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `OLE_E_ADVF`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
void* ppvOut = nullptr;
std::int32_t isLocalOxidVal{};
const auto res = CbNt::Layers::ComBase::InvokeInternalGetWindowPropInterface2(nullptr, 0ULL, 0, nullptr, &ppvOut, &isLocalOxidVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotEnumRunning`

**Kind:** `Function` | **Ordinal:** `501` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Enum Running`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotEnumRunning(void** mkInterfaceList)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mkInterfaceList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned mk interface list. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* mkInterfaceListOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotEnumRunning(&mkInterfaceListOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotEnumRunning2`

**Kind:** `Function` | **Ordinal:** `502` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Enum Running2`; delegates to `combase!IrotEnumRunning@CRpcResolver`; invoked by `ole32!_EnumRunning@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotEnumRunning@CRpcResolver`
- **Callers (1 across corpus):** `ole32!_EnumRunning@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotEnumRunning2(void** mkInterfaceList, std::int32_t param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mkInterfaceList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned mk interface list. |
| 1 | `param2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* mkInterfaceListOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotEnumRunning2(&mkInterfaceListOut, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotGetObject`

**Kind:** `Function` | **Ordinal:** `503` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Get Object`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotGetObject(std::uint32_t param1, void* mnkEqBuf, void* sCMREGKEY, void** param4, std::int32_t* param5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param1. |
| 1 | `mnkEqBuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing mnk eq buf storage. |
| 2 | `sCMREGKEY` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing s cmregkey storage. |
| 3 | `param4` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned param4. |
| 4 | `param5` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing param5 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* param4Out = nullptr;
std::int32_t param5Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotGetObject(0U, nullptr, nullptr, &param4Out, &param5Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotGetObject2`

**Kind:** `Function` | **Ordinal:** `504` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Get Object2`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotGetObject2(std::uint32_t param1, void* mnkEqBuf, void* sCMREGKEY, void** param4, std::int32_t* param5, std::int32_t param6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param1. |
| 1 | `mnkEqBuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing mnk eq buf storage. |
| 2 | `sCMREGKEY` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing s cmregkey storage. |
| 3 | `param4` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned param4. |
| 4 | `param5` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing param5 storage. |
| 5 | `param6` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param6. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* param4Out = nullptr;
std::int32_t param5Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotGetObject2(0U, nullptr, nullptr, &param4Out, &param5Val, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotGetObject3`

**Kind:** `Function` | **Ordinal:** `505` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Get Object3`; delegates to `combase!IrotGetObject@CRpcResolver`; invoked by `ole32!IGetObject@CRunningObjectTable`, `ole32!_GetObject@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotGetObject@CRpcResolver`
- **Callers (2 across corpus):** `ole32!IGetObject@CRunningObjectTable`, `ole32!_GetObject@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotGetObject3(void* dwProcessID, void* pmkeqbuf, void* psrkRegister, void** pifdObject, std::int32_t* pfRegisteredByAppContainer, std::uint32_t* pRegisteringPid, std::int32_t bTrustedOnly)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwProcessID` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing process id storage. |
| 1 | `pmkeqbuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing pmkeqbuf storage. |
| 2 | `psrkRegister` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing psrk register storage. |
| 3 | `pifdObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned pifd object. |
| 4 | `pfRegisteredByAppContainer` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing pf registered by app container storage. |
| 5 | `pRegisteringPid` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing registering pid storage. |
| 6 | `bTrustedOnly` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying trusted only. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* pifdObjectOut = nullptr;
std::int32_t pfRegisteredByAppContainerVal{};
std::uint32_t pRegisteringPidVal{};
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotGetObject3(nullptr, nullptr, nullptr, &pifdObjectOut, &pfRegisteredByAppContainerVal, &pRegisteringPidVal, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotGetTimeOfLastChange`

**Kind:** `Function` | **Ordinal:** `506` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Get Time Of Last Change`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotGetTimeOfLastChange(void* mnkEqBuf, void* fILETIME)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mnkEqBuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing mnk eq buf storage. |
| 1 | `fILETIME` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iletime storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotGetTimeOfLastChange(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotGetTimeOfLastChange2`

**Kind:** `Function` | **Ordinal:** `507` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Get Time Of Last Change2`; delegates to `combase!IrotGetTimeOfLastChange@CRpcResolver`; invoked by `ole32!_GetTimeOfLastChange@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotGetTimeOfLastChange@CRpcResolver`
- **Callers (1 across corpus):** `ole32!_GetTimeOfLastChange@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotGetTimeOfLastChange2(void* pmkeqbuf, void* pfiletime, std::uint32_t bTrustedOnly)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkeqbuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing pmkeqbuf storage. |
| 1 | `pfiletime` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pfiletime storage. |
| 2 | `bTrustedOnly` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying trusted only. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotGetTimeOfLastChange2(nullptr, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotIsRunning`

**Kind:** `Function` | **Ordinal:** `508` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Is Running`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotIsRunning(void* mnkEqBuf)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mnkEqBuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing mnk eq buf storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotIsRunning(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotIsRunning2`

**Kind:** `Function` | **Ordinal:** `509` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Is Running2`; delegates to `combase!IrotIsRunning@CRpcResolver`; invoked by `ole32!_IsRunning@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotIsRunning@CRpcResolver`
- **Callers (1 across corpus):** `ole32!_IsRunning@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotIsRunning2(const void* mnkEqBuf, std::int32_t param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `mnkEqBuf` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying mnk eq buf input data. |
| 1 | `param2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotIsRunning2(nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotNoteChangeTime`

**Kind:** `Function` | **Ordinal:** `510` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Note Change Time`; delegates to `combase!IrotNoteChangeTime@CRpcResolver`; invoked by `ole32!NoteChangeTime@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotNoteChangeTime@CRpcResolver`
- **Callers (1 across corpus):** `ole32!NoteChangeTime@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotNoteChangeTime(const void* sCMREGKEY, const void* fILETIME)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sCMREGKEY` | `const void*` | `in, opt` | `8/4B` | Read-only pointer (`const void*`) supplying s cmregkey input data. |
| 1 | `fILETIME` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying iletime input data. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotNoteChangeTime(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotRegister`

**Kind:** `Function` | **Ordinal:** `511` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Register`; delegates to `combase!IrotRegister@CRpcResolver`; invoked by `ole32!Register@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotRegister@CRpcResolver`
- **Callers (1 across corpus):** `ole32!Register@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotRegister(void* pmkeqbuf, void* pifdObject, void* pifdObjectName, void* pfiletime, std::uint32_t dwProcessID, std::uint32_t dwFlags, void* psrkRegister)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pmkeqbuf` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing pmkeqbuf storage. |
| 1 | `pifdObject` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pifd object storage. |
| 2 | `pifdObjectName` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pifd object name storage. |
| 3 | `pfiletime` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pfiletime storage. |
| 4 | `dwProcessID` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying process id. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `psrkRegister` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing psrk register storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotRegister(nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIrotRevoke`

**Kind:** `Function` | **Ordinal:** `512` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Internal Irot Revoke`; delegates to `combase!IrotRevoke@CRpcResolver`; invoked by `ole32!RevokeHelper@CRunningObjectTable`.

- **Direct Callees:** `combase!IrotRevoke@CRpcResolver`
- **Callers (1 across corpus):** `ole32!RevokeHelper@CRunningObjectTable`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIrotRevoke(void* psrkRegister, void** ppifdObject, void** ppifdName, std::int32_t* pfRegisteredByAppContainer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `psrkRegister` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing psrk register storage. |
| 1 | `ppifdObject` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppifd object. |
| 2 | `ppifdName` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned ppifd name. |
| 3 | `pfRegisteredByAppContainer` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing pf registered by app container storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppifdObjectOut = nullptr;
void* ppifdNameOut = nullptr;
std::int32_t pfRegisteredByAppContainerVal{};
const auto res = CbNt::Layers::ComBase::InvokeInternalIrotRevoke(nullptr, &ppifdObjectOut, &ppifdNameOut, &pfRegisteredByAppContainerVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIsApartmentInitialized`

**Kind:** `Function` | **Ordinal:** `513` | **CC:** `stdcall` | **x86 stack:** `0B`

Tests whether apartment initialized; delegates to `combase!IsApartmentInitialized`.

- **Direct Callees:** `combase!IsApartmentInitialized`
- **Callers (6 across corpus):** `ole32!GetRunningObjectTable@CBindCtx`, `ole32!GetRunningObjectTable`, `ole32!OleRegisterDropTargetInternal`, `ole32!OleRevokeDropTargetInternal`, `ole32!RegisterActiveObjectExt`, `ole32!RevokeActiveObjectExt`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIsApartmentInitialized()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIsApartmentInitialized();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalIsProcessInitialized`

**Kind:** `Function` | **Ordinal:** `514` | **CC:** `stdcall` | **x86 stack:** `0B`

Tests whether process initialized.

- **Callers (4 across corpus):** `ole32!GetRunningObjectTable@CBindCtx`, `ole32!GetRunningObjectTable`, `ole32!RegisterActiveObjectExt`, `ole32!RevokeActiveObjectExt`
- **Signature:** `std::int32_t CBNT_WINAPI InternalIsProcessInitialized()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalIsProcessInitialized();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalMarshalObjRef`

**Kind:** `Function` | **Ordinal:** `515` | **CC:** `stdcall` | **x86 stack:** `24B`

Marshals obj ref.

- **Signature:** `std::int32_t CBNT_WINAPI InternalMarshalObjRef(void* param1, const void* gUID, void* param3, std::uint32_t param4, std::uint32_t param5, void* param6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 2 | `param3` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param3 storage. |
| 3 | `param4` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param4. |
| 4 | `param5` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param5. |
| 5 | `param6` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param6 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalMarshalObjRef(nullptr, nullptr, nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalNotifyDDStartOrStop`

**Kind:** `Function` | **Ordinal:** `516` | **CC:** `stdcall` | **x86 stack:** `4B`

Delivers notification for dd start or stop; delegates to `combase!NotifyDDStartOrStop@CRpcResolver`.

- **Direct Callees:** `combase!NotifyDDStartOrStop@CRpcResolver`
- **Callers (1 across corpus):** `ole32!DoDragDrop`
- **Signature:** `std::int32_t CBNT_WINAPI InternalNotifyDDStartOrStop(std::int32_t param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalNotifyDDStartOrStop(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalOle1ClassFromCLSID2`

**Kind:** `Function` | **Ordinal:** `517` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Internal Ole1 Class From CLSID2`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalOle1ClassFromCLSID2(void* clsid, wchar_t* szOut, std::int32_t cb)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing clsid storage. |
| 1 | `szOut` | `wchar_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for out. |
| 2 | `cb` | `std::int32_t` | `in` | `4/4B` | Count or size value (`std::int32_t`) specifying the extent of cb. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t szOutBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeInternalOle1ClassFromCLSID2(nullptr, szOutBuf, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalOleModalLoopBlockFn`

**Kind:** `Function` | **Ordinal:** `518` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Internal Ole Modal Loop Block Fn`; delegates to `combase!BlockFn@CCliModalLoop`; invoked by `ole32!SendReceive2@CDdeServerCallMgr`, `ole32!SendReceive2@DDE_CHANNEL`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!BlockFn@CCliModalLoop`
- **Callers (2 across corpus):** `ole32!SendReceive2@CDdeServerCallMgr`, `ole32!SendReceive2@DDE_CHANNEL`
- **Signature:** `std::int32_t CBNT_WINAPI InternalOleModalLoopBlockFn()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalOleModalLoopBlockFn();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalRegOpenClassKey`

**Kind:** `Function` | **Ordinal:** `519` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Internal Reg Open Class Key`; delegates to `combase!wStringFromUUID`, `combase!OpenClassesRootKeyExW`, `combase!Return_Win32@in1diag3@details@wil`; invoked by `ole32!EnumCategoriesOfClass@CComCat`, `ole32!IsRegistryClassOfCategories@CComCat`, `ole32!OleGetAutoConvertInternal`.

- **Direct Callees:** `combase!wStringFromUUID`, `combase!OpenClassesRootKeyExW`, `combase!Return_Win32@in1diag3@details@wil`
- **Callers (8 across corpus):** `ole32!EnumCategoriesOfClass@CComCat`, `ole32!IsRegistryClassOfCategories@CComCat`, `ole32!OleGetAutoConvertInternal`, `ole32!OleRegGetMiscStatusInternal`, `ole32!wNeedToPackage`, `ole32!wQueryUseCustomLink`
- **Signature:** `std::int32_t CBNT_WINAPI InternalRegOpenClassKey(void* rguid, std::uint32_t samDesired, void** phkResult)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguid` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing rguid storage. |
| 1 | `samDesired` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying sam desired. |
| 2 | `phkResult` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned phk result. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `REGDB_E_CLASSNOTREG`, `S_OK`, `E_UNEXPECTED`, `E_INVALIDARG`, `ERROR_ACCESS_DENIED`, `REGDB_E_READREGDB`
```cpp
void* phkResultOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalRegOpenClassKey(nullptr, 0U, &phkResultOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalRegisterWindowPropInterface`

**Kind:** `Function` | **Ordinal:** `520` | **CC:** `stdcall` | **x86 stack:** `20B`

Registers window prop interface.

- **Signature:** `std::int32_t CBNT_WINAPI InternalRegisterWindowPropInterface(void* hWND, const void* param2, const void* param3, std::int32_t param4, std::uint64_t* param5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWND` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wnd storage. |
| 1 | `param2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying param2 input data. |
| 2 | `param3` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying param3 input data. |
| 3 | `param4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param4. |
| 4 | `param5` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param5 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t param5Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalRegisterWindowPropInterface(nullptr, nullptr, nullptr, 0, &param5Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalRegisterWindowPropInterface2`

**Kind:** `Function` | **Ordinal:** `521` | **CC:** `stdcall` | **x86 stack:** `20B`

Registers window prop interface2; delegates to `ucrtbase!memset`, `combase!MarshalObjRef`, `combase!FillOXID_INFO@OXIDEntry`, `combase!GetStringBindings`.

- **Direct Callees:** `ucrtbase!memset`, `combase!MarshalObjRef`, `combase!FillOXID_INFO@OXIDEntry`, `combase!GetStringBindings`, `combase!Return_Hr@in1diag3@details@wil`, `combase!ClearOxidInfo`, `combase!RegisterWindowPropInterface@CRpcResolver`, `combase!DecRefCnt@OXIDEntry`, `combase!InternalRelease@CObjectContext`
- **Callers (2 across corpus):** `ole32!$AssignEndpointObject@VCInterfaceFromWindowProp`, `ole32!$AssignEndpointObject@VCPrivDragDrop`
- **Signature:** `std::int32_t CBNT_WINAPI InternalRegisterWindowPropInterface2(void* hWND, const void* gUID, void* iUnknown, std::int32_t param4, std::uint64_t* param5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWND` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wnd storage. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |
| 2 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 3 | `param4` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param4. |
| 4 | `param5` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing param5 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t param5Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalRegisterWindowPropInterface2(nullptr, nullptr, nullptr, 0, &param5Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalReleaseMarshalObjRef`

**Kind:** `Function` | **Ordinal:** `522` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases marshal obj ref.

- **Signature:** `std::int32_t CBNT_WINAPI InternalReleaseMarshalObjRef(void* param1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalReleaseMarshalObjRef(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalRevokeWindowPropInterface`

**Kind:** `Function` | **Ordinal:** `523` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `combase.dll` routine implementing `Internal Revoke Window Prop Interface`; delegates to `ucrtbase!memset`, `combase!GetWindowPropInterface@CRpcResolver`, `combase!CompleteObjRef`, `combase!EffectiveUnmarshalingPolicyForUnknownSource`; invoked by `ole32!UnAssignEndpointProperty`.

- **Direct Callees:** `ucrtbase!memset`, `combase!GetWindowPropInterface@CRpcResolver`, `combase!CompleteObjRef`, `combase!EffectiveUnmarshalingPolicyForUnknownSource`, `combase!ReleaseMarshalObjRef`, `combase!FreeObjRef`, `combase!ClearOxidInfo`
- **Callers (1 across corpus):** `ole32!UnAssignEndpointProperty`
- **Signature:** `std::int32_t CBNT_WINAPI InternalRevokeWindowPropInterface(void* hWnd, std::uintptr_t dwCookie, void* iid, std::uint32_t* arg4, std::uint32_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hWnd` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing wnd storage. |
| 1 | `dwCookie` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying cookie. |
| 2 | `iid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing iid storage. |
| 3 | `arg4` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg4 storage. |
| 4 | `arg5` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing arg5 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t arg4Val{};
std::uint32_t arg5Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalRevokeWindowPropInterface(nullptr, 0ULL, nullptr, &arg4Val, &arg5Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalSTAInvoke`

**Kind:** `Function` | **Ordinal:** `524` | **CC:** `stdcall` | **x86 stack:** `28B`

Internal/undocumented `combase.dll` routine implementing `Internal STAInvoke`; delegates to `combase!DDEInvokeInApartment`; invoked by `ole32!DocHandleIncomingCall`, `ole32!OleCallBack@CDdeObject`, `ole32!OnData@CDdeObject`.

- **Direct Callees:** `combase!DDEInvokeInApartment`
- **Callers (4 across corpus):** `ole32!DocHandleIncomingCall`, `ole32!OleCallBack@CDdeObject`, `ole32!OnData@CDdeObject`, `ole32!SrvrHandleIncomingCall`
- **Signature:** `std::int32_t CBNT_WINAPI InternalSTAInvoke(void* pMsg, std::uint32_t callCatIn, void* pStub, void* pChnl, void* pv, void* pIPIDEntry, std::uint32_t* pdwFault)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing msg storage. |
| 1 | `callCatIn` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying call cat in. |
| 2 | `pStub` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub storage. |
| 3 | `pChnl` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing chnl storage. |
| 4 | `pv` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing pv storage. |
| 5 | `pIPIDEntry` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing ipid entry storage. |
| 6 | `pdwFault` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing fault storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t pdwFaultVal{};
const auto res = CbNt::Layers::ComBase::InvokeInternalSTAInvoke(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, &pdwFaultVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalServerExceptionFilter`

**Kind:** `Function` | **Ordinal:** `525` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Server Exception Filter`; delegates to `combase!ServerExceptionFilter`; invoked by `coml2!InPageExceptionFilter`.

- **Direct Callees:** `combase!ServerExceptionFilter`
- **Callers (1 across corpus):** `coml2!InPageExceptionFilter`
- **Signature:** `std::int32_t CBNT_WINAPI InternalServerExceptionFilter(void* lpep)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `lpep` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing lpep storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalServerExceptionFilter(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalSetAptCallCtrlOnTlsIfRequired`

**Kind:** `Function` | **Ordinal:** `526` | **CC:** `stdcall` | **x86 stack:** `0B`

Updates or configures apt call ctrl on tls if required; delegates to `ntdll!RtlAllocateHeap`, `combase!0CAptCallCtrl`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `combase!0CAptCallCtrl`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `ole32!SendMsgAndWaitForReply@CDdeObject`
- **Signature:** `std::int32_t CBNT_WINAPI InternalSetAptCallCtrlOnTlsIfRequired()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeInternalSetAptCallCtrlOnTlsIfRequired();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalSetOleThunkWowPtr`

**Kind:** `Function` | **Ordinal:** `527` | **CC:** `stdcall` | **x86 stack:** `4B`

Updates or configures ole thunk wow ptr.

- **Signature:** `void CBNT_WINAPI InternalSetOleThunkWowPtr(void* oleThunkWOW)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `oleThunkWOW` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ole thunk wow storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeInternalSetOleThunkWowPtr(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!InternalStubInvoke`

**Kind:** `Function` | **Ordinal:** `528` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `combase.dll` routine implementing `Internal Stub Invoke`.

- **Signature:** `std::int32_t CBNT_WINAPI InternalStubInvoke(void* param1, void* cStdIdentity, void* iRpcStubBuffer, void* iRpcChannelBuffer, void* param5, std::uint32_t* param6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `cStdIdentity` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing c std identity storage. |
| 2 | `iRpcStubBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rpc stub buffer storage. |
| 3 | `iRpcChannelBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rpc channel buffer storage. |
| 4 | `param5` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param5 storage. |
| 5 | `param6` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing param6 storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t param6Val{};
const auto res = CbNt::Layers::ComBase::InvokeInternalStubInvoke(nullptr, nullptr, nullptr, nullptr, nullptr, &param6Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalTlsAllocData`

**Kind:** `Function` | **Ordinal:** `529` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Internal Tls Alloc Data`; delegates to `kernel32!GetCurrentThreadId`, `combase!TLSPreallocateData`; invoked by `coml2!1CExposedStream`, `coml2!2CMallocBased`, `coml2!3CMallocBased`.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `kernel32!GetCurrentThreadId`, `combase!TLSPreallocateData`
- **Callers (54 across corpus):** `coml2!1CExposedStream`, `coml2!2CMallocBased`, `coml2!3CMallocBased`, `coml2!_GCDirectStream`, `coml2!_GCExposedStream`, `coml2!DfCreateSharedAllocator`
- **Signature:** `std::int32_t CBNT_WINAPI InternalTlsAllocData(void** arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg1. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`
```cpp
void* arg1Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalTlsAllocData(&arg1Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!InternalUnmarshalObjRef`

**Kind:** `Function` | **Ordinal:** `530` | **CC:** `stdcall` | **x86 stack:** `12B`

Unmarshals obj ref.

- **Signature:** `std::int32_t CBNT_WINAPI InternalUnmarshalObjRef(void* param1, void** param2, std::int32_t param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing param1 storage. |
| 1 | `param2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned param2. |
| 2 | `param3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* param2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeInternalUnmarshalObjRef(nullptr, &param2Out, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!IsErrorPropagationEnabled`

**Kind:** `Function` | **Ordinal:** `531` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-iserrorpropagationenabled)

Note This function is deprecated. Going forward, all Windows 8.1 and Windows 10 apps can operate automatically as if error propagation is enabled, and do not need to check dynamically whether error propagation is enabled.

- **Direct Callees:** `kernelbase!QuirkIsEnabled`
- **Callers (899 across corpus):** `aarsvc!$InvokeDelegates@V<lambda_55754a0b34f894202429a7`, `aboutsettingshandlers!sub_18000EF0C`, `accountsrt!sub_18001051C`, `accountsrt!sub_1800240F0`, `activationmanager!$InvokeDelegates@V<lambda_470dfedb29dd42e256622e`, `aepic!FireProgressErrorPropagationPolicyFilter@?$Error`
- **Signature:** `std::int32_t CBNT_WINAPI IsErrorPropagationEnabled()`

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeIsErrorPropagationEnabled();
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!NdrCStdStubBuffer2_Release`

**Kind:** `Function` | **Ordinal:** `532` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrcstdstubbuffer2_release)

[IUnknown_Release_Proxy is not supported and may be altered or unavailable in the future.] The NdrCStdStubBuffer2_Release function implements the IRpcStubBuffer::Release method.

- **Signature:** `std::uint32_t CBNT_WINAPI NdrCStdStubBuffer2_Release(void* arg1, void* pPSF)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pPSF` | `void*` | `in` | `8/4B` | Pointer to the IPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeNdrCStdStubBuffer2_Release(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!NdrCStdStubBuffer_Release`

**Kind:** `Function` | **Ordinal:** `533` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/rpcproxy/nf-rpcproxy-ndrcstdstubbuffer_release)

[IUnknown_Release_Proxy is not supported and may be altered or unavailable in the future.] The NdrCStdStubBuffer_Release function implements the IRpcStubBuffer::Release method.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `combase!RealCStdStubBuffer_Release`, `rpcrt4!I_RpcRequestMutex`, `rpcrt4!I_RpcClearMutex`, `combase!CoTaskMemFree`, `combase!CStdPSFactoryBuffer_Release`, `rpcrt4!NdrRpcSsDefaultFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (6 across corpus):** `bitsproxy!CStdStubBuffer2_Release`, `bitsproxy!CStdStubBuffer_Release`, `oleaut32!CStdStubBuffer2_Release`, `oleaut32!CStdStubBuffer_Release`, `synchostps!sub_1800020D0`, `syncinfrastructureps!sub_180001AD0`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrCStdStubBuffer_Release(void* arg1, void* pPSF)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void*` | `in` | `8/4B` | Pointer to the IRpcStubBuffer object. |
| 1 | `pPSF` | `void*` | `in` | `8/4B` | Pointer to the IPSFactoryBuffer object. The pointer is contained in the global variable, gPFactory, defined in RpcProxy.h. |

- **Returns:** Returns an integer from 1 to n , indicating the value of the new reference count.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeNdrCStdStubBuffer_Release(nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!NdrExtStubInitialize`

**Kind:** `Function` | **Ordinal:** `534` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Ndr Ext Stub Initialize`; delegates to `rpcrt4!NdrServerInitialize`, `rpcrt4!RpcRaiseException`; invoked by `combase!Ndr64DcomAsyncStubCall`, `combase!NdrDcomAsyncStubCall`, `ole32!Unmarshal@Interceptor`.

- **Direct Callees:** `rpcrt4!NdrServerInitialize`, `rpcrt4!RpcRaiseException`
- **Callers (3 across corpus):** `combase!Ndr64DcomAsyncStubCall`, `combase!NdrDcomAsyncStubCall`, `ole32!Unmarshal@Interceptor`
- **Signature:** `std::uintptr_t CBNT_WINAPI NdrExtStubInitialize(void* pRpcMsg, void* pStubMsg, const void* pStubDescriptor, void* pChannel)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRpcMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing rpc msg storage. |
| 1 | `pStubMsg` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing stub msg storage. |
| 2 | `pStubDescriptor` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying stub descriptor input data. |
| 3 | `pChannel` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing channel storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeNdrExtStubInitialize(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!NdrOleDllGetClassObject`

**Kind:** `Function` | **Ordinal:** `535` | **CC:** `stdcall` | **x86 stack:** `24B`

Internal/undocumented `combase.dll` routine implementing `Ndr Ole Dll Get Class Object`; delegates to `combase!NdrpInitializeProxyDll`, `ucrtbase!memcmp`; invoked by `ole32!ComPs_NdrDllGetClassObject`.

- **Direct Callees:** `combase!NdrpInitializeProxyDll`, `ucrtbase!memcmp`
- **Callers (1 across corpus):** `ole32!ComPs_NdrDllGetClassObject`
- **Signature:** `std::int32_t CBNT_WINAPI NdrOleDllGetClassObject(const void* buf2, const void* arg2, void** arg3, void** pProxyFileList, std::uint64_t* arg5, void* pPSFactoryBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `buf2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buf2 input data. |
| 1 | `arg2` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying arg2 input data. |
| 2 | `arg3` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg3. |
| 3 | `pProxyFileList` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned proxy file list. |
| 4 | `arg5` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg5 storage. |
| 5 | `pPSFactoryBuffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing ps factory buffer storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `CLASS_E_CLASSNOTAVAILABLE`, `E_NOINTERFACE`
```cpp
void* arg3Out = nullptr;
void* pProxyFileListOut = nullptr;
std::uint64_t arg5Val{};
const auto res = CbNt::Layers::ComBase::InvokeNdrOleDllGetClassObject(nullptr, nullptr, &arg3Out, &pProxyFileListOut, &arg5Val, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!NdrOleInitializeExtension`

**Kind:** `Function` | **Ordinal:** `536` | **CC:** `stdcall` | **x86 stack:** `8B`

Internal/undocumented `combase.dll` routine implementing `Ndr Ole Initialize Extension`; delegates to `combase!NdrLoadOleRoutines`, `combase!NdrOleInitializeImports`.

- **Direct Callees:** `combase!NdrLoadOleRoutines`, `combase!NdrOleInitializeImports`
- **Signature:** `std::uint32_t CBNT_WINAPI NdrOleInitializeExtension(void** arg1, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg1. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* arg1Out = nullptr;
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeNdrOleInitializeExtension(&arg1Out, &arg2Out);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!NdrProxyForwardingFunction10`

**Kind:** `Function` | **Ordinal:** `39` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function10`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction10_0`, `comsvcs!NdrProxyForwardingFunction10_0`, `edgecontent!NdrProxyForwardingFunction10_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (19 across corpus):** `actxprxy!NdrProxyForwardingFunction10_0`, `comsvcs!NdrProxyForwardingFunction10_0`, `edgecontent!NdrProxyForwardingFunction10_0`, `es!NdrProxyForwardingFunction10_0`, `execmodelproxy!NdrProxyForwardingFunction10`, `ieproxy!NdrProxyForwardingFunction10`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction10()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction10(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction11`

**Kind:** `Function` | **Ordinal:** `40` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function11`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction11_0`, `comsvcs!NdrProxyForwardingFunction11_0`, `edgecontent!NdrProxyForwardingFunction11_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (17 across corpus):** `actxprxy!NdrProxyForwardingFunction11_0`, `comsvcs!NdrProxyForwardingFunction11_0`, `edgecontent!NdrProxyForwardingFunction11_0`, `es!NdrProxyForwardingFunction11_0`, `execmodelproxy!NdrProxyForwardingFunction11`, `ieproxy!NdrProxyForwardingFunction11`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction11()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction11(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction12`

**Kind:** `Function` | **Ordinal:** `41` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function12`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction12_0`, `comsvcs!NdrProxyForwardingFunction12_0`, `es!NdrProxyForwardingFunction12_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (13 across corpus):** `actxprxy!NdrProxyForwardingFunction12_0`, `comsvcs!NdrProxyForwardingFunction12_0`, `es!NdrProxyForwardingFunction12_0`, `ieproxy!NdrProxyForwardingFunction12`, `locationframeworkinternalps!NdrProxyForwardingFunction12`, `mmcndmgr!NdrProxyForwardingFunction12_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction12()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction12(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction13`

**Kind:** `Function` | **Ordinal:** `42` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function13`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction13_0`, `ieproxy!NdrProxyForwardingFunction13`, `locationframeworkinternalps!NdrProxyForwardingFunction13`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (11 across corpus):** `actxprxy!NdrProxyForwardingFunction13_0`, `ieproxy!NdrProxyForwardingFunction13`, `locationframeworkinternalps!NdrProxyForwardingFunction13`, `mmcndmgr!NdrProxyForwardingFunction13_0`, `mmgaproxystub!NdrProxyForwardingFunction13`, `msctfp!NdrProxyForwardingFunction13`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction13()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction13(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction14`

**Kind:** `Function` | **Ordinal:** `43` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function14`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction14_0`, `fhengine!NdrProxyForwardingFunction14_0`, `ieproxy!NdrProxyForwardingFunction14`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (10 across corpus):** `actxprxy!NdrProxyForwardingFunction14_0`, `fhengine!NdrProxyForwardingFunction14_0`, `ieproxy!NdrProxyForwardingFunction14`, `locationframeworkinternalps!NdrProxyForwardingFunction14`, `msctfp!NdrProxyForwardingFunction14`, `mssprxy!NdrProxyForwardingFunction14_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction14()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction14(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction15`

**Kind:** `Function` | **Ordinal:** `44` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function15`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction15_0`, `execmodelproxy!NdrProxyForwardingFunction15`, `gpedit!NdrProxyForwardingFunction15`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (9 across corpus):** `actxprxy!NdrProxyForwardingFunction15_0`, `execmodelproxy!NdrProxyForwardingFunction15`, `gpedit!NdrProxyForwardingFunction15`, `locationframeworkinternalps!NdrProxyForwardingFunction15`, `msctfp!NdrProxyForwardingFunction15`, `mssprxy!NdrProxyForwardingFunction15_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction15()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction15(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction16`

**Kind:** `Function` | **Ordinal:** `45` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function16`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction16_0`, `locationframeworkinternalps!NdrProxyForwardingFunction16`, `msctfp!NdrProxyForwardingFunction16`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (7 across corpus):** `actxprxy!NdrProxyForwardingFunction16_0`, `locationframeworkinternalps!NdrProxyForwardingFunction16`, `msctfp!NdrProxyForwardingFunction16`, `mssprxy!NdrProxyForwardingFunction16_0`, `msvidctl!NdrProxyForwardingFunction16_0`, `onecoreuapcommonproxystub!NdrProxyForwardingFunction16_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction16()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction16(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction17`

**Kind:** `Function` | **Ordinal:** `46` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function17`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction17_0`, `locationframeworkinternalps!NdrProxyForwardingFunction17`, `msctfp!NdrProxyForwardingFunction17`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (7 across corpus):** `actxprxy!NdrProxyForwardingFunction17_0`, `locationframeworkinternalps!NdrProxyForwardingFunction17`, `msctfp!NdrProxyForwardingFunction17`, `mssprxy!NdrProxyForwardingFunction17_0`, `msvidctl!NdrProxyForwardingFunction17_0`, `onecoreuapcommonproxystub!NdrProxyForwardingFunction17_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction17()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction17(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction18`

**Kind:** `Function` | **Ordinal:** `47` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function18`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction18_0`, `locationframeworkinternalps!NdrProxyForwardingFunction18`, `msctfp!NdrProxyForwardingFunction18`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (7 across corpus):** `actxprxy!NdrProxyForwardingFunction18_0`, `locationframeworkinternalps!NdrProxyForwardingFunction18`, `msctfp!NdrProxyForwardingFunction18`, `mssprxy!NdrProxyForwardingFunction18_0`, `msvidctl!NdrProxyForwardingFunction18_0`, `onecoreuapcommonproxystub!NdrProxyForwardingFunction18_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction18()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction18(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction19`

**Kind:** `Function` | **Ordinal:** `48` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function19`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction19_0`, `locationframeworkinternalps!NdrProxyForwardingFunction19`, `msctfp!NdrProxyForwardingFunction19`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (7 across corpus):** `actxprxy!NdrProxyForwardingFunction19_0`, `locationframeworkinternalps!NdrProxyForwardingFunction19`, `msctfp!NdrProxyForwardingFunction19`, `mssprxy!NdrProxyForwardingFunction19_0`, `msvidctl!NdrProxyForwardingFunction19_0`, `onecoreuapcommonproxystub!NdrProxyForwardingFunction19_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction19()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction19(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction20`

**Kind:** `Function` | **Ordinal:** `49` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function20`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction20_0`, `cscobj!NdrProxyForwardingFunction20_0`, `gpedit!NdrProxyForwardingFunction20`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (9 across corpus):** `actxprxy!NdrProxyForwardingFunction20_0`, `cscobj!NdrProxyForwardingFunction20_0`, `gpedit!NdrProxyForwardingFunction20`, `locationframeworkinternalps!NdrProxyForwardingFunction20`, `msctfp!NdrProxyForwardingFunction20`, `mssprxy!NdrProxyForwardingFunction20_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction20()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction20(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction21`

**Kind:** `Function` | **Ordinal:** `50` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function21`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction21_0`, `locationframeworkinternalps!NdrProxyForwardingFunction21`, `msctfp!NdrProxyForwardingFunction21`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (7 across corpus):** `actxprxy!NdrProxyForwardingFunction21_0`, `locationframeworkinternalps!NdrProxyForwardingFunction21`, `msctfp!NdrProxyForwardingFunction21`, `mssprxy!NdrProxyForwardingFunction21_0`, `msvidctl!NdrProxyForwardingFunction21_0`, `onecoreuapcommonproxystub!NdrProxyForwardingFunction21_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction21()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction21(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction22`

**Kind:** `Function` | **Ordinal:** `51` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function22`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction22_0`, `locationframeworkinternalps!NdrProxyForwardingFunction22`, `msctfp!NdrProxyForwardingFunction22`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (6 across corpus):** `actxprxy!NdrProxyForwardingFunction22_0`, `locationframeworkinternalps!NdrProxyForwardingFunction22`, `msctfp!NdrProxyForwardingFunction22`, `mssprxy!NdrProxyForwardingFunction22_0`, `msvidctl!NdrProxyForwardingFunction22_0`, `semgrps!NdrProxyForwardingFunction22`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction22()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction22(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction23`

**Kind:** `Function` | **Ordinal:** `52` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function23`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction23_0`, `locationframeworkinternalps!NdrProxyForwardingFunction23`, `msctfp!NdrProxyForwardingFunction23`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (6 across corpus):** `actxprxy!NdrProxyForwardingFunction23_0`, `locationframeworkinternalps!NdrProxyForwardingFunction23`, `msctfp!NdrProxyForwardingFunction23`, `mssprxy!NdrProxyForwardingFunction23_0`, `msvidctl!NdrProxyForwardingFunction23_0`, `semgrps!NdrProxyForwardingFunction23`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction23()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction23(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction24`

**Kind:** `Function` | **Ordinal:** `53` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function24`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction24_0`, `locationframeworkinternalps!NdrProxyForwardingFunction24`, `mfps!NdrProxyForwardingFunction24`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (6 across corpus):** `actxprxy!NdrProxyForwardingFunction24_0`, `locationframeworkinternalps!NdrProxyForwardingFunction24`, `mfps!NdrProxyForwardingFunction24`, `msctfp!NdrProxyForwardingFunction24`, `msvidctl!NdrProxyForwardingFunction24_0`, `semgrps!NdrProxyForwardingFunction24`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction24()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction24(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction25`

**Kind:** `Function` | **Ordinal:** `54` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function25`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction25_0`, `mfps!NdrProxyForwardingFunction25`, `mfsvr!NdrProxyForwardingFunction25_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (5 across corpus):** `actxprxy!NdrProxyForwardingFunction25_0`, `mfps!NdrProxyForwardingFunction25`, `mfsvr!NdrProxyForwardingFunction25_0`, `msvidctl!NdrProxyForwardingFunction25_0`, `semgrps!NdrProxyForwardingFunction25`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction25()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction25(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction26`

**Kind:** `Function` | **Ordinal:** `55` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function26`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction26_0`, `mfsvr!NdrProxyForwardingFunction26_0`, `msvidctl!NdrProxyForwardingFunction26_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (4 across corpus):** `actxprxy!NdrProxyForwardingFunction26_0`, `mfsvr!NdrProxyForwardingFunction26_0`, `msvidctl!NdrProxyForwardingFunction26_0`, `semgrps!NdrProxyForwardingFunction26`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction26()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction26(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction27`

**Kind:** `Function` | **Ordinal:** `56` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function27`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction27_0`, `msvidctl!NdrProxyForwardingFunction27_0`, `semgrps!NdrProxyForwardingFunction27`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (3 across corpus):** `actxprxy!NdrProxyForwardingFunction27_0`, `msvidctl!NdrProxyForwardingFunction27_0`, `semgrps!NdrProxyForwardingFunction27`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction27()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction27(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction28`

**Kind:** `Function` | **Ordinal:** `57` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function28`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction28_0`, `msvidctl!NdrProxyForwardingFunction28_0`, `semgrps!NdrProxyForwardingFunction28`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (3 across corpus):** `actxprxy!NdrProxyForwardingFunction28_0`, `msvidctl!NdrProxyForwardingFunction28_0`, `semgrps!NdrProxyForwardingFunction28`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction28()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction28(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction29`

**Kind:** `Function` | **Ordinal:** `58` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function29`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction29_0`, `msvidctl!NdrProxyForwardingFunction29_0`, `semgrps!NdrProxyForwardingFunction29`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (3 across corpus):** `actxprxy!NdrProxyForwardingFunction29_0`, `msvidctl!NdrProxyForwardingFunction29_0`, `semgrps!NdrProxyForwardingFunction29`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction29()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction29(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction3`

**Kind:** `Function` | **Ordinal:** `32` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function3`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction3_0`, `comsvcs!NdrProxyForwardingFunction3_0`, `cscobj!NdrProxyForwardingFunction3_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (57 across corpus):** `actxprxy!NdrProxyForwardingFunction3_0`, `comsvcs!NdrProxyForwardingFunction3_0`, `cscobj!NdrProxyForwardingFunction3_0`, `devicecompanionappinstall!NdrProxyForwardingFunction3`, `devicesetupmanagerapi!NdrProxyForwardingFunction3_0`, `dispex!NdrProxyForwardingFunction3_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction3()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction3(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction30`

**Kind:** `Function` | **Ordinal:** `59` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function30`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction30_0`, `msvidctl!NdrProxyForwardingFunction30_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (2 across corpus):** `actxprxy!NdrProxyForwardingFunction30_0`, `msvidctl!NdrProxyForwardingFunction30_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction30()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction30(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction31`

**Kind:** `Function` | **Ordinal:** `60` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function31`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction31_0`, `msvidctl!NdrProxyForwardingFunction31_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (2 across corpus):** `actxprxy!NdrProxyForwardingFunction31_0`, `msvidctl!NdrProxyForwardingFunction31_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction31()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction31(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction32`

**Kind:** `Function` | **Ordinal:** `61` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function32`; delegates to `combase!_guard_check_icall_nop`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction32()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction32(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction4`

**Kind:** `Function` | **Ordinal:** `33` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function4`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction4_0`, `comsvcs!NdrProxyForwardingFunction4_0`, `cscobj!NdrProxyForwardingFunction4_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (52 across corpus):** `actxprxy!NdrProxyForwardingFunction4_0`, `comsvcs!NdrProxyForwardingFunction4_0`, `cscobj!NdrProxyForwardingFunction4_0`, `devicecompanionappinstall!NdrProxyForwardingFunction4`, `devicesetupmanagerapi!NdrProxyForwardingFunction4_0`, `dispex!NdrProxyForwardingFunction4_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction4()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction4(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction5`

**Kind:** `Function` | **Ordinal:** `34` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function5`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction5_0`, `comsvcs!NdrProxyForwardingFunction5_0`, `cscobj!NdrProxyForwardingFunction5_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (51 across corpus):** `actxprxy!NdrProxyForwardingFunction5_0`, `comsvcs!NdrProxyForwardingFunction5_0`, `cscobj!NdrProxyForwardingFunction5_0`, `devicecompanionappinstall!NdrProxyForwardingFunction5`, `devicesetupmanagerapi!NdrProxyForwardingFunction5_0`, `dispex!NdrProxyForwardingFunction5_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction5()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction5(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction6`

**Kind:** `Function` | **Ordinal:** `35` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function6`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction6_0`, `comsvcs!NdrProxyForwardingFunction6_0`, `cscobj!NdrProxyForwardingFunction6_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (49 across corpus):** `actxprxy!NdrProxyForwardingFunction6_0`, `comsvcs!NdrProxyForwardingFunction6_0`, `cscobj!NdrProxyForwardingFunction6_0`, `devicecompanionappinstall!NdrProxyForwardingFunction6`, `devicesetupmanagerapi!NdrProxyForwardingFunction6_0`, `dispex!NdrProxyForwardingFunction6_0`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction6()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction6(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction7`

**Kind:** `Function` | **Ordinal:** `36` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function7`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction7_0`, `comsvcs!NdrProxyForwardingFunction7_0`, `cscobj!NdrProxyForwardingFunction7_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (27 across corpus):** `actxprxy!NdrProxyForwardingFunction7_0`, `comsvcs!NdrProxyForwardingFunction7_0`, `cscobj!NdrProxyForwardingFunction7_0`, `edgecontent!NdrProxyForwardingFunction7_0`, `es!NdrProxyForwardingFunction7_0`, `execmodelproxy!NdrProxyForwardingFunction7`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction7()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction7(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction8`

**Kind:** `Function` | **Ordinal:** `37` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function8`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction8_0`, `comsvcs!NdrProxyForwardingFunction8_0`, `edgecontent!NdrProxyForwardingFunction8_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (23 across corpus):** `actxprxy!NdrProxyForwardingFunction8_0`, `comsvcs!NdrProxyForwardingFunction8_0`, `edgecontent!NdrProxyForwardingFunction8_0`, `es!NdrProxyForwardingFunction8_0`, `execmodelproxy!NdrProxyForwardingFunction8`, `ieproxy!NdrProxyForwardingFunction8`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction8()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction8(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrProxyForwardingFunction9`

**Kind:** `Function` | **Ordinal:** `38` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Ndr Proxy Forwarding Function9`; delegates to `combase!_guard_check_icall_nop`; invoked by `actxprxy!NdrProxyForwardingFunction9_0`, `comsvcs!NdrProxyForwardingFunction9_0`, `edgecontent!NdrProxyForwardingFunction9_0`.

- **Direct Callees:** `combase!_guard_check_icall_nop`
- **Callers (22 across corpus):** `actxprxy!NdrProxyForwardingFunction9_0`, `comsvcs!NdrProxyForwardingFunction9_0`, `edgecontent!NdrProxyForwardingFunction9_0`, `es!NdrProxyForwardingFunction9_0`, `execmodelproxy!NdrProxyForwardingFunction9`, `ieproxy!NdrProxyForwardingFunction9`
- **Signature:** `void CBNT_WINAPI NdrProxyForwardingFunction9()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeNdrProxyForwardingFunction9(); !res.has_value()) { /* handle load error */ }
```

### `combase!NdrpFindInterface`

**Kind:** `Function` | **Ordinal:** `537` | **CC:** `stdcall` | **x86 stack:** `16B`

Wrapper in `combase.dll` around `ucrtbase!memcmp` (compares the first `count` bytes of two memory buffers lexicographically as unsigned bytes).

- **Direct Callees:** `ucrtbase!memcmp`
- **Callers (5 across corpus):** `combase!NdrpCreateDelegatedAsyncProxy`, `combase!NdrpCreateDelegatedAsyncStub`, `combase!NdrpCreateNonDelegatedAsyncProxy`, `combase!NdrpCreateNonDelegatedAsyncStub`, `ole32!SetIID@Interceptor`
- **Signature:** `std::uintptr_t CBNT_WINAPI NdrpFindInterface(std::uint64_t* arg1, void* riid, void** arg3, std::int32_t* arg4)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `in` | `8/4B` | Pointer (`std::uint64_t*`) referencing arg1 storage. |
| 1 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |
| 2 | `arg3` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg3. |
| 3 | `arg4` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing arg4 storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint64_t arg1Val{};
void* arg3Out = nullptr;
std::int32_t arg4Val{};
const auto res = CbNt::Layers::ComBase::InvokeNdrpFindInterface(&arg1Val, nullptr, &arg3Out, &arg4Val);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!ObjectStublessClient10`

**Kind:** `Function` | **Ordinal:** `9` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client10`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient10_0`, `blb_ps!ObjectStublessClient10_0`, `comsvcs!ObjectStublessClient10_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (47 across corpus):** `actxprxy!ObjectStublessClient10_0`, `blb_ps!ObjectStublessClient10_0`, `comsvcs!ObjectStublessClient10_0`, `cscobj!ObjectStublessClient10_0`, `ddp_ps!ObjectStublessClient10`, `dispex!ObjectStublessClient10_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient10()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient10(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient11`

**Kind:** `Function` | **Ordinal:** `10` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client11`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient11_0`, `blb_ps!ObjectStublessClient11_0`, `comsvcs!ObjectStublessClient11_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (46 across corpus):** `actxprxy!ObjectStublessClient11_0`, `blb_ps!ObjectStublessClient11_0`, `comsvcs!ObjectStublessClient11_0`, `cscobj!ObjectStublessClient11_0`, `ddp_ps!ObjectStublessClient11`, `dispex!ObjectStublessClient11_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient11()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient11(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient12`

**Kind:** `Function` | **Ordinal:** `11` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client12`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient12_0`, `blb_ps!ObjectStublessClient12_0`, `comsvcs!ObjectStublessClient12_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (47 across corpus):** `actxprxy!ObjectStublessClient12_0`, `blb_ps!ObjectStublessClient12_0`, `comsvcs!ObjectStublessClient12_0`, `cscobj!ObjectStublessClient12_0`, `ddp_ps!ObjectStublessClient12`, `dispex!ObjectStublessClient12_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient12()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient12(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient13`

**Kind:** `Function` | **Ordinal:** `12` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client13`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient13_0`, `blb_ps!ObjectStublessClient13_0`, `comsvcs!ObjectStublessClient13_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (46 across corpus):** `actxprxy!ObjectStublessClient13_0`, `blb_ps!ObjectStublessClient13_0`, `comsvcs!ObjectStublessClient13_0`, `cscobj!ObjectStublessClient13_0`, `ddp_ps!ObjectStublessClient13`, `dispex!ObjectStublessClient13_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient13()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient13(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient14`

**Kind:** `Function` | **Ordinal:** `13` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client14`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient14_0`, `blb_ps!ObjectStublessClient14_0`, `comsvcs!ObjectStublessClient14_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (43 across corpus):** `actxprxy!ObjectStublessClient14_0`, `blb_ps!ObjectStublessClient14_0`, `comsvcs!ObjectStublessClient14_0`, `cscobj!ObjectStublessClient14_0`, `ddp_ps!ObjectStublessClient14`, `dispex!ObjectStublessClient14_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient14()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient14(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient15`

**Kind:** `Function` | **Ordinal:** `14` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client15`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient15_0`, `blb_ps!ObjectStublessClient15_0`, `comsvcs!ObjectStublessClient15_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (37 across corpus):** `actxprxy!ObjectStublessClient15_0`, `blb_ps!ObjectStublessClient15_0`, `comsvcs!ObjectStublessClient15_0`, `cscobj!ObjectStublessClient15_0`, `edgecontent!ObjectStublessClient15_0`, `es!ObjectStublessClient15_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient15()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient15(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient16`

**Kind:** `Function` | **Ordinal:** `15` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client16`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient16_0`, `blb_ps!ObjectStublessClient16_0`, `comsvcs!ObjectStublessClient16_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (35 across corpus):** `actxprxy!ObjectStublessClient16_0`, `blb_ps!ObjectStublessClient16_0`, `comsvcs!ObjectStublessClient16_0`, `cscobj!ObjectStublessClient16_0`, `edgecontent!ObjectStublessClient16_0`, `es!ObjectStublessClient16_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient16()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient16(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient17`

**Kind:** `Function` | **Ordinal:** `16` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client17`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient17_0`, `blb_ps!ObjectStublessClient17_0`, `comsvcs!ObjectStublessClient17_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (32 across corpus):** `actxprxy!ObjectStublessClient17_0`, `blb_ps!ObjectStublessClient17_0`, `comsvcs!ObjectStublessClient17_0`, `cscobj!ObjectStublessClient17_0`, `edgecontent!ObjectStublessClient17_0`, `es!ObjectStublessClient17_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient17()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient17(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient18`

**Kind:** `Function` | **Ordinal:** `17` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client18`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient18_0`, `blb_ps!ObjectStublessClient18_0`, `comsvcs!ObjectStublessClient18_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (30 across corpus):** `actxprxy!ObjectStublessClient18_0`, `blb_ps!ObjectStublessClient18_0`, `comsvcs!ObjectStublessClient18_0`, `cscobj!ObjectStublessClient18_0`, `edgecontent!ObjectStublessClient18_0`, `es!ObjectStublessClient18_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient18()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient18(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient19`

**Kind:** `Function` | **Ordinal:** `18` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client19`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient19_0`, `blb_ps!ObjectStublessClient19_0`, `comsvcs!ObjectStublessClient19_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (28 across corpus):** `actxprxy!ObjectStublessClient19_0`, `blb_ps!ObjectStublessClient19_0`, `comsvcs!ObjectStublessClient19_0`, `cscobj!ObjectStublessClient19_0`, `edgecontent!ObjectStublessClient19_0`, `es!ObjectStublessClient19_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient19()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient19(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient20`

**Kind:** `Function` | **Ordinal:** `19` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client20`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient20_0`, `blb_ps!ObjectStublessClient20_0`, `comsvcs!ObjectStublessClient20_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (26 across corpus):** `actxprxy!ObjectStublessClient20_0`, `blb_ps!ObjectStublessClient20_0`, `comsvcs!ObjectStublessClient20_0`, `edgecontent!ObjectStublessClient20_0`, `es!ObjectStublessClient20_0`, `firewallapi!ObjectStublessClient20_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient20()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient20(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient21`

**Kind:** `Function` | **Ordinal:** `20` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client21`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient21_0`, `blb_ps!ObjectStublessClient21_0`, `comsvcs!ObjectStublessClient21_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (25 across corpus):** `actxprxy!ObjectStublessClient21_0`, `blb_ps!ObjectStublessClient21_0`, `comsvcs!ObjectStublessClient21_0`, `cscobj!ObjectStublessClient21_0`, `edgecontent!ObjectStublessClient21_0`, `es!ObjectStublessClient21_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient21()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient21(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient22`

**Kind:** `Function` | **Ordinal:** `21` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client22`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient22_0`, `blb_ps!ObjectStublessClient22_0`, `comsvcs!ObjectStublessClient22_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (25 across corpus):** `actxprxy!ObjectStublessClient22_0`, `blb_ps!ObjectStublessClient22_0`, `comsvcs!ObjectStublessClient22_0`, `edgecontent!ObjectStublessClient22_0`, `es!ObjectStublessClient22_0`, `firewallapi!ObjectStublessClient22_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient22()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient22(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient23`

**Kind:** `Function` | **Ordinal:** `22` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client23`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient23_0`, `blb_ps!ObjectStublessClient23_0`, `comsvcs!ObjectStublessClient23_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (23 across corpus):** `actxprxy!ObjectStublessClient23_0`, `blb_ps!ObjectStublessClient23_0`, `comsvcs!ObjectStublessClient23_0`, `edgecontent!ObjectStublessClient23_0`, `es!ObjectStublessClient23_0`, `firewallapi!ObjectStublessClient23_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient23()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient23(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient24`

**Kind:** `Function` | **Ordinal:** `23` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client24`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient24_0`, `comsvcs!ObjectStublessClient24_0`, `edgecontent!ObjectStublessClient24_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (22 across corpus):** `actxprxy!ObjectStublessClient24_0`, `comsvcs!ObjectStublessClient24_0`, `edgecontent!ObjectStublessClient24_0`, `es!ObjectStublessClient24_0`, `firewallapi!ObjectStublessClient24_0`, `ieproxy!ObjectStublessClient24`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient24()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient24(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient25`

**Kind:** `Function` | **Ordinal:** `24` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client25`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient25_0`, `comsvcs!ObjectStublessClient25_0`, `edgecontent!ObjectStublessClient25_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (21 across corpus):** `actxprxy!ObjectStublessClient25_0`, `comsvcs!ObjectStublessClient25_0`, `edgecontent!ObjectStublessClient25_0`, `es!ObjectStublessClient25_0`, `firewallapi!ObjectStublessClient25_0`, `ieproxy!ObjectStublessClient25`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient25()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient25(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient26`

**Kind:** `Function` | **Ordinal:** `25` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client26`; delegates to `combase!ObjectStubless`; invoked by `comsvcs!ObjectStublessClient26_0`, `edgecontent!ObjectStublessClient26_0`, `es!ObjectStublessClient26_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (19 across corpus):** `comsvcs!ObjectStublessClient26_0`, `edgecontent!ObjectStublessClient26_0`, `es!ObjectStublessClient26_0`, `firewallapi!ObjectStublessClient26_0`, `ieproxy!ObjectStublessClient26`, `locationframeworkinternalps!ObjectStublessClient26`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient26()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient26(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient27`

**Kind:** `Function` | **Ordinal:** `26` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client27`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient27_0`, `comsvcs!ObjectStublessClient27_0`, `edgecontent!ObjectStublessClient27_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (18 across corpus):** `actxprxy!ObjectStublessClient27_0`, `comsvcs!ObjectStublessClient27_0`, `edgecontent!ObjectStublessClient27_0`, `es!ObjectStublessClient27_0`, `ieproxy!ObjectStublessClient27`, `locationframeworkinternalps!ObjectStublessClient27`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient27()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient27(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient28`

**Kind:** `Function` | **Ordinal:** `27` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client28`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient28_0`, `comsvcs!ObjectStublessClient28_0`, `edgecontent!ObjectStublessClient28_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (14 across corpus):** `actxprxy!ObjectStublessClient28_0`, `comsvcs!ObjectStublessClient28_0`, `edgecontent!ObjectStublessClient28_0`, `es!ObjectStublessClient28_0`, `ieproxy!ObjectStublessClient28`, `locationframeworkinternalps!ObjectStublessClient28`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient28()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient28(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient29`

**Kind:** `Function` | **Ordinal:** `28` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client29`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient29_0`, `edgecontent!ObjectStublessClient29_0`, `ieproxy!ObjectStublessClient29`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (12 across corpus):** `actxprxy!ObjectStublessClient29_0`, `edgecontent!ObjectStublessClient29_0`, `ieproxy!ObjectStublessClient29`, `locationframeworkinternalps!ObjectStublessClient29`, `mfsvr!ObjectStublessClient29_0`, `msvidctl!ObjectStublessClient29_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient29()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient29(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient3`

**Kind:** `Function` | **Ordinal:** `2` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client3`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient3_0`, `blb_ps!ObjectStublessClient3_0`, `cdp!ObjectStublessClient3_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (32 across corpus):** `actxprxy!ObjectStublessClient3_0`, `blb_ps!ObjectStublessClient3_0`, `cdp!ObjectStublessClient3_0`, `comsvcs!ObjectStublessClient3_0`, `cscobj!ObjectStublessClient3_0`, `ddp_ps!ObjectStublessClient3`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient3()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient3(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient30`

**Kind:** `Function` | **Ordinal:** `29` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client30`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient30_0`, `edgecontent!ObjectStublessClient30_0`, `ieproxy!ObjectStublessClient30`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (8 across corpus):** `actxprxy!ObjectStublessClient30_0`, `edgecontent!ObjectStublessClient30_0`, `ieproxy!ObjectStublessClient30`, `msvidctl!ObjectStublessClient30_0`, `onecoreuapcommonproxystub!ObjectStublessClient30_0`, `semgrps!ObjectStublessClient30`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient30()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient30(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient31`

**Kind:** `Function` | **Ordinal:** `30` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client31`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient31_0`, `edgecontent!ObjectStublessClient31_0`, `ieproxy!ObjectStublessClient31`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (7 across corpus):** `actxprxy!ObjectStublessClient31_0`, `edgecontent!ObjectStublessClient31_0`, `ieproxy!ObjectStublessClient31`, `msvidctl!ObjectStublessClient31_0`, `onecoreuapcommonproxystub!ObjectStublessClient31_0`, `semgrps!ObjectStublessClient31`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient31()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient31(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient32`

**Kind:** `Function` | **Ordinal:** `31` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client32`; delegates to `combase!ObjectStubless`.

- **Direct Callees:** `combase!ObjectStubless`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient32()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient32(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient4`

**Kind:** `Function` | **Ordinal:** `3` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client4`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient4_0`, `blb_ps!ObjectStublessClient4_0`, `comsvcs!ObjectStublessClient4_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (36 across corpus):** `actxprxy!ObjectStublessClient4_0`, `blb_ps!ObjectStublessClient4_0`, `comsvcs!ObjectStublessClient4_0`, `cscobj!ObjectStublessClient4_0`, `ddp_ps!ObjectStublessClient4`, `edgecontent!ObjectStublessClient4_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient4()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient4(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient5`

**Kind:** `Function` | **Ordinal:** `4` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client5`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient5_0`, `blb_ps!ObjectStublessClient5_0`, `cdp!ObjectStublessClient5_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (38 across corpus):** `actxprxy!ObjectStublessClient5_0`, `blb_ps!ObjectStublessClient5_0`, `cdp!ObjectStublessClient5_0`, `comsvcs!ObjectStublessClient5_0`, `cscobj!ObjectStublessClient5_0`, `ddp_ps!ObjectStublessClient5`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient5()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient5(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient6`

**Kind:** `Function` | **Ordinal:** `5` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client6`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient6_0`, `blb_ps!ObjectStublessClient6_0`, `cdp!ObjectStublessClient6_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (36 across corpus):** `actxprxy!ObjectStublessClient6_0`, `blb_ps!ObjectStublessClient6_0`, `cdp!ObjectStublessClient6_0`, `comsvcs!ObjectStublessClient6_0`, `cscobj!ObjectStublessClient6_0`, `ddp_ps!ObjectStublessClient6`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient6()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient6(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient7`

**Kind:** `Function` | **Ordinal:** `6` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client7`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient7_0`, `blb_ps!ObjectStublessClient7_0`, `comsvcs!ObjectStublessClient7_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (56 across corpus):** `actxprxy!ObjectStublessClient7_0`, `blb_ps!ObjectStublessClient7_0`, `comsvcs!ObjectStublessClient7_0`, `cscobj!ObjectStublessClient7_0`, `ddp_ps!ObjectStublessClient7`, `devicecompanionappinstall!ObjectStublessClient7`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient7()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient7(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient8`

**Kind:** `Function` | **Ordinal:** `7` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client8`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient8_0`, `blb_ps!ObjectStublessClient8_0`, `comsvcs!ObjectStublessClient8_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (53 across corpus):** `actxprxy!ObjectStublessClient8_0`, `blb_ps!ObjectStublessClient8_0`, `comsvcs!ObjectStublessClient8_0`, `cscobj!ObjectStublessClient8_0`, `ddp_ps!ObjectStublessClient8`, `devicecompanionappinstall!ObjectStublessClient8`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient8()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient8(); !res.has_value()) { /* handle load error */ }
```

### `combase!ObjectStublessClient9`

**Kind:** `Function` | **Ordinal:** `8` | **CC:** `stdcall` | **x86 stack:** `0B`

Internal/undocumented `combase.dll` routine implementing `Object Stubless Client9`; delegates to `combase!ObjectStubless`; invoked by `actxprxy!ObjectStublessClient9_0`, `blb_ps!ObjectStublessClient9_0`, `comsvcs!ObjectStublessClient9_0`.

- **Direct Callees:** `combase!ObjectStubless`
- **Callers (51 across corpus):** `actxprxy!ObjectStublessClient9_0`, `blb_ps!ObjectStublessClient9_0`, `comsvcs!ObjectStublessClient9_0`, `cscobj!ObjectStublessClient9_0`, `ddp_ps!ObjectStublessClient9`, `dispex!ObjectStublessClient9_0`
- **Signature:** `void CBNT_WINAPI ObjectStublessClient9()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeObjectStublessClient9(); !res.has_value()) { /* handle load error */ }
```

### `combase!ProgIDFromCLSID`

**Kind:** `Function` | **Ordinal:** `538` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-progidfromclsid)

Retrieves the ProgID for a given CLSID.

- **Internal Behavior / Modes:** Accesses per-thread `TEB` state (`NtCurrentTeb()`).
- **Direct Callees:** `combase!wCoIsOle1Class`, `combase!GetComCatalogObject`, `combase!Release@CComCatalog`, `combase!GetProgId@CComClassInfo`, `combase!$make_unique_string_nothrow@V?$unique_any_t@V?$unique_storage@U?$resource_policy@PEAGP6AXPEAX@Z$1?CoTaskMemFree`, `combase!Return_Hr@in1diag3@details@wil`, `combase!TLSAllocData@COleTls`, `combase!wkProgIDFromCLSID`
- **Callers (37 across corpus):** `atl!AtlSetErrorInfo`, `cdosys!sub_180037FD0`, `comsvcs!AnalyzeRecord@CRMClerk`, `comsvcs!AtlSetErrorInfo@ATL`, `comsvcs!LoadEntry@CClerksCollection`, `comsvcs!LogAccessFailure@CSecurityCallCtx`
- **Signature:** `std::int32_t CBNT_WINAPI ProgIDFromCLSID(const void* clsid, void* lplpszProgID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `clsid` | `const void*` | `in` | `8/4B` | The CLSID for which the ProgID is to be requested. |
| 1 | `lplpszProgID` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives the ProgID string. The string that represents clsid includes enclosing braces. |

- **Returns:** This function can return the following values.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `REGDB_E_READREGDB`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeProgIDFromCLSID(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!PropVariantClear`

**Kind:** `Function` | **Ordinal:** `539` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-propvariantclear)

The PropVariantClear function frees all elements that can be freed in a given PROPVARIANT structure. For complex elements with known element pointers, the underlying elements are freed prior to freeing the containing element.

- **Direct Callees:** `combase!PropVariantClearWorker`
- **Callers (6,759 across corpus):** `aadcloudap!_Gtest_flag@tip2`, `aadcloudap!get_or_add_flag_under_lock@?$shared_data@$0A@$0A`, `aboutsettingshandlers!sub_180031A08`, `aboutsettingshandlers!sub_180043014`, `activationmanager!clear@?$vector_nothrow@Utest_flag@tip2`, `acwinrt!NS_ActivateAudioInterfaceAsyncXboxSupport::Match`
- **Signature:** `std::int32_t CBNT_WINAPI PropVariantClear(void* pvar)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvar` | `void*` | `in` | `8/4B` | A pointer to an initialized PROPVARIANT structure for which any deallocatable elements are to be freed. On return, all zeroes are written to the PROPVARIANT structure. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokePropVariantClear(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!PropVariantCopy`

**Kind:** `Function` | **Ordinal:** `540` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-propvariantcopy)

The PropVariantCopy function copies the contents of one PROPVARIANT structure to another.

- **Internal Behavior / Modes:** Dispatches `switch (vt)` across 10 case(s) (incl. `30`, `65`, `70`, `66`, `67`, `68`); Checks flag/bitmask branch(es): `vt & 0x1000`.
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `oleaut32!SysAllocString`, `oleaut32!VariantCopy`, `combase!CoTaskMemAlloc`, `ucrtbase!memmove`, `combase!AllocAndCopy`, `combase!CoTaskMemFree`, `combase!PropVariantCopy`, `combase!PropVariantClearWorker`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (760 across corpus):** `applicationframe!sub_180065E80`, `applicationframe!sub_180065F20`, `applicationframe!sub_180066900`, `applicationframe!sub_1800670D0`, `applicationframe!sub_1800677FC`, `audioresourceregistrar!AddExtendedTopologyInfo@EndpointInfo`
- **Signature:** `std::int32_t CBNT_WINAPI PropVariantCopy(void* pvarDest, const void* pvarSrc)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvarDest` | `void*` | `inout` | `8/4B` | Pointer to an uninitialized PROPVARIANT structure that receives the copy. |
| 1 | `pvarSrc` | `const void*` | `in` | `8/4B` | Pointer to the PROPVARIANT structure to be copied. |

- **Returns:** This function returns HRESULT.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `STG_E_INVALIDPARAMETER`, `STG_E_INSUFFICIENTMEMORY`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokePropVariantCopy(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!ReleaseFuncDescs`

**Kind:** `Function` | **Ordinal:** `541` | **CC:** `stdcall` | **x86 stack:** `8B`

Releases func descs.

- **Callers (2 across corpus):** `combase!GetVtbl`, `ole32!TryGetNdrTypeInfo`
- **Signature:** `std::uintptr_t CBNT_WINAPI ReleaseFuncDescs(std::uint16_t numMethods, std::uintptr_t arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `numMethods` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying num methods. |
| 1 | `arg2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg2. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeReleaseFuncDescs(0U, 0ULL);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoActivateInstance`

**Kind:** `Function` | **Ordinal:** `542` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-roactivateinstance)

Activates the specified Windows Runtime class.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!_RoActivateInstance`, `combase!Return_Hr@in1diag3@details@wil`, `combase!Return_Win32Msg@in1diag3@details@wil`
- **Callers (1,627 across corpus):** `aboutsettingshandlers!sub_180076ACC`, `aboutsettingshandlers!sub_18009E7D0`, `aboutsettingshandlers!sub_1800A8F84`, `abovelockapphost!sub_180017520`, `abovelockapphost!sub_18003D80C`, `abovelockapphost!sub_18003E74C`
- **Signature:** `std::int32_t CBNT_WINAPI RoActivateInstance(void* activatableClassId, void** activatableClassId_0)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `activatableClassId` | `void*` | `in` | `8/4B` | Type: HSTRING The class identifier that is associated with the activatable runtime class. |
| 1 | `activatableClassId_0` | `void**` | `out` | `8/4B` | Type: IInspectable A pointer to the activated instance of the runtime class. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `CO_E_NOTINITIALIZED`, `E_ACCESSDENIED`, `E_NOINTERFACE`, `E_OUTOFMEMORY`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
void* activatableClassId_0Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoActivateInstance(nullptr, &activatableClassId_0Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoCaptureErrorContext`

**Kind:** `Function` | **Ordinal:** `543` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rocaptureerrorcontext)

Saves the current error context so that it's available for later calls to the RoFailFastWithErrorContext function.

- **Direct Callees:** `combase!CoGetErrorInfo`, `combase!$As@UIRestrictedErrorInfo`, `combase!GetHrFromRestrictedErrorInfo`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!CaptureContext@CRestrictedError`, `combase!CoSetErrorInfo`, `combase!PutNewRestrictedErrorInfo`, `combase!GetRestrictedErrorInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (5 across corpus):** `windows.ai.agents!0hresult_error@winrt`, `windows.ai.agents!originate@hresult_error@winrt`, `windows.ai.agents!to_abi@hresult_error@winrt`, `windows.ai.agents!DllGetActivationFactory`, `windows.ai.agents!RoCaptureErrorContext_0`
- **Signature:** `std::int32_t CBNT_WINAPI RoCaptureErrorContext(std::uint32_t hrError)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hrError` | `std::uint32_t` | `in` | `4/4B` | The HRESULT associated with the error. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `S_FALSE`, `E_NOINTERFACE`, `E_INVALIDARG`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoCaptureErrorContext(0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoClearError`

**Kind:** `Function` | **Ordinal:** `544` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roclearerror)

Removes existing error information from the current thread environment block (TEB).

- **Direct Callees:** `combase!McGenEventWrite_EventWriteTransfer`, `combase!TlsClearErrorInfo`
- **Callers (12 across corpus):** `combase!RoTransformErrorImpl`, `windows.globalization!`Windows::Globalization::FormatContext::GetCalen`, `windows.globalization!`Windows::Globalization::FormatContext::LocaleSu`, `windows.ui.xaml.inkcontrols!$DoInvoke@V<lambda_fcc40a3f3f9515a700c9cee08bd85`, `windows.ui.xaml.maps!$DoInvoke@V<lambda_112bc1ad0ffc83474aaecbd9c51d0`, `windows.ui.xaml.maps!$DoInvoke@V<lambda_2177f903de41b4794383dc56401f9`
- **Signature:** `void CBNT_WINAPI RoClearError()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeRoClearError(); !res.has_value()) { /* handle load error */ }
```

### `combase!RoFailFastWithErrorContext`

**Kind:** `Function` | **Ordinal:** `545` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rofailfastwitherrorcontext)

Raises a non-continuable exception in the current process.

- **Direct Callees:** `combase!RoFailFastWithErrorContextInternal2`
- **Callers (1,006 across corpus):** `aboutsettingshandlers!RoFailFastWithErrorContext`, `aboutsettingshandlers!sub_180049940`, `activationmanager!FailfastWithContextCallback@details@wil`, `aicomponentmgmt!FailfastWithContextCallback@details@wil`, `appresolver!sub_180041400`, `bingmaps!<lambda_2980257166a5a672a10814ade607fbab>::opera`
- **Signature:** `void CBNT_WINAPI RoFailFastWithErrorContext(std::int32_t hrError)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hrError` | `std::int32_t` | `in` | `4/4B` | The HRESULT associated with the current error. The exception is raised for any value of hrError . |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeRoFailFastWithErrorContext(0); !res.has_value()) { /* handle load error */ }
```

### `combase!RoFailFastWithErrorContextInternal`

**Kind:** `Function` | **Ordinal:** `83` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Ro Fail Fast With Error Context Internal`.

- **Signature:** `void CBNT_WINAPI RoFailFastWithErrorContextInternal(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hrError` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying error. |
| 1 | `cStowedExceptions` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c stowed exceptions. |
| 2 | `aStowedExceptionPointers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned a stowed exception pointers. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    void* aStowedExceptionPointersOut = nullptr;
if (auto res = CbNt::Layers::ComBase::InvokeRoFailFastWithErrorContextInternal(0, 0U, &aStowedExceptionPointersOut); !res.has_value()) { /* handle load error */ }
```

### `combase!RoFailFastWithErrorContextInternal2`

**Kind:** `Function` | **Ordinal:** `82` | **CC:** `stdcall` | **x86 stack:** `12B`

Internal/undocumented `combase.dll` routine implementing `Ro Fail Fast With Error Context Internal2`.

- **Signature:** `void CBNT_WINAPI RoFailFastWithErrorContextInternal2(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hrError` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying error. |
| 1 | `cStowedExceptions` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying c stowed exceptions. |
| 2 | `aStowedExceptionPointers` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned a stowed exception pointers. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
    void* aStowedExceptionPointersOut = nullptr;
if (auto res = CbNt::Layers::ComBase::InvokeRoFailFastWithErrorContextInternal2(0, 0U, &aStowedExceptionPointersOut); !res.has_value()) { /* handle load error */ }
```

### `combase!RoFreeParameterizedTypeExtra`

**Kind:** `Function` | **Ordinal:** `546` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roparameterizediid/nf-roparameterizediid-rofreeparameterizedtypeextra)

Frees the handle allocated by RoGetParameterizedTypeInstanceIID .

- **Direct Callees:** `combase!1SimpleMetaDataBuffer@detail@Ro`, `combase!3@YAXPEAX_K@Z`
- **Signature:** `void CBNT_WINAPI RoFreeParameterizedTypeExtra(void* block)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `block` | `void*` | `in` | `8/4B` | Type: ROPARAMIIDHANDLE A handle to the IID. |

- **Returns:** Type: HRESULT If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeRoFreeParameterizedTypeExtra(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!RoGetActivatableClassRegistration`

**Kind:** `Function` | **Ordinal:** `547` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roregistrationapi/nf-roregistrationapi-rogetactivatableclassregistration)

Enables retrieving class registration information.

- **Direct Callees:** `ntdll!RtlAllocateHeap`, `combase!GetActivatableClassRegistration@CActivationStore`, `combase!Release@CActivationStore`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (11 across corpus):** `activationmanager!PrepareExtensionForActivate@AppActivation`, `audioendpointbuilder!EnumerateMidiSynth@CMidiBuilder`, `combase!GetDesktopApplicationPathIfPresentInClassRegistr`, `settingsenvironment.desktop!IsCameraCaptureRuntimeClassRegistered@Environmen`, `twinapi.appcore!ActivateSpecificInternal@CoreApplication@Core@Ap`, `twinapi.appcore!GetActivationFactory@ApplicationActivationFactor`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetActivatableClassRegistration(void* activatableClassId, void** activatableClassRegistration)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `activatableClassId` | `void*` | `in` | `8/4B` | Type: HSTRING The ID of the activatable class. |
| 1 | `activatableClassRegistration` | `void**` | `out` | `8/4B` | Type: PActivatableClassRegistration* The registration information about the activatable class. |

- **Returns:** Type: HRESULT If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* activatableClassRegistrationOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoGetActivatableClassRegistration(nullptr, &activatableClassRegistrationOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetActivationFactory`

**Kind:** `Function` | **Ordinal:** `548` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-rogetactivationfactory)

Gets the activation factory for the specified runtime class.

- **Direct Callees:** `combase!_RoGetActivationFactory`, `combase!Return_Hr@in1diag3@details@wil`, `ntdll!RtlDllShutdownInProgress`, `ntdll!RtlApplicationVerifierStop`, `combase!Return_Win32Msg@in1diag3@details@wil`
- **Syscall Reach:** `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (7,559 across corpus):** `aadwamextension!$CreateExternalObjectVector@VWebTokenResponse@Co`, `aadwamextension!$GetActivationFactory@V?$ComPtr@UITokenBrokerInt`, `aadwamextension!$GetActivationFactory@V?$ComPtr@UIWebProviderErr`, `aadwamextension!$GetActivationFactory@V?$ComPtr@UIWebTokenRespon`, `aarsvc!$CreateExternalObjectVector@VActivationSignalDet`, `aarsvc!$CreateExternalObjectVector@VConversationalAgent`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetActivationFactory(void* activatableClassId, void* iid, void* factory)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `activatableClassId` | `void*` | `in` | `8/4B` | Type: HSTRING The ID of the activatable class. |
| 1 | `iid` | `void*` | `in` | `8/4B` | Type: REFIID The reference ID of the interface. |
| 2 | `factory` | `void*` | `out` | `8/4B` | Type: void The activation factory. |

- **Returns:** Type: HRESULT If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_POSSIBLE_DEADLOCK`, `STATUS_BUFFER_OVERFLOW`, `STATUS_SUCCESS`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoGetActivationFactory(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetAgileReference`

**Kind:** `Function` | **Ordinal:** `549` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-rogetagilereference)

Creates an agile reference for an object specified by the given interface.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `options & 0xFFFFFFFE`.
- **Synchronization / Locks:** `Event / Wait`
- **Direct Callees:** `combase!QueryInterface@CInternalUnk@CStdIdentity`, `combase!$As@UINoMarshal`, `combase!InternalAddRef@?$ComPtr@VOutParameterMarshalingClient`, `combase!GitRegisterHlp`, `combase!EnableExtendedApartmentLifetime`, `combase!$Make@VCAgileReferenceToAgileObject`, `kernelbase!SetEvent`, `combase!IUnknown_QueryInterface_Proxy`, `combase!GetCurrentApartmentType`, `combase!GetCurrentComApartment`
- **Syscall Reach:** `NtSetEvent`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4,295 across corpus):** `aarsvc!$CreateGitHelper@U?$ITypedEventHandler@PEAVActiv`, `aboutsettingshandlers!RoGetAgileReference`, `aboutsettingshandlers!sub_18008E148`, `aboutsettingshandlers!sub_18008E2A0`, `abovelockapphost!sub_18000D4B0`, `abovelockapphost!sub_18000D620`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetAgileReference(std::int32_t param1, const void* gUID, void* iUnknown, void** iAgileReference)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | The registration options. |
| 1 | `gUID` | `const void*` | `in` | `8/4B` | The interface ID of the object for which an agile reference is being obtained. |
| 2 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer to the interface to be encapsulated in an agile reference. It must be the same type as riid . It may be a pointer to an in-process object or a pointer to a proxy of an object. |
| 3 | `iAgileReference` | `void**` | `out` | `8/4B` | The agile reference for the object. Call the Resolve method to localize the object into the apartment in which Resolve is called. |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_NOINTERFACE`, `CO_E_NOT_SUPPORTED`, `E_UNEXPECTED`, `ERROR_INVALID_HANDLE`, `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `STATUS_SUCCESS`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
void* iAgileReferenceOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoGetAgileReference(0, nullptr, nullptr, &iAgileReferenceOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetApartmentIdentifier`

**Kind:** `Function` | **Ordinal:** `550` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-rogetapartmentidentifier)

Gets a unique identifier for the current apartment.

- **Direct Callees:** `combase!CoGetApartmentIdentifier`
- **Callers (10 across corpus):** `dxgi!GetApartmentId@apartment_variable_platform@wil`, `osclient.api!GetMarshalByValueValueSetFactory@implementation@`, `osclient.api!ensure_current_apartment_variables@?$apartment_v`, `osclient.api!get_current_apartment_variable_storage@?$apartme`, `osclient.api!wil::details::apartment_variable_base<1,wil::apa`, `vccorlib140!GetActivationFactoryByPCWSTR`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetApartmentIdentifier(std::uint64_t* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint64_t*` | `out` | `8/4B` | A process-unique identifier for the current apartment. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
std::uint64_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeRoGetApartmentIdentifier(&arg1Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetErrorReportingFlags`

**Kind:** `Function` | **Ordinal:** `551` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rogeterrorreportingflags)

Gets the current reporting behavior of Windows Runtime error functions.

- **Callers (7 across corpus):** `firewallapi!NetworkIsolationDiagnoseConnectFailure`, `windows.media.audio!0CSuppressWinRTError`, `windows.ui.xaml!$GetValueByKnownIndex@W4VerticalAlignment@Xaml@U`, `windows.ui.xaml!GetValue@DependencyObject@DirectUI`, `windows.ui.xaml!GetValueByKnownIndex@DependencyObject@DirectUI`, `windows.ui.xaml!OriginateError@ErrorHelper@DirectUI`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetErrorReportingFlags(std::uint32_t* arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t*` | `out` | `8/4B` | Type: UINT32* A pointer to the bitmask of RO_ERROR_REPORTING_FLAGS values that represents the current error-reporting behavior. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`
```cpp
std::uint32_t arg1Val{};
const auto res = CbNt::Layers::ComBase::InvokeRoGetErrorReportingFlags(&arg1Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetMatchingRestrictedErrorInfo`

**Kind:** `Function` | **Ordinal:** `552` | **CC:** `stdcall` | **x86 stack:** `8B`

Retrieves matching restricted error info; delegates to `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!GetRestrictedErrorInfo`, `combase!RoOriginateError`, `oleaut32!SysFreeString`.

- **Direct Callees:** `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!GetRestrictedErrorInfo`, `combase!RoOriginateError`, `oleaut32!SysFreeString`
- **Callers (1,206 across corpus):** `aarsvc!$InvokeDelegates@V<lambda_55754a0b34f894202429a7`, `aboutsettingshandlers!sub_18000EF0C`, `abovelockapphost!sub_180027EB8`, `accountsrt!sub_18001051C`, `accountsrt!sub_1800240F0`, `activationmanager!$InvokeDelegates@V<lambda_470dfedb29dd42e256622e`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetMatchingRestrictedErrorInfo(std::int32_t error, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `error` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying error. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned arg2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `E_UNEXPECTED`, `S_FALSE`, `E_NOINTERFACE`, `E_INVALIDARG`
```cpp
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoGetMatchingRestrictedErrorInfo(0, &arg2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetParameterizedTypeInstanceIID`

**Kind:** `Function` | **Ordinal:** `553` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roparameterizediid/nf-roparameterizediid-rogetparameterizedtypeinstanceiid)

Computes the interface identifier (IID) of the interface or delegate type that results when a parameterized interface or delegate is instantiated with the specified type arguments.

- **Direct Callees:** `combase!0SimpleMetaDataBuffer@detail@Ro`, `combase!SendArguments@SimpleMetaDataBuilder@detail@Ro`, `combase!GuidFromName@detail@Ro`, `combase!1?$Vec@_K$0A`, `combase!1?$Vec@D$0BAA`, `combase!1SimpleMetaDataBuffer@detail@Ro`, `combase!_Grow@?$Vec@D$0BAA`, `ntdll!RtlAllocateHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `combase!Initialize@MetadataPInterfaceInstance@Marshaling`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetParameterizedTypeInstanceIID(std::uint32_t nameElementCount, const wchar_t** nameElements, const void* arg3, void* guidNamespace, void** arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `nameElementCount` | `std::uint32_t` | `in` | `4/4B` | Type: UINT32 Number of elements in nameElements. |
| 1 | `nameElements` | `const wchar_t**` | `in` | `8/4B` | Type: PCWSTR* A parsed Windows Runtime type name, as returned by the RoParseTypeName function. For example, "Windows.Foundation.Collections.IVector1", and "N1.N2.IFoo". |
| 2 | `arg3` | `const void*` | `in` | `8/4B` | Type: const IRoMetaDataLocator A callback to use for resolving metadata. An implementation should use the RoGetMetaDataFile function to discover the necessary metadata (.winmd) file and examine the metadata to determine the necessary type information. |
| 3 | `guidNamespace` | `void*` | `out` | `8/4B` | Type: GUID* The IID of the interface or delegate that corresponds with nameElements . |
| 4 | `arg5` | `void**` | `out, opt` | `8/4B` | Type: ROPARAMIIDHANDLE* Handle to the IID that corresponds with nameElements . |

- **Returns:** Type: HRESULT A failure may also occur if a type is inappropriate for the context in which it appears.
- **Possible Error / Status Codes:** `S_OK`, `E_OUTOFMEMORY`, `E_INVALIDARG`, `E_ABORT`, `E_UNEXPECTED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const wchar_t* nameElementsOut = nullptr;
void* arg5Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoGetParameterizedTypeInstanceIID(0U, &nameElementsOut, nullptr, nullptr, &arg5Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoGetServerActivatableClasses`

**Kind:** `Function` | **Ordinal:** `554` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roregistrationapi/nf-roregistrationapi-rogetserveractivatableclasses)

Retrieves the activatable classes that are registered for a given executable (EXE) server, which was registered under the package ID of the calling process.

- **Direct Callees:** `combase!HasEmbeddedNull@StringReference@Internal@Windows`, `combase!WindowsIsStringEmpty`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!WinRTGetServerInfo`, `combase!1String@Internal@Windows`, `combase!SplitStringsInMultiSz`, `combase!RoOriginateError`
- **Callers (1 across corpus):** `twinapi.appcore!RegisterApplicationServers@CoreApplication@Core@`
- **Signature:** `std::int32_t CBNT_WINAPI RoGetServerActivatableClasses(void* serverId, void** stringArray, std::uint32_t* count)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `serverId` | `void*` | `in` | `8/4B` | Type: HSTRING The name of the server to retrieve class registrations for. This server name is passed on the command line when the server is activated. |
| 1 | `stringArray` | `void**` | `out` | `8/4B` | Type: HSTRING A callee-allocated array of activatable class ID strings which the server is registered to serve. |
| 2 | `count` | `std::uint32_t*` | `out` | `8/4B` | Type: DWORD* The count of activatable class IDs returned in the activatableClassIds array. |

- **Returns:** Type: HRESULT The method returns S_OK on success, otherwise an error code, including the following.
- **Possible Error / Status Codes:** `S_OK`, `REGDB_E_CLASSNOTREG`, `E_ACCESSDENIED`, `E_INVALIDARG`
```cpp
void* stringArrayOut = nullptr;
std::uint32_t countVal{};
const auto res = CbNt::Layers::ComBase::InvokeRoGetServerActivatableClasses(nullptr, &stringArrayOut, &countVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoInitialize`

**Kind:** `Function` | **Ordinal:** `555` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-roinitialize)

Initializes the Windows Runtime on the current thread with the specified concurrency model.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!RoInitializeForApartmentType`, `combase!Return_Win32Msg@in1diag3@details@wil`, `combase!IsInSendMessageExPresent`, `combase!GetAppModelPolicyValue@ProcessToken`, `combase!Return_Hr@in1diag3@details@wil`
- **Callers (871 across corpus):** `aadjcsp!sub_180007AB0`, `aarsvc!$Initialize@USecurityPolicyEveryoneLocal@Service`, `aboutsettingshandlers!sub_18001D1A8`, `aboutsettingshandlers!sub_18001D4DC`, `aboutsettingshandlers!sub_18001DC08`, `aboutsettingshandlers!sub_180086B60`
- **Signature:** `std::int32_t CBNT_WINAPI RoInitialize(std::int32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::int32_t` | `in` | `4/4B` | Type: RO_INIT_TYPE The concurrency model for the thread. The default is RO_INIT_MULTITHREADED . |

- **Returns:** Type: HRESULT This function can return the standard return values E_INVALIDARG , E_OUTOFMEMORY , and E_UNEXPECTED , as well as the following values.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `S_FALSE`, `RPC_E_CHANGED_MODE`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoInitialize(0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoInspectCapturedStackBackTrace`

**Kind:** `Function` | **Ordinal:** `556` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roinspectcapturedstackbacktrace)

Provides a way to for debuggers to inspect a call stack from a target process.

- **Signature:** `std::int32_t CBNT_WINAPI RoInspectCapturedStackBackTrace(std::uintptr_t targetErrorInfoAddress, std::uint16_t machine, void* readMemoryCallback, void* context, std::uint32_t* frameCount, std::uint8_t* targetBackTraceAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetErrorInfoAddress` | `std::uintptr_t` | `in` | `8/4B` | The address of the error info object in the target process. Get the targetErrorInfoAddress by calling the RoInspectThreadErrorInfo function. |
| 1 | `machine` | `std::uint16_t` | `in` | `2/2B` | The machine to debug. |
| 2 | `readMemoryCallback` | `void*` | `in` | `8/4B` | A callback function to read the buffer from the target TEB address space. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Custom context data. |
| 4 | `frameCount` | `std::uint32_t*` | `out` | `8/4B` | The number of stack frames stored in the error object. |
| 5 | `targetBackTraceAddress` | `std::uint8_t*` | `out` | `8/4B` | The stack back trace address in the target process. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
std::uint32_t frameCountVal{};
const auto res = CbNt::Layers::ComBase::InvokeRoInspectCapturedStackBackTrace(0ULL, 0U, nullptr, nullptr, &frameCountVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoInspectThreadErrorInfo`

**Kind:** `Function` | **Ordinal:** `557` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roinspectthreaderrorinfo)

Gets the error object that represents the call stack at the point where the error originated

- **Signature:** `std::int32_t CBNT_WINAPI RoInspectThreadErrorInfo(std::uintptr_t arg1, std::int16_t arg2, void* arg3, std::uintptr_t arg4, std::uint64_t* arg5)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | The target thread environment block (TEB). |
| 1 | `arg2` | `std::int16_t` | `in` | `2/2B` | The machine to debug. |
| 2 | `arg3` | `void*` | `in` | `8/4B` | A callback function to read the buffer from the target TEB address space. |
| 3 | `arg4` | `std::uintptr_t` | `in, opt` | `8/4B` | Custom context data. |
| 4 | `arg5` | `std::uint64_t*` | `out` | `8/4B` | The address of the error object. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `CO_E_NOTINITIALIZED`
```cpp
std::uint64_t arg5Val{};
const auto res = CbNt::Layers::ComBase::InvokeRoInspectThreadErrorInfo(0ULL, 0, nullptr, 0ULL, &arg5Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoOriginateError`

**Kind:** `Function` | **Ordinal:** `558` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rooriginateerror)

Reports an error and an informative string to an attached debugger.

- **Direct Callees:** `combase!WindowsGetStringLen`, `combase!McGenEventWrite_EventWriteTransfer`, `combase!SendReport`
- **Callers (19,091 across corpus):** `aadtb!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aadtb!ActivateInstance@?$ActivationFactory@U?$Implemen`, `aadtb!GetRuntimeClassName@?$ActivationFactory@U?$Imple`, `aadtb!UnregisterCOMObject@?$Module@$00V?$DefaultModule`, `aadtb!UnregisterWinRTObject@?$Module@$00VInProcModule@`, `aadtb!RoOriginateError_0`
- **Signature:** `std::uintptr_t CBNT_WINAPI RoOriginateError(std::int32_t error, void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `error` | `std::int32_t` | `in` | `4/4B` | Type: HRESULT The error code associated with the error condition. If error is a success code, such as S_OK , the function has no effect and returns FALSE . |
| 1 | `string` | `void*` | `in` | `8/4B` | Type: HSTRING An informative string to help developers to correct the reported error condition. |

- **Returns:** Type: BOOL
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoOriginateError(0, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoOriginateErrorW`

**Kind:** `Function` | **Ordinal:** `559` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rooriginateerrorw)

Reports an error and an informative string to an attached debugger.

- **Direct Callees:** `combase!McGenEventWrite_EventWriteTransfer`, `combase!SendReport`
- **Callers (4,486 across corpus):** `aadtb!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aadtb!OriginateError@Diagnostics@Foundation@Windows`, `aadwamextension!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aarsvc!$ActivationFactoryCallback@$01@Details@WRL@Micro`, `aarsvc!DllGetActivationFactory`, `abovelockapphost!sub_1800168F0`
- **Signature:** `std::int32_t CBNT_WINAPI RoOriginateErrorW(std::int32_t param1, std::uint32_t param2, const wchar_t* str)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::int32_t` | `in` | `4/4B` | Type: HRESULT The error code associated with the error condition. If error is a success code, such as S_OK , the function has no effect and returns FALSE . |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Type: UINT The maximum number of characters in message , excluding the terminating NUL character. |
| 2 | `str` | `const wchar_t*` | `in` | `8/4B` | Type: PCWSTR An informative string to help developers to correct the reported error condition. |

- **Returns:** Type: BOOL
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoOriginateErrorW(0, 0U, L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoOriginateLanguageException`

**Kind:** `Function` | **Ordinal:** `560` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rooriginatelanguageexception)

Reports an error, an informative string, and an error object to an attached debugger.

- **Direct Callees:** `combase!WindowsGetStringLen`, `combase!McTemplateU0dzp_EventWriteTransfer`, `combase!SendReport`
- **Callers (616 across corpus):** `aboutsettingshandlers!RoOriginateLanguageException`, `aboutsettingshandlers!sub_18002447C`, `adpsvc!RoOriginateLanguageException`, `adpsvc!sub_18000833C`, `aicomponentmgmt!originate@hresult_error@winrt`, `aicomponentmgmt!RoOriginateLanguageException_0`
- **Signature:** `std::uintptr_t CBNT_WINAPI RoOriginateLanguageException(std::uint32_t error, void** string, void* error_0)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `error` | `std::uint32_t` | `in` | `4/4B` | The error code associated with the error condition. If error is a success code, like S_OK , the function has no effect and returns FALSE . This behavior enables calling the function when no error has occurred without causing an unwanted error message. |
| 1 | `string` | `void**` | `in, opt` | `8/4B` | An informative string to help developers to correct the reported error condition. |
| 2 | `error_0` | `void*` | `in` | `8/4B` | An error object that's apartment-agile, in-proc, and marshal-by-value across processes. This object should implement ILanguageExceptionStackBackTrace and ILanguageExceptionTransform if necessary. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* stringOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoOriginateLanguageException(0U, &stringOut, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoParameterizedTypeExtraGetTypeSignature`

**Kind:** `Function` | **Ordinal:** `561` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roparameterizediid/nf-roparameterizediid-roparameterizedtypeextragettypesignature)

Gets the type signature used to compute the IID from the last call to RoGetParameterizedTypeInstanceIID with the specified handle.

- **Signature:** `const char* CBNT_WINAPI RoParameterizedTypeExtraGetTypeSignature(void* rOPARAMIIDHANDLE)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rOPARAMIIDHANDLE` | `void*` | `in` | `8/4B` | Type: ROPARAMIIDHANDLE A handle to the IID. |

- **Returns:** Type: HRESULT If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoParameterizedTypeExtraGetTypeSignature(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!RoRegisterActivationFactories`

**Kind:** `Function` | **Ordinal:** `562` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-roregisteractivationfactories)

Registers an array out-of-process activation factories for a Windows Runtime exe server.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `combase!IsApartmentInitialized`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `combase!reset@?$com_ptr_t@UIUnknown`, `combase!WinRTGetRuntimeClassInfo`, `combase!CCRegisterWinRTActivationFactories`, `combase!Return_Hr@in1diag3@details@wil`, `combase!1?$com_ptr_t@VCMachineGlobalObjectTable`, `combase!FreeProcessHeap@details@wil`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (74 across corpus):** `aarsvc!$RegisterWinRTObject@$01@Details@WRL@Microsoft`, `activationmanager!$RegisterWinRTObject@$01@Details@WRL@Microsoft`, `adpsvc!sub_180010C1C`, `appreadiness!$RegisterWinRTObject@$01@Details@WRL@Microsoft`, `appxdeploymentserver!sub_1801F5060`, `assignedaccessmanagersvc!sub_18000BD50`
- **Signature:** `std::int32_t CBNT_WINAPI RoRegisterActivationFactories(std::uintptr_t arg1, void* activationFactoryCallbacks, std::uint32_t count, void** cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Type: HSTRING * An array of class identifiers that are associated with activatable runtime classes. |
| 1 | `activationFactoryCallbacks` | `void*` | `in` | `8/4B` | Type: PFNGETACTIVATIONFACTORY * An array of callback functions that you can use to retrieve the activation factories that correspond with activatableClassIds . |
| 2 | `count` | `std::uint32_t` | `in` | `4/4B` | Type: UINT32 The number of items in the activatableClassIds and activationFactoryCallbacks arrays. |
| 3 | `cookie` | `void**` | `out` | `8/4B` | Type: RO_REGISTRATION_COOKIE * A cookie that identifies the registered factories. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `CO_E_NOT_SUPPORTED`, `CO_E_NOTINITIALIZED`, `CO_E_ALREADYINITIALIZED`, `REGDB_E_CLASSNOTREG`, `ERROR_POSSIBLE_DEADLOCK`, `E_OUTOFMEMORY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
void* cookieOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoRegisterActivationFactories(0ULL, nullptr, 0U, &cookieOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoRegisterForApartmentShutdown`

**Kind:** `Function` | **Ordinal:** `563` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-roregisterforapartmentshutdown)

Registers an IApartmentShutdown callback to be invoked when the current apartment shuts down.

- **Direct Callees:** `combase!CoRegisterForApartmentShutdown`
- **Callers (10 across corpus):** `appxpackaging!RuntimeClassInitialize@CachedXmlSchemaCollection`, `appxsip!sub_18003C500`, `dxgi!RegisterForApartmentShutdown@apartment_variable_`, `osclient.api!RegisterForApartmentShutdown@apartment_variable_`, `vccorlib140!GetActivationFactoryByPCWSTR`
- **Signature:** `std::int32_t CBNT_WINAPI RoRegisterForApartmentShutdown(void* iApartmentShutdown, std::uint64_t* param2, void** param3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iApartmentShutdown` | `void*` | `in` | `8/4B` | The application-supplied IApartmentShutdown interface. |
| 1 | `param2` | `std::uint64_t*` | `out` | `8/4B` | The identifier for the current apartment. |
| 2 | `param3` | `void**` | `out` | `8/4B` | A cookie that you can use to unregister the callback. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
std::uint64_t param2Val{};
void* param3Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoRegisterForApartmentShutdown(nullptr, &param2Val, &param3Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoReportCapabilityCheckFailure`

**Kind:** `Function` | **Ordinal:** `564` | **CC:** `stdcall` | **x86 stack:** `16B`

Reports capability check failure; delegates to `combase!SendReport`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `combase!SendReport`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `firewallapi!NetworkIsolationDiagnoseConnectFailure`, `windows.storage!CheckCapabilityAndReportErrorArgsList`, `windows.storage!ReportMissingCapabilityForFolder@Internal@Storag`, `windows.ui.immersive!CheckCapabilityAndReportErrorArgsList`
- **Signature:** `std::int32_t CBNT_WINAPI RoReportCapabilityCheckFailure(std::uint32_t error, std::uint32_t cchMax, void* message, void* pExceptionObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `error` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying error. |
| 1 | `cchMax` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of max. |
| 2 | `message` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing message storage. |
| 3 | `pExceptionObject` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing exception object storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoReportCapabilityCheckFailure(0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoReportFailedDelegate`

**Kind:** `Function` | **Ordinal:** `565` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roreportfaileddelegate)

Triggers the Global Error Handler when a delegate failure occurs.

- **Direct Callees:** `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `kernel32!GetCurrentProcess`, `combase!CallErrorForwarder`, `kernel32!GetCurrentProcessId`, `kernelbase!QuirkIsEnabledForProcess`, `combase!InternalClose@?$HandleT@UHANDLENullTraits@HandleTraits@Wrappers@WRL@Microsoft`, `kernelbase!GetLastError`, `combase!RaiseException@Details@WRL@Microsoft`, `combase!_tlgKeywordOn`, `combase!$Write@U?$_tlgWrapperByRef@$0BA`
- **Callers (889 across corpus):** `aarsvc!$InvokeDelegates@V<lambda_55754a0b34f894202429a7`, `aboutsettingshandlers!sub_18000EF0C`, `accountsrt!sub_18001051C`, `accountsrt!sub_1800240F0`, `activationmanager!$InvokeDelegates@V<lambda_470dfedb29dd42e256622e`, `aepic!FireProgressErrorPropagationPolicyFilter@?$Error`
- **Signature:** `std::int32_t CBNT_WINAPI RoReportFailedDelegate(void* handler, void* pRestrictedErrorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `handler` | `void*` | `in` | `8/4B` | The delegate to report. |
| 1 | `pRestrictedErrorInfo` | `void*` | `in` | `8/4B` | The error to report. Call the GetRestrictedErrorInfo function to get the IRestrictedErrorInfo that represents the error. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `E_NOTIMPL`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoReportFailedDelegate(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoReportUnhandledError`

**Kind:** `Function` | **Ordinal:** `566` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roreportunhandlederror)

Triggers the Global Error Handler when an unhandled exception occurs.

- **Direct Callees:** `kernel32!GetCurrentProcess`, `combase!CallErrorForwarder`
- **Callers (7 across corpus):** `constraintindex.search!`Concurrency::details::_ExceptionHolder::ReportU`, `mapcontrolcore!sub_18000E034`, `msvcp_win!`Concurrency::details::_ExceptionHolder::ReportU`, `threadpoolwinrt!sub_1800062E0`, `windows.ui!1?$CCoreAsyncBase@U?$IAsyncOperation@_N@Foundati`, `windows.ui!_E?$CCoreAsyncBase@UIAsyncAction@Foundation@Wind`
- **Signature:** `std::int32_t CBNT_WINAPI RoReportUnhandledError(void* pRestrictedErrorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pRestrictedErrorInfo` | `void*` | `in` | `8/4B` | The error to report. Call the GetRestrictedErrorInfo function to get the IRestrictedErrorInfo that represents the error. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoReportUnhandledError(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoResolveRestrictedErrorInfoReference`

**Kind:** `Function` | **Ordinal:** `567` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roresolverestrictederrorinforeference)

Returns the IRestrictedErrorInfo interface pointer based on the given reference.

- **Direct Callees:** `combase!CRestrictedErrorObjectCF_CreateInstance`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`
- **Signature:** `std::int32_t CBNT_WINAPI RoResolveRestrictedErrorInfoReference(const wchar_t* arg1, void** arg2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `const wchar_t*` | `in` | `8/4B` | Type: PCWSTR Identifies an error object which contains relevant information for the specific error. |
| 1 | `arg2` | `void**` | `out` | `8/4B` | Type: IRestrictedErrorInfo The output parameter for the object associated with the given reference. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `CLASS_E_NOAGGREGATION`, `E_INVALIDARG`, `E_FAIL`
```cpp
void* arg2Out = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeRoResolveRestrictedErrorInfoReference(L"", &arg2Out);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoRevokeActivationFactories`

**Kind:** `Function` | **Ordinal:** `568` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-rorevokeactivationfactories)

Removes an array of registered activation factories from the Windows Runtime.

- **Direct Callees:** `combase!CoVrfCheckDangerousThreadAndProcessStateForComApi`, `ntdll!RtlDllShutdownInProgress`, `combase!Log_Win32Msg@in1diag3@details@wil`, `combase!RevokeWinRTLocalServers@CClassCache`
- **Callers (90 across corpus):** `aarsvc!UnregisterWinRTObject@?$Module@$01VSvcHostModule`, `activationmanager!UnregisterWinRTObject@?$Module@$01V?$DefaultModu`, `adpsvc!sub_180010984`, `adpsvc!sub_180010B74`, `adpsvc!sub_180010C1C`, `adpsvc!sub_180010DB8`
- **Signature:** `std::int32_t CBNT_WINAPI RoRevokeActivationFactories(void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cookie` | `void*` | `in` | `8/4B` | Type: RO_REGISTRATION_COOKIE |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `S_OK`, `ERROR_POSSIBLE_DEADLOCK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoRevokeActivationFactories(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!RoSetErrorReportingFlags`

**Kind:** `Function` | **Ordinal:** `569` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-roseterrorreportingflags)

Sets the reporting behavior of Windows Runtime error functions.

- **Callers (9 across corpus):** `appxdeploymentclient!EnsurePackageIsRegisteredByFamilyNameForUserWith`, `appxdeploymentclient!FindPackageByUserSecurityIdPackageFullName@Packa`, `appxdeploymentclient!FindPackagesByUserSecurityIdPackageFamilyNameWit`, `appxdeploymentclient!FindUsers@PackageManager@Deployment@Management@W`, `appxdeploymentclient!OriginateWinRTError`, `appxdeploymentclient!get_UserSecurityId@PackageUserInformation@Deploy`
- **Signature:** `std::uintptr_t CBNT_WINAPI RoSetErrorReportingFlags(std::uint32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Type: UINT32 A bitmask of RO_ERROR_REPORTING_FLAGS values. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoSetErrorReportingFlags(0U);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoTransformError`

**Kind:** `Function` | **Ordinal:** `570` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rotransformerror)

Reports a modified error and an informative string to an attached debugger.

- **Direct Callees:** `combase!WindowsGetStringLen`, `combase!RoTransformErrorImpl`
- **Callers (3,909 across corpus):** `aarsvc!$InvokeDelegates@V<lambda_55754a0b34f894202429a7`, `aarsvc!First@?$SimpleVectorView@W4ActivationSignalDetec`, `aarsvc!First@?$SimpleVectorView@W4ConversationalAgentVo`, `aarsvc!First@?$SimpleVectorView@W4SignalDetectorResourc`, `aarsvc!GetAt@?$SimpleVectorView@W4ConversationalAgentVo`
- **Signature:** `std::uintptr_t CBNT_WINAPI RoTransformError(std::int32_t oldError, std::uint32_t newError, void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `oldError` | `std::int32_t` | `in` | `4/4B` | Type: HRESULT The original error code associated with the error condition. |
| 1 | `newError` | `std::uint32_t` | `in` | `4/4B` | Type: HRESULT A different error code to associate with the error condition. If oldError and newError are the same, or both are success codes, such as S_OK , the function has no effect and returns FALSE . |
| 2 | `string` | `void*` | `in` | `8/4B` | Type: HSTRING An informative string to help developers to correct the reported error condition. |

- **Returns:** Type: BOOL
- **Possible Error / Status Codes:** `E_FAIL`, `E_FILENOTFOUND`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoTransformError(0, 0U, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoTransformErrorW`

**Kind:** `Function` | **Ordinal:** `571` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-rotransformerrorw)

Reports a transformed error and an informative string to an attached debugger.

- **Direct Callees:** `combase!RoTransformErrorImpl`
- **Callers (17 across corpus):** `licensemanager!CallCallbacks@Listener@LicenseInstance`, `mbussdapi!sub_1800038D4`, `msxml6!setErrorInfo@_dispatchImpl`, `provcore!TransformError@ErrorReportUtils`, `rpcss!GetProxyStubCLSIDForInterface@CWinRTActivationSt`, `rpcss!GetRuntimeClassInfo@CWinRTActivationStoreCatalog`
- **Signature:** `std::uintptr_t CBNT_WINAPI RoTransformErrorW(std::uintptr_t oldError, std::uintptr_t newError, const void* cchMax, const wchar_t* message)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `oldError` | `std::uintptr_t` | `in` | `8/4B` | Type: HRESULT The original error code associated with the error condition. |
| 1 | `newError` | `std::uintptr_t` | `in` | `8/4B` | Type: HRESULT The custom error code to associate with the error condition. If oldError and newError are the same, or both are success codes, such as S_OK , the function has no effect and returns FALSE . |
| 2 | `cchMax` | `const void*` | `in` | `8/4B` | Type: UINT The maximum number of characters in message , excluding the terminating null character. |
| 3 | `message` | `const wchar_t*` | `in` | `8/4B` | Type: PCWSTR An informative string to help developers to correct the reported error condition. |

- **Returns:** Type: BOOL
- **Possible Error / Status Codes:** `E_FAIL`, `E_FILENOTFOUND`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoTransformErrorW(0ULL, 0ULL, nullptr, L"");
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!RoUninitialize`

**Kind:** `Function` | **Ordinal:** `572` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-rouninitialize)

Closes the Windows Runtime on the current thread.

- **Direct Callees:** `combase!CoUninitialize`
- **Syscall Reach:** `NtQuerySystemInformation`, `NtRaiseHardError`, `NtRaiseException`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
- **Callers (1,069 across corpus):** `aarsvc!Uninitialize@ServiceModuleBase@Internal@Windows`, `aboutsettingshandlers!sub_18001319C`, `aboutsettingshandlers!sub_18001D1A8`, `aboutsettingshandlers!sub_18001D4DC`, `aboutsettingshandlers!sub_18001DC08`, `aboutsettingshandlers!sub_1800869A0`
- **Signature:** `void CBNT_WINAPI RoUninitialize()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `S_FALSE`, `ERROR_POSSIBLE_DEADLOCK`, `ERROR_ACCESS_DENIED`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `STATUS_FAIL_FAST_EXCEPTION`, `STATUS_TIMEOUT`, `STATUS_SUCCESS`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PARAMETER`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeRoUninitialize(); !res.has_value()) { /* handle load error */ }
```

### `combase!RoUnregisterForApartmentShutdown`

**Kind:** `Function` | **Ordinal:** `573` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roapi/nf-roapi-rounregisterforapartmentshutdown)

Unregisters a previously registered IApartmentShutdown interface.

- **Direct Callees:** `combase!CoUnregisterForApartmentShutdown`
- **Callers (15 across corpus):** `dxgi!1?$unique_storage@U?$resource_policy@PEAUAPARTME`, `osclient.api!1?$_List_node_emplace_op2@V?$allocator@U?$_List_`, `osclient.api!1?$_Node_handle@U?$_List_node@U?$pair@$$CB_KUapa`, `osclient.api!1?$list@U?$pair@$$CB_KUapartment_variable_storag`, `osclient.api!1?$pair@$$CB_KUapartment_variable_storage@?$apar`, `osclient.api!1?$unique_any_t@V?$unique_storage@U?$resource_po`
- **Signature:** `std::int32_t CBNT_WINAPI RoUnregisterForApartmentShutdown(void* cookie)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `cookie` | `void*` | `in` | `8/4B` | A registration cookie obtained from a previous call to the RoRegisterForApartmentShutdown function. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeRoUnregisterForApartmentShutdown(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!SetCleanupFlag`

**Kind:** `Function` | **Ordinal:** `574` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Set Cleanup Flag`; invoked by `ole32!Create@CRunningObjectTable`, `ole32!wCoGetClassExt`, `ole32!wCoGetClassPattern`.

- **Callers (3 across corpus):** `ole32!Create@CRunningObjectTable`, `ole32!wCoGetClassExt`, `ole32!wCoGetClassPattern`
- **Signature:** `void CBNT_WINAPI SetCleanupFlag(std::uint32_t arg1)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg1. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeSetCleanupFlag(0U); !res.has_value()) { /* handle load error */ }
```

### `combase!SetErrorInfo`

**Kind:** `Function` | **Ordinal:** `575` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/oleauto/nf-oleauto-seterrorinfo)

Sets the error information object for the current logical thread of execution.

- **Signature:** `std::int32_t CBNT_WINAPI SetErrorInfo(std::uint32_t dwReserved, void* perrinfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwReserved` | `std::uint32_t` | `in` | `4/4B` | Reserved for future use. Must be zero. |
| 1 | `perrinfo` | `void*` | `in, opt` | `8/4B` | An error object. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`, `DISP_E_EXCEPTION`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeSetErrorInfo(0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!SetRestrictedErrorInfo`

**Kind:** `Function` | **Ordinal:** `576` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/roerrorapi/nf-roerrorapi-setrestrictederrorinfo)

Sets the restricted error information object for the current thread.

- **Direct Callees:** `combase!IsRestrictedErrorObject`, `combase!InternalRelease@?$ComPtr@U?$IVector@PEAUHSTRING__`, `combase!$AsIID@V?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`, `oleaut32!SetErrorInfo`, `combase!QueryInterface@?$RuntimeClassImpl@U?$RuntimeClassFlags@$01@WRL@Microsoft`
- **Callers (1,157 across corpus):** `abovelockapphost!sub_180027EB8`, `accountsrt!sub_18000F818`, `activationmanager!EnsureStackSnapshot@?$DelegateTraits@$0?0@WRL@Mi`, `activationmanager!FailfastWithContextCallback@details@wil`, `activationmanager!RaiseRoOriginateOnWilExceptions@details@wil`, `aepic!ErrorCode@?$AsyncBase@U?$IAsyncOperationComplete`
- **Signature:** `std::int32_t CBNT_WINAPI SetRestrictedErrorInfo(void* iRestrictedErrorInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iRestrictedErrorInfo` | `void*` | `in` | `8/4B` | The restricted error information object associated with the current thread. |

- **Returns:** If this function succeeds, it returns S_OK . Otherwise, it returns an HRESULT error code.
- **Possible Error / Status Codes:** `S_OK`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeSetRestrictedErrorInfo(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!StringFromCLSID`

**Kind:** `Function` | **Ordinal:** `577` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromclsid)

Converts a CLSID into a string of printable characters. Different CLSIDs always convert to different strings.

- **Direct Callees:** `combase!CRetailMalloc_Alloc`, `combase!Return_Hr@in1diag3@details@wil`, `ucrtbase!memmove`, `ucrtbase!memset`, `ucrtbase!_o__errno`, `ucrtbase!_o__invalid_parameter_noinfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (795 across corpus):** `adsldp!sub_180026910`, `adsnt!sub_180031870`, `aeinv!SendEvent@ApplicationKb`, `amsi!AmsiComSecureLoadInProcServer`, `appcontracts!InitializeStreamSupport@BackgroundContractOperat`, `appcontracts!Utils::FormatGuidString`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromCLSID(const void* rclsid, void* lplpsz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The CLSID to be converted. |
| 1 | `lplpsz` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives a pointer to the resulting string. The string that represents rclsid includes enclosing braces. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`, `EINVAL`, `ERANGE`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeStringFromCLSID(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!StringFromGUID2`

**Kind:** `Function` | **Ordinal:** `578` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromguid2)

Converts a globally unique identifier (GUID) into a string of printable characters.

- **Callers (2,605 across corpus):** `aadauthhelper!0CorrelationId`, `aadauthhelper!GuidToString@StringUtility`, `aadauthhelper!OpenIdentityProviderKey@RegistryHelper`, `aadcloudap!0CorrelationId`, `aadcloudap!GuidToString@StringUtility`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromGUID2(const void* rguid, wchar_t* lpsz, std::int32_t cchMax)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rguid` | `const void*` | `in` | `8/4B` | The GUID to be converted. |
| 1 | `lpsz` | `wchar_t*` | `out` | `8/4B` | A pointer to a caller-allocated string variable to receive the resulting string. The string that represents rguid includes enclosing braces. |
| 2 | `cchMax` | `std::int32_t` | `in` | `4/4B` | The number of characters available in the lpsz buffer. |

- **Returns:** If the function succeeds, the return value is the number of characters in the returned string, including the null terminator. If the buffer is too small to contain the string, the return value is 0.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
wchar_t lpszBuf[64]{};
const auto res = CbNt::Layers::ComBase::InvokeStringFromGUID2(nullptr, lpszBuf, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!StringFromIID`

**Kind:** `Function` | **Ordinal:** `579` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-stringfromiid)

Converts an interface identifier into a string of printable characters.

- **Direct Callees:** `combase!wStringFromIID`
- **Callers (98 across corpus):** `audioeng!GetOverrideMaxDynamicObjectCount`, `audioeng!GetPackageFullNameIfSupportsSpatialTech@ASAR`, `audioses!GetOverrideMaxDynamicObjectCount`, `audiosrv!GetOverrideMaxDynamicObjectCount`, `catsrvut!OnPopulateCache@CEndpointsTable`, `catsrvut!OnUpdateStore@CEndpointsTable`
- **Signature:** `std::int32_t CBNT_WINAPI StringFromIID(const void* rclsid, void* lplpsz)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rclsid` | `const void*` | `in` | `8/4B` | The interface identifier to be converted. |
| 1 | `lplpsz` | `void*` | `out` | `8/4B` | The address of a pointer variable that receives a pointer to the resulting string. The string that represents rclsid includes enclosing braces. |

- **Returns:** This function can return the standard return values E_OUTOFMEMORY and S_OK.
- **Possible Error / Status Codes:** `E_OUTOFMEMORY`, `S_OK`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeStringFromIID(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!UpdateDCOMSettings`

**Kind:** `Function` | **Ordinal:** `580` | **CC:** `stdcall` | **x86 stack:** `0B`

Updates dcom settings; delegates to `combase!UpdateActivationSettings@CRpcResolver`.

- **Direct Callees:** `combase!UpdateActivationSettings@CRpcResolver`
- **Callers (2 across corpus):** `catsrvut!OnUpdateStore@CMachineSettings`, `comuid!sub_180071DC0`
- **Signature:** `void CBNT_WINAPI UpdateDCOMSettings()`

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeUpdateDCOMSettings(); !res.has_value()) { /* handle load error */ }
```

### `combase!UpdateProcessTracing`

**Kind:** `Function` | **Ordinal:** `84` | **CC:** `stdcall` | **x86 stack:** `8B`

Updates process tracing.

- **Signature:** `std::int32_t CBNT_WINAPI UpdateProcessTracing(std::uint32_t param1, std::int32_t param2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param1. |
| 1 | `param2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying param2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeUpdateProcessTracing(0U, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserFree`

**Kind:** `Function` | **Ordinal:** `581` | **CC:** `stdcall` | **x86 stack:** `4B`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Free`; invoked by `combase!WdtpInterfacePointer_UserFree64`.

- **Callers (1 across corpus):** `combase!WdtpInterfacePointer_UserFree64`
- **Signature:** `void CBNT_WINAPI WdtpInterfacePointer_UserFree(void* iUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!WdtpInterfacePointer_UserFree64`

**Kind:** `Function` | **Ordinal:** `582` | **CC:** `stdcall`

Wrapper in `combase.dll` around `combase!WdtpInterfacePointer_UserFree` (internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Free`; invoked by `combase!WdtpInterfacePointer_UserFree64`).

- **Direct Callees:** `combase!WdtpInterfacePointer_UserFree`
- **Signature:** `void CBNT_WINAPI WdtpInterfacePointer_UserFree64(void* iUnknown)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
if (auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserFree64(nullptr); !res.has_value()) { /* handle load error */ }
```

### `combase!WdtpInterfacePointer_UserMarshal`

**Kind:** `Function` | **Ordinal:** `583` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Marshal`; delegates to `combase!0CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!0CBaseMarshalingStreamOnBuffer`, `combase!CoMarshalInterface`; invoked by `combase!STGMEDIUM_UserMarshal`, `oleaut32!BRECORD_UserMarshal`, `oleaut32!LPSAFEARRAY_Marshal`.

- **Direct Callees:** `combase!0CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!0CBaseMarshalingStreamOnBuffer`, `combase!CoMarshalInterface`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `combase!STGMEDIUM_UserMarshal`, `oleaut32!BRECORD_UserMarshal`, `oleaut32!LPSAFEARRAY_Marshal`, `oleaut32!VARIANT_UserMarshal`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserMarshal(std::uint32_t* pFlags, std::uint32_t dwDestContext, std::uint8_t* pContext, void* pUnk, void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pFlags` | `std::uint32_t*` | `in` | `8/4B` | Bitmask or mode selector (`std::uint32_t*`) controlling flags behavior. |
| 1 | `dwDestContext` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying dest context. |
| 2 | `pContext` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing context storage. |
| 3 | `pUnk` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing unk storage. |
| 4 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t pFlagsVal{};
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserMarshal(&pFlagsVal, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserMarshal64`

**Kind:** `Function` | **Ordinal:** `584` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Marshal64`; delegates to `combase!0CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_4129802552`, `combase!0CBaseMarshalingStreamOnBuffer`; invoked by `combase!STGMEDIUM_UserMarshal64`, `oleaut32!BRECORD_UserMarshal64`, `oleaut32!LPSAFEARRAY_UserMarshal64`.

- **Direct Callees:** `combase!0CUserMarshalInfo`, `combase!AlignAndZeroGap`, `combase!__private_IsEnabled@?$FeatureImpl@U__WilFeatureTraits_Feature_4129802552`, `combase!0CBaseMarshalingStreamOnBuffer`, `combase!CoMarshalInterface`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `combase!STGMEDIUM_UserMarshal64`, `oleaut32!BRECORD_UserMarshal64`, `oleaut32!LPSAFEARRAY_UserMarshal64`, `oleaut32!VARIANT_UserMarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserMarshal64(void* uSER_MARSHAL_CB, std::uint32_t param2, std::uint8_t* param3, void* iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param2. |
| 2 | `param3` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing param3 storage. |
| 3 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 4 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `E_FAIL`, `E_OUTOFMEMORY`, `E_UNEXPECTED`, `S_OK`, `CO_E_NOTINITIALIZED`, `ERROR_POSSIBLE_DEADLOCK`, `E_INVALIDARG`, `CO_E_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserMarshal64(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserSize`

**Kind:** `Function` | **Ordinal:** `585` | **CC:** `stdcall` | **x86 stack:** `20B`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Size`; delegates to `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`; invoked by `combase!STGMEDIUM_UserSize`, `oleaut32!BRECORD_UserSize`, `oleaut32!LPSAFEARRAY_Size`.

- **Direct Callees:** `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `combase!STGMEDIUM_UserSize`, `oleaut32!BRECORD_UserSize`, `oleaut32!LPSAFEARRAY_Size`, `oleaut32!VARIANT_UserSize`
- **Signature:** `std::uintptr_t CBNT_WINAPI WdtpInterfacePointer_UserSize(std::uintptr_t arg1, std::uint8_t dwDestCtx, std::uint32_t arg3, void* pUnk, void* riid)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `arg1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying arg1. |
| 1 | `dwDestCtx` | `std::uint8_t` | `in` | `1/1B` | Value parameter (`std::uint8_t`) specifying dest ctx. |
| 2 | `arg3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying arg3. |
| 3 | `pUnk` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing unk storage. |
| 4 | `riid` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing riid storage. |

- **Returns:** Returns `std::uintptr_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserSize(0ULL, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserSize64`

**Kind:** `Function` | **Ordinal:** `586` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Size64`; delegates to `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`; invoked by `combase!STGMEDIUM_UserSize64`, `oleaut32!BRECORD_UserSize64`, `oleaut32!LPSAFEARRAY_UserSize64`.

- **Direct Callees:** `combase!SafeIntOnOverflow@?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!$AdditionThrow@V?$SafeIntExceptionHandler@VSafeIntTransmitException`, `combase!CoGetMarshalSizeMaxEx`, `rpcrt4!RpcRaiseException`
- **Callers (4 across corpus):** `combase!STGMEDIUM_UserSize64`, `oleaut32!BRECORD_UserSize64`, `oleaut32!LPSAFEARRAY_UserSize64`, `oleaut32!VARIANT_UserSize64`
- **Signature:** `std::uint32_t CBNT_WINAPI WdtpInterfacePointer_UserSize64(void* uSER_MARSHAL_CB, std::uint32_t param2, std::uint32_t param3, void* iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `param2` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param2. |
| 2 | `param3` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying param3. |
| 3 | `iUnknown` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing unknown storage. |
| 4 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserSize64(nullptr, 0U, 0U, nullptr, nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserUnmarshal`

**Kind:** `Function` | **Ordinal:** `587` | **CC:** `stdcall` | **x86 stack:** `16B`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Unmarshal`; delegates to `combase!0CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`; invoked by `oleaut32!BRECORD_GetCbRec`, `oleaut32!BRECORD_ValidateBuffer`, `oleaut32!SafeArray_RetrieveRecordSize`.

- **Direct Callees:** `combase!0CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`
- **Callers (6 across corpus):** `oleaut32!BRECORD_GetCbRec`, `oleaut32!BRECORD_ValidateBuffer`, `oleaut32!SafeArray_RetrieveRecordSize`, `oleaut32!BRECORD_UserUnmarshal`, `oleaut32!LPSAFEARRAY_Unmarshal`, `oleaut32!VARIANT_UserUnmarshal`
- **Signature:** `const std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserUnmarshal(void* pContext, const std::uint8_t* pBuffer, void** ppIf, void* IId)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `pBuffer` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying buffer input data. |
| 2 | `ppIf` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned if. |
| 3 | `IId` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing i id storage. |

- **Returns:** `const std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* ppIfOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserUnmarshal(nullptr, nullptr, &ppIfOut, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!WdtpInterfacePointer_UserUnmarshal64`

**Kind:** `Function` | **Ordinal:** `588` | **CC:** `stdcall`

Internal/undocumented `combase.dll` routine implementing `Wdtp Interface Pointer User Unmarshal64`; delegates to `combase!0CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`; invoked by `oleaut32!BRECORD_GetCbRec64`, `oleaut32!BRECORD_ValidateBuffer`, `oleaut32!SafeArray_RetrieveRecordSize`.

- **Direct Callees:** `combase!0CUserMarshalInfo`, `combase!WdtpInterfacePointer_UserUnmarshalWorker`
- **Callers (6 across corpus):** `oleaut32!BRECORD_GetCbRec64`, `oleaut32!BRECORD_ValidateBuffer`, `oleaut32!SafeArray_RetrieveRecordSize`, `oleaut32!BRECORD_UserUnmarshal64`, `oleaut32!LPSAFEARRAY_UserUnmarshal64`, `oleaut32!VARIANT_UserUnmarshal64`
- **Signature:** `std::uint8_t* CBNT_WINAPI WdtpInterfacePointer_UserUnmarshal64(void* uSER_MARSHAL_CB, std::uint8_t* param2, void** iUnknown, const void* gUID)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `uSER_MARSHAL_CB` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing ser marshal cb storage. |
| 1 | `param2` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing param2 storage. |
| 2 | `iUnknown` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned unknown. |
| 3 | `gUID` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying g uid input data. |

- **Returns:** `std::uint8_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
void* iUnknownOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeWdtpInterfacePointer_UserUnmarshal64(nullptr, nullptr, &iUnknownOut, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!WindowsCompareStringOrdinal`

**Kind:** `Function` | **Ordinal:** `589` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowscomparestringordinal)

Compares two specified HSTRING objects and returns an integer that indicates their relative position in a sort order.

- **Direct Callees:** `kernelbase!CompareStringOrdinal`, `combase!RoOriginateErrorW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1,024 across corpus):** `aadtb!<lambda_45f85cfd722cd71aac4e2019732f44ea>::opera`, `aadtb!<lambda_9b34b30cf6f0d3313313e9b772bf9c1c>::opera`, `aadtb!<lambda_e7469609675f36c112222ed73b5150a6>::opera`, `aadtb!<lambda_ff864333e6f8ce1ad6e0449deb9bc13d>::opera`, `aadtb!$_Find_if@PEBQE$AAVString@Platform`, `aadtb!$_Insert_nohint@AEAU?$pair@QE$AAVString@Platform`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsCompareStringOrdinal(void* string1, void* string2, std::int32_t* result)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The first string to compare. |
| 1 | `string2` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The second string to compare. |
| 2 | `result` | `std::int32_t*` | `in` | `8/4B` | Type: [out] INT32* A value that indicates the lexical relationship between string1 and string2 . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::int32_t resultVal{};
const auto res = CbNt::Layers::ComBase::InvokeWindowsCompareStringOrdinal(nullptr, nullptr, &resultVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsConcatString`

**Kind:** `Function` | **Ordinal:** `590` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsconcatstring)

Concatenates two specified strings.

- **Direct Callees:** `combase!Duplicate@CHSTRINGUtil`, `combase!RoOriginateErrorW`, `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (272 across corpus):** `aadtb!Concat@String@Platform`, `aadtb!__Platform_WindowsConcatString`, `accountsrt!sub_18001F3D8`, `activationmanager!RuntimeClassInitialize@AppActivation`, `appxdeploymentextensions.desktop!sub_180144130`, `appxdeploymentextensions.desktop!sub_18015EBC0`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsConcatString(void* string1, void* string2, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string1` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The first string to be concatenated. |
| 1 | `string2` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The second string to be concatenated. |
| 2 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* The concatenation of string1 and string2 . If string1 and string2 are NULL , newString is NULL . If either string1 or string2 is NULL , newString is a copy of the non-null string. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_ARITHMETIC_OVERFLOW`, `CO_E_CLASS_CREATE_FAILED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsConcatString(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsCreateString`

**Kind:** `Function` | **Ordinal:** `591` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowscreatestring)

Creates a new HSTRING based on the specified source string.

- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`, `combase!RoOriginateErrorW`, `combase!McGenEventWrite_EventWriteTransfer`, `combase!SendReport`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (13,463 across corpus):** `aadtb!0String@Platform`, `aadtb!__windowsCreateString@__winRT`, `aadtb!WindowsCreateString_0`, `aadwamextension!GetRuntimeClassName@AadWamExtensionWorker@Aad@Au`, `aadwamextension!Set@HString@Wrappers@WRL@Microsoft`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsCreateString(const wchar_t* sourceString, std::uint32_t length, void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `const wchar_t*` | `out, opt` | `8/4B` | Type: [in, optional] LPCWSTR The UTF-16LE-encoded text buffer to use as the source for the new HSTRING. |
| 1 | `length` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The length of sourceString , in Unicode characters. Must be 0 if sourceString is NULL . |
| 2 | `string` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A pointer to the newly created HSTRING, or NULL if an error occurs. Any existing content in string is overwritten. The HSTRING is a standard handle type. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_POINTER`, `ERROR_ARITHMETIC_OVERFLOW`, `CO_E_CLASS_CREATE_FAILED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsCreateString(L"", 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsCreateStringReference`

**Kind:** `Function` | **Ordinal:** `592` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowscreatestringreference)

Creates a new string reference based on the specified string.

- **Direct Callees:** `combase!RoOriginateErrorW`
- **Callers (13,849 across corpus):** `aadtb!<lambda_9b34b30cf6f0d3313313e9b772bf9c1c>::opera`, `aadtb!<lambda_ff864333e6f8ce1ad6e0449deb9bc13d>::opera`, `aadtb!CallWAMForCleanupWPJWhenDJPP@RecoveryStatics@Bro`, `aadtb!CheckRecoveryStartTimestampRecentAndUpdateIfNot@`, `aadtb!FindAllLocalSSOAccounts@ClientCache`, `aadtb!HostWithScheme@Url`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsCreateStringReference(const wchar_t* sourceString, std::uint32_t length, void* hstringHeader, void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sourceString` | `const wchar_t*` | `in` | `8/4B` | Type: [in] PCWSTR A null-terminated string to use as the source for the new HSTRING. A value of NULL represents the empty string, if the value of length is 0. Should be allocated on the stack frame. |
| 1 | `length` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The length of sourceString , in Unicode characters. Must be 0 if sourceString is NULL . If greater than 0, sourceString must have a terminating null character. |
| 2 | `hstringHeader` | `void*` | `in` | `8/4B` | Type: [out] HSTRING_HEADER * A pointer to a structure that the Windows Runtime uses to identify string as a string reference, or fast-pass string. |
| 3 | `string` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A pointer to the newly created string, or NULL if an error occurs. Any existing content in string is overwritten. The HSTRING is a standard handle type. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `E_POINTER`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsCreateStringReference(L"", 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsDeleteString`

**Kind:** `Function` | **Ordinal:** `593` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsdeletestring)

Decrements the reference count of a string buffer.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlFreeHeap`, `combase!MicrosoftTelemetryAssertTriggeredNoArgs`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (22,503 across corpus):** `aadtb!<lambda_45f85cfd722cd71aac4e2019732f44ea>::opera`, `aadtb!<lambda_45f85cfd722cd71aac4e2019732f44ea>::~<lam`, `aadtb!<lambda_9b34b30cf6f0d3313313e9b772bf9c1c>::opera`, `aadtb!<lambda_da609307c3bca27292b1716ded6694c0>::~<lam`, `aadtb!<lambda_e7469609675f36c112222ed73b5150a6>::opera`, `aadtb!<lambda_fce79bcfcda2502a2bb6531d31c0e321>::opera`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsDeleteString(void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `out` | `8/4B` | Type: [in] HSTRING The string to be deleted. If string is a fast-pass string created by WindowsCreateStringReference , or if string is NULL or empty, no action is taken and S_OK is returned. |

- **Returns:** Type: HRESULT This function always returns S_OK .
- **Possible Error / Status Codes:** `S_OK`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsDeleteString(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsDeleteStringBuffer`

**Kind:** `Function` | **Ordinal:** `594` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsdeletestringbuffer)

Discards a preallocated string buffer if it was not promoted to an HSTRING.

- **Direct Callees:** `combase!WindowsDeleteString`, `kernelbase!RaiseException`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (146 across corpus):** `aboutsettingshandlers!sub_1800733A4`, `aboutsettingshandlers!sub_1800840B0`, `accountsrt!sub_1800207A4`, `appcontracts!$GetNameForClientOfObjectHelper@$$A6AJPEAXPEAIPE`, `appcontracts!1?$unique_storage@U?$resource_policy@PEAUHSTRING`, `appcontracts!reset@?$unique_storage@U?$resource_policy@PEAUHS`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsDeleteStringBuffer(void* bufferHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bufferHandle` | `void*` | `in` | `8/4B` | Type: [in] HSTRING_BUFFER The buffer to discard. The WindowsDeleteStringBuffer function raises an exception if bufferHandle was not allocated by a call to the WindowsPreallocateStringBuffer function. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsDeleteStringBuffer(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsDuplicateString`

**Kind:** `Function` | **Ordinal:** `595` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsduplicatestring)

Creates a copy of the specified string.

- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`, `combase!RoOriginateErrorW`, `combase!McGenEventWrite_EventWriteTransfer`, `combase!SendReport`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (7,000 across corpus):** `aadtb!<lambda_45f85cfd722cd71aac4e2019732f44ea>::opera`, `aadtb!<lambda_9b34b30cf6f0d3313313e9b772bf9c1c>::opera`, `aadtb!<lambda_ff864333e6f8ce1ad6e0449deb9bc13d>::opera`, `aadtb!$_Copy_backward@PEAPE$AAVString@Platform`, `aadtb!$_Move@PEAPE$AAVString@Platform`, `aadtb!AllocateAndCopyElements@?$WriteOnlyArray@PE$AAVS`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsDuplicateString(void* string, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to be copied. |
| 1 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A copy of string . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_ARITHMETIC_OVERFLOW`, `CO_E_CLASS_CREATE_FAILED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsDuplicateString(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsGetStringLen`

**Kind:** `Function` | **Ordinal:** `596` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsgetstringlen)

Gets the length, in Unicode characters, of the specified string.

- **Callers (1,038 across corpus):** `aadtb!HexEncode@AadSettingsContainer`, `aadtb!__Platform_WindowsGetStringLen`, `aboutsettingshandlers!sub_180082A40`, `abovelockapphost!sub_180036220`, `accountsrt!sub_180027D6C`, `acpbackgroundmanagerpolicy!SetTaskEntryPoint@PreInstallTaskUtils@Execution`
- **Signature:** `std::uint32_t CBNT_WINAPI WindowsGetStringLen(void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string whose length is to be found. |

- **Returns:** Type: UINT32 The number of Unicode characters in string , including embedded null characters, but excluding the terminating null; or 0 if string is NULL .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsGetStringLen(nullptr);
if (res.has_value() && (true)) { /* consume *res */ }
```

### `combase!WindowsGetStringRawBuffer`

**Kind:** `Function` | **Ordinal:** `597` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsgetstringrawbuffer)

Retrieves the backing buffer for the specified string.

- **Callers (15,465 across corpus):** `aadtb!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aadtb!AddValidHostToList@Discovery`, `aadtb!AdjustAndSetDefaultUserAuthorityAndIDPInfo@Defau`, `aadtb!AppendPopPayload@RefreshTokenRequest`, `aadtb!CleanupCookie@CookieStoreStatics@BrowserSSO@AAD@`, `aadtb!CreateRequest@UserCertsStatics@BrokerPlugin@AAD@`
- **Signature:** `const wchar_t* CBNT_WINAPI WindowsGetStringRawBuffer(void* string, std::uint32_t* length)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in, opt` | `8/4B` | Type: [in, optional] HSTRING An optional string for which the backing buffer is to be retrieved. Can be NULL. |
| 1 | `length` | `std::uint32_t*` | `in, opt` | `8/4B` | Type: [out, optional] UINT32 \* An optional pointer to a UINT32. If NULL is passed for *length*, then it is ignored. |

- **Returns:** Type: PCWSTR A pointer to the buffer that provides the backing store for string , or the empty string if string is NULL or the empty string.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
std::uint32_t lengthVal{};
const auto res = CbNt::Layers::ComBase::InvokeWindowsGetStringRawBuffer(nullptr, &lengthVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `combase!WindowsInspectString`

**Kind:** `Function` | **Ordinal:** `598` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsinspectstring)

Provides a way to for debuggers to display the value of a Windows Runtime HSTRING in another address space, remotely, or from a dump.

- **Direct Callees:** `combase!WindowsInspectStringImpl`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsInspectString(std::uintptr_t targetHString, std::uint16_t machine, void* callback, void* context, std::uint32_t* length, std::uintptr_t* targetStringAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `targetHString` | `std::uintptr_t` | `in` | `8/4B` | [in] The HSTRING to inspect. |
| 1 | `machine` | `std::uint16_t` | `in` | `2/2B` | The format of the target address space. Valid values are IMAGE_FILE_MACHINE_AMD64 for Win64, IMAGE_FILE_MACHINE_I386 for Win32, or IMAGE_FILE_MACHINE_ARM for 32-bit ARM. |
| 2 | `callback` | `void*` | `in` | `8/4B` | [in] A callback function to read the string buffer from the target address space. This function is called before the length and targetStringAddress parameters are computed by the WindowsInspectString function. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | [in, optional] Custom context data passed to the callback. |
| 4 | `length` | `std::uint32_t*` | `in` | `8/4B` | [out] The length of the string in the target address space, if the call to callback is successful; otherwise, 0. |
| 5 | `targetStringAddress` | `std::uintptr_t*` | `in` | `8/4B` | [out] The target address of the raw PCWSTR , if the call to callback is successful; otherwise, NULL . |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t lengthVal{};
std::uintptr_t targetStringAddressVal{};
const auto res = CbNt::Layers::ComBase::InvokeWindowsInspectString(0ULL, 0U, nullptr, nullptr, &lengthVal, &targetStringAddressVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsInspectString2`

**Kind:** `Function` | **Ordinal:** `599` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsinspectstring2)

Provides a way to for debuggers to display the value of a Windows Runtime HSTRING in another address space, remotely, or from a dump.

- **Direct Callees:** `combase!WindowsInspectStringImpl`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsInspectString2(std::uint64_t param1, std::uint16_t param2, void* param3, void* param4, std::uint32_t* param5, std::uint64_t* param6)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `param1` | `std::uint64_t` | `in` | `8/8B` | [in] The HSTRING to inspect. |
| 1 | `param2` | `std::uint16_t` | `in` | `2/2B` | The format of the target address space. Valid values are IMAGE_FILE_MACHINE_AMD64 for Win64, IMAGE_FILE_MACHINE_I386 for Win32, or IMAGE_FILE_MACHINE_ARM for 32-bit ARM. |
| 2 | `param3` | `void*` | `in` | `8/4B` | [in] A callback function to read the string buffer from the target address space. This function is called before the length and targetStringAddress parameters are computed by the WindowsInspectString2 function. |
| 3 | `param4` | `void*` | `in, opt` | `8/4B` | [in, optional] Custom context data passed to the callback. |
| 4 | `param5` | `std::uint32_t*` | `in` | `8/4B` | [out] The length of the string in the target address space, if the call to callback is successful; otherwise, 0. |
| 5 | `param6` | `std::uint64_t*` | `in` | `8/4B` | [out] The target address of the raw PCWSTR , if the call to callback is successful; otherwise, NULL . |

- **Returns:** This function can return one of these values.
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
std::uint32_t param5Val{};
std::uint64_t param6Val{};
const auto res = CbNt::Layers::ComBase::InvokeWindowsInspectString2(0ULL, 0U, nullptr, nullptr, &param5Val, &param6Val);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsIsStringEmpty`

**Kind:** `Function` | **Ordinal:** `600` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsisstringempty)

Indicates whether the specified string is the empty string.

- **Callers (1,700 across corpus):** `aadtb!<lambda_9b34b30cf6f0d3313313e9b772bf9c1c>::opera`, `aadtb!<lambda_ff864333e6f8ce1ad6e0449deb9bc13d>::opera`, `aadtb!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aadtb!8AccountId`, `aadtb!CompleteRequest@AuthenticationContext`, `aadtb!CompleteRequestLegacy@AuthenticationContext`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsIsStringEmpty(void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to be tested for content. |

- **Returns:** Type: BOOL TRUE if string is NULL or the empty string; otherwise, FALSE .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsIsStringEmpty(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsPreallocateStringBuffer`

**Kind:** `Function` | **Ordinal:** `601` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowspreallocatestringbuffer)

Allocates a mutable character buffer for use in HSTRING creation.

- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `combase!RoOriginateErrorW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (113 across corpus):** `aboutsettingshandlers!sub_1800840B0`, `accountsrt!sub_1800213D0`, `appcontracts!$GetNameForClientOfObjectHelper@$$A6AJPEAXPEAIPE`, `appcontracts!$str_build_nothrow@V?$unique_any_t@V?$unique_sto`, `appxdeploymentextensions.desktop!sub_180047670`, `appxdeploymentextensions.desktop!sub_1800CD3A0`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsPreallocateStringBuffer(std::uint32_t length, wchar_t** charBuffer, void* bufferHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `length` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The size of the buffer to allocate. A value of zero corresponds to the empty string. |
| 1 | `charBuffer` | `wchar_t**` | `in` | `8/4B` | Type: [out] WCHAR The mutable buffer that holds the characters. Note that the buffer already contains a terminating NULL character. |
| 2 | `bufferHandle` | `void*` | `in` | `8/4B` | Type: [out] HSTRING_BUFFER * The preallocated string buffer, or NULL if length is 0. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `E_OUTOFMEMORY`, `ERROR_ARITHMETIC_OVERFLOW`, `CO_E_CLASS_CREATE_FAILED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
wchar_t* charBufferOut = nullptr;
const auto res = CbNt::Layers::ComBase::InvokeWindowsPreallocateStringBuffer(0U, &charBufferOut, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsPromoteStringBuffer`

**Kind:** `Function` | **Ordinal:** `602` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowspromotestringbuffer)

Creates an HSTRING from the specified HSTRING_BUFFER .

- **Direct Callees:** `combase!RoOriginateErrorW`, `combase!Release@STRING_OPAQUE`
- **Callers (79 across corpus):** `aboutsettingshandlers!sub_1800733A4`, `accountsrt!sub_1800213D0`, `appcontracts!$GetNameForClientOfObjectHelper@$$A6AJPEAXPEAIPE`, `appcontracts!make_hstring_from_buffer_nothrow@wil`, `appxdeploymentextensions.desktop!sub_1800CF78C`, `appxdeploymentextensions.onecore!InitializeFromStringArray@MultiString`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsPromoteStringBuffer(void* bufferHandle, void* string)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `bufferHandle` | `void*` | `in` | `8/4B` | Type: [in] HSTRING_BUFFER The buffer to use for the new HSTRING. You must use the WindowsPreallocateStringBuffer function to create the HSTRING_BUFFER . |
| 1 | `string` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* The newly created HSTRING that contains the contents of bufferHandle . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_POINTER`, `E_INVALIDARG`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsPromoteStringBuffer(nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsReplaceString`

**Kind:** `Function` | **Ordinal:** `603` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsreplacestring)

Replaces all occurrences of a set of characters in the specified string with another set of characters to create a new string.

- **Direct Callees:** `combase!WindowsIsStringEmpty`, `combase!ReplaceInTwoPasses@CHSTRINGUtil`, `combase!RoOriginateErrorW`, `combase!ReplaceWithSameLength@CHSTRINGUtil`
- **Callers (20 across corpus):** `bcastdvruserservice!CleanupStringForFilename@GameDVRUtility@Internal`, `courtesyengine!ReplacePayloadQuestionParameters@Siuf@Internal@W`, `dlnashext!Replace@StringReference@Internal@Windows`, `edgecontent!FormatResourceString@AnnotationUtils`, `edgecontent!GetAssetFile@EpubUriToStreamOperation`, `edgecontent!ProcessDOMStringForSave@DOMHelpers@AnnotationUti`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsReplaceString(void* string, void* stringReplaced, void* stringReplaceWith, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The original string. |
| 1 | `stringReplaced` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to be replaced. |
| 2 | `stringReplaceWith` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to replace all occurrences of stringReplaced . If this parameter is NULL , all instances of stringReplaced are removed. |
| 3 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A string that is equivalent to the original, except that all instances of stringReplaced are replaced with stringReplaceWith . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsReplaceString(nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsStringHasEmbeddedNull`

**Kind:** `Function` | **Ordinal:** `604` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowsstringhasembeddednull)

Indicates whether the specified string has embedded null characters.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `string & 0x10`.
- **Direct Callees:** `combase!RoOriginateErrorW`
- **Callers (760 across corpus):** `aadtb!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aadwamextension!$GetActivationFactory@$00@Details@WRL@Microsoft`, `aarsvc!$ActivationFactoryCallback@$01@Details@WRL@Micro`, `aarsvc!DllGetActivationFactory`, `abovelockapphost!sub_1800168F0`, `accountsrt!sub_180003C30`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsStringHasEmbeddedNull(void* string, std::int32_t* hasEmbedNull)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to test for embedded null characters. |
| 1 | `hasEmbedNull` | `std::int32_t*` | `in` | `8/4B` | Type: [out] BOOL* TRUE if string has one or more embedded null characters; otherwise, FALSE . FALSE if string is NULL or the empty string. |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`
```cpp
std::int32_t hasEmbedNullVal{};
const auto res = CbNt::Layers::ComBase::InvokeWindowsStringHasEmbeddedNull(nullptr, &hasEmbedNullVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsSubstring`

**Kind:** `Function` | **Ordinal:** `605` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowssubstring)

Retrieves a substring from the specified string. The substring starts at the specified character position.

- **Direct Callees:** `combase!WindowsIsStringEmpty`, `combase!CreateString@CHSTRINGUtil`, `combase!RoOriginateErrorW`
- **Callers (16 across corpus):** `edgecontent!ProcessDOMStringForSave@DOMHelpers@AnnotationUti`, `edgecontent!IsSubPath`, `languageoverlayutil!GetBcp47TagFromPackageFamilyName`, `locationframework!sub_1800F942C`, `twinapi.appcore!RegisterApplicationServers@CoreApplication@Core@`, `windows.applicationmodel.store!sub_1800B57B0`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsSubstring(void* string, std::uint32_t startIndex, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The original string. |
| 1 | `startIndex` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The zero-based starting character position of a substring in this instance. |
| 2 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A string that is equivalent to the substring that begins at startIndex in string , or NULL if startIndex is equal to the length of string . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_BOUNDS`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsSubstring(nullptr, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsSubstringWithSpecifiedLength`

**Kind:** `Function` | **Ordinal:** `606` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowssubstringwithspecifiedlength)

Retrieves a substring from the specified string. The substring starts at a specified character position and has a specified length.

- **Direct Callees:** `kernelbase!GetProcessHeap`, `ntdll!RtlAllocateHeap`, `ucrtbase!memmove`, `combase!RoOriginateErrorW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (97 across corpus):** `abovelockapphost!sub_18003BC68`, `activationmanager!v_GetActivationKind@CActivatedEventArgsBase`, `appointmentactivation!sub_180016CC0`, `cloudexperiencehost!sub_180067474`, `contentdeliverymanager.utilities!sub_1800934F8`, `coreshell!sub_180140614`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsSubstringWithSpecifiedLength(void* string, std::uint32_t startIndex, std::uint32_t length, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The original string. |
| 1 | `startIndex` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The zero-based starting character position of a substring in this instance. |
| 2 | `length` | `std::uint32_t` | `in` | `4/4B` | Type: [in] UINT32 The number of characters in the substring. |
| 3 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* A string that is equivalent to the substring that begins at startIndex in string , or NULL if startIndex is equal to the length of string . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_BOUNDS`, `E_OUTOFMEMORY`, `ERROR_ARITHMETIC_OVERFLOW`, `CO_E_CLASS_CREATE_FAILED`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsSubstringWithSpecifiedLength(nullptr, 0U, 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsTrimStringEnd`

**Kind:** `Function` | **Ordinal:** `607` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowstrimstringend)

Removes all trailing occurrences of a specified set of characters from the source string.

- **Direct Callees:** `combase!WindowsIsStringEmpty`, `combase!`anonymous namespace'::__std_find_trivial<`anonymous namespace'::_Find_traits_2,unsigned short>`, `combase!Duplicate@CHSTRINGUtil`, `combase!RoOriginateErrorW`, `combase!CreateString@CHSTRINGUtil`
- **Callers (20 across corpus):** `dcomp!RuntimeClassInitialize@EdgyExperienceSource@Inte`, `dialclient!TrimEnd@String@Internal@Windows`, `enterprisemodernappmgmtcsp!RemoveWhitespace@EnterpriseModernAppManagement`, `inputhost!sub_1800F1EE0`, `networkmobilesettings!SetValue@CConnectionNetworkProfileListSearchSett`, `networkmobilesettings!_TrimString@CIpFamilyConfig@DataModel@SystemSett`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsTrimStringEnd(void* string, void* trimString, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to be trimmed. |
| 1 | `trimString` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The characters to remove from string . |
| 2 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* The string that remains after all occurrences of characters in the trimString parameter are removed from the end of string , or NULL if trimString contains all of the characters in string . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`, `ERROR_ARITHMETIC_OVERFLOW`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsTrimStringEnd(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `combase!WindowsTrimStringStart`

**Kind:** `Function` | **Ordinal:** `608` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/winstring/nf-winstring-windowstrimstringstart)

Removes all leading occurrences of a specified set of characters from the source string.

- **Direct Callees:** `combase!RoOriginateErrorW`, `combase!WindowsIsStringEmpty`, `combase!$SeekTrimmingCharacters@PEBG@CHSTRINGUtil`, `combase!Duplicate@CHSTRINGUtil`, `combase!CreateString@CHSTRINGUtil`
- **Callers (17 across corpus):** `dcomp!RuntimeClassInitialize@EdgyExperienceSource@Inte`, `enterprisemodernappmgmtcsp!RemoveWhitespace@EnterpriseModernAppManagement`, `inputhost!sub_1800F1EE0`, `networkmobilesettings!SetValue@CConnectionNetworkProfileListSearchSett`, `networkmobilesettings!_TrimString@CIpFamilyConfig@DataModel@SystemSett`, `settingshandlers_batteryusage!SetAppSearchString@UsageDataSingleton2@BatteryUs`
- **Signature:** `std::int32_t CBNT_WINAPI WindowsTrimStringStart(void* string, void* trimString, void* newString)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The string to be trimmed. |
| 1 | `trimString` | `void*` | `in` | `8/4B` | Type: [in] HSTRING The characters to remove from string . |
| 2 | `newString` | `void*` | `in` | `8/4B` | Type: [out] HSTRING* The string that remains after all occurrences of characters in the trimString parameter are removed from the start of string , or NULL if trimString contains all of the characters in string . |

- **Returns:** Type: HRESULT This function can return one of these values.
- **Possible Error / Status Codes:** `S_OK`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
const auto res = CbNt::Layers::ComBase::InvokeWindowsTrimStringStart(nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```
